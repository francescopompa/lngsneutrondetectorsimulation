#ifndef LNGSNeutronDetectorSteppingAction_HH
#define LNGSNeutronDetectorSteppingAction_HH 1
//
// Geant4 Includes and Class Forwarding
//
#include "G4UserSteppingAction.hh"
#include "globals.hh"
class G4Step;
//
// Project Includes and Class Forwarding
//
#include "LNGSNeutronDetectorSteppingActionMessenger.hh"

class LNGSNeutronDetectorSteppingAction : public G4UserSteppingAction
{
    public:
        LNGSNeutronDetectorSteppingAction();
        ~LNGSNeutronDetectorSteppingAction();

    public:
        void UserSteppingAction(const G4Step* pStep);
        void SetStepKillTimeInNanoseconds(G4double timeInNanosecond){stepKillTimeInNanoseconds=timeInNanosecond;}

    private:	
	G4double stepKillTimeInNanoseconds;
	LNGSNeutronDetectorSteppingActionMessenger *pSteppingActionMessenger;
};

#endif

