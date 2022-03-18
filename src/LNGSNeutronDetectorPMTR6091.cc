////////////////////////////////////////////////////////////////////////////////
/*
This class defines the geometry of the 3-inch Hamamatsu R6091 PMT.
This source code is inspired by another 3-inch Hamamatsu PMT (R11410)
model commonly used in major dark matter experiments.
********************************************************************************
Change log
    Jan-3-2022 - Initial submission based on 3-inch R11410 geometry
                 used in LZ and Darwin simulations
    Jan-5-2022 - Adding socket and magnetic shield case, and making
                 the PMT cap entirely out of PMT window
    Jan-17-2022 - Making the photocathode a sensitive volume
    Mar-18-2022 - Currently putting a hold on the photocathode optical border    
*******************************************************************************
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorPMTR6091.hh"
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

//#include "G4LogicalBorderSurface.hh"
//#include "G4LogicalSkinSurface.hh"
//#include "G4OpBoundaryProcess.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      LNGSNeutronDetectorPMTR6091
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorPMTR6091::LNGSNeutronDetectorPMTR6091()
{

    // Get material pointer
    LNGSNeutronDetectorMaterials * ptrMaterials =
    LNGSNeutronDetectorMaterials::GetInstance();

    // The PMT is modelled as two hollow cylinders (face and body)
    // merged together. The face volume contains PMT window, photocathode
    // and vaccum. The body volume comprises vacuum, dynode, ceramic
    // and dynode insulator, as inspired by the LZ simulations.

    // Set the dimensions here
    pmtCaseTotalHeight = 218.* mm;
    pmtCaseOuterDiameter = 83.*mm;
    G4double pmtCaseFaceHeight = 40.*mm;
    G4double pmtCaseBodyDiameter = 70.*mm;
    G4double pmtCaseThickness = 0.8*mm;

    G4double pmtCaseAirHeight = pmtCaseTotalHeight-pmtCaseThickness;
    G4double pmtCaseFaceAirHeight = pmtCaseFaceHeight-pmtCaseThickness;
    G4double pmtCaseFaceAirDiameter = pmtCaseOuterDiameter-2.*pmtCaseThickness;
    G4double pmtCaseBodyAirDiameter = pmtCaseBodyDiameter-2.*pmtCaseThickness;
    
    pmtTotalHeight = 137.*mm;
    pmtOuterDiameter = 76.*mm;
    G4double pmtFaceHeight = 39.*mm; // A little less than 40 mm to avoid overlap
    G4double pmtBodyDiameter = 51.5*mm;
    G4double pmtShellThickness = 1.*mm;

    G4double windowDiameter = pmtOuterDiameter; // The top cap is window
    G4double windowThickness = 3.*mm;
    G4double photoCathodeDiameter = 65.*mm;
    G4double photoCathodeThickness = windowThickness/100.;

    G4double vacuumHeight = pmtTotalHeight - windowThickness;
    G4double faceVacuumDiameter = pmtOuterDiameter - 2. * pmtShellThickness;
    G4double bodyVacuumDiameter = pmtBodyDiameter - 2. * pmtShellThickness;
    G4double faceVacuumHeight = pmtFaceHeight - windowThickness - pmtShellThickness;
    
    G4double ceramicThickness = 2. * mm; // Taken from LZ simulations
    G4double dynodeThickness = 3.6 * mm; // Taken from LZ simulations

    G4double zOffset;

    // First, we will make a skeleton of the magnetic shield case (H6559)
    // This unit is the main logical volume and will be made from Ni-Fe alloy.

    G4Tubs* pmtCase_solid1 = new G4Tubs("pmtCase_solid1",
        0 * mm,
        pmtCaseOuterDiameter / 2.,
        pmtCaseTotalHeight / 2.,
        0. * deg, 360. * deg);

    G4Tubs* pmtCase_solid2 = new G4Tubs("pmtCase_solid2",
        pmtCaseBodyDiameter/2.,
        pmtCaseOuterDiameter / 2.,
        pmtCaseTotalHeight / 2.,
        0. * deg, 360. * deg);

    zOffset = -pmtCaseFaceHeight;

    G4SubtractionSolid* pmtCase_solid3 = new G4SubtractionSolid("pmtCase_solid3",
        pmtCase_solid1,
        pmtCase_solid2,
        0,
        G4ThreeVector(0, 0, zOffset));

    mainLogicalVolume = new G4LogicalVolume(pmtCase_solid3,
        ptrMaterials->GetMaterial("NiFeAlloy"),
        "PMTMainLogical");

//    mainLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible()); // Set it invisible now
    mainLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Magenta"));

    //Fill the inside with air
    //Now make the case shell out of Ni-Fe alloy
    G4Tubs* pmtCaseAir_solid1 = new G4Tubs("pmtCaseAir_solid1",
        0 * mm,
        pmtCaseFaceAirDiameter / 2.,
        pmtCaseAirHeight / 2.,
        0. * deg, 360. * deg);

    G4Tubs* pmtCaseAir_solid2 = new G4Tubs("pmtCaseAir_solid2",
        pmtCaseBodyAirDiameter / 2.,
        pmtCaseFaceAirDiameter / 2.,
        pmtCaseAirHeight / 2.,
        0. * deg, 360. * deg);

    zOffset = -pmtCaseFaceAirHeight;

    G4SubtractionSolid* pmtCaseAir_solid3 = new G4SubtractionSolid("pmtCaseAir_solid3",
        pmtCaseAir_solid1,
        pmtCaseAir_solid2,
        0,
        G4ThreeVector(0, 0, zOffset));

    pmtCaseAir_log = new G4LogicalVolume(pmtCaseAir_solid3,
        ptrMaterials->GetMaterial("Air"),
        "pmtCaseAir_log");

    pmtCaseAir_log->SetVisAttributes(G4VisAttributes::GetInvisible()); // Set it invisible now
//    pmtCaseAir_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Cyan"));

    zOffset = pmtCaseThickness/2;

    PMTCaseAir = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
         pmtCaseAir_log, "PMTCaseAir", mainLogicalVolume, false, 0, true);

    // At this point, we have a shell of shielding case filled with air.
    // Now it is time to place the actual PMT body inside the air volume.

    // Let's make the main body of the PMT
    // We will make two cylinders and subtract one from another
    // to obtain two, one narrow and one wide, cylinders stuck to
    // each other.

    G4Tubs* pmtMain_solid1 = new G4Tubs("pmtMain_solid1",
        0 * mm,
        pmtOuterDiameter / 2.,
        pmtTotalHeight / 2.,
        0. * deg, 360. * deg);

    G4Tubs* pmtMain_solid2 = new G4Tubs("pmtMain_solid2",
        pmtBodyDiameter/2.,
        pmtOuterDiameter / 2.,
        pmtTotalHeight / 2.,
        0. * deg, 360. * deg);

    zOffset = -pmtFaceHeight;

    G4SubtractionSolid* pmtMain_solid3 = new G4SubtractionSolid("pmtMain_solid3",
        pmtMain_solid1,
        pmtMain_solid2,
        0,
        G4ThreeVector(0, 0, zOffset));

    pmtBody_log = new G4LogicalVolume(pmtMain_solid3,
        ptrMaterials->GetMaterial("Kovar"),
	"PMTBody");

    pmtBody_log->SetVisAttributes(G4VisAttributes::GetInvisible()); // Set it invisible now
//    pmtBody_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Orange"));

    zOffset = pmtCaseAirHeight / 2. - pmtTotalHeight / 2.;

    PMTBody = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
         pmtBody_log, "PMTBody", pmtCaseAir_log, false, 0, true);

    // Now let's place the vacuum inside
    G4Tubs* pmtVacuum_solid1 = new G4Tubs("pmtVacuum_solid1",
        0 * mm,
        faceVacuumDiameter / 2.,
        vacuumHeight / 2.,
        0. * deg, 360. * deg);

    G4Tubs* pmtVacuum_solid2 = new G4Tubs("pmtVacuum_solid2",
        bodyVacuumDiameter / 2.,
        faceVacuumDiameter / 2.,
        vacuumHeight / 2.,
        0. * deg, 360. * deg);

    zOffset = -faceVacuumHeight;

    G4SubtractionSolid* pmtVacuum_solid3 = new G4SubtractionSolid("pmtVacuum_solid3",
        pmtVacuum_solid1,
        pmtVacuum_solid2,
        0,
        G4ThreeVector(0, 0, zOffset));

    pmtVacuum_log = new G4LogicalVolume(pmtVacuum_solid3,
        ptrMaterials->GetMaterial("Vacuum"),
        "pmtVacuum_log");

    pmtVacuum_log->SetVisAttributes(G4VisAttributes::GetInvisible()); // Set it invisible now

    zOffset = -windowThickness / 2.;

    PMTVacuum = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
         pmtVacuum_log, "PMTVacuum", pmtBody_log, false, 0, true);

    // Now let's place the borosilicate window at the top of the PMT body
    G4Tubs* pmtWindow_solid = new G4Tubs("pmtWindow_solid",
        0.0 * mm,
        windowDiameter / 2.,
        windowThickness / 2.,
        0.0 * deg,
        360.0 * deg);

    pmtWindow_log = new G4LogicalVolume(pmtWindow_solid,
        ptrMaterials->GetMaterial("BorosilicateGlass"),
        "pmtWindow_log");
        
//    pmtWindow_log->SetVisAttributes(ptrMaterials->GetVisAttributes("White"));
    pmtWindow_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = pmtTotalHeight / 2 - windowThickness / 2;

    PMTWindow = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
         pmtWindow_log, "PMTWindow", pmtBody_log, false, 0, true);

    // Photocathode at the bottom of the window
    G4Tubs* pmtPhotoCathode_solid = new G4Tubs("pmtPhotoCathode_solid",
        0. * mm,
        photoCathodeDiameter / 2.,
        photoCathodeThickness / 2.,
        0. * deg, 360. * deg);

    pmtPhotoCathode_log = new G4LogicalVolume(pmtPhotoCathode_solid,
        ptrMaterials->GetMaterial("Bialkali"),
        "pmtPhotoCathode_log");

//    pmtPhotoCathode_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Magenta"));
    pmtPhotoCathode_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = -windowThickness / 2 + photoCathodeThickness / 2;
    
    PMTPhotoCathode = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
         pmtPhotoCathode_log, "PMTPhotoCathode", pmtWindow_log, false, 0, true);

    // Do not make the PMT optically sensitive at the moment
//    pmtOpticalSurface = new G4OpticalSurface("PMTOpticalSurface", glisur,
//        polished, dielectric_metal);
//    pmtOpticalSurface->SetMaterialPropertiesTable(ptrMaterials->BialkaliTable());

//    new G4LogicalSkinSurface("PMTOpticalSkinSurface", pmtPhotoCathode_log, pmtOpticalSurface);

    // Ceramic at the bottom of the vacuum
    G4Tubs* pmtCeramic_solid = new G4Tubs("pmtCeramic_solid",
        0.0 * mm,
        bodyVacuumDiameter / 2.,
        ceramicThickness / 2.,
        0.0 * deg, 360.0 * deg);

    pmtCeramic_log = new G4LogicalVolume(pmtCeramic_solid,
        ptrMaterials->GetMaterial("Ceramic"),
        "pmtCeramic_log");

//    pmtCeramic_log->SetVisAttributes(ptrMaterials->GetVisAttributes("LBlue"));
    pmtCeramic_log->SetVisAttributes(G4VisAttributes::GetInvisible());
 
    zOffset = -vacuumHeight / 2 + ceramicThickness / 2;

    PMTCeramic = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        pmtCeramic_log, "PMTCeramic", pmtVacuum_log, false, 0, true);

    // Dynode
    // Insert the internal dynodes as a steel disk laying between face and body volumes.

    G4Tubs* pmtDynode_solid = new G4Tubs("pmtDynode_solid",
        0.0 * mm,
        bodyVacuumDiameter / 2.,
        dynodeThickness / 2.,
        0.0 * deg,
        360.0 * deg);

    pmtDynode_log = new G4LogicalVolume(pmtDynode_solid,
        ptrMaterials->GetMaterial("Steel"),
        "pmtDynode_log");

//    pmtDynode_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Grey"));
    pmtDynode_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = vacuumHeight / 2 - pmtFaceHeight / 2;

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

//    pmtDynodeInsulator_log->SetVisAttributes(ptrMaterials->GetVisAttributes("White"));
    pmtDynodeInsulator_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = -pmtFaceHeight / 2; // Edit this if it causes a problem.

    PMTDynodeInsulator = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        pmtDynodeInsulator_log, "PMTDynodeInsulator", pmtVacuum_log, false, 0, true);


    // Let's now put PMT socket right under the PMT body
    // PMT socket is basically a cylinder made of two parts
    // The top part is basically a plastic piece with pin holes.
    // For simplicity, pin holes are ignored.
    // The bottom part is a hollow cylindirical metal can.

    G4double socketDiameter = 60. * mm;
    G4double socketHeight = 55. * mm;
    G4double socketPolyHeight = 13.4 * mm;
    G4double polyInnerDiameter = 15. * mm;
    G4double socketMetalThickness = 2. * mm;

    // Make the socket body out of air
    
    G4Tubs* socketBody_solid = new G4Tubs("socketBody_solid",
       	0.0 * mm,
	socketDiameter/2,
	socketHeight/2.,
	0.0 * deg,
	360.0 * deg);

    socketBody_log = new G4LogicalVolume(socketBody_solid,
        ptrMaterials->GetMaterial("Air"),
        "socketBody_log");

    socketBody_log->SetVisAttributes(G4VisAttributes::GetInvisible()); // Set it invisible now

    zOffset = pmtCaseAirHeight / 2. - pmtTotalHeight - socketHeight/2.;

    SocketBody = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        socketBody_log, "PMTSocketBody", pmtCaseAir_log, false, 0, true);

    // Top portion of the socket
    G4Tubs* socketPoly_solid = new G4Tubs("socketPoly_solid",
        polyInnerDiameter/2.,
        socketDiameter/2.,
        socketPolyHeight/2.,
        0.0 * deg,
        360.0 * deg);

    socketPoly_log = new G4LogicalVolume(socketPoly_solid,
        ptrMaterials->GetMaterial("Polyethylene"),
        "socketPoly_log");

//    socketPoly_log->SetVisAttributes(ptrMaterials->GetVisAttributes("White"));
    socketPoly_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = socketHeight/2. - socketPolyHeight/2.;

    SocketPoly = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        socketPoly_log, "PMTSocketPoly", socketBody_log, false, 0, true);

    // Bottom portion of the socket
    G4Tubs* socketHousing_solid1 = new G4Tubs("socketHousing_solid1",
        0. * mm,
        socketDiameter/2.,
        socketHeight/2. - socketPolyHeight/2.,
        0.0 * deg,
        360.0 * deg);

    G4Tubs* socketHousing_solid2 = new G4Tubs("socketHousing_solid2",
        0. * mm,
        socketDiameter/2.-socketMetalThickness,
        socketHeight/2. - socketPolyHeight/2. - socketMetalThickness,
        0.0 * deg,
        360.0 * deg);

    G4SubtractionSolid* socketHousing_solid3 = new G4SubtractionSolid("socketHousing_solid3",
        socketHousing_solid1,
        socketHousing_solid2,
        0,
        G4ThreeVector(0, 0, 0));

    socketHousing_log = new G4LogicalVolume(socketHousing_solid3,
        ptrMaterials->GetMaterial("Steel"),
        "socketHousing_log");

//    socketHousing_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Grey"));
    socketHousing_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    zOffset = -socketPolyHeight/2.;

    SocketHousing = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        socketHousing_log, "PMTSocketHousing", socketBody_log, false, 0, true);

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
//                      ~LNGSNeutronDetectorPMTR6091
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPMTR6091::~LNGSNeutronDetectorPMTR6091() { ; }

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                              Misc Class Functions
//------++++++------++++++------++++++------++++++------++++++------++++++------

G4LogicalVolume* LNGSNeutronDetectorPMTR6091::GetMainLogicalVolume()
{
    return mainLogicalVolume;
}

