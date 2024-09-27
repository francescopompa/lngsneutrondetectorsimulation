#include <G4SystemOfUnits.hh>
#include <G4UnitsTable.hh>
//#include <G4VVisManager.hh>
//#include <G4Circle.hh>
//#include <G4Colour.hh>
//#include <G4VisAttributes.hh>

#include "LNGSNeutronDetectorBGOHit.hh"

G4Allocator<LNGSNeutronDetectorBGOHit> LNGSNeutronDetectorBGOHitAllocator;

LNGSNeutronDetectorBGOHit::LNGSNeutronDetectorBGOHit() {}

LNGSNeutronDetectorBGOHit::~LNGSNeutronDetectorBGOHit()
{
        if(particleName) delete particleName;
        if(processName) delete processName;
        if(creatorProcessName) delete creatorProcessName;
        if(volumeName) delete volumeName;
}

LNGSNeutronDetectorBGOHit::LNGSNeutronDetectorBGOHit(const LNGSNeutronDetectorBGOHit &pLNGSNeutronDetectorBGOHit):G4VHit()
{
    particleName=pLNGSNeutronDetectorBGOHit.particleName;
    processName=pLNGSNeutronDetectorBGOHit.processName;
    volumeName=pLNGSNeutronDetectorBGOHit.volumeName;
    moduleNumber=pLNGSNeutronDetectorBGOHit.moduleNumber;
    superModuleNumber=pLNGSNeutronDetectorBGOHit.superModuleNumber;
    creatorProcessName=pLNGSNeutronDetectorBGOHit.creatorProcessName;
    position3D=pLNGSNeutronDetectorBGOHit.position3D;
    energyKinetic=pLNGSNeutronDetectorBGOHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorBGOHit.energyDeposit;
    time=pLNGSNeutronDetectorBGOHit.time;
    trackID=pLNGSNeutronDetectorBGOHit.trackID;
    parentID=pLNGSNeutronDetectorBGOHit.parentID;

}

const LNGSNeutronDetectorBGOHit & LNGSNeutronDetectorBGOHit::operator=(const LNGSNeutronDetectorBGOHit &pLNGSNeutronDetectorBGOHit)
{
    particleName=pLNGSNeutronDetectorBGOHit.particleName;
    processName=pLNGSNeutronDetectorBGOHit.processName;
    volumeName=pLNGSNeutronDetectorBGOHit.volumeName;
    moduleNumber=pLNGSNeutronDetectorBGOHit.moduleNumber;
    superModuleNumber=pLNGSNeutronDetectorBGOHit.superModuleNumber;
    creatorProcessName=pLNGSNeutronDetectorBGOHit.creatorProcessName;
    position3D=pLNGSNeutronDetectorBGOHit.position3D;
    energyKinetic=pLNGSNeutronDetectorBGOHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorBGOHit.energyDeposit;
    time=pLNGSNeutronDetectorBGOHit.time;
    trackID=pLNGSNeutronDetectorBGOHit.trackID;
    parentID=pLNGSNeutronDetectorBGOHit.parentID;

    return *this;
}

G4int LNGSNeutronDetectorBGOHit::operator==(const LNGSNeutronDetectorBGOHit &pLNGSNeutronDetectorBGOHit) const
{
        return ((this == &pLNGSNeutronDetectorBGOHit) ? (1) : (0));
}

void LNGSNeutronDetectorBGOHit::Draw()
{
}

void LNGSNeutronDetectorBGOHit::Print()
{
    G4cout << "--------------------BGO Detector Hit--------------------" << G4endl
        << "Particle Name: " << *particleName << G4endl
//	<< "Process Name: " << *processName << G4endl
//	<< "Creator Process Name: " << *creatorProcessName << G4endl
	<< "Volume Name: " << *volumeName << G4endl
	<< "Module Number: " << moduleNumber << G4endl
	<< "Supermodule Number: " << superModuleNumber << G4endl;
//	<< "Kinetic Energy: " << energyKinetic/keV << " keV" << G4endl
//	<< "Deposited Energy: " << energyDeposit/keV << " keV" << G4endl
//	<< "Time: " << time/ns << " ns" << G4endl
//	<< "Track ID: " << trackID << G4endl
//	<< "ParentID: " << parentID << G4endl;

}
