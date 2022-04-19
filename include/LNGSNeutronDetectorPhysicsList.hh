#ifndef LNGSNeutronDetectorPhysicsList_HH
#define LNGSNeutronDetectorPhysicsList_HH 1
//
// C++ Includes
//
#include <vector>
#include <memory>
//
// Geant4 Includes
//
#include "G4VModularPhysicsList.hh"
#include "globals.hh"
//
// Project Includes and Class Forwarding
//
#include "LNGSNeutronDetectorPhysicsListMessenger.hh"
class LNGSNeutronDetectorPhysicsListManager;

using namespace std;

class LNGSNeutronDetectorPhysicsList: public G4VModularPhysicsList
{

    public:
        LNGSNeutronDetectorPhysicsList();
        virtual ~LNGSNeutronDetectorPhysicsList(); // virtual expression is in QGSP_BIC.hh file

    public:
        //  void SetCuts();

        // Functions for the messenger interface
        void SetDiceboxGd(G4bool);
        void SetPhotonEvaporation(G4bool);
	void SetScintillation(G4bool);
	void SetCerenkov(G4bool);
	void UseThermalPhysics();

    private:

        std::shared_ptr<LNGSNeutronDetectorPhysicsListManager> physicsListManager;
        G4VPhysicsConstructor *OpticalPhysicsModel;

        G4double myDefaultCutValue;
/*
        // Copy-paste below from Darwin
  	G4double defaultCutValue;
  	G4double cutForGamma;
  	G4double cutForElectron;
  	G4double cutForPositron;
*/
        G4int VerboseLevel;
        LNGSNeutronDetectorPhysicsListMessenger *physicsListMessenger;

};
#endif


