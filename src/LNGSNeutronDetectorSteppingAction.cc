///////////////////////////////////////////////////////////////////////////////
/*
This SteppingAction is crafted for the TOF measurement simulations.
It enables to kill the primary neutrons and any secondary tracks after
certain time (typically after 500 ns) in order to reduce the computing time significantly.
********************************************************************************
Change Log
    Jan-10-2026 - Initial submission
*/
////////////////////////////////////////////////////////////////////////////////
//
// Geant4 Includes
//
#include "G4Step.hh"
#include "G4StepPoint.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"
//
// Project Includes
//
#include "LNGSNeutronDetectorSteppingAction.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        LNGSNeutronDetectorSteppingAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorSteppingAction::LNGSNeutronDetectorSteppingAction()
{
    stepKillTimeInNanoseconds = 150000; // in nanoseconds - 150 microseconds    
    pSteppingActionMessenger = new LNGSNeutronDetectorSteppingActionMessenger(this);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorSteppingAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorSteppingAction::~LNGSNeutronDetectorSteppingAction()
{
    delete pSteppingActionMessenger;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~UserSteppingAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorSteppingAction::UserSteppingAction(const G4Step* pStep){

    // Find the global time of the track and kill it as well as its secondaries
    // if the global time is later than the setting.	

    const G4StepPoint*  PostStepPoint= pStep->GetPostStepPoint(); 
    G4double time = (PostStepPoint) ? PostStepPoint->GetGlobalTime()/ns : 0.;
//    G4cout << "Step time in nanoseconds = " << time << G4endl;

    if (time >= stepKillTimeInNanoseconds){
//        G4cout<< " This is a late track. It shall be killed" << G4endl;
//	pStep->GetTrack()->SetTrackStatus(fKillTrackAndSecondaries); // This command deletes all the previous tracks in the stack.
	pStep->GetTrack()->SetTrackStatus(fStopAndKill);
    }
}
