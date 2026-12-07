#!/bin/bash
# Lab 9 - system calls seen from outside with strace (Linux)
export PATH=/usr/local/bin:/usr/bin:/bin
SRC=$(cd "$(dirname "$0")" && pwd)
run() { echo; echo "\$ $1"; eval "$1"; }
rm -rf ~/os-lab9 && mkdir -p ~/os-lab9/demo && cp "$SRC"/syscalls.c ~/os-lab9 && cd ~/os-lab9/demo
echo apple > a.txt; echo banana > b.txt
echo "===== PART 1: a real command ====="
run 'strace --version | head -1'
run 'strace -f -e trace=openat,read,write,close ls -l 2>&1 | head -12'
run 'strace -f -e trace=openat,read,write,close ls -l 2>&1 | tail -12'
run 'strace -e trace=write ls -l'
run 'strace ls -l 2>&1 | wc -l'
run 'strace -c ls -l 2>&1 | head -25'
cd ~/os-lab9
echo; echo "===== PART 2: my program ====="
run 'gcc -Wall -Wextra -o syscalls syscalls.c && ./syscalls'
run 'cat note.txt'
run 'strace -e trace=openat,read,write,close ./syscalls 2>&1 | tail -10'
run 'ls -l /proc/$$/fd'
echo; echo "===== PART 3: count one kind of call ====="
run 'strace -c -e trace=openat,read,write,close ./syscalls > /dev/null'
run 'strace -e trace=write ./syscalls > /dev/null'
run 'strace -o t1.txt -e trace=write ./syscalls > out.txt; grep -c "^write" t1.txt'
run 'script -qc "strace -o t2.txt -e trace=write ./syscalls" /dev/null > /dev/null; grep -c "^write" t2.txt; cat t2.txt'
run 'strace -c -e trace=write ls -lR /usr/include > /dev/null 2> cnt.txt; tail -4 cnt.txt'
run 'script -qc "strace -c -o cnt2.txt -e trace=write ls -lR /usr/include" /dev/null > /dev/null; tail -3 cnt2.txt'
