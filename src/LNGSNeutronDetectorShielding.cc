////////////////////////////////////////////////////////////////////////////////
/*
This class defines the geometry of the outermost gamma shield for the LNGS
neutron detector. As a first go, it is simply modeled as a hollow rectangular
box with a thin wall.
********************************************************************************
Change log
    Apr-20-2022 - Initial submission
    Feb-20-2025 - Bottom-plate-only option added, following up with Felix' branch
*******************************************************************************
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorShielding.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "LNGSNeutronDetectorShieldingSD.hh"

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
//                      LNGSNeutronDetectorShielding
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorShielding::LNGSNeutronDetectorShielding ( G4double innerX,
        G4double innerY, G4double innerZ, G4double shieldThickness, G4String materialName, G4bool OnlyBottomOn )
{

    // Get material pointer
    LNGSNeutronDetectorMaterials * ptrMaterials = LNGSNeutronDetectorMaterials::GetInstance();

    if(OnlyBottomOn)
    {
        G4Box *box1 = new G4Box("box1", innerX/2,
            innerY/2.+shieldThickness/2., innerZ/2);

        G4Box *box2 = new G4Box("box2", innerX/2.+10*mm,
            innerY/2, innerZ/2.+10*mm);

        G4SubtractionSolid *box = new G4SubtractionSolid("box",
            box1, box2, 0, G4ThreeVector(0.,shieldThickness/2.,0.));

        mainLogicalVolume = new G4LogicalVolume(box, ptrMaterials->GetMaterial(materialName),
            "ShieldingLogical");
    }
    else
    {
        G4Box *box1 = new G4Box("box1", innerX/2.+shieldThickness,
            innerY/2.+shieldThickness, innerZ/2.+shieldThickness);

        G4Box *box2 = new G4Box("box2", innerX/2.,
            innerY/2., innerZ/2.);

        G4SubtractionSolid *box = new G4SubtractionSolid("box",
            box1, box2, 0, G4ThreeVector(0.,0.,0.));

        mainLogicalVolume = new G4LogicalVolume(box, ptrMaterials->GetMaterial(materialName),
            "ShieldingLogical");
    }    

    mainLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Orange"));

    // Here we declare that the main logical volume is sensitive detector

    G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
    LNGSNeutronDetectorShieldingSD* pLNGSNeutronDetectorShieldingSD;

    if (pSDManager->GetCollectionID("ShieldingHitsCollection")==-1){
        G4cout <<"Creating a new sensitive detector for the scintillator modules." << G4endl;
        G4cout <<"You may safely ignore the -hit collection not found- error above." << G4endl;
        pLNGSNeutronDetectorShieldingSD = new LNGSNeutronDetectorShieldingSD("LNGSNeutronDetector/ShieldingSD");
        pSDManager->AddNewDetector(pLNGSNeutronDetectorShieldingSD);
        mainLogicalVolume->SetSensitiveDetector(pLNGSNeutronDetectorShieldingSD);
    }
    else {
        mainLogicalVolume->SetSensitiveDetector(pSDManager->FindSensitiveDetector("LNGSNeutronDetector/ShieldingSD", true));
    }    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      ~LNGSNeutronDetectorShielding
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorShielding::~LNGSNeutronDetectorShielding() { ; }

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                              Misc Class Functions
//------++++++------++++++------++++++------++++++------++++++------++++++------

G4LogicalVolume* LNGSNeutronDetectorShielding::GetMainLogicalVolume()
{
    return mainLogicalVolume;
}

