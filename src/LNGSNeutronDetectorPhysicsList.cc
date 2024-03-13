////////////////////////////////////////////////////////////////////////////////
/*
This class defines the list of physical processes used for the detector
simulation. The relevant physical processes are picked from G4's built-in
physics container.
********************************************************************************
Change Log
    Aug-23-2021 - Initial submission
    Jan-13-2022 - Both physics list manager and messenger are now attached
    Jan-14-2022 - Functions to turn on/off scintillation/Cerenkov light added
    Apr-19-2022 - Option to switch on/off the thermal neutron scattering data
    Mar-13-2024 - EM-standard-physics-option4 chosen and proton production cut set to be 1 um 
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorPhysicsList.hh"
#include "LNGSNeutronDetectorPhysicsListManager.hh"

//Header files copy-pasted from a Darwin project
//I will comment-out unnecessary ones later
#include <iomanip>
#include <vector>

#include "globals.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"

#include <G4OpticalPhysics.hh>
#include <G4EmStandardPhysics.hh>
#include <G4EmStandardPhysics_option4.hh>
#include <G4EmPenelopePhysics.hh>
#include <G4EmExtraPhysics.hh>
#include "G4EmLivermorePhysics.hh"
#include <G4DecayPhysics.hh>
#include "G4RadioactiveDecayPhysics.hh"
#include <G4StoppingPhysics.hh>
#include <G4NistManager.hh>
#include <G4EmCalculator.hh>

#include <G4HadronicProcessStore.hh>
#include <G4ios.hh>
#include "G4HadronElasticPhysicsHP.hh"
#include "G4HadronElasticPhysicsHP_TS.hh" // Thermal scattering included
//#include "G4HadronPhysicsFTFP_BERT_HP.hh"
#include "G4HadronPhysicsQGSP_BIC_HP_Gd.hh" // new Gd model
//#include "G4HadronPhysicsQGSP_BIC_HP.hh" // default inelastic physics list
//#include "G4HadronPhysicsQGSP_BERT_HP.hh"
//#include "G4HadronPhysicsQGSP_BERT.hh"
#include "G4HadronInelasticQBBC.hh"
#include "G4HadronPhysicsINCLXX.hh"
#include "G4HadronPhysicsShielding.hh"
#include "G4IonElasticPhysics.hh"
#include "G4IonPhysics.hh"
//#include "G4IonINCLXXPhysics.hh"

#include "G4PhysListFactory.hh"
#include "G4VModularPhysicsList.hh"

// One can, in principle, choose "QGSP_BIC_HP" reference factory with all of its
// physics lists therein.
// This reference list is suitable for radiation protection and medical physics applications.
// For the content of this reference physics list, check the link below:
// https://github.com/Geant4/geant4/blob/v10.6.2/source/physics_lists/lists/src/QGSP_BIC_HP.cc
// This reference list is suitable for radiation protection and medical physics applications.
// In order to allow for the editing of individual physics lists and for a simpler main G4 script,,
// I will instead register the
// existing physics lists on the link above one-by-one manually, similar to Darwin simulations.

// ADD THERMAL SCATTERING LATER!!!!
// CHECK G4 MANUAL TO CHANGE DEFAULT CUT VALUES

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorPhysicsList()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPhysicsList::LNGSNeutronDetectorPhysicsList():G4VModularPhysicsList(){

    physicsListManager = LNGSNeutronDetectorPhysicsListManager::GetInstance();	
    physicsListMessenger = new LNGSNeutronDetectorPhysicsListMessenger(this);
    VerboseLevel = 1;
    SetVerboseLevel(VerboseLevel);

    // Don't play with the intrinsic cut values at the moment
    // GET BACK TO THIS LATER!!!!
//    defaultCutValue = 1.0 * mm; // Default number in Darwin simulation
    
/*
    //Code snippet below from Darwin
    cutForGamma    = defaultCutValue;
    cutForElectron = defaultCutValue;
    cutForPositron = defaultCutValue;

    // Code snippet below from QGSP_BIC_HIP list
    defaultCutValue = 0.7*CLHEP::mm;
    SetCutValue(0, "proton");
    SetVerboseLevel(ver);
*/
    // Apply QGSP_BIC_HIP defaults
    myDefaultCutValue = 0.7*mm;
    SetDefaultCutValue(myDefaultCutValue);
    SetCutValue(0.001*mm, "proton"); // Set this to 1 um as in Darwin simulations. QGSP_BIC_HP default is 0.

    
    /// G4OpticalPhysics
    //  creates the following particles:
    //  bosons:  G4OpticalPhoton
    //  and adds the following physical processes to these particles:
    //  G4OpAbsorption, G4OpRayleigh, G4OpMieHG, G4OpBoundaryProcess, G4OpWLS, G4Scintillation, G4Cerenkov
    RegisterPhysics( OpticalPhysicsModel = new G4OpticalPhysics() ); // There is cluttering when verbosity=1
    // Turn off Cerenkov light automatically at the moment
    ( (G4OpticalPhysics*) OpticalPhysicsModel )->Configure( kCerenkov, false);


    // EM Standard Physics 
    // The reference physics list used _option4. However, I will use the standard one!
    // Darwin and other DM experiments use Livermore physics list.
    // Then, follow the customs
