#!/bin/sh
#SBATCH --job-name=Ly_KB_Standard
#SBATCH --partition=tesla.short
#SBATCH --array=1-250
#SBATCH --output=/kalinka/scratch/cz7466/SLURMJOBS/LogOutput/slurm_optical.o%j
#SBATCH --time=1-00:00:00 ##Runtime in D-HH:MM
./bin/LNGSNeutronDetector -p macros/preRunBatch.mac -m macros/GammaSourcesBatch.mac
