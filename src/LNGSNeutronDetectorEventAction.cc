///////////////////////////////////////////////////////////////////////////////
/*
This is the initial draft of EventAction, which calls Analysis Manager Base
in order to save the reduced quantities in each event.
********************************************************************************
Change Log
    Sep-17-2021 - Initial submission
*/
////////////////////////////////////////////////////////////////////////////////

//
// C++ Includes
//
#include <ctime>

//
// Geant4 Includes
//
#include "G4Event.hh"
#include "globals.hh"
//
// Project Includes
//
#include "LNGSNeutronDetectorEventAction.hh"
#include "LNGSNeutronDetectorAnalysisManagerBase.hh"


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        LNGSNeutronDetectorEventAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorEventAction::LNGSNeutronDetectorEventAction(LNGSNeutronDetectorAnalysisManagerBase *pAnalysisManager)
{
    eventNum = -1;
    eventProgressFrequency = 10000;    
    pointerAnalysisManagerBase = pAnalysisManager;
    pEventActionMessenger = new LNGSNeutronDetectorEventActionMessenger(this);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorEventAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorEventAction::~LNGSNeutronDetectorEventAction()
{
    delete pEventActionMessenger;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        BeginOfEventAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorEventAction::BeginOfEventAction(const G4Event* pEvent)
{ 

    eventNum = pEvent->GetEventID();
    if (!eventNum) {// eventNum=0
	time(&startTime);
    }	
    	
    if(pointerAnalysisManagerBase)
        pointerAnalysisManagerBase->BeginOfEvent(pEvent);

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        EndOfEventAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorEventAction::EndOfEventAction(const G4Event* pEvent)
{   

    // Smulation time progress
    if (eventNum % eventProgressFrequency == 0){
        time(&endTime);
	G4double timeDiffSeconds = difftime(endTime, startTime);
        G4cout <<"Processing event " << eventNum
	    <<" at " << timeDiffSeconds << " seconds." << G4endl;	
    }	    

    if(pointerAnalysisManagerBase)
        pointerAnalysisManagerBase->EndOfEvent(pEvent);

}
