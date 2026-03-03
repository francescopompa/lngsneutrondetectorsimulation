#ifndef LNGSNeutronDetectorSteppingActionMessenger_HH
#define LNGSNeutronDetectorSteppingActionMessenger_HH 1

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
class LNGSNeutronDetectorSteppingAction;


class LNGSNeutronDetectorSteppingActionMessenger: public G4UImessenger
{

    public:
        LNGSNeutronDetectorSteppingActionMessenger(LNGSNeutronDetectorSteppingAction* pSteppingAction);
        ~LNGSNeutronDetectorSteppingActionMessenger();
        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:
        LNGSNeutronDetectorSteppingAction* steppingAction;
        G4UIdirectory *steppingCmdDir;
        G4UIcmdWithADouble* stepKillTimeNanosecondCmd;

};

#endif

