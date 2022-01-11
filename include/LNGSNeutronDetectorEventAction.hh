#ifndef LNGSNeutronDetectorEventAction_HH
#define LNGSNeutronDetectorEventAction_HH 1
//
// C++ Includes
//
#include "time.h"
//
// Geant4 Includes and Class Forwarding
//
#include "G4UserEventAction.hh"
#include "globals.hh"
class G4Event;
//
// Project Includes and Class Forwarding
//
#include "LNGSNeutronDetectorEventActionMessenger.hh"
class LNGSNeutronDetectorAnalysisManagerBase;


class LNGSNeutronDetectorEventAction : public G4UserEventAction
{
    public:
        LNGSNeutronDetectorEventAction(LNGSNeutronDetectorAnalysisManagerBase *pAnalysisManager=0);
        ~LNGSNeutronDetectorEventAction();

    public:
        void BeginOfEventAction(const G4Event* pEvent);
        void EndOfEventAction(const G4Event* pEvent);
        void SetEventProgressFrequency(G4int evtFreq){eventProgressFrequency=evtFreq;}

    private:	
	G4int eventNum;
	G4int eventProgressFrequency;
	time_t startTime, endTime;
        LNGSNeutronDetectorAnalysisManagerBase *pointerAnalysisManagerBase;
	LNGSNeutronDetectorEventActionMessenger *pEventActionMessenger;
};

#endif
