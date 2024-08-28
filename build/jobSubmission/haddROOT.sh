#!/bin/sh
for i in `seq 2.048 0.001 2.050`
do
    for j in `seq 0.0151 0.0001 0.0157`
    do
        echo $i $j
	cd /kalinka/scratch/cz7466/LNGSNeutronDetector/SimulationOutput/OpticalSimulation/GammaCalibration/Cs137/SingleModule/StandardESRGlisur_98p5Refl_EMStandardPhysics_MinRange1um_SourceDistance_125mm_5MEvents_Ly_${i}_kB_${j} 
        hadd all_5MEvents.root *
	rm gammaSources*
    done
done

