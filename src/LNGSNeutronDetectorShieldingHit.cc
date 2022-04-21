#include <G4SystemOfUnits.hh>
#include <G4UnitsTable.hh>

#include "LNGSNeutronDetectorShieldingHit.hh"

G4Allocator<LNGSNeutronDetectorShieldingHit> LNGSNeutronDetectorShieldingHitAllocator;

LNGSNeutronDetectorShieldingHit::LNGSNeutronDetectorShieldingHit() {}

LNGSNeutronDetectorShieldingHit::~LNGSNeutronDetectorShieldingHit()
{
        if(particleName) delete particleName;
        if(processName) delete processName;
        if(creatorProcessName) delete creatorProcessName;
//        if(volumeName) delete volumeName;
}

LNGSNeutronDetectorShieldingHit::LNGSNeutronDetectorShieldingHit(const LNGSNeutronDetectorShieldingHit &pLNGSNeutronDetectorShieldingHit):G4VHit()
{
    particleName=pLNGSNeutronDetectorShieldingHit.particleName;
    processName=pLNGSNeutronDetectorShieldingHit.processName;
//    volumeName=pLNGSNeutronDetectorShieldingHit.volumeName;
    creatorProcessName=pLNGSNeutronDetectorShieldingHit.creatorProcessName;
    energyKinetic=pLNGSNeutronDetectorShieldingHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorShieldingHit.energyDeposit;
    time=pLNGSNeutronDetectorShieldingHit.time;
    trackID=pLNGSNeutronDetectorShieldingHit.trackID;
    parentID=pLNGSNeutronDetectorShieldingHit.parentID;

}

const LNGSNeutronDetectorShieldingHit & LNGSNeutronDetectorShieldingHit::operator=(const LNGSNeutronDetectorShieldingHit &pLNGSNeutronDetectorShieldingHit)
{
    particleName=pLNGSNeutronDetectorShieldingHit.particleName;
    processName=pLNGSNeutronDetectorShieldingHit.processName;
//    volumeName=pLNGSNeutronDetectorShieldingHit.volumeName;
    creatorProcessName=pLNGSNeutronDetectorShieldingHit.creatorProcessName;
    energyKinetic=pLNGSNeutronDetectorShieldingHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorShieldingHit.energyDeposit;
    time=pLNGSNeutronDetectorShieldingHit.time;
    trackID=pLNGSNeutronDetectorShieldingHit.trackID;
    parentID=pLNGSNeutronDetectorShieldingHit.parentID;

    return *this;
}

G4int LNGSNeutronDetectorShieldingHit::operator==(const LNGSNeutronDetectorShieldingHit &pLNGSNeutronDetectorShieldingHit) const
{
        return ((this == &pLNGSNeutronDetectorShieldingHit) ? (1) : (0));
}

void LNGSNeutronDetectorShieldingHit::Draw()
{
}

void LNGSNeutronDetectorShieldingHit::Print()
{
    G4cout << "--------------------Shielding Hit--------------------" << G4endl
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
