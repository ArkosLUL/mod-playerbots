#!/usr/bin/env bash
# usage: [RT_MAX_RAIDS=n] window.sh <jobs.json> <head-sha> <out-dir> <label> [prebuilt]
set -u
JOBS=$1 HEAD=$2 OUT=$3 LABEL=$4 PREBUILT=${5:-}
ROOT=${RT_ROOT:-/g/DevStuff/GitHub/azerothcore-wotlk-pb}
LOCKS=${RT_LOCKS:-G:/DevStuff/GitHub/.wave-loop/locks}
LOCK=$LOCKS/server
. "$(dirname "$0")/same-code.sh"
mkdir "$LOCK" || { echo "server lock held by: $(cat "$LOCK/owner")"; exit 1; }
wait_for_recording() {
  compgen -G "$LOCKS/recording-*" > /dev/null || return 0
  echo "waiting for the recordings to end: $(cat "$LOCKS"/recording-*/owner 2>/dev/null)"
  while compgen -G "$LOCKS/recording-*" > /dev/null; do sleep 20; done
}
cd "$ROOT" || exit 1
F="-f docker-compose.yml -f docker-compose.override.yml -f .agents/plans/worldserver-build/compose.build.yml"
if [ "$PREBUILT" = prebuilt ]; then
  echo "raid polish loop orchestrator: restart for $LABEL" > "$LOCK/owner"
  wait_for_recording
  NOW="$(git -C modules/mod-playerbots rev-parse HEAD) $(git -C modules/mod-dungeon-clear rev-parse HEAD) $(git rev-parse HEAD)"
  BUILT=$(cat "$OUT/build-$LABEL.head" 2>/dev/null)
  WANT=$(git -C modules/mod-playerbots rev-parse "$HEAD" 2>/dev/null)
  if ! same_code "$BUILT" "$NOW" || [ "${BUILT%% *}" != "$WANT" ]; then
    echo "refused: build.sh built '$BUILT', the trees are at '$NOW' and the head is '$WANT'; run without prebuilt"
    rm "$LOCK/owner" && rmdir "$LOCK"
    exit 1
  fi
else
  echo "raid polish loop orchestrator: rebuild for $LABEL" > "$LOCK/owner"
  wait_for_recording
  if ! docker compose $F build --progress plain ac-worldserver > "$OUT/build-$LABEL.log" 2>&1; then
    echo "build failed, lock kept"; tail -20 "$OUT/build-$LABEL.log"; exit 1
  fi
  echo "build ok"
fi
docker stop ac-mem-compact > /dev/null
docker compose $F stop ac-worldserver 2>&1 | tail -1
docker run --rm --privileged --network none alpine:3.20 \
  sh -c 'echo 1 > /proc/sys/vm/drop_caches && echo 1 > /proc/sys/vm/compact_memory' || echo "memory cleanup failed"
docker compose $F up -d --no-deps --force-recreate ac-worldserver 2>&1 | tail -2
sleep 5
until docker logs ac-worldserver 2>&1 | grep -q "worldserver-daemon) ready\|Segmentation\|core dumped"; do sleep 3; done
docker logs ac-worldserver 2>&1 | grep -E "ready|Segmentation|core dumped" | tail -1
rm "$LOCK/owner" && rmdir "$LOCK" || exit 1
cd "$ROOT/modules/mod-playerbots" || exit 1
python tools/raidtest/raidtest.py window --jobs "$JOBS" --head "$HEAD" --max-raids "${RT_MAX_RAIDS:-120}" --skip-rebuild \
  --report-dir "$OUT/$LABEL" --stop-file "$OUT/$LABEL.stop" --owner "raid polish loop orchestrator: $LABEL" \
  > "$OUT/$LABEL.out" 2>&1
CODE=$?
[ -d "$LOCK" ] || docker start ac-mem-compact > /dev/null
echo "window exit $CODE"
