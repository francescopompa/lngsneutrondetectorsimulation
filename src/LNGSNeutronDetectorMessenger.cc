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
    Mar-9-2022 - Aluminized Mylar replaced by ESR
    Apr-20-2022 - Detector configuration command removed
                 Few shielding commands are added
    May-5-2022 - Optical pad commands added
    Aug-2-2023 - Scintillation yield rescaling and  command    
    Aug-3-2023 - Gamma source commands implemented
    Feb-13-2024 - Electron Birks' constant command added 
    Sep-27-2024 - Lab wall, AmBe source and BGO commands added from Felix' branch
    Feb-20-2025 - Lead shield bottom-only-plate option command added, per Felix' branch  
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
#include "G4UIcmdWith3VectorAndUnit.hh"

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

    detectorScintAbsLengthCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setScintAbsLength", this);
    detectorScintAbsLengthCmd->SetGuidance("Setting the absorption length for the plastic scintillator");
    detectorScintAbsLengthCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorESRReflectivityCmd = new G4UIcmdWithADouble("/LNGS/detector/setESRReflectivity", this);
    detectorESRReflectivityCmd->SetGuidance("Setting the reflectivity of the ESR reflector");
    detectorESRReflectivityCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorESRSigmaAlphaCmd = new G4UIcmdWithADouble("/LNGS/detector/setESRSigmaAlpha", this);
    detectorESRSigmaAlphaCmd->SetGuidance("Setting the sigma alpha (in radians) of the reflector optical surface");
    detectorESRSigmaAlphaCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorShieldingOnCmd = new G4UIcmdWithABool("/LNGS/detector/shieldingOn", this);
    detectorShieldingOnCmd->SetGuidance("Adding a shield around the detector in the shape of a thin-walled hollow rectangular box");
    detectorShieldingOnCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorShieldingBottomOnlyOnCmd = new G4UIcmdWithABool("/LNGS/detector/shieldingBottomOnlyOn", this);
    detectorShieldingBottomOnlyOnCmd->SetGuidance("Adding a shield only on the bottom of the detector");
    detectorShieldingBottomOnlyOnCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorShieldingThicknessCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setShieldingThickness", this);
    detectorShieldingThicknessCmd->SetGuidance("Setting the shielding thickness");
    detectorShieldingThicknessCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorShieldingMaterialCmd = new G4UIcmdWithAString("/LNGS/detector/setShieldingMaterial", this);
    detectorShieldingMaterialCmd->SetGuidance("Setting the shielding material");
    detectorShieldingMaterialCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorOpticalPadThicknessCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setOpticalPadThickness", this);
    detectorOpticalPadThicknessCmd->SetGuidance("Setting the thickness of the optical pad");
    detectorOpticalPadThicknessCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorOpticalPadRefIndexCmd = new G4UIcmdWithADouble("/LNGS/detector/setOpticalPadRefIndex", this);
    detectorOpticalPadRefIndexCmd->SetGuidance("Setting the refreactive index of the optical pad");
    detectorOpticalPadRefIndexCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorOpticalPadAbsLengthCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setOpticalPadAbsLength", this);
    detectorOpticalPadAbsLengthCmd->SetGuidance("Setting the absorption length of the optical pad");
    detectorOpticalPadAbsLengthCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorRescalePVTScintYieldCmd = new G4UIcmdWithADouble("/LNGS/detector/rescalePVTScintYield", this);
    detectorRescalePVTScintYieldCmd->SetGuidance("Rescaling the yield of the scintillator");
    detectorRescalePVTScintYieldCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorGammaSourceOnCmd = new G4UIcmdWithABool("/LNGS/detector/gammaSourceOn", this);
    detectorGammaSourceOnCmd->SetGuidance("Placing a gamma source disk on top of module(s)");
    detectorGammaSourceOnCmd->AvailableForStates(G4State_PreInit, G4State_Idle);    
    
    detectorGammaSourceOffsetXCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setGammaSourceOffsetX", this);
    detectorGammaSourceOffsetXCmd->SetGuidance("Setting the x-offset of the gamma source");
    detectorGammaSourceOffsetXCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorGammaSourceOffsetYCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setGammaSourceOffsetY", this);
    detectorGammaSourceOffsetYCmd->SetGuidance("Setting the y-offset of the gamma source");
    detectorGammaSourceOffsetYCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorGammaSourceOffsetZCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/setGammaSourceOffsetZ", this);
    detectorGammaSourceOffsetZCmd->SetGuidance("Setting the z-offset of the gamma source");
    detectorGammaSourceOffsetZCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorScintElectronBirksCmd = new G4UIcmdWithADouble("/LNGS/detector/setScintillatorElectronBirksConstant", this);
    detectorScintElectronBirksCmd->SetGuidance("Setting the electron Birks' constant for electron radiation");
    detectorScintElectronBirksCmd->AvailableForStates(G4State_PreInit, G4State_Idle);    

    detectorBGODetectorOnCmd = new G4UIcmdWithABool("/LNGS/detector/BGODetectorOn", this);
    detectorBGODetectorOnCmd->SetGuidance("Add the BGO detector for the time of flight set up");
    detectorBGODetectorOnCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorBGOpositionCmd = new G4UIcmdWith3VectorAndUnit("/LNGS/detector/BGOposition", this);
    detectorBGOpositionCmd->SetGuidance("Adjust the BGO detectors position");
    detectorBGOpositionCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorBGORotationXCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/BGORotationX",this);
    detectorBGORotationXCmd->SetGuidance("Adjust the BGO detector by rotating along X-Axis");
    detectorBGORotationXCmd->SetDefaultValue(0*deg);
    detectorBGORotationXCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorBGORotationYCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/BGORotationY",this);
    detectorBGORotationYCmd->SetGuidance("Adjust the BGO detector by rotating along Y-Axis");
    detectorBGORotationYCmd->SetDefaultValue(0*deg);
    detectorBGORotationYCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAmBeSourceOnCmd = new G4UIcmdWithABool("/LNGS/detector/AmBeSourceOn", this);
    detectorAmBeSourceOnCmd->SetGuidance("Add the Geometry of the AmBe source capsula");
    detectorAmBeSourceOnCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAmBeSourcePositionCmd = new G4UIcmdWith3VectorAndUnit("/LNGS/detector/AmBePosition", this);
    detectorAmBeSourcePositionCmd->SetGuidance("Set position of AmBe source capsula");
    detectorAmBeSourcePositionCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAmBeRotationXCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/AmBeRotationX",this);
    detectorAmBeRotationXCmd->SetGuidance("Adjust the AmBe Source by rotating along X-Axis");
    detectorAmBeRotationXCmd->SetDefaultValue(0*deg);
    detectorAmBeRotationXCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAmBeRotationYCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/AmBeRotationY",this);
    detectorAmBeRotationYCmd->SetGuidance("Adjust the AmBe Source by rotating along Y-Axis");
    detectorAmBeRotationYCmd->SetDefaultValue(0*deg);
    detectorAmBeRotationYCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAmBShieldingOnCmd = new G4UIcmdWithABool("/LNGS/detector/AmBShieldingOn", this);
    detectorAmBShieldingOnCmd->SetGuidance("Adding a shield around the AmBoron source");
    detectorAmBShieldingOnCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAmBoronSourceOnCmd = new G4UIcmdWithABool("/LNGS/detector/AmBoronSourceOn", this);
    detectorAmBeSourceOnCmd->SetGuidance("Add the Geometry of the AmBe source capsula");
    detectorAmBeSourceOnCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAmBoronSourcePositionCmd = new G4UIcmdWith3VectorAndUnit("/LNGS/detector/AmBoronPosition", this);
    detectorAmBoronSourcePositionCmd->SetGuidance("Set position of AmBoron source capsula");
    detectorAmBoronSourcePositionCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAmBoronRotationXCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/AmBoronRotationX",this);
    detectorAmBoronRotationXCmd->SetGuidance("Adjust the AmBoron Source by rotating along X-Axis");
    detectorAmBoronRotationXCmd->SetDefaultValue(0*deg);
    detectorAmBoronRotationXCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorAmBoronRotationYCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/AmBoronRotationY",this);
    detectorAmBoronRotationYCmd->SetGuidance("Adjust the AmBoron Source by rotating along Y-Axis");
    detectorAmBoronRotationYCmd->SetDefaultValue(0*deg);
    detectorAmBoronRotationYCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorLabWallsOnCmd = new G4UIcmdWithABool("/LNGS/detector/LabWallsOn", this);
    detectorLabWallsOnCmd->SetGuidance("Add the Geometry of the AmBe source capsula");
    detectorLabWallsOnCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorLabWallPositionCmd = new G4UIcmdWith3VectorAndUnit("/LNGS/detector/LabWallPosition", this);
    detectorLabWallPositionCmd->SetGuidance("Set position of Lab Walls");
    detectorLabWallPositionCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorLabDimentionsCmd = new G4UIcmdWith3VectorAndUnit("/LNGS/detector/LabDimetions", this);
    detectorLabDimentionsCmd->SetGuidance("Set dimentions of Lab (width, deapth and height)");
    detectorLabDimentionsCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    detectorLabWallThicknessCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/detector/LabWallThickness",this);
    detectorLabWallThicknessCmd->SetGuidance("Adjust the Thickness of Lab Walls");
    detectorLabWallThicknessCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
    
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
    delete detectorScintAbsLengthCmd;
    delete detectorESRReflectivityCmd;
    delete detectorESRSigmaAlphaCmd;
    delete detectorAmBShieldingOnCmd;
    delete detectorShieldingOnCmd;
    delete detectorShieldingBottomOnlyOnCmd;
    delete detectorShieldingThicknessCmd;
    delete detectorShieldingMaterialCmd;
    delete detectorOpticalPadThicknessCmd;
    delete detectorOpticalPadRefIndexCmd;
    delete detectorOpticalPadAbsLengthCmd;
    delete detectorRescalePVTScintYieldCmd;
    delete detectorGammaSourceOnCmd;
    delete detectorGammaSourceOffsetXCmd;
    delete detectorGammaSourceOffsetYCmd;
    delete detectorGammaSourceOffsetZCmd;
    delete detectorScintElectronBirksCmd; 
    delete detectorBGODetectorOnCmd;
    delete detectorBGOpositionCmd;
    delete detectorAmBeSourceOnCmd;
    delete detectorAmBeSourcePositionCmd;
    delete detectorAmBoronSourceOnCmd;
    delete detectorAmBoronSourcePositionCmd;
    delete detectorLabWallsOnCmd;
    delete detectorBGORotationXCmd;
    delete detectorBGORotationYCmd;
    delete detectorAmBeRotationXCmd;
    delete detectorAmBeRotationYCmd;
    delete detectorAmBoronRotationXCmd;
    delete detectorAmBoronRotationYCmd;
    delete detectorLabWallPositionCmd;
    delete detectorLabDimentionsCmd;
    delete detectorLabWallThicknessCmd;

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

    if (command==detectorScintAbsLengthCmd)
        detectorConstruction->SetScintillatorAbsLength(detectorScintAbsLengthCmd->GetNewDoubleValue(newValue));

    if (command==detectorESRReflectivityCmd)
        detectorConstruction->SetESRReflectivity(detectorESRReflectivityCmd->GetNewDoubleValue(newValue));	    

    if (command==detectorESRSigmaAlphaCmd)
        detectorConstruction->SetESRSigmaAlpha(detectorESRSigmaAlphaCmd->GetNewDoubleValue(newValue));

    if (command==detectorShieldingOnCmd)
        detectorConstruction->SetShielding(detectorShieldingOnCmd->GetNewBoolValue(newValue));

    if (command==detectorShieldingBottomOnlyOnCmd)
        detectorConstruction->SetShieldingBottomOnly(detectorShieldingBottomOnlyOnCmd->GetNewBoolValue(newValue));

    if (command==detectorShieldingThicknessCmd)
        detectorConstruction->SetShieldingThickness(detectorShieldingThicknessCmd->GetNewDoubleValue(newValue));

    if (command==detectorShieldingMaterialCmd)
	detectorConstruction->SetShieldingMaterial(newValue);

    if (command==detectorOpticalPadThicknessCmd)
	detectorConstruction->SetOpticalPadThickness(detectorOpticalPadThicknessCmd->GetNewDoubleValue(newValue));    

    if (command==detectorOpticalPadRefIndexCmd)
        detectorConstruction->SetOpticalPadRefIndex(detectorOpticalPadRefIndexCmd->GetNewDoubleValue(newValue));

    if (command==detectorOpticalPadAbsLengthCmd)
        detectorConstruction->SetOpticalPadAbsLength(detectorOpticalPadAbsLengthCmd->GetNewDoubleValue(newValue));

    if (command==detectorRescalePVTScintYieldCmd)
        detectorConstruction->ResetPVTScintillationYield(detectorRescalePVTScintYieldCmd->GetNewDoubleValue(newValue));

    if (command==detectorGammaSourceOnCmd)
        detectorConstruction->SetGammaSource(detectorGammaSourceOnCmd->GetNewBoolValue(newValue));

    if (command==detectorGammaSourceOffsetXCmd)
        detectorConstruction->SetGammaSourcePositionX(detectorGammaSourceOffsetXCmd->GetNewDoubleValue(newValue));

    if (command==detectorGammaSourceOffsetYCmd)
        detectorConstruction->SetGammaSourcePositionY(detectorGammaSourceOffsetYCmd->GetNewDoubleValue(newValue));

    if (command==detectorGammaSourceOffsetZCmd)
        detectorConstruction->SetGammaSourcePositionZ(detectorGammaSourceOffsetZCmd->GetNewDoubleValue(newValue));

    if (command==detectorScintElectronBirksCmd)
        detectorConstruction->SetPVTElectronBirksConstant(detectorScintElectronBirksCmd->GetNewDoubleValue(newValue));

    if (command==detectorBGODetectorOnCmd)
        detectorConstruction->SetBGO(detectorBGODetectorOnCmd->GetNewBoolValue(newValue));

    if (command==detectorBGOpositionCmd)
        detectorConstruction->SetBGOposition(detectorBGOpositionCmd->GetNew3VectorValue(newValue));

    if (command==detectorBGORotationXCmd)
        detectorConstruction->SetBGORotateX(detectorBGORotationXCmd->GetNewDoubleValue(newValue));

    if (command==detectorBGORotationYCmd)
        detectorConstruction->SetBGORotateY(detectorBGORotationYCmd->GetNewDoubleValue(newValue));

    if (command==detectorAmBeRotationXCmd)
        detectorConstruction->SetAmBeRotateX(detectorAmBeRotationXCmd->GetNewDoubleValue(newValue));

    if (command==detectorAmBeRotationYCmd)
        detectorConstruction->SetAmBeRotateY(detectorAmBeRotationYCmd->GetNewDoubleValue(newValue));

    if (command==detectorAmBeSourceOnCmd)
        detectorConstruction->SetAmBeSource(detectorAmBeSourceOnCmd->GetNewBoolValue(newValue));

    if (command==detectorAmBeSourcePositionCmd)
        detectorConstruction->SetAmBePosition(detectorAmBeSourcePositionCmd->GetNew3VectorValue(newValue));
    
    if (command==detectorAmBoronRotationXCmd)
        detectorConstruction->SetAmBoronRotateX(detectorAmBoronRotationXCmd->GetNewDoubleValue(newValue));

    if (command==detectorAmBoronRotationYCmd)
        detectorConstruction->SetAmBoronRotateY(detectorAmBoronRotationYCmd->GetNewDoubleValue(newValue));

    if (command==detectorAmBoronSourceOnCmd)
        detectorConstruction->SetAmBoronSource(detectorAmBoronSourceOnCmd->GetNewBoolValue(newValue));

    if (command==detectorAmBoronSourcePositionCmd)
        detectorConstruction->SetAmBoronPosition(detectorAmBoronSourcePositionCmd->GetNew3VectorValue(newValue));
    
    if (command==detectorAmBShieldingOnCmd)
        detectorConstruction->SetAmBShielding(detectorAmBShieldingOnCmd->GetNewBoolValue(newValue));

    if (command==detectorLabWallsOnCmd)
        detectorConstruction->SetLabWallsOn(detectorLabWallsOnCmd->GetNewBoolValue(newValue));

    if (command==detectorLabWallPositionCmd)
        detectorConstruction->SetLabWallPosition(detectorLabWallPositionCmd->GetNew3VectorValue(newValue));

    if (command==detectorLabDimentionsCmd)
        detectorConstruction->SetLabDimentions(detectorLabDimentionsCmd->GetNew3VectorValue(newValue));

    if (command==detectorLabWallThicknessCmd)
        detectorConstruction->SetLabWallThickness(detectorLabWallThicknessCmd->GetNewDoubleValue(newValue));

}
