#ifndef LNGSNeutronDetectorPhysicsListMessenger_HH
#define LNGSNeutronDetectorPhysicsListMessenger_HH 1

//
// C++ Includes
//
#include <memory>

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

//
// Project Class Forwarding
//
class LNGSNeutronDetectorPhysicsListManager;

class LNGSNeutronDetectorPhysicsListMessenger: public G4UImessenger
{
    public:
        LNGSNeutronDetectorPhysicsListMessenger(LNGSNeutronDetectorPhysicsListManager* pPhysicsListManager);
        ~LNGSNeutronDetectorPhysicsListMessenger();
        void SetNewValue(G4UIcommand *command, G4String newValue);

    private:
	std::shared_ptr <LNGSNeutronDetectorPhysicsListManager> physicsListManager;
        G4UIdirectory *physicsCmdDir;

        G4UIcmdWithABool* setDiceboxGdCmd;
        G4UIcmdWithABool* setPhotonEvaporationCmd;

};

#endif

