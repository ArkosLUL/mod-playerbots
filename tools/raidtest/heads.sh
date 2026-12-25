# usage: heads, from the core's root: each tree's last commit that changes the binary
heads() {
  local module
  module=$(git -C modules/mod-playerbots log -1 --first-parent --format=%H -- . ':!docs' ':!tools' ':!*.md')
  echo "$module $(git -C modules/mod-dungeon-clear rev-parse HEAD) $(git rev-parse HEAD)"
}
