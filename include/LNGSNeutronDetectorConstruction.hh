#ifndef LNGSNeutronDetectorConstruction_HH
#define LNGSNeutronDetectorConstruction_HH 1

//
// C++ Includes
//
#include <vector>
//
// Geant4 Includes and Class Forwarding
//
#include "G4VUserDetectorConstruction.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalVolumeStore.hh"
class G4LogicalVolume;
class G4VPhysicalVolume;
//
// Project Includes
//
#include "LNGSNeutronDetectorScintillatorSuperModule.hh"
#include "LNGSNeutronDetectorPMT9302B.hh"
#include "LNGSNeutronDetectorPMTEndCap9302B.hh"
#include "LNGSNeutronDetectorShielding.hh"
#include "LNGSNeutronDetectorPolyethyleneShield.hh"
#include "LNGSNeutronDetectorBGO.hh"
#include "LNGSNeutronDetectorLabWalls.hh"
#include "LNGSNeutronDetectorMessenger.hh"

class LNGSNeutronDetectorConstruction : public G4VUserDetectorConstruction
{
    public:

        LNGSNeutronDetectorConstruction();
        ~LNGSNeutronDetectorConstruction();

    public:

        G4VPhysicalVolume* Construct();

        void ThoroughOverlapCheck();

    private:

        G4double labX, labY, labZ;
        G4double scintBarX, scintBarY, scintBarZ;
        G4double thicknessGd, thicknessReflector, sigmaAlpha;
	G4double Lx, Ly, Lz;
	G4double diaPMT, LxPMT, LxPMTEndCap;
        G4int nModulesY, nModulesZ;
	G4int nSuperModulesY, nSuperModulesZ;
	G4bool shieldingOn;
	G4bool shieldingBottomOnlyOn;
	G4bool gammaSourceOn;
        G4bool BGODetectorOn;
        G4bool AmBeSourceOn;
        G4bool LabWallsOn;
        G4bool polyShieldOn;
	G4double shieldingThickness;
    G4double polyShieldThickness;
	G4String shieldingMaterial;
	G4double opticalPadThickness;
	G4bool checkOverlap;
        G4double airGapBetweenSuperModulesY, airGapBetweenSuperModulesZ;
        G4double gammaSourcePositionX, gammaSourcePositionY, gammaSourcePositionZ;
	G4bool assemblePMTArray;

        G4ThreeVector polyShieldCavityDimentions;
        G4ThreeVector BGOposition,AmBePosition,LabWallPosition,LabDimentions;
        G4double BGORotateX, BGORotateY, AmBeRotateX, AmBeRotateY,LabWallThickness;
	
        G4LogicalVolume* labWorld_log;
        G4VPhysicalVolume* labWorld_phys;
 
	G4LogicalVolume* opticalPad_log;
        G4LogicalVolume* gammaSourceLogicalVolume;
        G4LogicalVolume* gammaSourceCenterLogicalVolume;
        G4LogicalVolume* AmBeSourceLogicalVolume;
        G4LogicalVolume* AmBeHousingLogicalVolume;
        G4LogicalVolume* AmBeRodLogicalVolume;
        G4LogicalVolume* AmBeMainLogicalVolume;
        G4LogicalVolume* LabWallsLogicalVolume;

        LNGSNeutronDetectorScintillatorSuperModule* scintSuperModule;
        LNGSNeutronDetectorPMT9302B* pmt9302B;
        LNGSNeutronDetectorPMTEndCap9302B* pmtEndCap9302B;
        LNGSNeutronDetectorShielding* shielding;
        LNGSNeutronDetectorPolyethyleneShield* polyethyleneShield;
        LNGSNeutronDetectorBGO* BGO;
        LNGSNeutronDetectorLabWalls* LabWalls;
	LNGSNeutronDetectorMaterials * ptrMaterials;
        LNGSNeutronDetectorMessenger* detectorMessenger;	

    public:

        void SetScintBarLengthX (G4double);
        void SetScintBarLengthY (G4double);
        void SetScintBarLengthZ (G4double);

	void SetGdThickness (G4double);
	void SetReflectorThickness (G4double);

        void SetNumberOfModulesY (G4int);
        void SetNumberOfModulesZ (G4int);

	void SetNumberOfSuperModulesY (G4int);
	void SetNumberOfSuperModulesZ (G4int);

	void SetAirGapBetweenSuperModulesY (G4double);
	void SetAirGapBetweenSuperModulesZ (G4double);

    public:
     
        void SetOverlapCheck(G4bool val){checkOverlap=val;}
        void SetPMTAssembly(G4bool val){assemblePMTArray=val;}
        void SetScintillatorAbsLength (G4double);	
        void SetESRReflectivity (G4double);
        void SetESRSigmaAlpha (G4double);

    public:
  
        void SetShielding (G4bool);
	void SetShieldingBottomOnly (G4bool);
        void SetShieldingThickness (G4double);	
        void SetShieldingMaterial (G4String);	

    public:
  
        void SetBGO (G4bool);
        void SetBGOposition(G4ThreeVector);
        void SetBGORotateX (G4double val){BGORotateX=val;};
        void SetBGORotateY (G4double val){BGORotateY=val;};

    public:
  
        void SetAmBeSource (G4bool);
        void SetAmBePosition(G4ThreeVector);
        void SetAmBeRotateX (G4double val){AmBeRotateX=val;};
        void SetAmBeRotateY (G4double val){AmBeRotateY=val;};

    public:
        void SetLabWallsOn(G4bool val){LabWallsOn=val;};
        void SetLabWallPosition(G4ThreeVector);
        void SetLabDimentions(G4ThreeVector);
        void SetLabWallThickness(G4double);

    public:
        void SetPolyShieldOn(G4bool val){polyShieldOn=val;};
        void SetPolyShieldThickness(G4double);
        void SetPolyShieldCavityDimentions(G4ThreeVector);

    public:
        
        void SetOpticalPadThickness (G4double);
        void SetOpticalPadRefIndex (G4double);
        void SetOpticalPadAbsLength (G4double);	
        void ResetPVTScintillationYield (G4double);
	void SetGammaSource (G4bool);
        void SetGammaSourcePositionX (G4double);
        void SetGammaSourcePositionY (G4double);
        void SetGammaSourcePositionZ (G4double);
        void SetPVTElectronBirksConstant (G4double);	
	
};

#endif
