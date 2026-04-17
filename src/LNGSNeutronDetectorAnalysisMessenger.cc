////////////////////////////////////////////////////////////////////////////////
/*
This class is to  define the analysis messenger macro commands, which allow
us to edit/redefine some members (output file name or output file directory)
of the analysis manager class.
********************************************************************************
Change log
  Oct-4-2021 - Initial submission 
  Sep-27-2024 - Lab wall hit command added (originally by Felix)
  Apr-16-2026 - Paraffin box hit command added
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
#include "LNGSNeutronDetectorAnalysisManager.hh"
#include "LNGSNeutronDetectorAnalysisMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorAnalysisMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorAnalysisMessenger::LNGSNeutronDetectorAnalysisMessenger(LNGSNeutronDetectorAnalysisManager* man)
    : analysisManager(man)
{

    analysisCmdDir = new G4UIdirectory("/LNGS/analysis/");
    analysisCmdDir->SetGuidance("Commands relevant to simulation analysis");

    analysisOutputDirCmd = new G4UIcmdWithAString("/LNGS/analysis/outputFileDir", this);
    analysisOutputDirCmd->SetGuidance("Set the output directory of the ROOT file.");
    analysisOutputDirCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    analysisOutputFileCmd = new G4UIcmdWithAString("/LNGS/analysis/outputFileName", this);
    analysisOutputFileCmd->SetGuidance("Set the name of the ROOT file.");
    analysisOutputFileCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    analysisSaveNonZeroEnergyStepsOnlyCmd = new G4UIcmdWithABool("/LNGS/analysis/energyDepositsOnly", this);
    analysisSaveNonZeroEnergyStepsOnlyCmd->SetGuidance("Only save the steps with non-zero energy deposit in the output");
    analysisSaveNonZeroEnergyStepsOnlyCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    analysisSavePositionInScintillatorCmd = new G4UIcmdWithABool("/LNGS/analysis/saveTrackPositionInScintillator", this);
    analysisSavePositionInScintillatorCmd->SetGuidance("Save the position of the tracks in the scintillator");
    analysisSavePositionInScintillatorCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    analysisSaveLabWallHitsCmd = new G4UIcmdWithABool("/LNGS/analysis/saveLabWallHits", this);
    analysisSaveLabWallHitsCmd->SetGuidance("Save Hits in Lab Wall");
    analysisSaveLabWallHitsCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    analysisSaveParaffinBoxHitsCmd = new G4UIcmdWithABool("/LNGS/analysis/saveParaffinBoxHits", this);
    analysisSaveParaffinBoxHitsCmd->SetGuidance("Save Hits in Lab Wall");
    analysisSaveParaffinBoxHitsCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorAnalysisMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorAnalysisMessenger::~LNGSNeutronDetectorAnalysisMessenger()
{

    delete analysisCmdDir;
    delete analysisOutputDirCmd;
    delete analysisOutputFileCmd;    
    delete analysisSaveNonZeroEnergyStepsOnlyCmd;
    delete analysisSavePositionInScintillatorCmd;
    delete analysisSaveLabWallHitsCmd;
    delete analysisSaveParaffinBoxHitsCmd;

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorAnalysisMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command == analysisOutputDirCmd)
        analysisManager->SetOutputDir(newValue);

    if (command == analysisOutputFileCmd)
        analysisManager->SetOutputFileName(newValue);	    

    if (command == analysisSaveNonZeroEnergyStepsOnlyCmd)
        analysisManager->SaveEnergyDepositsOnly(analysisSaveNonZeroEnergyStepsOnlyCmd->GetNewBoolValue(newValue));

    if (command == analysisSavePositionInScintillatorCmd)
        analysisManager->SavePositionInScintillator(analysisSavePositionInScintillatorCmd->GetNewBoolValue(newValue));

    if (command == analysisSaveLabWallHitsCmd)
        analysisManager->SaveLabWallHits(analysisSaveLabWallHitsCmd->GetNewBoolValue(newValue));

    if (command == analysisSaveParaffinBoxHitsCmd)
        analysisManager->SaveParaffinBoxHits(analysisSaveParaffinBoxHitsCmd->GetNewBoolValue(newValue));
}
