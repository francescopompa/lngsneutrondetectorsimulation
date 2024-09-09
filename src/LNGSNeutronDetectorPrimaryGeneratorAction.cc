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

#include "LNGSNeutronDetectorPrimaryGeneratorActionMessenger.hh"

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

    pPrimaryGeneratorActionMessenger = new LNGSNeutronDetectorPrimaryGeneratorActionMessenger(this);
    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorPrimaryGeneratorAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPrimaryGeneratorAction::~LNGSNeutronDetectorPrimaryGeneratorAction()
{
    delete gps;
    delete AmBe;

    delete pPrimaryGeneratorActionMessenger;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        GeneratePrimaries()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
    //AmBee Source
    if(useAmBe)
        AmBe->GeneratePrimaryVertex(anEvent);
    
    // General Particle Source
    if(useGPS){
        gps->SetParticleTime(0.0*ns); //Initial particle set @ t=0	
        gps->GeneratePrimaryVertex(anEvent);
    }
}

