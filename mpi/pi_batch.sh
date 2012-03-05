#!/bin/bash
# MPI pi benchmark: runs ./pi n times for each process count and sample size
# Uses 1, 2, 4 and 8 processes and 100000, 1000000 and 10000000 points; hosts come from mpd.hosts.
# Input: n, the number of runs per setting. Output: a "Sampling" line per setting, then what ./pi prints.
# Needs an MPI mpiexec and the compiled ./pi program in the current folder; run as: bash pi_batch.sh n
###pi_batch.sh###
#arg:1 n=numbr of trials
n=$1
for p in 1 2 4 8; do
    for size in 100000 1000000 10000000; do 
      echo Sampling $size points on $p processors $n times
      for i in `seq 1 $n`; do
        mpiexec -machinefile mpd.hosts -n $p ./pi $size 
      done
    done
done
