////////////////////////////////////////////////////////////////////////////////
/*
This class defines the geometry of the 3-inch ET 9302B (low background) PMT.
The source code is based on 3-inch Hamamatsu R6091 PMT class, which
was our intial choice before the low background (U/Th content) requirement.
********************************************************************************
Change log
    Oct-4-2022 - Initial submission based on 3-inch Hamamatsu R6091 geometry
                 used previously
    Oct-19-2022 - Glass window and glass envelope thicknesses changed		 
*******************************************************************************
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorPMT9302B.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "LNGSNeutronDetectorPmtSD.hh"

#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"
#include "G4SDManager.hh"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SubtractionSolid.hh"
#include "G4UnionSolid.hh"

#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"

#include "G4VisAttributes.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      LNGSNeutronDetectorPMT9302B
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorPMT9302B::LNGSNeutronDetectorPMT9302B(G4double pmtGlassFaceHeight)
{

    // Get material pointer
    LNGSNeutronDetectorMaterials * ptrMaterials =
    LNGSNeutronDetectorMaterials::GetInstance();

    // The PMT geometry essentially comprises nested cylindirical
    // volumes. From outward to inward these parts are the PVC
    // sleeve (for insulation), mu-metal (magnetic shielding),
    // the PMT glass and the vacuum. The vacuum consists of
    // window and photocathode at the top, dynode and dynode
    // insulator at the center, and ceramic at the bottom.
    // The geometry is quite similar to that of PMT R6091
    // except for the mu-metal and PVC shells.

    // Let's assign some dimensions
  
    // Starting with the PMT glass first
    G4double pmtGlassFaceDiameter = 78*mm;
//    G4double pmtGlassFaceHeight = 49.4*mm;
//    G4double pmtGlassFaceHeight = 38.*mm;
    G4double pmtGlassBodyDiameter = 51.5*mm;
    pmtGlassTotalHeight = 113*mm;

    G4double pmtGlassWindowDiameter = pmtGlassFaceDiameter;
    G4double pmtGlassWindowThickness = 3.25*mm; // Based on input from ET
    G4double pmtGlassPhotocathodeDiameter = 70*mm; // active diameter based on the datasheet
    G4double pmtGlassPhotocathodeThickness = pmtGlassWindowThickness/100.;

    G4double pmtGlassFaceSideWallThickness = 1.5*mm; // input from ET (1.35+-0.15, worst case taken)
    G4double pmtGlassBodySideWallThickness = 1.5*mm; // input from ET
    G4double pmtGlassBodyBottomWallThickness = 1.5*mm; // input from ET

    // PMT vacuum
    G4double pmtVacuumHeight = pmtGlassTotalHeight - pmtGlassWindowThickness - pmtGlassBodyBottomWallThickness;
    G4double pmtVacuumFaceDiameter = pmtGlassFaceDiameter - 2*pmtGlassFaceSideWallThickness;
    G4double pmtVacuumBodyDiameter = pmtGlassBodyDiameter - 2*pmtGlassBodySideWallThickness;
    G4double pmtVacuumFaceHeight = pmtGlassFaceHeight - pmtGlassWindowThickness - pmtGlassFaceSideWallThickness;

    // PMT magnetic shielding
    G4double pmtMagneticShieldThickness = 0.254*mm;
    G4double pmtMagneticShieldFaceHeight = pmtGlassFaceHeight + pmtMagneticShieldThickness;
    G4double pmtMagneticShieldFaceDiameter = pmtGlassFaceDiameter + 2*pmtMagneticShieldThickness;
    G4double pmtMagneticShieldBodyDiameter = pmtGlassBodyDiameter + 2*pmtMagneticShieldThickness;

    // PMT PVC sleeve
    G4double pmtPVCSleeveThickness = 0.4*mm; // Taken conservatively, the actual value is about 0.25 mm
    G4double pmtPVCSleeveFaceHeight = pmtMagneticShieldFaceHeight + pmtPVCSleeveThickness;
    pmtPVCSleeveFaceDiameter = pmtMagneticShieldFaceDiameter + 2*pmtPVCSleeveThickness;
    G4double pmtPVCSleeveBodyDiameter = pmtMagneticShieldBodyDiameter + 2*pmtPVCSleeveThickness;

    // PMT Dynode
    G4double dynodeThickness = 3.6 * mm; // Taken from LZ simulations

    G4double zOffset;

    // First build the main volume out of PVC
    G4Tubs* pvcSleeve_solid1 = new G4Tubs("pvcSleeve_solid1",
        0 * mm,
	pmtPVCSleeveFaceDiameter / 2.,
	pmtGlassTotalHeight / 2,
        0. * deg, 360. * deg);

    G4Tubs* pvcSleeve_solid2 = new G4Tubs("pvcSleeve_solid2",
        pmtPVCSleeveBodyDiameter / 2.,
	pmtPVCSleeveFaceDiameter / 2.+0.01*mm,
	pmtGlassTotalHeight / 2,
	0. * deg, 360. * deg);

    zOffset = -pmtPVCSleeveFaceHeight;

    G4SubtractionSolid* pvcSleeve_solid3 = new G4SubtractionSolid("pvcSleeve_solid3",
	pvcSleeve_solid1,
	pvcSleeve_solid2,
	0,
	G4ThreeVector(0, 0, zOffset)); 

    mainLogicalVolume = new G4LogicalVolume(pvcSleeve_solid3,
        ptrMaterials->GetMaterial("PVC"),
        "PMTMainLogical");

    mainLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Orange"));
//    mainLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible());

    // Now place the mumetal volume inside

    G4Tubs* pmtMagnetic_solid1 = new G4Tubs("pmtMagnetic_solid1",
        0 * mm,
        pmtMagneticShieldFaceDiameter / 2.,
        pmtGlassTotalHeight / 2,
        0. * deg, 360. * deg);

    G4Tubs* pmtMagnetic_solid2 = new G4Tubs("pmtMagnetic_solid2",
        pmtMagneticShieldBodyDiameter / 2.,
        pmtMagneticShieldFaceDiameter / 2.+0.01*mm,
        pmtGlassTotalHeight / 2,
        0. * deg, 360. * deg);

    zOffset = -pmtMagneticShieldFaceHeight;

    G4SubtractionSolid* pmtMagnetic_solid3 = new G4SubtractionSolid("pmtMagnetic_solid3",
        pmtMagnetic_solid1,
        pmtMagnetic_solid2,
        0,
        G4ThreeVector(0, 0, zOffset));

    pmtMagneticShield_log = new G4LogicalVolume(pmtMagnetic_solid3,
        ptrMaterials->GetMaterial("MuMetal"),
        "pmtMagneticShielding_log");

    pmtMagneticShield_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Magenta"));
//    pmtMagneticShield_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    PMTMagneticShield = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.),
        pmtMagneticShield_log, "PMTMagneticShield", mainLogicalVolume, false, 0, true);

    // PMT Body, made from borosilicate glass, inside the magnetic shield volume

    G4Tubs* pmtBody_solid1 = new G4Tubs("pmtBody_solid1",
        0 * mm,
        pmtGlassFaceDiameter / 2.,
        pmtGlassTotalHeight / 2,
        0. * deg, 360. * deg);

    G4Tubs* pmtBody_solid2 = new G4Tubs("pmtBody_solid2",
        pmtGlassBodyDiameter / 2.,
        pmtGlassFaceDiameter / 2.+0.01*mm,
        pmtGlassTotalHeight / 2,
        0. * deg, 360. * deg);

    zOffset = -pmtGlassFaceHeight;

    G4SubtractionSolid* pmtBody_solid3 = new G4SubtractionSolid("pmtBody_solid3",
        pmtBody_solid1,
        pmtBody_solid2,
        0,
        G4ThreeVector(0, 0, zOffset));

    pmtBody_log = new G4LogicalVolume(pmtBody_solid3,
        ptrMaterials->GetMaterial("BorosilicateGlass"),
        "pmtBody_log");

    pmtBody_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Yellow"));
//    pmtBody_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    PMTGlassBody = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.),
        pmtBody_log, "PMTGlassBody", pmtMagneticShield_log, false, 0, true);

    // Now let's place the borosilicate window at the top of the PMT body
    G4Tubs* pmtWindow_solid = new G4Tubs("pmtWindow_solid",
        0.0 * mm,
        pmtGlassWindowDiameter / 2.,
        pmtGlassWindowThickness / 2.,
        0.0 * deg,
        360.0 * deg);

    pmtWindow_log = new G4LogicalVolume(pmtWindow_solid,
        ptrMaterials->GetMaterial("BorosilicateGlass"),
        "pmtWindow_log");

    pmtWindow_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Yellow"));
//    pmtWindow_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = pmtGlassTotalHeight / 2 - pmtGlassWindowThickness / 2;

    PMTWindow = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
         pmtWindow_log, "PMTWindow", pmtBody_log, false, 0, true);

    // Photocathode at the bottom of the window
    G4Tubs* pmtPhotoCathode_solid = new G4Tubs("pmtPhotoCathode_solid",
        0. * mm,
        pmtGlassPhotocathodeDiameter / 2.,
        pmtGlassPhotocathodeThickness / 2.,
        0. * deg, 360. * deg);

    pmtPhotoCathode_log = new G4LogicalVolume(pmtPhotoCathode_solid,
        ptrMaterials->GetMaterial("Bialkali"),
        "pmtPhotoCathode_log");

//    pmtPhotoCathode_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Green"));
    pmtPhotoCathode_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Magenta"));
//    pmtPhotoCathode_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = -pmtGlassWindowThickness / 2 + pmtGlassPhotocathodeThickness / 2;

    PMTPhotoCathode = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
         pmtPhotoCathode_log, "PMTPhotoCathode", pmtWindow_log, false, 0, true);    

    // Let's fill the rest of the pmt body with vacuum
    
    G4Tubs* pmtVacuum_solid1 = new G4Tubs("pmtVacuum_solid1",
        0 * mm,
        pmtVacuumFaceDiameter / 2.,
        pmtVacuumHeight / 2,
        0. * deg, 360. * deg);

    G4Tubs* pmtVacuum_solid2 = new G4Tubs("pmtVacuum_solid2",
        pmtVacuumBodyDiameter / 2.,
        pmtVacuumFaceDiameter / 2.+0.01*mm,
        pmtVacuumHeight / 2,
        0. * deg, 360. * deg);

    zOffset = -pmtVacuumFaceHeight;

    G4SubtractionSolid* pmtVacuum_solid3 = new G4SubtractionSolid("pmtVacuum_solid3",
        pmtVacuum_solid1,
        pmtVacuum_solid2,
        0,
        G4ThreeVector(0, 0, zOffset));

    pmtVacuum_log = new G4LogicalVolume(pmtVacuum_solid3,
        ptrMaterials->GetMaterial("Vacuum"),
        "pmtVacuum_log");

    pmtVacuum_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = pmtGlassTotalHeight/2. - pmtVacuumHeight/2. - pmtGlassWindowThickness;

    PMTVacuum = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        pmtVacuum_log, "PMTVacuum", pmtBody_log, false, 0, true); 

    // So far, we have established the basic components of the PMT
    // Inspired by PMT R6091 class, which is based on LZ simulations,
    // the dynode and dynode insulator are added.

    // Dynode
    // Insert the internal dynodes as a steel disk laying between face and body volumes.

    G4Tubs* pmtDynode_solid = new G4Tubs("pmtDynode_solid",
        0.0 * mm,
        pmtVacuumBodyDiameter / 2.,
	dynodeThickness / 2.,
        0.0 * deg,
        360.0 * deg);

    pmtDynode_log = new G4LogicalVolume(pmtDynode_solid,
        ptrMaterials->GetMaterial("Steel"),
        "pmtDynode_log");

    pmtDynode_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Cyan"));
//    pmtDynode_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = pmtVacuumHeight / 2 - pmtGlassFaceHeight / 2;

    PMTDynode = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        pmtDynode_log, "PMTDynode", pmtVacuum_log, false, 0, true);

    // Dynode insulator

    // Insert the dynodes insulator as a box, laying vertical between
    // the internal dynodes and the window. Use borosilicate as material.
    // Dimensions = 1.4 * 28 * 50 mm (from LZ model of R11410 PMT))

    G4Box* pmtDynodeInsulator_solid = new G4Box("pmtDynodeInsulator_solid",
        0.7 * mm,
        14 * mm,
        25 * mm);

    pmtDynodeInsulator_log = new G4LogicalVolume(pmtDynodeInsulator_solid,
        ptrMaterials->GetMaterial("BorosilicateGlass"),
        "pmtDynodeInsulator_log");

    pmtDynodeInsulator_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Grey"));
//    pmtDynodeInsulator_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = pmtVacuumHeight / 2 - pmtGlassFaceHeight / 2 - dynodeThickness - 26*mm; // a little below the dynode

    PMTDynodeInsulator = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        pmtDynodeInsulator_log, "PMTDynodeInsulator", pmtVacuum_log, false, 0, true);    

    // Here we declare that the photocathode is sensitive detector
    // This part is inspired from Darwin simulation code.

    G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
    LNGSNeutronDetectorPmtSD* pLNGSNeutronDetectorPmtSD;

    if (pSDManager->GetCollectionID("PmtHitsCollection")==-1){
        G4cout <<"Creating a new sensitive detector for the PMTs." << G4endl;
        G4cout <<"You may safely ignore the -hit collection not found- error above." << G4endl;
        pLNGSNeutronDetectorPmtSD = new LNGSNeutronDetectorPmtSD("LNGSNeutronDetector/PmtSD");
        pSDManager->AddNewDetector(pLNGSNeutronDetectorPmtSD);
        pmtPhotoCathode_log->SetSensitiveDetector(pLNGSNeutronDetectorPmtSD);
//        pmtWindow_log->SetSensitiveDetector(pLNGSNeutronDetectorPmtSD);
    }
    else {
        pmtPhotoCathode_log->SetSensitiveDetector(pSDManager->FindSensitiveDetector("LNGSNeutronDetector/PmtSD", true));
//        pmtWindow_log->SetSensitiveDetector(pSDManager->FindSensitiveDetector("LNGSNeutronDetector/PmtSD", true));
    }    

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      ~LNGSNeutronDetectorPMT9302B
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPMT9302B::~LNGSNeutronDetectorPMT9302B() { ; }

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                              Misc Class Functions
//------++++++------++++++------++++++------++++++------++++++------++++++------

G4LogicalVolume* LNGSNeutronDetectorPMT9302B::GetMainLogicalVolume()
{
    return mainLogicalVolume;
}

