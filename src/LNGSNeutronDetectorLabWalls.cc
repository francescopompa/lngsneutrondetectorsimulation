////////////////////////////////////////////////////////////////////////////////
/*
This class defines the geometry of the outermost gamma shield for the LNGS
neutron detector. As a first go, it is simply modeled as a hollow rectangular
box with a thin wall.
********************************************************************************
Change log
    Apr-20-2022 - Initial submission
*******************************************************************************
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorLabWalls.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "LNGSNeutronDetectorLabWallsSD.hh"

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
//                      LNGSNeutronDetectorLabWalls
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorLabWalls::LNGSNeutronDetectorLabWalls ( G4ThreeVector LabDimentions , G4double LabWallThickness)
{

    // Get material pointer
    LNGSNeutronDetectorMaterials * ptrMaterials = LNGSNeutronDetectorMaterials::GetInstance();

     G4double LabX=LabDimentions.x();
     G4double LabY=LabDimentions.y();
     G4double LabZ=LabDimentions.z();


     G4Box*WallSolid_1=new G4Box("WallSolid_1",
            LabX/2+LabWallThickness,LabY/2+LabWallThickness,LabZ/2+LabWallThickness);

    G4Box*WallSolid_2=new G4Box("WallSolid_2",
            LabX/2,LabY/2,LabZ/2);

    G4SubtractionSolid*LabWalls_solid=new G4SubtractionSolid("LabWalls_solid",
            WallSolid_1,WallSolid_2, 0, G4ThreeVector(0.,0.,0.));

    mainLogicalVolume=new G4LogicalVolume(LabWalls_solid,
            ptrMaterials->GetMaterial("Concrete"),"LabWallsLogical");
        
    mainLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Orange"));
//    mainLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible());

    // Here we declare that the main logical volume is sensitive detector

    G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
    LNGSNeutronDetectorLabWallsSD* pLNGSNeutronDetectorLabWallsSD;

    if (pSDManager->GetCollectionID("LabWallsHitsCollection")==-1){
        G4cout <<"Creating a new sensitive detector for the scintillator modules." << G4endl;
        G4cout <<"You may safely ignore the -hit collection not found- error above." << G4endl;
        pLNGSNeutronDetectorLabWallsSD = new LNGSNeutronDetectorLabWallsSD("LNGSNeutronDetector/LabWallsSD");
        pSDManager->AddNewDetector(pLNGSNeutronDetectorLabWallsSD);
        mainLogicalVolume->SetSensitiveDetector(pLNGSNeutronDetectorLabWallsSD);
    }
    else {
        mainLogicalVolume->SetSensitiveDetector(pSDManager->FindSensitiveDetector("LNGSNeutronDetector/LabWallsSD", true));
    }    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      ~LNGSNeutronDetectorLabWalls
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorLabWalls::~LNGSNeutronDetectorLabWalls() { ; }

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                              Misc Class Functions
//------++++++------++++++------++++++------++++++------++++++------++++++------

G4LogicalVolume* LNGSNeutronDetectorLabWalls::GetMainLogicalVolume()
{
    return mainLogicalVolume;
}

