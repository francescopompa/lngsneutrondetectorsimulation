////////////////////////////////////////////////////////////////////////////////
/*
This class defines the geometry of the paraffin box used in the TOF configuration
********************************************************************************
Change log
    Apr-16-2026 - Initial submission
*******************************************************************************
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorParaffinBox.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "LNGSNeutronDetectorParaffinBoxSD.hh"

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
//                      LNGSNeutronDetectorParaffinBox
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorParaffinBox::LNGSNeutronDetectorParaffinBox ()
{

    // Get material pointer
    LNGSNeutronDetectorMaterials * ptrMaterials = LNGSNeutronDetectorMaterials::GetInstance();

     G4double ParaffinX=18.2*cm;
     G4double ParaffinY=19.2*cm;
     G4double ParaffinZ=28.5*cm;


     G4Box*ParaffinSolid=new G4Box("ParaffinSolid",
            ParaffinX/2,ParaffinY/2,ParaffinZ/2);

    mainLogicalVolume=new G4LogicalVolume(ParaffinSolid,
            ptrMaterials->GetMaterial("Paraffin"),"ParaffinBoxLogical");
        
    mainLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("White"));
//    mainLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible());

    // Here we declare that the main logical volume is sensitive detector

    G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
    LNGSNeutronDetectorParaffinBoxSD* pLNGSNeutronDetectorParaffinBoxSD;

    if (pSDManager->GetCollectionID("ParaffinBoxHitsCollection")==-1){
        G4cout <<"Creating a new sensitive detector for the scintillator modules." << G4endl;
        G4cout <<"You may safely ignore the -hit collection not found- error above." << G4endl;
        pLNGSNeutronDetectorParaffinBoxSD = new LNGSNeutronDetectorParaffinBoxSD("LNGSNeutronDetector/ParaffinBoxSD");
        pSDManager->AddNewDetector(pLNGSNeutronDetectorParaffinBoxSD);
        mainLogicalVolume->SetSensitiveDetector(pLNGSNeutronDetectorParaffinBoxSD);
    }
    else {
        mainLogicalVolume->SetSensitiveDetector(pSDManager->FindSensitiveDetector("LNGSNeutronDetector/ParaffinBoxSD", true));
    }    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      ~LNGSNeutronDetectorParaffinBox
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorParaffinBox::~LNGSNeutronDetectorParaffinBox() { ; }

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                              Misc Class Functions
//------++++++------++++++------++++++------++++++------++++++------++++++------

G4LogicalVolume* LNGSNeutronDetectorParaffinBox::GetMainLogicalVolume()
{
    return mainLogicalVolume;
}

