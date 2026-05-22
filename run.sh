#!/usr/bin/env bash
set -e

run_test() {
    while read word exp; do
        got=$(echo $word | ./words | cut -d' ' -sf2)
        if [[ "$exp" != "$got" ]]; then
            echo -e "test failed at \"${word}\": got=${got} expected=${exp}"
            exit 1
        fi
    done << EOF
asdf OK
trewq OK
trewWwq E3:
rFv OK
VfR OK
CfT OK
tFfc OK
BhytrFvBnHhG OK
s1kkl E1:
iHjk E2:
EOF
}

case "$1" in
    "build")
         make -B
         ;;
     "test")
         make -B DEBUG=1
         ./words utest || echo unit tests failed
         run_test || echo integral tests failed
         echo tests passed
         ;;
     *)
         echo "usage: $0 {build | test}"
         ;;
esac
