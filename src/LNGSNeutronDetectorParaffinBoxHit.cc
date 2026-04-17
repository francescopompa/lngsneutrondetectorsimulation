#include <G4SystemOfUnits.hh>
#include <G4UnitsTable.hh>

#include "LNGSNeutronDetectorParaffinBoxHit.hh"

G4Allocator<LNGSNeutronDetectorParaffinBoxHit> LNGSNeutronDetectorParaffinBoxHitAllocator;

LNGSNeutronDetectorParaffinBoxHit::LNGSNeutronDetectorParaffinBoxHit() {}

LNGSNeutronDetectorParaffinBoxHit::~LNGSNeutronDetectorParaffinBoxHit()
{
        if(particleName) delete particleName;
        if(processName) delete processName;
        if(creatorProcessName) delete creatorProcessName;
//        if(volumeName) delete volumeName;
}

LNGSNeutronDetectorParaffinBoxHit::LNGSNeutronDetectorParaffinBoxHit(const LNGSNeutronDetectorParaffinBoxHit &pLNGSNeutronDetectorParaffinBoxHit):G4VHit()
{
    particleName=pLNGSNeutronDetectorParaffinBoxHit.particleName;
    processName=pLNGSNeutronDetectorParaffinBoxHit.processName;
//    volumeName=pLNGSNeutronDetectorParaffinBoxHit.volumeName;
    creatorProcessName=pLNGSNeutronDetectorParaffinBoxHit.creatorProcessName;
    energyKinetic=pLNGSNeutronDetectorParaffinBoxHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorParaffinBoxHit.energyDeposit;
    time=pLNGSNeutronDetectorParaffinBoxHit.time;
    trackID=pLNGSNeutronDetectorParaffinBoxHit.trackID;
    parentID=pLNGSNeutronDetectorParaffinBoxHit.parentID;

}

const LNGSNeutronDetectorParaffinBoxHit & LNGSNeutronDetectorParaffinBoxHit::operator=(const LNGSNeutronDetectorParaffinBoxHit &pLNGSNeutronDetectorParaffinBoxHit)
{
    particleName=pLNGSNeutronDetectorParaffinBoxHit.particleName;
    processName=pLNGSNeutronDetectorParaffinBoxHit.processName;
//    volumeName=pLNGSNeutronDetectorParaffinBoxHit.volumeName;
    creatorProcessName=pLNGSNeutronDetectorParaffinBoxHit.creatorProcessName;
    energyKinetic=pLNGSNeutronDetectorParaffinBoxHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorParaffinBoxHit.energyDeposit;
    time=pLNGSNeutronDetectorParaffinBoxHit.time;
    trackID=pLNGSNeutronDetectorParaffinBoxHit.trackID;
    parentID=pLNGSNeutronDetectorParaffinBoxHit.parentID;

    return *this;
}

G4int LNGSNeutronDetectorParaffinBoxHit::operator==(const LNGSNeutronDetectorParaffinBoxHit &pLNGSNeutronDetectorParaffinBoxHit) const
{
        return ((this == &pLNGSNeutronDetectorParaffinBoxHit) ? (1) : (0));
}

void LNGSNeutronDetectorParaffinBoxHit::Draw()
{
}

void LNGSNeutronDetectorParaffinBoxHit::Print()
{
    G4cout << "--------------------ParaffinBox Hit--------------------" << G4endl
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
