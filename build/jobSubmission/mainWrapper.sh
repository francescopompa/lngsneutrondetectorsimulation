#!/bin/sh
# Ly loop
for i in `seq 2.048 0.001 2.048`
do
    # kB loop	
    for j in `seq 0.0155 0.0001 0.0155`
    do
#        echo $i $j	    
        sh wrapper.sh $i $j
    done
    echo "Jobs submitted for Ly = " $i
#    sleep 4000    
done    

