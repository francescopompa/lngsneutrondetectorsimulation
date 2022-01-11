////////////////////////////////////////////////////////////////////////////////
/*
The purpose of this class is to define the event action messenger macro commands
********************************************************************************
Change log
  Oct-22-2021 - Initial submission 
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
#include "LNGSNeutronDetectorEventAction.hh"
#include "LNGSNeutronDetectorEventActionMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorEventActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorEventActionMessenger::LNGSNeutronDetectorEventActionMessenger
(LNGSNeutronDetectorEventAction* man) : eventAction(man)
{

    eventCmdDir = new G4UIdirectory("/LNGS/event/");
    eventCmdDir->SetGuidance("Commands pertaining to event action class");

    eventProgressFrequencyCmd = new G4UIcmdWithAnInteger("/LNGS/event/setEventProgressFrequency", this);
    eventProgressFrequencyCmd->SetGuidance("Set how often time progression is displayed on the screen.");
    eventProgressFrequencyCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorEventActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorEventActionMessenger::~LNGSNeutronDetectorEventActionMessenger()
{

    delete eventCmdDir;
    delete eventProgressFrequencyCmd;

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorEventActionMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command == eventProgressFrequencyCmd)
        eventAction->SetEventProgressFrequency(eventProgressFrequencyCmd->GetNewIntValue(newValue));

}
