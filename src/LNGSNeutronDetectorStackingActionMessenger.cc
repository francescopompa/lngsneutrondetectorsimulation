////////////////////////////////////////////////////////////////////////////////
/*
The purpose of this class is to define the stacking action messenger macro commands
********************************************************************************
Change log
  Feb-19-2024 - Initial submission 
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
#include "LNGSNeutronDetectorStackingAction.hh"
#include "LNGSNeutronDetectorStackingActionMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorStackingActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorStackingActionMessenger::LNGSNeutronDetectorStackingActionMessenger
(LNGSNeutronDetectorStackingAction* man) : stackingAction(man)
{

    stackingCmdDir = new G4UIdirectory("/LNGS/stacking/");
    stackingCmdDir->SetGuidance("Commands pertaining to stacking action class");

    stackingUseLCEMapCmd = new G4UIcmdWithABool("/LNGS/stacking/setUseLCEMap", this);
    stackingUseLCEMapCmd->SetGuidance("Turn on/off the light collection map");
    stackingUseLCEMapCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorStackingActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorStackingActionMessenger::~LNGSNeutronDetectorStackingActionMessenger()
{

    delete stackingCmdDir;
    delete stackingUseLCEMapCmd;

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorStackingActionMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command == stackingUseLCEMapCmd)
        stackingAction->SetUseLCEMap(stackingUseLCEMapCmd->GetNewBoolValue(newValue));

}
