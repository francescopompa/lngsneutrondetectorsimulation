#ifndef LNGSNeutronDetectorStackingAction_HH
#define LNGSNeutronDetectorStackingAction_HH 1

//
// C++ Includes
//
using namespace std;
//
// Geant4 Includes and Class Forwarding
//
#include "G4UserStackingAction.hh"
#include "globals.hh"
//
// Project Includes and Class Forwarding
//
#include "LNGSNeutronDetectorStackingActionMessenger.hh"
class LNGSNeutronDetectorAnalysisManagerBase;

class LNGSNeutronDetectorStackingAction: public G4UserStackingAction
{
public:
        LNGSNeutronDetectorStackingAction(LNGSNeutronDetectorAnalysisManagerBase *pAnalysisManager=0);
        ~LNGSNeutronDetectorStackingAction();

        virtual G4ClassificationOfNewTrack ClassifyNewTrack(const G4Track* aTrack);
        virtual void NewStage();
        virtual void PrepareNewEvent();
	G4int GetXIndex(G4float);
	G4int GetYZIndex(G4float);
	G4bool IsPmtHit(G4ThreeVector);
	G4int PheNumber(G4double);
        LNGSNeutronDetectorStackingActionMessenger *pStackingActionMessenger;

private:
        LNGSNeutronDetectorAnalysisManagerBase *pointerAnalysisManagerBase;
        G4bool useLCEMap;
	#include "LCEMapESRReflectivity98p5Percent50by10by10Array.hh" // LCE Map

public:
	inline void SetUseLCEMap(G4bool val) { useLCEMap = val; };

};

#endif

