////////////////////////////////////////////////////////////////////////////////
/*
The purpose of this class is to define the run action messenger macro commands
********************************************************************************
Change log
  Oct-29-2021 - Initial submission 
*/
////////////////////////////////////////////////////////////////////////////////

// Geant4 Header Files
#include "G4UIcmdWithABool.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UIdirectory.hh"

// Project Header Files
#include "LNGSNeutronDetectorRunAction.hh"
#include "LNGSNeutronDetectorRunActionMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorRunActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorRunActionMessenger::LNGSNeutronDetectorRunActionMessenger
(LNGSNeutronDetectorRunAction* man) : runAction(man)
{

    runCmdDir = new G4UIdirectory("/LNGS/run/");
    runCmdDir->SetGuidance("Commands pertaining to run action class");

    runSetRandomSeedCmd = new G4UIcmdWithAnInteger("/LNGS/run/setRandomSeed", this);
    runSetRandomSeedCmd->SetGuidance("Set the initial number provided to the randomization engine.");
    runSetRandomSeedCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorRunActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorRunActionMessenger::~LNGSNeutronDetectorRunActionMessenger()
{

    delete runCmdDir;
    delete runSetRandomSeedCmd;

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorRunActionMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command == runSetRandomSeedCmd)
        runAction->SetRandomSeed(runSetRandomSeedCmd->GetNewIntValue(newValue));

}
