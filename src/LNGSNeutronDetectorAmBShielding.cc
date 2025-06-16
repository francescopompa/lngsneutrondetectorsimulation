////////////////////////////////////////////////////////////////////////////////
/*
This class defines the geometry of the stailess steel shielding of the 
americium-boron source at Frascati Neutron Generator.
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorAmBShielding.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "LNGSNeutronDetectorAmBShieldingSD.hh"

#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"
#include "G4SDManager.hh"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4PVReplica.hh"
#include "G4SubtractionSolid.hh"
#include "G4UnionSolid.hh"

#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"

#include "G4VisAttributes.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      LNGSNeutronDetectorAmBShielding
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorAmBShielding::LNGSNeutronDetectorAmBShielding ( )
{

    // Get material pointer
    // get logical volume pointer somehow
    G4double slabThickness = 0.8*cm;
    G4double slabLength = 18*cm;
    G4double slabHeight = 17*cm;
    G4double baseThickness = 3.0*cm;
    G4double baseLength = 30*cm;
    G4double baseWidth = 26*cm;

    G4Box* steelSlabSolid = new G4Box("steelSlabSolid",
            slabLength/2, slabThickness/2, slabHeight/2);

    G4Box* baseSolid = new G4Box("baseSolid",baseLength/2,
            baseWidth/2, baseThickness/2);

    G4UnionSolid* AmBoronShieldingSolid = new G4UnionSolid("AmBoronShieldingSolid",
            steelSlabSolid, baseSolid, 0, G4ThreeVector(0., -baseWidth/2, -slabHeight/2));
    // Create the logical volume for the AmBoronShielding
    LNGSNeutronDetectorMaterials * ptrMaterials = LNGSNeutronDetectorMaterials::GetInstance();
    mainLogicalVolume = new G4LogicalVolume(AmBoronShieldingSolid,
            ptrMaterials->GetMaterial("Steel"), "AmBoronShieldingLogical");
    // Set the visual attributes for the logical volume
    mainLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Orange"));

    // Here we declare that the main logical volume is sensitive detector

    G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
    LNGSNeutronDetectorAmBShieldingSD* pLNGSNeutronDetectorAmBShieldingSD;

    if (pSDManager->GetCollectionID("AmBShieldingHitsCollection")==-1){
        G4cout <<"Creating a new sensitive detector for the AmB shielding." << G4endl;
        G4cout <<"You may safely ignore the -hit collection not found- error above." << G4endl;
        pLNGSNeutronDetectorAmBShieldingSD = new LNGSNeutronDetectorAmBShieldingSD("LNGSNeutronDetector/AmBShieldingSD");
        pSDManager->AddNewDetector(pLNGSNeutronDetectorAmBShieldingSD);
        mainLogicalVolume->SetSensitiveDetector(pLNGSNeutronDetectorAmBShieldingSD);
    }
    else {
        mainLogicalVolume->SetSensitiveDetector(pSDManager->FindSensitiveDetector("LNGSNeutronDetector/AmBShieldingSD", true));
    }    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      ~LNGSNeutronDetectorAmBShielding
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorAmBShielding::~LNGSNeutronDetectorAmBShielding() { ; }

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                              Misc Class Functions
//------++++++------++++++------++++++------++++++------++++++------++++++------

G4LogicalVolume* LNGSNeutronDetectorAmBShielding::GetMainLogicalVolume()
{
    return mainLogicalVolume;
}

