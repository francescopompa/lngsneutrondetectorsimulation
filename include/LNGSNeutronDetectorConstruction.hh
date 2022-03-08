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
#include "LNGSNeutronDetectorPMTR6091.hh"
#include "LNGSNeutronDetectorMessenger.hh"

class LNGSNeutronDetectorConstruction : public G4VUserDetectorConstruction
{
    public:

        LNGSNeutronDetectorConstruction();
        ~LNGSNeutronDetectorConstruction();

    public:

        G4VPhysicalVolume* Construct();
      //  void ConstructSDandField();

        void ThoroughOverlapCheck();

    //    void SetRoomEnergyCut(G4double);
    //    void SetEnergyCut(G4double);
    //    void SetTimeCut(G4double);
    //    void SetRoomTimeCut(G4double);

    private:

        G4double labX, labY, labZ;
        G4double scintBarX, scintBarY, scintBarZ;
        G4double thicknessGd, thicknessReflector, sigmaAlpha;
	G4double Lx, Ly, Lz;
	G4double diaPMT, LxPMT;
        G4int nModulesY, nModulesZ;
	G4int nSuperModulesY, nSuperModulesZ;
	G4bool checkOverlap;
        G4double airGapBetweenSuperModulesY, airGapBetweenSuperModulesZ;
        G4bool assemblePMTArray;
	G4String detectorConfig; // "Diamond" or "Checkers"

        G4LogicalVolume* labWorld_log;
        G4VPhysicalVolume* labWorld_phys;

//        std::vector<LNGSNeutronDetectorScintillatorModule*> scintModule;
        LNGSNeutronDetectorScintillatorSuperModule* scintSuperModule;
        LNGSNeutronDetectorPMTR6091* pmt6091;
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
        void SetDetectorConfiguration (G4String);
        void SetScintillatorAbsLength (G4double);	
        void SetAlMylarReflectivity (G4double);
        void SetAlMylarSigmaAlpha (G4double);	

};

#endif
