#!/bin/bash

if [ $# -ne 1 ]; then
  echo "Usage: $0 <num_trials>"
  exit 1
fi

num_trials=$1
cd ./bin

for n in 10 100 1000 10000 # Can't be larger due to memory limits
do
  ./tester $n $num_trials
done