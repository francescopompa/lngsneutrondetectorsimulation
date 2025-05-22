////////////////////////////////////////////////////////////////////////////////
/*
The purpose of this class is to define the PrimaryGenerator action messenger macro commands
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
#include "LNGSNeutronDetectorPrimaryGeneratorAction.hh"
#include "LNGSNeutronDetectorPrimaryGeneratorActionMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorPrimaryGeneratorActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPrimaryGeneratorActionMessenger::LNGSNeutronDetectorPrimaryGeneratorActionMessenger
(LNGSNeutronDetectorPrimaryGeneratorAction* man) : PrimaryGeneratorAction(man)
{

    PrimaryGeneratorCmdDir = new G4UIdirectory("/LNGS/PrimaryGenerator/");
    PrimaryGeneratorCmdDir->SetGuidance("Commands pertaining to PrimaryGenerator action class");

    PrimaryGeneratorUseAmBeSourceCmd = new G4UIcmdWithABool("/LNGS/PrimaryGenerator/useAmBeSource", this);
    PrimaryGeneratorUseAmBeSourceCmd->SetGuidance("Use AmBe source to generate Primaries");
    PrimaryGeneratorUseAmBeSourceCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    PrimaryGeneratorUseAmBoronSourceCmd = new G4UIcmdWithABool("/LNGS/PrimaryGenerator/useAmBoronSource", this);
    PrimaryGeneratorUseAmBoronSourceCmd->SetGuidance("Use AmBe source to generate Primaries");
    PrimaryGeneratorUseAmBoronSourceCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
/*
    PrimaryGeneratorUseGPSCmd = new G4UIcmdWithABool("/LNGS/PrimaryGenerator/useGPS", this);
    PrimaryGeneratorUseGPSCmd->SetGuidance("Use GPS to generate Primaries");
    PrimaryGeneratorUseGPSCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
*/
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorPrimaryGeneratorActionMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPrimaryGeneratorActionMessenger::~LNGSNeutronDetectorPrimaryGeneratorActionMessenger()
{

    delete PrimaryGeneratorCmdDir;
    delete PrimaryGeneratorUseAmBeSourceCmd;
    delete PrimaryGeneratorUseAmBoronSourceCmd;
//    delete PrimaryGeneratorUseGPSCmd;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorPrimaryGeneratorActionMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command == PrimaryGeneratorUseAmBeSourceCmd)
        PrimaryGeneratorAction->SetAmBeSource(PrimaryGeneratorUseAmBeSourceCmd->GetNewBoolValue(newValue));

    if (command == PrimaryGeneratorUseAmBoronSourceCmd)
        PrimaryGeneratorAction->SetAmBoronSource(PrimaryGeneratorUseAmBoronSourceCmd->GetNewBoolValue(newValue));
/*
    if (command == PrimaryGeneratorUseGPSCmd)
        PrimaryGeneratorAction->SetGPS(PrimaryGeneratorUseGPSCmd->GetNewBoolValue(newValue));
*/
}
