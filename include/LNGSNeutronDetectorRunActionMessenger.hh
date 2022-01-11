#ifndef LNGSNeutronDetectorRunActionMessenger_HH
#define LNGSNeutronDetectorRunActionMessenger_HH 1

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
class LNGSNeutronDetectorRunAction;


class LNGSNeutronDetectorRunActionMessenger: public G4UImessenger
{

    public:
        LNGSNeutronDetectorRunActionMessenger(LNGSNeutronDetectorRunAction* pRunAction);
        ~LNGSNeutronDetectorRunActionMessenger();
        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:
        LNGSNeutronDetectorRunAction* runAction;
        G4UIdirectory *runCmdDir;
        G4UIcmdWithAnInteger* runSetRandomSeedCmd;

};

#endif


