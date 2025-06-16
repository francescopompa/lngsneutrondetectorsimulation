#ifndef LNGSNeutronDetectorMessenger_HH
#define LNGSNeutronDetectorMessenger_HH 1

//
// Geant4 Includes
//
#include "globals.hh"
#include "G4UImessenger.hh"

//
// Geant4 Class Forwarding
//
class G4UIcommand;
class G4UIdirectory;
class G4UIcmdWithAnInteger;
class G4UIcmdWithoutParameter;
class G4UIcmdWithAString;
class G4UIcmdWithABool;
class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWithADouble;
class G4UIcmdWith3VectorAndUnit;

//
// Project Class Forwarding
//
class LNGSNeutronDetectorConstruction;

class LNGSNeutronDetectorMessenger: public G4UImessenger
{
    public:
        LNGSNeutronDetectorMessenger(LNGSNeutronDetectorConstruction* pDetectorConstruction);
	~LNGSNeutronDetectorMessenger();
	void SetNewValue(G4UIcommand *command, G4String newValue);

    private:
	LNGSNeutronDetectorConstruction* detectorConstruction;
	G4UIdirectory *detectorCmdDir;

	G4UIcmdWithADoubleAndUnit *detectorScintBarLengthXCmd; 
	G4UIcmdWithADoubleAndUnit *detectorScintBarLengthYCmd; 
	G4UIcmdWithADoubleAndUnit *detectorScintBarLengthZCmd; 

	G4UIcmdWithADoubleAndUnit *detectorGdThicknessCmd;
	G4UIcmdWithADoubleAndUnit *detectorReflectorThicknessCmd;

        G4UIcmdWithAnInteger *detectorNumberOfModulesYCmd;
        G4UIcmdWithAnInteger *detectorNumberOfModulesZCmd;

        G4UIcmdWithAnInteger *detectorNumberOfSuperModulesYCmd;
        G4UIcmdWithAnInteger *detectorNumberOfSuperModulesZCmd;

        G4UIcmdWithADoubleAndUnit *detectorAirGapBetweenSuperModulesYCmd;
        G4UIcmdWithADoubleAndUnit *detectorAirGapBetweenSuperModulesZCmd;

	G4UIcmdWithABool* detectorOverlapCheckCmd;	
	G4UIcmdWithABool* detectorPMTAssemblyCmd;

        G4UIcmdWithADoubleAndUnit *detectorScintAbsLengthCmd;	
        G4UIcmdWithADouble *detectorESRReflectivityCmd;	
        G4UIcmdWithADouble *detectorESRSigmaAlphaCmd;

        G4UIcmdWithABool *detectorShieldingOnCmd;
	G4UIcmdWithABool *detectorShieldingBottomOnlyOnCmd;
        G4UIcmdWithADoubleAndUnit *detectorShieldingThicknessCmd;
        G4UIcmdWithAString *detectorShieldingMaterialCmd;

        G4UIcmdWithADoubleAndUnit *detectorOpticalPadThicknessCmd;
        G4UIcmdWithADouble *detectorOpticalPadRefIndexCmd;	
        G4UIcmdWithADoubleAndUnit *detectorOpticalPadAbsLengthCmd;	

	G4UIcmdWithADouble *detectorRescalePVTScintYieldCmd;
	G4UIcmdWithABool *detectorGammaSourceOnCmd;
	G4UIcmdWithADoubleAndUnit *detectorGammaSourceOffsetXCmd;
	G4UIcmdWithADoubleAndUnit *detectorGammaSourceOffsetYCmd;
	G4UIcmdWithADoubleAndUnit *detectorGammaSourceOffsetZCmd;

        G4UIcmdWithADouble *detectorScintElectronBirksCmd;

        G4UIcmdWithABool *detectorBGODetectorOnCmd;
        G4UIcmdWith3VectorAndUnit *detectorBGOpositionCmd;
        G4UIcmdWithADoubleAndUnit *detectorBGORotationYCmd;
        G4UIcmdWithADoubleAndUnit *detectorBGORotationXCmd;
        
        G4UIcmdWithABool *detectorAmBeSourceOnCmd;
        G4UIcmdWith3VectorAndUnit *detectorAmBeSourcePositionCmd;
        G4UIcmdWithADoubleAndUnit *detectorAmBeRotationYCmd;
        G4UIcmdWithADoubleAndUnit *detectorAmBeRotationXCmd;

        G4UIcmdWithABool *detectorAmBoronSourceOnCmd;
        G4UIcmdWith3VectorAndUnit *detectorAmBoronSourcePositionCmd;
        G4UIcmdWithADoubleAndUnit *detectorAmBoronRotationYCmd;
        G4UIcmdWithADoubleAndUnit *detectorAmBoronRotationXCmd;

        G4UIcmdWithABool *detectorAmBShieldingOnCmd;

        G4UIcmdWithABool *detectorLabWallsOnCmd;
        G4UIcmdWith3VectorAndUnit *detectorLabWallPositionCmd;
        G4UIcmdWith3VectorAndUnit *detectorLabDimentionsCmd;
        G4UIcmdWithADoubleAndUnit *detectorLabWallThicknessCmd;
	
};

#endif

