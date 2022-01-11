////////////////////////////////////////////////////////////////////////////////
/*
This class is to  define the neutron capture model messenger, which allows
us to switch between final state (G4 default), photon evaporation and
Dicebox-based neutron capture models.
********************************************************************************
Change log
    Dec-10-2021 - Initial submission
*/
////////////////////////////////////////////////////////////////////////////////

// Geant4 Header Files
#include "G4UIcmdWithABool.hh"
#include "G4UIdirectory.hh"

// Project Header Files
#include "LNGSNeutronDetectorPhysicsListManager.hh"
#include "LNGSNeutronDetectorPhysicsListMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorPhysicsListMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPhysicsListMessenger::LNGSNeutronDetectorPhysicsListMessenger(LNGSNeutronDetectorPhysicsListManager *pPhysicsListManager)
:physicsListManager(pPhysicsListManager)
{

    physicsCmdDir = new G4UIdirectory("/LNGS/capture/");
    physicsCmdDir->SetGuidance("The directory pertaining to physics commands");

    setDiceboxGdCmd = new G4UIcmdWithABool("/LNGS/physics/setDiceboxGd", this);
    setDiceboxGdCmd->SetGuidance("Turn on Dicebox model for the two Gd isotopes");
    setDiceboxGdCmd->AvailableForStates(G4State_PreInit);

    setPhotonEvaporationCmd = new G4UIcmdWithABool("/LNGS/physics/setPhotonEvaporation", this);
    setPhotonEvaporationCmd->SetGuidance("Turn on the evaporation model for all isotopes");
    setPhotonEvaporationCmd->AvailableForStates(G4State_PreInit);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorPhysicsListMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPhysicsListMessenger::~LNGSNeutronDetectorPhysicsListMessenger()
{

    delete physicsCmdDir;
    delete setDiceboxGdCmd;
    delete setPhotonEvaporationCmd;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorPhysicsListMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command==setDiceboxGdCmd)
       	physicsListManager->SetDiceboxGd(setDiceboxGdCmd->GetNewBoolValue(newValue));    
    if (command==setPhotonEvaporationCmd)
       	physicsListManager->SetPhotonEvaporation(setPhotonEvaporationCmd->GetNewBoolValue(newValue));    

}	
