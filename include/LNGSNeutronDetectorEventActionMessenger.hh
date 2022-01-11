#ifndef LNGSNeutronDetectorEventActionMessenger_HH
#define LNGSNeutronDetectorEventActionMessenger_HH 1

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
class LNGSNeutronDetectorEventAction;


class LNGSNeutronDetectorEventActionMessenger: public G4UImessenger
{

    public:
        LNGSNeutronDetectorEventActionMessenger(LNGSNeutronDetectorEventAction* pEventAction);
        ~LNGSNeutronDetectorEventActionMessenger();
        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:
        LNGSNeutronDetectorEventAction* eventAction;
        G4UIdirectory *eventCmdDir;
        G4UIcmdWithAnInteger* eventProgressFrequencyCmd;

};

#endif


