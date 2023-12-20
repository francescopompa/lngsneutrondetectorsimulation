////////////////////////////////////////////////////////////////////////////////
/*      
This class defines the geometry of one super scintillator module. Each super
module consists of an nY x nZ plastic scintillator array. Each scintillator
is wrapped by a reflector first on each side except the front end.
Then, the whole structure gets covered by the Gd foil everywhere except
front and back ends.
********************************************************************************
Change log
    Nov-29-2021 - Initial submission
    Jan-16-2022 - Optical surface for the reflector added
    Jan-17-2022 - Tiny air gap added to the skin of the plastic scintillator
    Mar-8-2022  - Optical surface model switched from glisur to unified
                  Reflector surface's sigma alpha is now a new input argument
		  in the constructor
    Mar-9-2022  - Aluminized Mylar replaced by ESR
    Dec-19-2023 - Add the aluminum foil layer on top of the scintillator bar    
*******************************************************************************
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorScintillatorSuperModule.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "LNGSNeutronDetectorScintillatorModuleSD.hh"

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

//#include "G4LogicalBorderSurface.hh"
//#include "G4LogicalSkinSurface.hh"
//#include "G4OpBoundaryProcess.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      LNGSNeutronDetectorScintillatorSuperModule
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorScintillatorSuperModule::LNGSNeutronDetectorScintillatorSuperModule ( G4double scintX,
		G4double scintY, G4double scintZ,
		G4double thicknessGd, G4double thicknessReflector, G4double sigmaAlpha,  G4int nModuleY, G4int nModuleZ )
{

    // Get material pointer
    LNGSNeutronDetectorMaterials * ptrMaterials =
    LNGSNeutronDetectorMaterials::GetInstance();

    // Set the dimensions here
    G4double thicknessAlu = 1.335*mm; // overall y-z bar thickness shall be about 53 mm
    superModuleLengthX = scintX+thicknessReflector+thicknessAlu;
    G4double moduleLengthY = scintY+2.*(thicknessReflector+thicknessGd+thicknessAlu);
    superModuleLengthY = nModuleY * moduleLengthY;
    G4double moduleLengthZ = scintZ+2.*(thicknessReflector+thicknessGd+thicknessAlu);
    superModuleLengthZ = nModuleZ * moduleLengthZ;
    // Add a tiny air gap between plastic scintillator and the reflector
    G4double airGapThickness = 0.001*mm;

    // Define the whole super module as a PVT cubical volume 
    G4Box *scint_boxBig = new G4Box("scint_boxBig",
        superModuleLengthX/2., superModuleLengthY/2., superModuleLengthZ/2.);

    mainLogicalVolume = new G4LogicalVolume(scint_boxBig, ptrMaterials->GetMaterial("Air"),
         "ScintillatorSuperModuleLogical");

    mainLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible());

    // Define the individual plastic scintillator module with reflector and Gd layers
    G4Box *scint_box = new G4Box("scint_box",
        superModuleLengthX/2., moduleLengthY/2., moduleLengthZ/2.);

    plasticLogicalVolume = new G4LogicalVolume(scint_box,
        ptrMaterials->GetMaterial("PVT"), "PlasticScintillatorLogicalVolume");

    plasticLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Blue"));

    // Aluminum foil, the new outermost layer
    G4Box *alu_cutOut = new G4Box("alu_cutOut",
        superModuleLengthX/2, moduleLengthY/2.-thicknessAlu, moduleLengthZ/2.-thicknessAlu);

    G4SubtractionSolid *alu_box = new G4SubtractionSolid("alu_box",
        scint_box, alu_cutOut, 0, G4ThreeVector(thicknessAlu,0.,0.));

    aluLogicalVolume = new G4LogicalVolume(alu_box, ptrMaterials->GetMaterial("Aluminum"),
         "AluFoilLogical");

    aluLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible());

    aluPhysicalVolume = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.),
         aluLogicalVolume, "AluminumLayer", plasticLogicalVolume, false, 0, true);

    // Gd foil, under the aluminum layer

    G4Box *gd_cutOut1 = new G4Box("gd_cutOut1",
        (superModuleLengthX-thicknessAlu)/2, moduleLengthY/2.-thicknessAlu, moduleLengthZ/2.-thicknessAlu);
    
    G4Box *gd_cutOut2 = new G4Box("gd_cutOut2",
        (superModuleLengthX-thicknessAlu)/2, moduleLengthY/2.-thicknessGd-thicknessAlu, moduleLengthZ/2.-thicknessGd-thicknessAlu);

    G4SubtractionSolid *gd_box = new G4SubtractionSolid("gd_box",
        gd_cutOut1, gd_cutOut2, 0, G4ThreeVector(0.,0.,0.));

    gdLogicalVolume = new G4LogicalVolume(gd_box, ptrMaterials->GetMaterial("Gadolinium"),
         "GdFoilLogical");

    gdLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Green"));

    // Set overlap check to false, a thorough check will be performed
    // in the main detector construction.
    gdPhysicalVolume = new G4PVPlacement(0, G4ThreeVector(thicknessAlu/2., 0., 0.),
         gdLogicalVolume, "GadoliniumLayer", plasticLogicalVolume, false, 0, true);

    // Now add the optical reflector layer

    G4Box *reflector_cutOut = new G4Box("reflector_cutOut",
        (superModuleLengthX-thicknessAlu)/2, scintY/2., scintZ/2.);

    G4SubtractionSolid *reflector_box = new G4SubtractionSolid("reflector_box",
        gd_cutOut2, reflector_cutOut, 0, G4ThreeVector(thicknessReflector, 0.,0.));

    reflectorLogicalVolume = new G4LogicalVolume(reflector_box, ptrMaterials->GetMaterial("ESR"),
        "ReflectorLogical");

    reflectorLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("White"));

    reflectorPhysicalVolume = new G4PVPlacement(0, G4ThreeVector(thicknessAlu/2., 0, 0),
        reflectorLogicalVolume, "ReflectorLayer", plasticLogicalVolume, false, 0, true);

    // Make the reflector optically sensitive
    esrOpticalSurface = new G4OpticalSurface("ESROpticalSurface", unified,
        ground, dielectric_metal);
    esrOpticalSurface->SetSigmaAlpha(sigmaAlpha); // in radians (0=specular spike reflection)
    esrOpticalSurface->SetMaterialPropertiesTable(ptrMaterials->ESRTable());

    new G4LogicalSkinSurface("ESROpticalSkinSurface", reflectorLogicalVolume, esrOpticalSurface);

    // Place a thin air gap on the skin of the plastic scintillator
    G4Box *airGap_solid1 = new G4Box("airGap_solid1",
        scintX/2, scintY/2, scintZ/2);

    G4Box *airGap_solid2 = new G4Box("airGap_solid2",
        scintX/2, scintY/2-airGapThickness, scintZ/2-airGapThickness);

    G4SubtractionSolid *airGap_solid3 = new G4SubtractionSolid("airGap_solid3",
        airGap_solid1, airGap_solid2, 0, G4ThreeVector(airGapThickness,0.,0.));

    airGapLogicalVolume = new G4LogicalVolume(airGap_solid3,  ptrMaterials->GetMaterial("Air"),
        "AirGapLogical");

    airGapLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible());

    airGapPhysicalVolume = new G4PVPlacement(0, G4ThreeVector((superModuleLengthX-scintX)/2., 0, 0),
        airGapLogicalVolume, "AirGap", plasticLogicalVolume, false, 0, true);

    // I got errors when I was trying to implement G4PVReplica method
    // I will use G4PVPlacement method to place individual modules
    G4double xOffset, yOffset, zOffset;
    xOffset = 0.; yOffset = 0; zOffset = 0.;
    G4int counter =0;

    for (G4int i=1; i<=nModuleZ; i++){
        // The nY x nZ scintillator array lies on y-z plane
        // The enumeration starts from 1st row on the
        // positive z-axis. The module number increases
        // from left to right and from top to bottom.
        // The whole array is symmetric around x-axis.	    
	zOffset = superModuleLengthZ/2.-moduleLengthZ*(static_cast<double>(i)-0.5); 
        for (G4int j=1; j<=nModuleY; j++){
	    yOffset = -superModuleLengthY/2.+moduleLengthY*(static_cast<double>(j)-0.5);
	    new G4PVPlacement(0, G4ThreeVector(xOffset, yOffset, zOffset),
                plasticLogicalVolume, "PlasticScintillator", mainLogicalVolume,
                false, counter, true); // Turn off the on-the-fly overlap check
            counter++;
	}
    }

    G4cout <<"Number of plastic scintillators per supermodule is " << counter << G4endl;

    // Here we declare that the main logical volume is sensitive detector
    // This part is inspired from Darwin simulation code.

    G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
    LNGSNeutronDetectorScintillatorModuleSD* pLNGSNeutronDetectorScintillatorModuleSD;

    if (pSDManager->GetCollectionID("ScintillatorModuleHitsCollection")==-1){
        G4cout <<"Creating a new sensitive detector for the scintillator modules." << G4endl;
        G4cout <<"You may safely ignore the -hit collection not found- error above." << G4endl;
    	pLNGSNeutronDetectorScintillatorModuleSD = new LNGSNeutronDetectorScintillatorModuleSD("LNGSNeutronDetector/ScintillatorModuleSD");
	pSDManager->AddNewDetector(pLNGSNeutronDetectorScintillatorModuleSD);
        plasticLogicalVolume->SetSensitiveDetector(pLNGSNeutronDetectorScintillatorModuleSD);
        gdLogicalVolume->SetSensitiveDetector(pLNGSNeutronDetectorScintillatorModuleSD);
    }
    else {
        plasticLogicalVolume->SetSensitiveDetector(pSDManager->FindSensitiveDetector("LNGSNeutronDetector/ScintillatorModuleSD", true));
        gdLogicalVolume->SetSensitiveDetector(pSDManager->FindSensitiveDetector("LNGSNeutronDetector/ScintillatorModuleSD", true));
    }

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      ~LNGSNeutronDetectorScintillatorSuperModule
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorScintillatorSuperModule::~LNGSNeutronDetectorScintillatorSuperModule() { ; }

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                              Misc Class Functions
//------++++++------++++++------++++++------++++++------++++++------++++++------


G4LogicalVolume* LNGSNeutronDetectorScintillatorSuperModule::GetMainLogicalVolume()
{
    return mainLogicalVolume;
}

