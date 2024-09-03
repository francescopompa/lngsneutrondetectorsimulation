////////////////////////////////////////////////////////////////////////////////
/*
This class defines the geometry of the BGO Detector used 
to perform Timr Of Flight measurements
********************************************************************************
Change log
    Aug-20-2024 - Initial submission
*******************************************************************************
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorBGO.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "LNGSNeutronDetectorBGOSD.hh"
#include "LNGSNeutronDetectorPMT9302B.hh"

#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"
#include "G4SDManager.hh"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4Cons.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4PVReplica.hh"
#include "G4SubtractionSolid.hh"
#include "G4UnionSolid.hh"
#include "G4MultiUnion.hh"

#include "G4ThreeVector.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"

#include "G4VisAttributes.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      LNGSNeutronDetectorBGO
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorBGO::LNGSNeutronDetectorBGO ()
{

    // Get material pointer
    LNGSNeutronDetectorMaterials * ptrMaterials = LNGSNeutronDetectorMaterials::GetInstance();

    // Define Dimentions:
    G4double length = 262 *mm;
    G4double lengthTop = 137 *mm;
    G4double lengthBottom = 114.3 *mm;
    G4double dOuterTop=58.8*mm;
    G4double dOuterBottom=83.2*mm;

    G4double lengthAluBottom=114.3-43.5*mm; //measured from sketch
    G4double lengthAluTop=34.3*mm; //measured from sketch

    G4double AluThickWall=1.5*mm;
    G4double AluThickEnd=1.*mm;
    G4double ShieldThick=0.64*mm;

    G4double LengthBGO=76*mm;
    G4double dBGO=76*mm;

/*    //PMT:
    G4double pmtGlassWindowThickness = 3.25*mm; // Based on input from ET
    G4double pmtGlassPhotocathodeDiameter = 70*mm; // active diameter based on the datasheet
    G4double pmtGlassPhotocathodeThickness = pmtGlassWindowThickness/100.;
*/
    // Main Logical Volume
    G4double lengthMainTube1=lengthTop+AluThickWall;
    auto mainTube1 = new G4Tubs("tube1",
    0.,dOuterTop/2.,(lengthMainTube1)/2.
    ,0*deg,360*deg);

    G4double lengthMainTube2=lengthBottom+AluThickEnd;
    auto mainTube2 = new G4Tubs("tube2",
    0.,dOuterBottom/2.,(lengthMainTube2)/2.
    ,0*deg,360*deg);

    G4double lengthCon1=length-lengthTop-lengthBottom;
    auto mainCon1 = new G4Cons("con1",
    0.,dOuterBottom/2.,
    0.,dOuterTop/2.,
    (lengthCon1)/2.,
    0*deg,360*deg);

    G4UnionSolid* main_solid1 = new G4UnionSolid("shield_solid1",
        mainCon1,mainTube1,0,
        G4ThreeVector(0, 0,(lengthMainTube1+lengthCon1)/2));

    G4UnionSolid* main_solid2 = new G4UnionSolid("shield",
        mainTube2,main_solid1,0,
        G4ThreeVector(0, 0,(lengthCon1+lengthMainTube2)/2));


    mainLogicalVolume = new G4LogicalVolume(main_solid2,ptrMaterials->GetMaterial("Air"),
	    "mainLogicalVolume"); 
    mainLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible());
//    mainLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Cyan"));
    // Detector Shield
    G4double lengthTube1=lengthTop-lengthAluTop;
    auto tube1 = new G4Tubs("tube1",
    dOuterTop/2.-ShieldThick,dOuterTop/2.,(lengthTube1)/2.
    ,0*deg,360*deg);

    G4double lengthTube2=lengthBottom-lengthAluBottom;
    auto tube2 = new G4Tubs("tube2",
    dOuterBottom/2.-ShieldThick,dOuterBottom/2.,(lengthTube2)/2.
    ,0*deg,360*deg);

//    G4double lengthCon1=length-lengthTop-lengthBottom;
    auto con1 = new G4Cons("con1",
    dOuterBottom/2.-ShieldThick,dOuterBottom/2.,
    dOuterTop/2.-ShieldThick,dOuterTop/2.,
    (lengthCon1)/2.,
    0*deg,360*deg);

    G4double lengthMuShield=lengthTube1+lengthTube2+lengthCon1;
    G4UnionSolid* shield_solid1 = new G4UnionSolid("shield_solid1",
        con1,tube1,0,
        G4ThreeVector(0, 0,(lengthTube1+lengthCon1)/2));

    G4UnionSolid* shield = new G4UnionSolid("shield",
        tube2,shield_solid1,0,
        G4ThreeVector(0, 0,(lengthCon1+lengthTube2)/2));

    MuMetalShieldLogicalVolume = new G4LogicalVolume(shield,ptrMaterials->GetMaterial("MuMetal"),
	    "MuMetalShield_log"); 
    MuMetalShieldLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Blue"));

    MuMetalShieldPhysicalVolume=new  G4PVPlacement(0, G4ThreeVector(0., 0.,-lengthTube2/2+lengthMainTube2/2),
        MuMetalShieldLogicalVolume, "MuMetalShield", mainLogicalVolume, false, 0, true);

