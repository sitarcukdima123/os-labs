#!/bin/bash
# Lab 12 - classic synchronization problems (Linux, pthreads)
export PATH=/usr/local/bin:/usr/bin:/bin
SRC=$(cd "$(dirname "$0")" && pwd)
run() { echo; echo "\$ $1"; eval "$1"; }
rm -rf ~/os-lab12 && mkdir -p ~/os-lab12 && cp "$SRC"/*.c ~/os-lab12 && cd ~/os-lab12
echo "===== PART 1: producer and consumer ====="
run 'gcc -Wall -pthread -o prodcons prodcons.c && ./prodcons'
run 'gcc -Wall -pthread -DSWAPPED -o prodcons_swapped prodcons.c && timeout 5 ./prodcons_swapped; echo "exit code: $?"'
echo; echo "===== PART 2: condition variable ====="
run 'gcc -Wall -pthread -o condvar condvar.c && ./condvar'
run 'gcc -Wall -pthread -DUSE_IF -o condvar_if condvar.c && ./condvar_if'
echo; echo "===== PART 3: readers and writers ====="
run 'gcc -Wall -pthread -o readers readers.c && ./readers'
echo; echo "===== PART 4: deadlock ====="
run 'gcc -Wall -pthread -DSTUCK -o deadlock_stuck deadlock.c && timeout 5 ./deadlock_stuck; echo "exit code: $?"'
run 'gcc -Wall -pthread -o deadlock deadlock.c && timeout 5 ./deadlock; echo "exit code: $?"'
run 'gcc -Wall -pthread -DSTUCK -DNOSLEEP -o deadlock_nosleep deadlock.c'
run 'for i in $(seq 1 20); do timeout 2 ./deadlock_nosleep > /dev/null; printf "%s " $?; done; echo'
