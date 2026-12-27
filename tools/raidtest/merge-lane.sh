#!/usr/bin/env bash
# usage: merge-lane.sh <branch> <subject> [repo]
set -u
BRANCH=$1 SUBJECT=$2
REPO=${3:-/g/DevStuff/GitHub/azerothcore-wotlk-pb/modules/mod-playerbots}
LOCKS=${RT_LOCKS:-G:/DevStuff/GitHub/.wave-loop/locks}
if [ -f "$LOCKS/server/owner" ] && grep -v "^raidtest window: " "$LOCKS/server/owner" | grep -q "rebuild"; then
  echo "refused: a rebuild reads the source tree: $(cat "$LOCKS/server/owner")"; exit 1
fi
if [ -d "$LOCKS/build" ]; then
  echo "refused: a build reads the source tree: $(cat "$LOCKS/build/owner" 2>/dev/null)"; exit 1
fi
cd "$REPO" || exit 1
COMMITS=$(git log --oneline "HEAD..$BRANCH") || exit 1
if [ -z "$COMMITS" ]; then echo "refused: $BRANCH has no commits ahead of $(git branch --show-current)"; exit 1; fi
echo "$COMMITS"
if ! TREE=$(git merge-tree --write-tree --name-only HEAD "$BRANCH"); then
  echo "refused: the merge conflicts in:"; echo "$TREE" | tail -n +2 | sed '/^$/,$d'; exit 1
fi
DIFF=$(git diff "HEAD...$BRANCH" -- src)
REMOVED=$(printf '%s\n' "$DIFF" | grep -E '^-\s*(//|/\*)' | sed -E 's/^-\s*//; s/\s+$//' | LC_ALL=C sort -u)
ADDED=$(printf '%s\n' "$DIFF" | grep -E '^\+\s*(//|/\*)' | sed -E 's/^\+\s*//; s/\s+$//' | grep -vxF '/*' \
  | LC_ALL=C sort -u | LC_ALL=C comm -23 - <(printf '%s\n' "$REMOVED"))
if [ -n "$ADDED" ] && [ -n "${RT_ALLOW_COMMENTS:-}" ]; then
  ADDED=$(printf '%s\n' "$ADDED" | grep -vxF -f <(printf '%s\n' "$RT_ALLOW_COMMENTS" | sed '/^$/d'))
fi
if [ -n "$ADDED" ]; then echo "refused: the lane adds comment lines under src/:"; echo "$ADDED" | head -10; exit 1; fi
CHANGED=$(git diff --name-only --diff-filter=AMR "HEAD...$BRANCH" -- 'src/*.h' 'src/*.cpp')
if [ -n "$CHANGED" ]; then
  WT=$(git worktree list --porcelain \
    | awk -v want="branch refs/heads/$BRANCH" '/^worktree /{wt = substr($0, 10)} $0 == want {print wt}')
  if [ -z "$WT" ]; then echo "refused: no worktree holds $BRANCH, so pblint can't read the lane"; exit 1; fi
  if [ -n "$(git -C "$WT" status --porcelain -- src)" ]; then echo "refused: $WT has uncommitted changes under src/"; exit 1; fi
  BASE=$(git merge-base HEAD "$BRANCH")
  if ! LINT=$(cd "$WT" && python tools/pblint/pblint.py --base "$BASE" $CHANGED); then
    printf '%s\n' "$LINT" | sed -n "s/^\(.*\):[0-9]*: \[\([a-z-]*\)\] .*/$(date +%Y-%m-%dT%H:%M)\t\2\t\1/p" \
      >> "$HOME/.claude/pb-check-log.tsv"
    echo "refused: pblint fails on the lane:"; echo "$LINT" | tail -15; exit 1
  fi
fi
git merge --no-ff -q -m "Merge $BRANCH: $SUBJECT" "$BRANCH" || exit 1
git log -1 --format='%h %s'
git diff --stat HEAD^1 HEAD | tail -1
SHARED=$(git diff --name-only HEAD^1 HEAD -- src ':!src/Ai/Raid/*/*' ':!src/Bot/Debug')
if [ -n "$SHARED" ]; then
  echo "shared code changed: add it to docs/plans/shared-changes-upstream/shared-changes-upstream.PLAN.md"
  printf '%s\n' "$SHARED"
fi
