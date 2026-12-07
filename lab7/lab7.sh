#!/bin/bash
# Lab 7 - processes from the inside (Linux)
export PATH=/usr/local/bin:/usr/bin:/bin
SRC=$(cd "$(dirname "$0")" && pwd)
run() { echo; echo "\$ $1"; eval "$1"; }
rm -rf ~/os-lab7 && mkdir -p ~/os-lab7 && cp "$SRC"/*.c ~/os-lab7 && cd ~/os-lab7
echo "===== PART 1: fork + exec + wait ====="
run 'gcc -Wall -Wextra -o run run.c && ./run'
run './run date'
run './run nosuchprog'
echo; echo "===== PART 2: zombie ====="
run 'gcc -Wall -Wextra -o zombie zombie.c'
run './zombie > zombie.log & sleep 2; Z=$(pgrep -P $!); ps -o pid,ppid,stat,cmd -p $!,$Z'
run 'sleep 20; cat zombie.log; ps -o pid,ppid,stat,cmd -p $Z || echo "no process $Z any more"'
echo; echo "===== PART 3: redirect ====="
run 'gcc -Wall -Wextra -o redirect redirect.c && ./redirect'
run 'head -4 out.txt'
run 'ls -l out.txt'
echo; echo "===== PART 4: pipe ====="
run 'gcc -Wall -Wextra -o pipeline pipeline.c && ./pipeline'
run 'ls /etc | wc -l'
run 'gcc -Wall -Wextra -DBROKEN -o pipeline_broken pipeline.c'
run './pipeline_broken & sleep 1; W=$(pgrep -P $!); ps -o pid,ppid,stat,cmd -p $!,$W'
run 'kill $!; sleep 1; ps -o pid,ppid,stat,cmd -p $!,$W'
run 'gcc -Wall -Wextra -o pipeline3 pipeline3.c && ./pipeline3'
run 'ls /usr/bin | grep x | wc -l'
