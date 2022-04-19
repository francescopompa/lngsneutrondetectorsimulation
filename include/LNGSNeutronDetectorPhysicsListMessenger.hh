#ifndef LNGSNeutronDetectorPhysicsListMessenger_HH
#define LNGSNeutronDetectorPhysicsListMessenger_HH 1
//
// Geant4 Includes
//
#include "globals.hh"
#include "G4UImessenger.hh"

//
// Geant4 Class Forwarding
//
class G4UIcommand;
class G4UIdirectory;
class G4UIcmdWithABool;
class G4UIcmdWithoutParameter;

//
// Project Class Forwarding
//
class LNGSNeutronDetectorPhysicsList;

class LNGSNeutronDetectorPhysicsListMessenger: public G4UImessenger
{
    public:
        LNGSNeutronDetectorPhysicsListMessenger(LNGSNeutronDetectorPhysicsList* pPhysicsList);
        ~LNGSNeutronDetectorPhysicsListMessenger();
        void SetNewValue(G4UIcommand *command, G4String newValue);

    private:
        LNGSNeutronDetectorPhysicsList* physicsList;
	G4UIdirectory *physicsCmdDir;

        G4UIcmdWithABool* setDiceboxGdCmd;
        G4UIcmdWithABool* setPhotonEvaporationCmd;
        G4UIcmdWithABool* setScintillationCmd;
        G4UIcmdWithABool* setCerenkovCmd;
	G4UIcmdWithoutParameter* useThermalPhysicsCmd;


};

#endif
