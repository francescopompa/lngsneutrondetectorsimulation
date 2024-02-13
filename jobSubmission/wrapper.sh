#!/bin/sh
export kB=$2
export Ly=$1
mkdir -p /kalinka/scratch/cz7466/LNGSNeutronDetector/SimulationOutput/OpticalSimulation/GammaCalibration/Cs137/SingleModule/StandardESRGlisur_98p5Refl_EMStandardPhysics_MinRange1um_SourceDistance_125mm_5MEvents_Ly_${Ly}_kB_${kB}
sbatch slurmJobBatch.sh --export=kB=$kB --export=Ly=$Ly
