////////////////////////////////////////////////////////////////////////////////
/*
The purpose of this class is to define the stepping action messenger macro commands
********************************************************************************
Change log
  Jan-10-2026 - Initial submission 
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
#include "LNGSNeutronDetectorSteppingAction.hh"
#include "LNGSNeutronDetectorSteppingActionMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorSteppingActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorSteppingActionMessenger::LNGSNeutronDetectorSteppingActionMessenger
(LNGSNeutronDetectorSteppingAction* man) : steppingAction(man)
{

    steppingCmdDir = new G4UIdirectory("/LNGS/stepping/");
    steppingCmdDir->SetGuidance("Commands pertaining to stepping action class");

    stepKillTimeNanosecondCmd = new G4UIcmdWithADouble("/LNGS/stepping/setStepKillTimeInNanoseconds", this);
    stepKillTimeNanosecondCmd->SetGuidance("Set the maximum time for the tracks to propogate.");
    stepKillTimeNanosecondCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorSteppingActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorSteppingActionMessenger::~LNGSNeutronDetectorSteppingActionMessenger()
{

    delete steppingCmdDir;
    delete stepKillTimeNanosecondCmd;

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorSteppingActionMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command == stepKillTimeNanosecondCmd)
        steppingAction->SetStepKillTimeInNanoseconds(stepKillTimeNanosecondCmd->GetNewDoubleValue(newValue));

}