//    RegisterPhysics( new G4EmStandardPhysics(VerboseLevel, "") );
//    RegisterPhysics( new G4EmLivermorePhysics(VerboseLevel) ); LZ legacy
    RegisterPhysics( new G4EmStandardPhysics_option4(VerboseLevel, "") ); // Option 4 considered to be optimal across different applications

    // EM Extra Physics
    // Synchroton Radiation & GN Physics
    RegisterPhysics( new G4EmExtraPhysics(VerboseLevel) );

    // Decays
    RegisterPhysics( new G4DecayPhysics(VerboseLevel) );
    RegisterPhysics( new G4RadioactiveDecayPhysics(VerboseLevel) );

    // Hadron Elastic scattering
    RegisterPhysics( new G4HadronElasticPhysicsHP(VerboseLevel) ); // The default elastic model with no special thermal neutron treatment

    // Hadron Inelastic Physics
    RegisterPhysics(  new G4HadronPhysicsQGSP_BIC_HP_Gd(VerboseLevel)); // with new Gd model

    // Stopping Physics
    RegisterPhysics( new G4StoppingPhysics(VerboseLevel) );

    // Ion Physics
    RegisterPhysics( new G4IonElasticPhysics(VerboseLevel) );
    RegisterPhysics( new G4IonPhysics(VerboseLevel));


}


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorPhysicsList()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorPhysicsList::~LNGSNeutronDetectorPhysicsList()
{
    delete physicsListMessenger;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetDiceboxGd()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorPhysicsList::SetDiceboxGd(G4bool val)
{
    physicsListManager->SetDiceboxGd(val);    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetPhotonEvaporation()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorPhysicsList::SetPhotonEvaporation(G4bool val)
{
    physicsListManager->SetPhotonEvaporation(val);    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetScintillation()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorPhysicsList::SetScintillation(G4bool val)
{
    ((G4OpticalPhysics *)OpticalPhysicsModel)->Configure(kScintillation, val);
    G4cout << "LNGSNeutronDetectorPhysicsList::SetScintillation(): " << val << G4endl;    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetCerenkov()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorPhysicsList::SetCerenkov(G4bool val)
{
    ((G4OpticalPhysics *)OpticalPhysicsModel)->Configure(kCerenkov, val);
    G4cout << "LNGSNeutronDetectorPhysicsList::SetCerenkov(): " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  UseThermalPhysics()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorPhysicsList::UseThermalPhysics()
{
    ReplacePhysics( new G4HadronElasticPhysicsHP_TS(VerboseLevel) ); // turn on the thermal neutron scattering data
    G4cout << "LNGSNeutronDetectorPhysicsList::UseThermalPhysics(): true" << G4endl;
}
