
#ifndef LNGSNeutronDetectorPhysicsList_HH
#define LNGSNeutronDetectorPhysicsList_HH 1

#include "G4VModularPhysicsList.hh"
//#include "DarwinPhysicsMessenger.hh"
#include "globals.hh"

#include <vector>
using namespace std;

class LNGSNeutronDetectorPhysicsListManager;

class LNGSNeutronDetectorPhysicsList: public G4VModularPhysicsList
{

public:
    LNGSNeutronDetectorPhysicsList();
    virtual ~LNGSNeutronDetectorPhysicsList(); // virtual expression is in QGSP_BIC.hh file

public:
//  void SetCuts();

  // functions for the messenger interface
//  void SetCerenkov(G4bool useCerenkov);
//  void SetEMlowEnergyModel(G4String theModel);
//  void SetHadronicModel(G4String theModel);

private:

    std::shared_ptr<LNGSNeutronDetectorPhysicsListManager> physicsListManager;
//  G4VPhysicsConstructor *OpticalPhysicsModel;


    G4double myDefaultCutValue; //
//  G4double cutForGamma;
//  G4double cutForElectron;
//  G4double cutForPositron;

    G4int VerboseLevel;

//  DarwinPhysicsMessenger *m_pMessenger;
//  G4String m_hEMlowEnergyModel;
//  G4String m_hHadronicModel;
//  G4bool m_bCerenkov;
};
#endif


