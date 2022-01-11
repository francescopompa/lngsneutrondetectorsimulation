///////////////////////////////////////////////////////////////////////////////
/*
As a first go, use G4's generic particle generator. Later, you may add some
extra futures for your own purposes.
********************************************************************************
Change Log
    Aug-24-2021 - Initial submission
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorPrimaryGeneratorAction.hh"

#include "G4Event.hh"
#include "G4GeneralParticleSource.hh"


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        LNGSNeutronDetectorPrimaryGeneratorAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPrimaryGeneratorAction::LNGSNeutronDetectorPrimaryGeneratorAction()
{
    particleGun = new G4GeneralParticleSource ();
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorPrimaryGeneratorAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPrimaryGeneratorAction::~LNGSNeutronDetectorPrimaryGeneratorAction()
{
    delete particleGun;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        GeneratePrimaries()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
    particleGun->SetParticleTime(0.0*ns); //Initial particle set @ t=0	
    particleGun->GeneratePrimaryVertex(anEvent);
}

