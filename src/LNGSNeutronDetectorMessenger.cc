////////////////////////////////////////////////////////////////////////////////
/*
This class is to  define the detector construction messenger, which allows
us to edit the detector dimensions via macro commands.
********************************************************************************
Change log
    Oct-6-2021 - Initial submission
    Dec-3-2021 - Supermodule dimensions and the air gap between them
    		 can now be set with macro commands.
    Jan-7-2022 - PMT array can be switched on/off
    Jan-16-2022 - Reflectivity and absorption length commands in place    
    Mar-8-2022 - Sigma alpha of the reflector surface can now be adjusted
                 via a macro command    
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
#include "LNGSNeutronDetectorConstruction.hh"
#include "LNGSNeutronDetectorMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorMessenger::LNGSNeutronDetectorMessenger(LNGSNeutronDetectorConstruction *pDetectorConstruction)
:detectorConstruction(pDetectorConstruction)
{

    detectorCmdDir = new G4UIdirectory("/LNGS/detector/");
    detectorCmdDir->SetGuidance("Commands to change the detector geometry");

    detectorScintBarLengthXCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setScintBarLengthX", this);
    detectorScintBarLengthXCmd->SetGuidance("Changing the dimension of each plastic scintillator module on x-axis");
    detectorScintBarLengthXCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorScintBarLengthYCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setScintBarLengthY", this);
    detectorScintBarLengthYCmd->SetGuidance("Changing the dimension of each plastic scintillator module on y-axis");
    detectorScintBarLengthYCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorScintBarLengthZCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setScintBarLengthZ", this);
    detectorScintBarLengthZCmd->SetGuidance("Changing the dimension of each plastic scintillator module on z-axis");
    detectorScintBarLengthZCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorGdThicknessCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setGdThickness", this);
    detectorGdThicknessCmd->SetGuidance("Changing the thickness of the Gadolinium foils");
    detectorGdThicknessCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorReflectorThicknessCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setReflectorThickness", this);
    detectorReflectorThicknessCmd->SetGuidance("Changing the thickness of the reflector layers");
    detectorReflectorThicknessCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorNumberOfModulesYCmd = new G4UIcmdWithAnInteger("/LNGS/detector/setNumberOfModulesY", this);
    detectorNumberOfModulesYCmd->SetGuidance("Setting the y-dimension of the scintillator supermodule");
    detectorNumberOfModulesYCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorNumberOfModulesZCmd = new G4UIcmdWithAnInteger("/LNGS/detector/setNumberOfModulesZ", this);
    detectorNumberOfModulesZCmd->SetGuidance("Setting the z-dimension of the scintillator supermodule");
    detectorNumberOfModulesZCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorNumberOfSuperModulesYCmd = new G4UIcmdWithAnInteger("/LNGS/detector/setNumberOfSuperModulesY", this);
    detectorNumberOfSuperModulesYCmd->SetGuidance("Setting the y-dimension of the supermodule array");
    detectorNumberOfSuperModulesYCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorNumberOfSuperModulesZCmd = new G4UIcmdWithAnInteger("/LNGS/detector/setNumberOfSuperModulesZ", this);
    detectorNumberOfSuperModulesZCmd->SetGuidance("Setting the z-dimension of the supermodule array");
    detectorNumberOfSuperModulesZCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAirGapBetweenSuperModulesYCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setAirGapBetweenSuperModulesY", this);
    detectorAirGapBetweenSuperModulesYCmd->SetGuidance("Setting the air gap between supermodules along y-axis");
    detectorAirGapBetweenSuperModulesYCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAirGapBetweenSuperModulesZCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setAirGapBetweenSuperModulesZ", this);
    detectorAirGapBetweenSuperModulesZCmd->SetGuidance("Setting the air gap between supermodules along z-axis");
    detectorAirGapBetweenSuperModulesZCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorOverlapCheckCmd = new G4UIcmdWithABool("/LNGS/detector/checkOverlap", this);
    detectorOverlapCheckCmd->SetGuidance("Perform thorough overlap check");
    detectorOverlapCheckCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorPMTAssemblyCmd = new G4UIcmdWithABool("/LNGS/detector/assemblePMTArray", this);
    detectorPMTAssemblyCmd->SetGuidance("Add PMT array to the detector geometry");
    detectorPMTAssemblyCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorConfigurationCmd = new G4UIcmdWithAString("/LNGS/detector/setDetectorConfiguration", this);
    detectorConfigurationCmd->SetGuidance("Switch between Diamond (PMTs on one side) and Checkers (PMTs on both sides) geometry configurations");
    detectorConfigurationCmd->AvailableForStates(G4State_PreInit, G4State_Idle); 

    detectorScintAbsLengthCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setScintAbsLength", this);
    detectorScintAbsLengthCmd->SetGuidance("Setting the absorption length for the plastic scintillator");
    detectorScintAbsLengthCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAlMylarReflectivityCmd = new G4UIcmdWithADouble("/LNGS/detector/setAlMylarReflectivity", this);
    detectorAlMylarReflectivityCmd->SetGuidance("Setting the reflectivity of the aluminized mylar reflector");
    detectorAlMylarReflectivityCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAlMylarSigmaAlphaCmd = new G4UIcmdWithADouble("/LNGS/detector/setAlMylarSigmaAlpha", this);
    detectorAlMylarSigmaAlphaCmd->SetGuidance("Setting the sigma alpha (in radians) of the reflector optical surface");
    detectorAlMylarSigmaAlphaCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorMessenger::~LNGSNeutronDetectorMessenger()
{

    delete detectorCmdDir;
    delete detectorScintBarLengthXCmd;
    delete detectorScintBarLengthYCmd;
    delete detectorScintBarLengthZCmd;
    delete detectorGdThicknessCmd;
    delete detectorReflectorThicknessCmd;    
    delete detectorNumberOfModulesYCmd;
    delete detectorNumberOfModulesZCmd;
    delete detectorNumberOfSuperModulesYCmd;
    delete detectorNumberOfSuperModulesZCmd;
    delete detectorAirGapBetweenSuperModulesYCmd;
    delete detectorAirGapBetweenSuperModulesZCmd;
    delete detectorOverlapCheckCmd;
    delete detectorPMTAssemblyCmd;
    delete detectorConfigurationCmd;
    delete detectorScintAbsLengthCmd;
    delete detectorAlMylarReflectivityCmd;
    delete detectorAlMylarSigmaAlphaCmd;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command==detectorScintBarLengthXCmd)
        detectorConstruction->SetScintBarLengthX(detectorScintBarLengthXCmd->GetNewDoubleValue(newValue));

    if (command==detectorScintBarLengthYCmd)
        detectorConstruction->SetScintBarLengthY(detectorScintBarLengthYCmd->GetNewDoubleValue(newValue));

    if (command==detectorScintBarLengthZCmd)
        detectorConstruction->SetScintBarLengthZ(detectorScintBarLengthZCmd->GetNewDoubleValue(newValue));

    if (command==detectorGdThicknessCmd)
        detectorConstruction->SetGdThickness(detectorGdThicknessCmd->GetNewDoubleValue(newValue));

    if (command==detectorReflectorThicknessCmd)
        detectorConstruction->SetReflectorThickness(detectorReflectorThicknessCmd->GetNewDoubleValue(newValue));
    
    if (command==detectorNumberOfModulesYCmd)
        detectorConstruction->SetNumberOfModulesY(detectorNumberOfModulesYCmd->GetNewIntValue(newValue));

    if (command==detectorNumberOfModulesZCmd)
        detectorConstruction->SetNumberOfModulesZ(detectorNumberOfModulesZCmd->GetNewIntValue(newValue));

    if (command==detectorNumberOfSuperModulesYCmd)
        detectorConstruction->SetNumberOfSuperModulesY(detectorNumberOfSuperModulesYCmd->GetNewIntValue(newValue));

    if (command==detectorNumberOfSuperModulesZCmd)
        detectorConstruction->SetNumberOfSuperModulesZ(detectorNumberOfSuperModulesZCmd->GetNewIntValue(newValue));

    if (command==detectorAirGapBetweenSuperModulesYCmd)
        detectorConstruction->SetAirGapBetweenSuperModulesY(detectorAirGapBetweenSuperModulesYCmd->GetNewDoubleValue(newValue));

    if (command==detectorAirGapBetweenSuperModulesZCmd)
        detectorConstruction->SetAirGapBetweenSuperModulesZ(detectorAirGapBetweenSuperModulesZCmd->GetNewDoubleValue(newValue));

    if (command==detectorOverlapCheckCmd)
        detectorConstruction->SetOverlapCheck(detectorOverlapCheckCmd->GetNewBoolValue(newValue));

    if (command==detectorPMTAssemblyCmd)
        detectorConstruction->SetPMTAssembly(detectorPMTAssemblyCmd->GetNewBoolValue(newValue));

    if (command==detectorConfigurationCmd)
        detectorConstruction->SetDetectorConfiguration(newValue);

    if (command==detectorScintAbsLengthCmd)
        detectorConstruction->SetScintillatorAbsLength(detectorScintAbsLengthCmd->GetNewDoubleValue(newValue));

    if (command==detectorAlMylarReflectivityCmd)
        detectorConstruction->SetAlMylarReflectivity(detectorAlMylarReflectivityCmd->GetNewDoubleValue(newValue));	    

    if (command==detectorAlMylarSigmaAlphaCmd)
        detectorConstruction->SetAlMylarSigmaAlpha(detectorAlMylarSigmaAlphaCmd->GetNewDoubleValue(newValue));	    
}
