#!/bin/sh
# Builds and runs every *_test.cpp here inside the acore build image. No server or build tree needed.
#
# usage: tools/nativetest/run.sh
#
# env: PB_IMAGE, PB_SANITIZE (default thread; address,undefined also works), PB_JOBS (tests at once, default 4)

set -e
export MSYS_NO_PATHCONV=1  # or Git Bash rewrites the container-side mount paths

MODULE=$(cd "$(dirname "$0")/../.." && { pwd -W 2>/dev/null || pwd; })
IMAGE=${PB_IMAGE:-acore/ac-wotlk-build:master}
SANITIZE=${PB_SANITIZE:-thread}

docker run --rm -e SANITIZE="$SANITIZE" -e JOBS="${PB_JOBS:-4}" -v "$MODULE:/module:ro" --entrypoint sh "$IMAGE" -c '
set -e
mkdir /tmp/m
cd /module
# compile from a copy, each include looks through every raid folder and the Windows mount makes that take minutes
find src/Ai/Raid src/Mgr/Item src/Bot/Factory tools/nativetest \( -name "*.h" -o -name "*_test.cpp" \) -print0 |
    tar -c --null -T - | tar -x -C /tmp/m
cd /tmp/m
export RAID_DIRS=$(find src/Ai/Raid -type d -printf "-I%p ")
cat > /tmp/one.sh <<"EOF"
name=$(basename "$1" .cpp)
{
    c++ -std=gnu++20 -Wall -Wextra -Werror -g -O1 -pthread -fsanitize="$SANITIZE" \
        $RAID_DIRS -I src/Mgr/Item -I src/Bot/Factory "$1" -o "/tmp/$name" && "/tmp/$name"
} > "/tmp/$name.log" 2>&1
code=$?
cat "/tmp/$name.log"
[ $code = 0 ] || echo "$name: FAILED ($code)"
exit $code
EOF
printf "%s\n" tools/nativetest/*_test.cpp | xargs -P "$JOBS" -n 1 sh /tmp/one.sh
'
