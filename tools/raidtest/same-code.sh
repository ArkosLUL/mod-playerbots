# usage: same_code "<module sha> <dungeon clear sha> <core sha>" "<the same three later>", from the core's root
same_code() {
  local -a old=($1) new=($2)
  [ ${#old[@]} = 3 ] && [ ${#new[@]} = 3 ] || return 1
  [ "${old[1]} ${old[2]}" = "${new[1]} ${new[2]}" ] || return 1
  git -C modules/mod-playerbots diff --quiet "${old[0]}" "${new[0]}" -- . ':!docs' ':!tools' ':!*.md'
}
