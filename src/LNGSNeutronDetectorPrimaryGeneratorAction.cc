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

#include "LNGSNeutronDetectorGeneratorAmBeSOURCES4A.hh"

#include "G4Event.hh"
#include "G4GeneralParticleSource.hh"
#include "G4ParticleGun.hh"


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        LNGSNeutronDetectorPrimaryGeneratorAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPrimaryGeneratorAction::LNGSNeutronDetectorPrimaryGeneratorAction()
{
    AmBe = new LNGSNeutronDetectorGeneratorAmBeSOURCES4A();
    gps = new G4GeneralParticleSource ();
    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorPrimaryGeneratorAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPrimaryGeneratorAction::~LNGSNeutronDetectorPrimaryGeneratorAction()
{
    delete gps;
    delete AmBe;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        GeneratePrimaries()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
    //AmBee Source
    AmBe->GeneratePrimaryVertex(anEvent);
    
    // General Particle Source
    gps->SetParticleTime(0.0*ns); //Initial particle set @ t=0	
//    gps->GeneratePrimaryVertex(anEvent);
}

