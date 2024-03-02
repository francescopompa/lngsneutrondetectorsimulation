#ifndef LNGSNeutronDetectorStackingActionMessenger_HH
#define LNGSNeutronDetectorStackingActionMessenger_HH 1

//
//Geant4 Includes
//
#include <globals.hh>
#include <G4UImessenger.hh>

//
// Geant4 Class Forwarding
//
class G4UIcommand;
class G4UIdirectory;
class G4UIcmdWithAnInteger;
class G4UIcmdWithoutParameter;
class G4UIcmdWithAString;
class G4UIcmdWithABool;
class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWithADouble;

//
// Project Class Forwarding
//
class LNGSNeutronDetectorStackingAction;


class LNGSNeutronDetectorStackingActionMessenger: public G4UImessenger
{

    public:
        LNGSNeutronDetectorStackingActionMessenger(LNGSNeutronDetectorStackingAction* pStackingAction);
        ~LNGSNeutronDetectorStackingActionMessenger();
        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:
        LNGSNeutronDetectorStackingAction* stackingAction;
        G4UIdirectory *stackingCmdDir;
        G4UIcmdWithABool* stackingUseLCEMapCmd;

};

#endif