//    mainLogicalVolume=MuMetalShieldLogicalVolume;

    //Aluminim Housings:
    //Top:
    G4Tubs* tubeAluTop = new G4Tubs("tubeAluTop",
    dOuterTop/2.-AluThickWall,dOuterTop/2.,(lengthAluTop)/2.
    ,0*deg,360*deg);
    
    G4Tubs* capAluTop = new G4Tubs("capAluTop",
    0,dOuterTop/2.,(AluThickWall)/2.
    ,0*deg,360*deg);

    G4UnionSolid* housingTop = new G4UnionSolid("housingAluTop",
        tubeAluTop,capAluTop,0,
        G4ThreeVector(0, 0,(lengthAluTop+AluThickWall)/2));
    
    AluHousingTopLogicalVolume = new G4LogicalVolume(housingTop,ptrMaterials->GetMaterial("Aluminum"),
	    "housingTop_log"); 
    AluHousingTopLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("White"));

    AluHousingTopPhysicalVolume=new  G4PVPlacement(0, G4ThreeVector(0., 0.,+lengthMainTube2/2-lengthAluTop/2+lengthCon1+lengthTube1+lengthAluTop),AluHousingTopLogicalVolume, "AluHousingTop", mainLogicalVolume, false, 0, true);

    G4Tubs* tubeAluBottom = new G4Tubs("tubeAluBottom",
    dOuterBottom/2.-AluThickEnd,dOuterBottom/2.,(lengthAluBottom)/2.
    ,0*deg,360*deg);
    
    G4Tubs* capAluBottom = new G4Tubs("capAluBottom",
    0,dOuterBottom/2.,(AluThickEnd)/2.
    ,0*deg,360*deg);

    G4UnionSolid* housingBottom = new G4UnionSolid("housingAluTop",
        capAluBottom,tubeAluBottom,0,
        G4ThreeVector(0, 0,(lengthAluBottom+AluThickEnd)/2));

    AluHousingBottomLogicalVolume = new G4LogicalVolume(housingBottom,ptrMaterials->GetMaterial("Aluminum"),
	    "housingBottom_log"); 
    AluHousingBottomLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("White"));

    AluHousingBottomPhysicalVolume=new G4PVPlacement(0, G4ThreeVector(0., 0.,-lengthMainTube2/2+AluThickEnd/2),AluHousingBottomLogicalVolume, "AluHousingBottom", mainLogicalVolume, false, 0, true);

    
    //BGO Cristall
    G4Tubs* BGOtub = new G4Tubs("BGOtub",
    0,dBGO/2.,(LengthBGO)/2.
    ,0*deg,360*deg);

    BGOLogicalVolume= new G4LogicalVolume(BGOtub,ptrMaterials->GetMaterial("BGO"),
	    "BGO_log"); 
    BGOLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Green"));

    BGOPhysicalVolume= new G4PVPlacement(0, G4ThreeVector(0., 0.,lengthMainTube2/2+LengthBGO/2.-lengthBottom),BGOLogicalVolume, "BGOCrystal", mainLogicalVolume, false, 0, true);

    //PMT
    G4double pmtGlassFaceHeight=38.*mm; //Adjusted so that PNT fits into MuMetal shielding
    LNGSNeutronDetectorPMT9302B* pmt9302B = new LNGSNeutronDetectorPMT9302B(pmtGlassFaceHeight);
    G4double pmtGlassTotalHeight=pmt9302B->GetPMTHeight();
    G4RotationMatrix* Rotation = new G4RotationMatrix();
    Rotation->rotateY(180*deg);
//    new G4PVPlacement(Rotation, G4ThreeVector(0., 0.,LengthBGO/2+2.*mm),pmt9302B->GetMainLogicalVolume(), "BGOpmt", mainLogicalVolume,false, 0, false); 
    new G4PVPlacement(Rotation, G4ThreeVector(0., 0.,-lengthMainTube2/2+pmtGlassTotalHeight/2+AluThickEnd+LengthBGO),pmt9302B->GetMainLogicalVolume(), "BGOpmt", mainLogicalVolume,false, 0, false); 

    // Here we declare that the main logical volume is sensitive detector

    G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
    LNGSNeutronDetectorBGOSD* pLNGSNeutronDetectorBGOSD;

    if (pSDManager->GetCollectionID("BGOHitsCollection")==-1){
        G4cout <<"Creating a new sensitive detector for the BGO Detector." << G4endl;
        G4cout <<"You may safely ignore the -hit collection not found- error above." << G4endl;
        pLNGSNeutronDetectorBGOSD = new LNGSNeutronDetectorBGOSD("LNGSNeutronDetector/BGOSD");
        pSDManager->AddNewDetector(pLNGSNeutronDetectorBGOSD);
        BGOLogicalVolume->SetSensitiveDetector(pLNGSNeutronDetectorBGOSD);
    }
    else {
        BGOLogicalVolume->SetSensitiveDetector(pSDManager->FindSensitiveDetector("LNGSNeutronDetector/BGOSD", true));
    }
        
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      ~LNGSNeutronDetectorShielding
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorBGO::~LNGSNeutronDetectorBGO() { ; }

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                              Misc Class Functions
//------++++++------++++++------++++++------++++++------++++++------++++++------

G4LogicalVolume* LNGSNeutronDetectorBGO::GetMainLogicalVolume()
{
    return mainLogicalVolume;
}

