#!/bin/sh
#SBATCH --job-name=slurm_optical
#SBATCH --partition=tesla.short
#SBATCH --array=1-250
#SBATCH --output=/kalinka/scratch/cz7466/SLURMJOBS/LogOutput/slurm_optical.o%j
#SBATCH --time=1-00:00:00 ##Runtime in D-HH:MM
#./bin/LNGSNeutronDetector -p macros/preRun.mac -m macros/optPhoton_run_volume.mac
./bin/LNGSNeutronDetector -p macros/preRun.mac -m macros/GammaSources.mac
#./bin/LNGSNeutronDetector -p macros/preRun.mac -m macros/geantino_run.mac
