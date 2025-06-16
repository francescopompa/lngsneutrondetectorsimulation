#include <G4SystemOfUnits.hh>
#include <G4UnitsTable.hh>

#include "LNGSNeutronDetectorAmBShieldingHit.hh"

G4Allocator<LNGSNeutronDetectorAmBShieldingHit> LNGSNeutronDetectorAmBShieldingHitAllocator;

LNGSNeutronDetectorAmBShieldingHit::LNGSNeutronDetectorAmBShieldingHit() {}

LNGSNeutronDetectorAmBShieldingHit::~LNGSNeutronDetectorAmBShieldingHit()
{
        if(particleName) delete particleName;
        if(processName) delete processName;
        if(creatorProcessName) delete creatorProcessName;
//        if(volumeName) delete volumeName;
}

LNGSNeutronDetectorAmBShieldingHit::LNGSNeutronDetectorAmBShieldingHit(const LNGSNeutronDetectorAmBShieldingHit &pLNGSNeutronDetectorAmBShieldingHit):G4VHit()
{
    particleName=pLNGSNeutronDetectorAmBShieldingHit.particleName;
    processName=pLNGSNeutronDetectorAmBShieldingHit.processName;
//    volumeName=pLNGSNeutronDetectorAmBShieldingHit.volumeName;
    creatorProcessName=pLNGSNeutronDetectorAmBShieldingHit.creatorProcessName;
    energyKinetic=pLNGSNeutronDetectorAmBShieldingHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorAmBShieldingHit.energyDeposit;
    time=pLNGSNeutronDetectorAmBShieldingHit.time;
    trackID=pLNGSNeutronDetectorAmBShieldingHit.trackID;
    parentID=pLNGSNeutronDetectorAmBShieldingHit.parentID;

}

const LNGSNeutronDetectorAmBShieldingHit & LNGSNeutronDetectorAmBShieldingHit::operator=(const LNGSNeutronDetectorAmBShieldingHit &pLNGSNeutronDetectorAmBShieldingHit)
{
    particleName=pLNGSNeutronDetectorAmBShieldingHit.particleName;
    processName=pLNGSNeutronDetectorAmBShieldingHit.processName;
//    volumeName=pLNGSNeutronDetectorAmBShieldingHit.volumeName;
    creatorProcessName=pLNGSNeutronDetectorAmBShieldingHit.creatorProcessName;
    energyKinetic=pLNGSNeutronDetectorAmBShieldingHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorAmBShieldingHit.energyDeposit;
    time=pLNGSNeutronDetectorAmBShieldingHit.time;
    trackID=pLNGSNeutronDetectorAmBShieldingHit.trackID;
    parentID=pLNGSNeutronDetectorAmBShieldingHit.parentID;

    return *this;
}

G4int LNGSNeutronDetectorAmBShieldingHit::operator==(const LNGSNeutronDetectorAmBShieldingHit &pLNGSNeutronDetectorAmBShieldingHit) const
{
        return ((this == &pLNGSNeutronDetectorAmBShieldingHit) ? (1) : (0));
}

void LNGSNeutronDetectorAmBShieldingHit::Draw()
{
}

void LNGSNeutronDetectorAmBShieldingHit::Print()
{
    G4cout << "--------------------AmBShielding Hit--------------------" << G4endl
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
