#!/bin/bash
# Lab 11 - race conditions, mutex, semaphore (Linux, pthreads)
export PATH=/usr/local/bin:/usr/bin:/bin
SRC=$(cd "$(dirname "$0")" && pwd)
run() { echo; echo "\$ $1"; eval "$1"; }
rm -rf ~/os-lab11 && mkdir -p ~/os-lab11 && cp "$SRC"/*.c ~/os-lab11 && cd ~/os-lab11
echo "===== PART 1: the race ====="
run 'nproc'
run 'gcc -Wall -pthread -o race race.c'
run 'for i in 1 2 3 4 5; do ./race; done'
run "objdump -d --no-show-raw-insn race | sed -n '/<add>:/,/ret/p'"
echo; echo "===== PART 2: mutex, then semaphore ====="
run 'gcc -Wall -pthread -DUSE_MUTEX -o mutex race.c && for i in 1 2 3; do ./mutex; done'
run 'gcc -Wall -pthread -DUSE_SEM=1 -o sem race.c && for i in 1 2 3; do ./sem; done'
run 'gcc -Wall -pthread -DUSE_ATOMIC -o atomic race.c && for i in 1 2 3; do ./atomic; done'
TIMEFORMAT='real %3R s   user %3U s   sys %3S s'
run 'for p in race mutex sem atomic; do echo "== $p"; time ./$p; done 2>&1'
run 'gcc -Wall -pthread -DUSE_SEM=2 -o sem2 race.c && for i in 1 2 3; do ./sem2; done'
echo; echo "===== PART 3: a semaphore as a signal ====="
run 'gcc -Wall -pthread -o order order.c && ./order'
run 'gcc -Wall -pthread -DSTART=1 -o order1 order.c && ./order1'
echo; echo "===== PART 4: a semaphore as a counter ====="
run 'gcc -Wall -pthread -o parking parking.c && ./parking'
run "./parking | awk -F'inside: ' '{ sub(/\\)/, \"\", \$2); if (\$2 > max) max = \$2 } END { print \"largest value of inside:\", max }'"
run 'gcc -Wall -pthread -DPLACES=1 -o parking1 parking.c && ./parking1'
