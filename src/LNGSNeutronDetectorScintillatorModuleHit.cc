#include <G4SystemOfUnits.hh>
#include <G4UnitsTable.hh>
//#include <G4VVisManager.hh>
//#include <G4Circle.hh>
//#include <G4Colour.hh>
//#include <G4VisAttributes.hh>

#include "LNGSNeutronDetectorScintillatorModuleHit.hh"

G4Allocator<LNGSNeutronDetectorScintillatorModuleHit> LNGSNeutronDetectorScintillatorModuleHitAllocator;

LNGSNeutronDetectorScintillatorModuleHit::LNGSNeutronDetectorScintillatorModuleHit() {}

LNGSNeutronDetectorScintillatorModuleHit::~LNGSNeutronDetectorScintillatorModuleHit()
{
        if(particleName) delete particleName;
        if(processName) delete processName;
        if(creatorProcessName) delete creatorProcessName;
        if(volumeName) delete volumeName;
}

LNGSNeutronDetectorScintillatorModuleHit::LNGSNeutronDetectorScintillatorModuleHit(const LNGSNeutronDetectorScintillatorModuleHit &pLNGSNeutronDetectorScintillatorModuleHit):G4VHit()
{
    particleName=pLNGSNeutronDetectorScintillatorModuleHit.particleName;
    processName=pLNGSNeutronDetectorScintillatorModuleHit.processName;
    volumeName=pLNGSNeutronDetectorScintillatorModuleHit.volumeName;
    moduleNumber=pLNGSNeutronDetectorScintillatorModuleHit.moduleNumber;
    superModuleNumber=pLNGSNeutronDetectorScintillatorModuleHit.superModuleNumber;
    creatorProcessName=pLNGSNeutronDetectorScintillatorModuleHit.creatorProcessName;
    position3D=pLNGSNeutronDetectorScintillatorModuleHit.position3D;
    energyKinetic=pLNGSNeutronDetectorScintillatorModuleHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorScintillatorModuleHit.energyDeposit;
    time=pLNGSNeutronDetectorScintillatorModuleHit.time;
    trackID=pLNGSNeutronDetectorScintillatorModuleHit.trackID;
    parentID=pLNGSNeutronDetectorScintillatorModuleHit.parentID;

}

const LNGSNeutronDetectorScintillatorModuleHit & LNGSNeutronDetectorScintillatorModuleHit::operator=(const LNGSNeutronDetectorScintillatorModuleHit &pLNGSNeutronDetectorScintillatorModuleHit)
{
    particleName=pLNGSNeutronDetectorScintillatorModuleHit.particleName;
    processName=pLNGSNeutronDetectorScintillatorModuleHit.processName;
    volumeName=pLNGSNeutronDetectorScintillatorModuleHit.volumeName;
    moduleNumber=pLNGSNeutronDetectorScintillatorModuleHit.moduleNumber;
    superModuleNumber=pLNGSNeutronDetectorScintillatorModuleHit.superModuleNumber;
    creatorProcessName=pLNGSNeutronDetectorScintillatorModuleHit.creatorProcessName;
    position3D=pLNGSNeutronDetectorScintillatorModuleHit.position3D;
    energyKinetic=pLNGSNeutronDetectorScintillatorModuleHit.energyKinetic;
    energyDeposit=pLNGSNeutronDetectorScintillatorModuleHit.energyDeposit;
    time=pLNGSNeutronDetectorScintillatorModuleHit.time;
    trackID=pLNGSNeutronDetectorScintillatorModuleHit.trackID;
    parentID=pLNGSNeutronDetectorScintillatorModuleHit.parentID;

    return *this;
}

G4int LNGSNeutronDetectorScintillatorModuleHit::operator==(const LNGSNeutronDetectorScintillatorModuleHit &pLNGSNeutronDetectorScintillatorModuleHit) const
{
        return ((this == &pLNGSNeutronDetectorScintillatorModuleHit) ? (1) : (0));
}

void LNGSNeutronDetectorScintillatorModuleHit::Draw()
{
}

void LNGSNeutronDetectorScintillatorModuleHit::Print()
{
    G4cout << "--------------------Scintillator Module Hit--------------------" << G4endl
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
