////////////////////////////////////////////////////////////////////////////////
/*
This class is a simple implementation of the geometry of the end cap assembly,
consisting of a base cap and a voltage divider, for the 3-inch ET 9302B PMT.
********************************************************************************
Change log
    Oct-19-2022 - Initial submission
*******************************************************************************
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorPMTEndCap9302B.hh"
#include "LNGSNeutronDetectorMaterials.hh"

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

// C++ Library
#include <cmath>

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      LNGSNeutronDetectorPMTEndCap9302B
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPMTEndCap9302B::LNGSNeutronDetectorPMTEndCap9302B()
{

    // Get material pointer
    LNGSNeutronDetectorMaterials * ptrMaterials =
    LNGSNeutronDetectorMaterials::GetInstance();

    // The main volume is made of air, as two unionized cylinders.
    // The daughter volumes are made from small acetal, BeCu and PCB pieces.

    // Dimensions
    endCapTotalHeight = 57.*mm;
    G4double baseCapHeight = 23.*mm;
    G4double dividerShellHeight = endCapTotalHeight - baseCapHeight;
    G4double baseCapPortHeight = 20.*mm;
    G4double dividerShellOpeningHeight = 4.*mm;
    G4double baseCapPinHeight = 7.44*mm;

    G4double baseCapDiameter = 56.8*mm;
    G4double baseCapPortDiameter = 19.685*mm;
    G4double dividerShellDiameter = 59.*mm;
    G4double baseCapThickness = 2*mm; // placeholder for now
    G4double dividerShellThickness = 2.*mm;
    G4double baseCapPinDiameter = 1.016*mm;
    G4double PCBthickness = 1.57*mm; // standard value for the circuit boards

    G4double baseCapPinDistanceToCenter = 1.125*25.4*mm - 5.*mm; // 5 mm off to avoid overlap

    G4double xOffset, yOffset, zOffset, theta;

    // Let's construct the main value as two combined cylinders
    G4Tubs* main_solid1 = new G4Tubs("main_solid1",
        0 * mm,
        baseCapDiameter / 2.,
        endCapTotalHeight / 2,
        0. * deg, 360. * deg);

    G4Tubs* main_solid2 = new G4Tubs("main_solid2",
        baseCapDiameter / 2.,
        dividerShellDiameter / 2.,
        dividerShellHeight / 2,
        0. * deg, 360. * deg);

    zOffset = -endCapTotalHeight / 2 + dividerShellHeight / 2;

    G4UnionSolid* main_solid3 = new G4UnionSolid("main_solid3",
        main_solid1,
	main_solid2,
	0,
	G4ThreeVector(0, 0, zOffset));

    mainLogicalVolume = new G4LogicalVolume(main_solid3,
        ptrMaterials->GetMaterial("Air"),
        "PMTEndCapMainLogical");

//    mainLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Red"));
    mainLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible());

    // Place the base cap to the top part
    G4Tubs* base_solid1 = new G4Tubs("base_solid1",
        0.*mm,
	baseCapDiameter/2.,
	baseCapHeight/2.,
	0. * deg, 360. * deg);

    G4Tubs* base_solid2 = new G4Tubs("base_solid2",
        0.*mm,
	baseCapDiameter/2.-baseCapThickness,
	baseCapHeight/2.-baseCapThickness,
	0. * deg, 360. * deg);

    G4SubtractionSolid* base_solid3 = new G4SubtractionSolid("base_solid3",
        base_solid1,
	base_solid2,
	0,
	G4ThreeVector(0, 0, 0));

    baseCap_log = new G4LogicalVolume(base_solid3,
        ptrMaterials->GetMaterial("Acetal"),
        "BaseCapLogicalVolume");

    baseCap_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Blue"));

    zOffset = endCapTotalHeight/2. - baseCapHeight/2.;

    PMTBaseCap = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        baseCap_log, "PMTBaseCap", mainLogicalVolume, false, 0, true);

    // PMT Base Port
    G4Tubs* basePort_solid1 = new G4Tubs("basePort_solid1",
        0.*mm,
	baseCapPortDiameter/2.,
	baseCapPortHeight/2.,
	0. * deg, 360. * deg);

    basePort_log = new G4LogicalVolume(basePort_solid1,
        ptrMaterials->GetMaterial("Acetal"),
        "BasePortLogicalVolume");

    basePort_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Blue"));

    zOffset = endCapTotalHeight/2. - baseCapHeight - baseCapPortHeight/2.;

    PMTBasePort = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        basePort_log, "PMTBasePort", mainLogicalVolume, false, 0, true);

    // PMT Base Pins
    G4Tubs* basePin_solid1 = new G4Tubs("basePin_solid1",
        0.*mm,
        baseCapPinDiameter/2.,
        baseCapPinHeight/2.,
        0. * deg, 360. * deg);

    basePin_log = new G4LogicalVolume(basePin_solid1,
        ptrMaterials->GetMaterial("BeCu"),
        "BasePinLogicalVolume");

    basePin_log->SetVisAttributes(ptrMaterials->GetVisAttributes("LGrey"));

    zOffset = endCapTotalHeight/2. - baseCapHeight - baseCapPinHeight/2.;

    for (G4int i = 0; i < 14; i++){
    	theta = (CLHEP::pi/7)*i;
        xOffset = baseCapPinDistanceToCenter*cos(theta);	
        yOffset = baseCapPinDistanceToCenter*sin(theta);	
        new G4PVPlacement(0, G4ThreeVector(xOffset, yOffset, zOffset),
            basePin_log, "PMTBasePin", mainLogicalVolume,
            false, i, true);
    }	    

    // PMT PCB
    G4Tubs* shellPCB_solid1 = new G4Tubs("shellPCB_solid1",
        0.*mm,
	dividerShellDiameter/2. - dividerShellThickness -1.*mm, // 1 mm as a gap margin
	PCBthickness/2.,
	0. * deg, 360. * deg);

    shellPCB_log = new G4LogicalVolume(shellPCB_solid1,
        ptrMaterials->GetMaterial("PCB"),
        "ShellPCBLogicalVolume");

    shellPCB_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Cyan"));

    zOffset = endCapTotalHeight/2. - baseCapHeight - baseCapPortHeight - 2 *mm; // 2 mm below the center port
    
    PMTShellPCB = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        shellPCB_log, "PMTShellPCB", mainLogicalVolume, false, 0, true);

    // PMT Shell Divider
    G4Tubs* shellDivider_solid1 = new G4Tubs("shellDivider_solid1",
        dividerShellDiameter/2. - dividerShellThickness,
	dividerShellDiameter/2.,
	dividerShellHeight/2. -dividerShellOpeningHeight/2.,
	0. * deg, 360. * deg);

    G4Tubs* shellDivider_solid2 = new G4Tubs("shellDivider_solid2",
        18.*mm/2,
	dividerShellDiameter/2.,
	dividerShellThickness/2.,
	0. * deg, 360. * deg);

    G4Tubs* shellDivider_solid3 = new G4Tubs("shellDivider_solid3",
        18.*mm/2,
	20.*mm/2,
	dividerShellOpeningHeight/2.,
	0. * deg, 360. * deg);

    zOffset = -dividerShellThickness/2.-dividerShellOpeningHeight/2.;

    G4UnionSolid* shellDivider_solid4 = new G4UnionSolid("shellDivider_solid4",
        shellDivider_solid2,
	shellDivider_solid3,
	0,
        G4ThreeVector(0, 0, zOffset));

    zOffset = -dividerShellHeight/2.+dividerShellOpeningHeight/2.+dividerShellThickness/2.;

    G4UnionSolid* shellDivider_solid5 = new G4UnionSolid("shellDivider_solid5",
	shellDivider_solid1,
	shellDivider_solid4,
	0,
	G4ThreeVector(0, 0, zOffset));

    shellDivider_log = new G4LogicalVolume(shellDivider_solid5,
        ptrMaterials->GetMaterial("Acetal"),
        "ShellDividerLogicalVolume");

    shellDivider_log->SetVisAttributes(ptrMaterials->GetVisAttributes("Magenta"));
    
    zOffset = -endCapTotalHeight/2. + dividerShellHeight/2. + dividerShellOpeningHeight/2.;

    PMTShellDivider = new G4PVPlacement(0, G4ThreeVector(0., 0., zOffset),
        shellDivider_log, "PMTShellDivider", mainLogicalVolume, false, 0, true);

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      ~LNGSNeutronDetectorPMTEndCap9302B
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPMTEndCap9302B::~LNGSNeutronDetectorPMTEndCap9302B() { ; }

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                              Misc Class Functions
//------++++++------++++++------++++++------++++++------++++++------++++++------

G4LogicalVolume* LNGSNeutronDetectorPMTEndCap9302B::GetMainLogicalVolume()
{
    return mainLogicalVolume;
}
