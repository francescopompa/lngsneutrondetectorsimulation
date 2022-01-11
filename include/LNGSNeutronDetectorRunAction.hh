#ifndef LNGSNeutronDetectorRunAction_HH
#define LNGSNeutronDetectorRunAction_HH 1
//
// C++ Includes
//
#include "time.h"
//
// Geant4 Class Forwarding and Includes
//
#include "globals.hh"
#include "G4UserRunAction.hh"
#include "G4ThreeVector.hh"
class G4Run;
//
// Project Class Forwarding and Includes
//
#include "LNGSNeutronDetectorRunActionMessenger.hh"
class LNGSNeutronDetectorAnalysisManagerBase;

class LNGSNeutronDetectorRunAction : public G4UserRunAction
{
    public:
        LNGSNeutronDetectorRunAction(LNGSNeutronDetectorAnalysisManagerBase *pAnalysisManager=0);
        ~LNGSNeutronDetectorRunAction();

    public:
        void BeginOfRunAction(const G4Run* aRun);
        void EndOfRunAction(const G4Run*);
	void SetRandomSeed(G4long seed){aSeed = seed;}
    
    private:
        G4long aSeed; 
        time_t startTime;
	LNGSNeutronDetectorAnalysisManagerBase *pointerAnalysisManagerBase;
        LNGSNeutronDetectorRunActionMessenger *pRunActionMessenger;
};

#endif
