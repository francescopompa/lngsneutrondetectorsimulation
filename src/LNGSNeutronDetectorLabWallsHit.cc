#include <G4SystemOfUnits.hh>
#include <G4UnitsTable.hh>

#include "LNGSNeutronDetectorLabWallsHit.hh"

G4Allocator<LNGSNeutronDetectorLabWallsHit> LNGSNeutronDetectorLabWallsHitAllocator;

LNGSNeutronDetectorLabWallsHit::LNGSNeutronDetectorLabWallsHit() {}

LNGSNeutronDetectorLabWallsHit::~LNGSNeutronDetectorLabWallsHit()
{
        if(particleName) delete particleName;
        if(processName) delete processName;
        if(creatorProcessName) delete creatorProcessName;
//        if(volumeName) delete volumeName;
}

LNGSNeutronDetectorLabWallsHit::LNGSNeutronDetectorLabWallsHit(const LNGSNeutronDetectorLabWallsHit &pLNGSNeutronDetectorLabWallsHit):G4VHit()
{
    particleName=pLNGSNeutronDetectorLabWallsHit.particleName;
    processName=pLNGSNeutronDetectorLabWallsHit.processName;
//    volumeName=pLNGSNeutronDetectorLabWallsHit.volumeName;
    creatorProcessName=pLNGSNeutronDetectorLabWallsHit.creatorProcessName;
    energyKinetic=pLNGSNeutronDetectorLabWallsHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorLabWallsHit.energyDeposit;
    time=pLNGSNeutronDetectorLabWallsHit.time;
    trackID=pLNGSNeutronDetectorLabWallsHit.trackID;
    parentID=pLNGSNeutronDetectorLabWallsHit.parentID;

}

const LNGSNeutronDetectorLabWallsHit & LNGSNeutronDetectorLabWallsHit::operator=(const LNGSNeutronDetectorLabWallsHit &pLNGSNeutronDetectorLabWallsHit)
{
    particleName=pLNGSNeutronDetectorLabWallsHit.particleName;
    processName=pLNGSNeutronDetectorLabWallsHit.processName;
//    volumeName=pLNGSNeutronDetectorLabWallsHit.volumeName;
    creatorProcessName=pLNGSNeutronDetectorLabWallsHit.creatorProcessName;
    energyKinetic=pLNGSNeutronDetectorLabWallsHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorLabWallsHit.energyDeposit;
    time=pLNGSNeutronDetectorLabWallsHit.time;
    trackID=pLNGSNeutronDetectorLabWallsHit.trackID;
    parentID=pLNGSNeutronDetectorLabWallsHit.parentID;

    return *this;
}

G4int LNGSNeutronDetectorLabWallsHit::operator==(const LNGSNeutronDetectorLabWallsHit &pLNGSNeutronDetectorLabWallsHit) const
{
        return ((this == &pLNGSNeutronDetectorLabWallsHit) ? (1) : (0));
}

void LNGSNeutronDetectorLabWallsHit::Draw()
{
}

void LNGSNeutronDetectorLabWallsHit::Print()
{
    G4cout << "--------------------LabWalls Hit--------------------" << G4endl
        << "Particle Name: " << *particleName << G4endl
	<< "Process Name: " << *processName << G4endl
	<< "Creator Process Name: " << *creatorProcessName << G4endl
//	<< "Volume Name: " << *volumeName << G4endl
	<< "Kinetic Energy: " << energyKinetic/keV << " keV" << G4endl
	<< "Deposited Energy: " << energyDeposit/keV << " keV" << G4endl
	<< "Time: " << time/ns << " ns" << G4endl
	<< "Track ID: " << trackID << G4endl
	<< "ParentID: " << parentID << G4endl;
}
