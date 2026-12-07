#!/bin/bash
# Lab 17 - threads share memory, and race (Linux)
export PATH=/usr/local/bin:/usr/bin:/bin
SRC=$(cd "$(dirname "$0")" && pwd)
run() { echo; echo "\$ $1"; eval "$1"; }
rm -rf ~/os-lab17 && mkdir -p ~/os-lab17 && cp "$SRC"/fire.c ~/os-lab17 && cd ~/os-lab17
echo "===== PART 1: shared and racing ====="
run 'nproc; gcc --version | head -1'
run 'gcc -Wall -Wextra -pthread -o fire fire.c'
run 'for i in 1 2 3 4 5; do ./fire; echo; done'
run 'for i in $(seq 1 40); do ./fire | grep "thread 2"; done | sort | uniq -c | sort -rn | head -8'
run "objdump -d --no-show-raw-insn fire | sed -n '/<work>:/,/ret/p'"
echo; echo "===== PART 2: make it worse ====="
run 'gcc -Wall -Wextra -pthread -DTHREADS=4 -o fire4 fire.c'
run 'for i in 1 2 3 4 5; do ./fire4 | tail -1; done'
run 'for p in fire fire4; do for i in $(seq 1 10); do ./$p | tail -1; done | awk -v p=$p "{ e=\$2; s+=\$6 } END { printf \"%s: average lost %d of %d (%.1f %%)\\n\", p, s/NR, e, 100*s/NR/e }"; done'
run 'gcc -Wall -Wextra -pthread -O2 -o fire_O2 fire.c && for i in 1 2 3; do ./fire_O2 | tail -1; done'
run "objdump -d --no-show-raw-insn fire_O2 | sed -n '/<work>:/,/ret/p' | grep -B1 -A1 counter"
