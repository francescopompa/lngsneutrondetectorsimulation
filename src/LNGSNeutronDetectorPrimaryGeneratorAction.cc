///////////////////////////////////////////////////////////////////////////////
/*
As a first go, use G4's generic particle generator. Later, you may add some
extra futures for your own purposes.
********************************************************************************
Change Log
    Aug-24-2021 - Initial submission
    Sep-27-2024 - Felix' AmBe generator patch added
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorPrimaryGeneratorAction.hh"
#include "LNGSNeutronDetectorGeneratorAmBeSOURCES4A.hh"
#include "LNGSNeutronDetectorGeneratorAmBoron.hh"
#include "LNGSNeutronDetectorPrimaryGeneratorActionMessenger.hh"


#include "G4Event.hh"
#include "G4GeneralParticleSource.hh"
#include "G4ParticleGun.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        LNGSNeutronDetectorPrimaryGeneratorAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPrimaryGeneratorAction::LNGSNeutronDetectorPrimaryGeneratorAction()
{
    gps = new G4GeneralParticleSource();
    AmBe = new LNGSNeutronDetectorGeneratorAmBeSOURCES4A();
    useAmBe = false;
    AmBoron = new LNGSNeutronDetectorGeneratorAmBoron();
    useAmBoron = false;
    pPrimaryGeneratorActionMessenger = new LNGSNeutronDetectorPrimaryGeneratorActionMessenger(this);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorPrimaryGeneratorAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPrimaryGeneratorAction::~LNGSNeutronDetectorPrimaryGeneratorAction()
{
    delete gps;
    delete AmBe;
    delete AmBoron;

    delete pPrimaryGeneratorActionMessenger;
	
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        GeneratePrimaries()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
    //AmBe Source
    if(useAmBe){
        AmBe->GeneratePrimaryVertex(anEvent);
    }else if(useAmBoron){
        AmBoron->GeneratePrimaryVertex(anEvent);
    }else { // Otherwise use the standard gps
        gps->SetParticleTime(0.0*ns); //Initial particle set @ t=0	
        gps->GeneratePrimaryVertex(anEvent);	    
    }
}

