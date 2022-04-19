////////////////////////////////////////////////////////////////////////////////
/*
This class describes the physics list  messenger.
********************************************************************************
Change log
    Dec-10-2021 - Initial submission
    Jan-13-2022 - This class is now tied to the physics list not the manager
    Jan-14-2022 - Macros for scintillation/Cerenkov light activation/deactivation
                  now in place
    Apr-19-2022 - Thermal neutron physics macro added
*/
////////////////////////////////////////////////////////////////////////////////

// Geant4 Header Files
#include "G4UIcmdWithABool.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithoutParameter.hh"

// Project Header Files
#include "LNGSNeutronDetectorPhysicsList.hh"
#include "LNGSNeutronDetectorPhysicsListMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorPhysicsListMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPhysicsListMessenger::LNGSNeutronDetectorPhysicsListMessenger(LNGSNeutronDetectorPhysicsList *pPhysicsList)
:physicsList(pPhysicsList)
{

    physicsCmdDir = new G4UIdirectory("/LNGS/physics/");
    physicsCmdDir->SetGuidance("The directory pertaining to physics commands");

    setDiceboxGdCmd = new G4UIcmdWithABool("/LNGS/physics/setDiceboxGd", this);
    setDiceboxGdCmd->SetGuidance("Turn on Dicebox model for the two Gd isotopes");
    setDiceboxGdCmd->AvailableForStates(G4State_PreInit);

    setPhotonEvaporationCmd = new G4UIcmdWithABool("/LNGS/physics/setPhotonEvaporation", this);
    setPhotonEvaporationCmd->SetGuidance("Turn on the evaporation model for all isotopes");
    setPhotonEvaporationCmd->AvailableForStates(G4State_PreInit);

    setScintillationCmd = new G4UIcmdWithABool("/LNGS/physics/setScintillation", this);
    setScintillationCmd->SetGuidance("Turn on (DEFAULT)/off the scintillation light");
    setScintillationCmd->AvailableForStates(G4State_PreInit);

    setCerenkovCmd = new G4UIcmdWithABool("/LNGS/physics/setCerenkov", this);
    setCerenkovCmd->SetGuidance("Turn on (DEFAULT)/off the Cerenkov light");
    setCerenkovCmd->AvailableForStates(G4State_PreInit);

    useThermalPhysicsCmd = new G4UIcmdWithoutParameter("/LNGS/physics/useThermalNeutronScatteringData", this);
    useThermalPhysicsCmd->SetGuidance("Turn on thermal neutron physics below 4*eV for a more realistic neutron diffusion");
    useThermalPhysicsCmd->AvailableForStates(G4State_PreInit);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorPhysicsListMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPhysicsListMessenger::~LNGSNeutronDetectorPhysicsListMessenger()
{

    delete physicsCmdDir;
    delete setDiceboxGdCmd;
    delete setPhotonEvaporationCmd;
    delete setScintillationCmd;
    delete setCerenkovCmd;
    delete useThermalPhysicsCmd;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorPhysicsListMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command==setDiceboxGdCmd)
       	physicsList->SetDiceboxGd(setDiceboxGdCmd->GetNewBoolValue(newValue));    
    if (command==setPhotonEvaporationCmd)
       	physicsList->SetPhotonEvaporation(setPhotonEvaporationCmd->GetNewBoolValue(newValue));
    if (command==setScintillationCmd)
        physicsList->SetScintillation(setScintillationCmd->GetNewBoolValue(newValue));	    
    if (command==setCerenkovCmd)
        physicsList->SetCerenkov(setCerenkovCmd->GetNewBoolValue(newValue));
    if (command==useThermalPhysicsCmd)
        physicsList->UseThermalPhysics();   

}	
