////////////////////////////////////////////////////////////////////////////////
/*
This class describes the main geometry of the project, where the "LabWorld"
is defined. The scintillator modules and other necessary detector and
environmental components are defined separately and called by this class.
********************************************************************************
Change Log
    Sep-2-2021 - Initial submission
    Oct-6-2021 - Default parameters values are defined in the constructor
                 These parameters can now be edited with a macro command
		 via a detector messenger
    Oct-29-2021 - Detector deep overlap check can be turned on via
                 a macro command.
    Nov-29-2021 - Scintillator super modules are implemented.	 
    Jan-4-2022 - PMTs are added.
    Apr-20-2022 - The detector configuration is now fixed to the Checkers design.
                  Shielding is also added.
    May-6-2022 - Optical pad geometry is coded.
    Oct-18-2022 - 9302B PMT main body added.    
    Oct-19-2022 - 9302B PMT end cap added.
    Oct-24-2022 - Optical pad thickness changed for the epoxy-based glue
    Aug-3-2023  - Gamma disk source placed
    Sep-27-2024 - Adding BGO, AmBe source and lab walls as coded by Felix
    Feb-20-2025 - Adding the bottom-plate-only for the lead shield, as imported from Felix' branch
    Mar-3-2026 - Adding a flag to pick the TOF measurement configuration
    Apr-16-2026 - Adding a paraffin box to the TOF configuration
*/
////////////////////////////////////////////////////////////////////////////////

//Many useful headers are included previously in the scintillator super module class.
//No need to re-include them here, unless the compiler complains about it.

#include "LNGSNeutronDetectorConstruction.hh"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4UnionSolid.hh"

#include "G4PVPlacement.hh"
#include "G4GeometryManager.hh"
#include "G4LogicalBorderSurface.hh"
#include "G4LogicalSkinSurface.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"
#include "G4RunManager.hh"
#include "G4RotationMatrix.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        LNGSNeutronDetectorConstruction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorConstruction::LNGSNeutronDetectorConstruction()
{

    // The default dimensions used to be in the file below	
    #include "LNGSNeutronDetectorParameters.input"
    checkOverlap=false; // By default, don't check the overlaps	
    assemblePMTArray=true;
    shieldingOn=false;
    shieldingBottomOnlyOn=false;
    gammaSourceOn=false;
    BGODetectorOn=false;
    AmBeSourceOn=false;
    LabWallsOn=false;
    TOFSetupOn=false;
    TOFParaffinBoxOn=false;
    // Construction of materials
    ptrMaterials = LNGSNeutronDetectorMaterials::GetInstance();
    // Detector messenger
    detectorMessenger = new LNGSNeutronDetectorMessenger(this);

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorConstruction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorConstruction::~LNGSNeutronDetectorConstruction()
{
    delete detectorMessenger;
}


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          Construct()
//------++++++------++++++------++++++------++++++------++++++------++++++------

G4VPhysicalVolume* LNGSNeutronDetectorConstruction::Construct() {

/*	
    //-----------------------------
    // construction of materials
    //-----------------------------
  
    LNGSNeutronDetectorMaterials * ptrMaterials = 
    LNGSNeutronDetectorMaterials::GetInstance();	
*/
    // Print out all the available materials
    ptrMaterials->PrintMaterials();

    // Construct the lab world
    G4Box *labWorld_box = new G4Box("labWorld_box",
        labX/2., labY/2., labZ/2.);

//    labWorld_log = new G4LogicalVolume(labWorld_box, ptrMaterials->GetMaterial("Air"), "labWorld_log");
    // Set the lab world material to be vacuum now. Air can change the incoming neutron energies
    // This may be reverted back to air later    
    labWorld_log = new G4LogicalVolume(labWorld_box, ptrMaterials->GetMaterial("Vacuum"), "labWorld_log");
    labWorld_log->SetVisAttributes(G4VisAttributes::GetInvisible());

    labWorld_phys = new G4PVPlacement(0, G4ThreeVector(0.,0.,0.),
        labWorld_log, "LabWorld", 0, false, 0, false);

    std::stringstream name;
    G4double xOffset, yOffset, zOffset;
    xOffset = 0.; yOffset = 0; zOffset = 0.;
    G4int counter =0;

    // Scintillator Module Instance
    scintSuperModule = new LNGSNeutronDetectorScintillatorSuperModule(scintBarX, scintBarY, scintBarZ, thicknessGd, thicknessReflector, sigmaAlpha, nModulesY, nModulesZ);
    // Get the dimensions of each supermodule
    Lx = scintSuperModule->GetSuperModuleLengthX();
    Ly = scintSuperModule->GetSuperModuleLengthY();
    Lz = scintSuperModule->GetSuperModuleLengthZ();

    // Now define the rotation of the scintillator modules
    G4RotationMatrix *rotScint = new G4RotationMatrix();
    rotScint->rotateZ(180. * deg); // To reverse the scintillator direction

    //PMT Instance
    pmt9302B = new LNGSNeutronDetectorPMT9302B();
    diaPMT = pmt9302B->GetPMTOuterDiameter();
    LxPMT = pmt9302B->GetPMTHeight();

    //PMT Endcap Instance
    pmtEndCap9302B = new LNGSNeutronDetectorPMTEndCap9302B();
    LxPMTEndCap = pmtEndCap9302B->GetPMTEndCapHeight();

    // Shielding inner dimensions (5.*cm margin at the moment)
    G4double innerX = Lx+2*(LxPMT+LxPMTEndCap)+5.*cm;
    G4double innerY = nSuperModulesY*Ly+(nSuperModulesY-1)*airGapBetweenSuperModulesY+5.*cm;
    G4double innerZ = nSuperModulesZ*Lz+(nSuperModulesZ-1)*airGapBetweenSuperModulesZ+5.*cm;
    //Shielding Instance
    shielding = new LNGSNeutronDetectorShielding(innerX, innerY, innerZ, shieldingThickness, shieldingMaterial,shieldingBottomOnlyOn);
    //BGO Instance
    BGO=new LNGSNeutronDetectorBGO();
    //LabWall Instance
    LabWalls=new LNGSNeutronDetectorLabWalls(LabDimentions,LabWallThickness);
    //ParaffinBox instance
    ParaffinBox=new LNGSNeutronDetectorParaffinBox();

    // Define optical pad geometry
    G4Box* opticalPad_tubs = new G4Box("opticalPad_tubs",
        opticalPadThickness / 2.,
	Ly/2.,
	Lz/2.);

    opticalPad_log = new G4LogicalVolume(opticalPad_tubs, ptrMaterials->GetMaterial("SiliconeRubber"), "opticalPad_log");
//    opticalPad_log->SetVisAttributes(G4VisAttributes::GetInvisible());
    opticalPad_log->SetVisAttributes(ptrMaterials->GetVisAttributes("White"));

    // Now define the rotation of the PMTs
    G4RotationMatrix *rotPMT = new G4RotationMatrix();
    rotPMT->rotateY(90. * deg);

    // Define second rotation for the PMTs
    G4RotationMatrix *rotPMTv2 = new G4RotationMatrix();
    rotPMTv2->rotateY(270. * deg);

    // Now define the rotation of the scintillator module for the TOF
    G4RotationMatrix *rotScintTOF = new G4RotationMatrix();
    rotScintTOF->rotateY(90. * deg); // To make it perpendicular to the x-axis

    // Now define the rotation of the scintillator module for the TOF
    G4RotationMatrix *rotPMTTOF = new G4RotationMatrix();
    rotPMTTOF->rotateX(180. * deg);
//    rotPMTTOF->rotateY(90. * deg); // First make it parallel to the x-axis
//    rotPMTTOF->rotateZ(90. * deg); // To make it perpendicular to the x-axis

    // Make a special case for the TOF simulations if the flag is true
    // The standard ALMOND configuration is chosen otherwise
    if (TOFSetupOn){
    	// Note that the lab position must be set to (0,0,0) in the preRun macro
	// All the position offsets will be applied to the single module
	xOffset = 0;
	yOffset = 0;
	zOffset = 0;

	new G4PVPlacement(rotScintTOF, G4ThreeVector(xOffset, yOffset, zOffset),
            scintSuperModule->GetMainLogicalVolume(), "TOFScintillatorModule", labWorld_log,
            false, 0, true); // Turn off the on-the-fly overlap check

        //Place the optical pad
        zOffset = Lx/2.+ opticalPadThickness/2.; // x-z offsets are same
        // Optical pad physical volume
        new G4PVPlacement(rotScintTOF, G4ThreeVector(xOffset, yOffset, zOffset),
            opticalPad_log, "TOFOpticalPad", labWorld_log,
            false, 0, true); // Turn off the on-the-fly overlap check	
        //Then place the PMT
        zOffset = LxPMT/2. + Lx/2. + opticalPadThickness; // x-z offsets are same
        // Now place the physical volume of the PMT
        new G4PVPlacement(rotPMTTOF, G4ThreeVector(xOffset, yOffset, zOffset),
            pmt9302B->GetMainLogicalVolume(), "TOFPMT", labWorld_log,
            false, 0, true); // Turn off the on-the-fly overlap check         
        //Then place the PMT endcap
        zOffset = LxPMTEndCap/2. + Lx/2 + LxPMT + opticalPadThickness; // x-z offsets are same
        // Now place the physical volume of the PMT endcap
        new G4PVPlacement(rotPMTTOF, G4ThreeVector(xOffset, yOffset, zOffset),
            pmtEndCap9302B->GetMainLogicalVolume(), "TOFPMTEndcap", labWorld_log,
            false, 0, true); // Turn off the on-the-fly overlap check
	if (TOFParaffinBoxOn){
	    xOffset = 110.*cm;
    	    yOffset = 0.*cm;
	    zOffset = 0.*cm;
	    new G4PVPlacement(0, G4ThreeVector(xOffset, yOffset, zOffset),
                ParaffinBox->GetMainLogicalVolume(), "TOFParaffinBox", labWorld_log,
                false, counter, true); // Turn off the on-the-fly overlap check            	    
	}	
    }
    else {
    	for (G4int i=1; i<=nSuperModulesZ; i++){
            // The nY x nZ scintillator array lies on y-z plane
            // The enumeration starts from 1st row on the
	    // positive z-axis. The module number increases 
	    // from left to right and from top to bottom.
            // The whole array is symmetric around x-axis.
            for (G4int j=1; j<=nSuperModulesY; j++){	
	        //The y-z offsets are determined by the bar size and air gap dimensions
	    	// The z-air gap must be set to at least 1.6 cm in the macro to avoid overlap
                
            	// Set the y-z offsets for this module
            	zOffset = static_cast<double>(nSuperModulesZ-2*i+1)*(Lz+airGapBetweenSuperModulesZ)*0.5;
            	yOffset = static_cast<double>(-nSuperModulesY+2*j-1)*(Ly+airGapBetweenSuperModulesY)*0.5;
            	// Now place the physical volume of the individual module
            	// We need to rotate the modules such that any two adjacent modules
	    	// do not face in the same direction
	    	if ((i%2 == 1 && j%2==1) || (i%2 == 0 && j%2==0)){
	       	    // if both row and column are even or odd,
		    // the scintillator faces +x and PMT faces -x direction
                    // Now place the physical volume of the individual module
		    // Don't rotate the scintillator modules
		    // For this configuration, x=0 is always the middle of the scintillator modules.
                    xOffset = 0.;
		    name.str("");
                    name << "ScintillatorSuperModule_" << counter;
                    new G4PVPlacement(0, G4ThreeVector(xOffset, yOffset, zOffset),
                       scintSuperModule->GetMainLogicalVolume(), name.str(), labWorld_log,
                       false, counter, true); // Turn off the on-the-fly overlap check
	            if (assemblePMTArray){
		        //Place the optical pad
		        xOffset = Lx/2. + opticalPadThickness/2.; // y-z offsets are same
	                name.str("");
	                name <<"OpticalPad_" << counter;
	                // Optical pad physical volume
//		        new G4PVPlacement(rotPMT, G4ThreeVector(xOffset, yOffset, zOffset),
		        new G4PVPlacement(0, G4ThreeVector(xOffset, yOffset, zOffset),
		            opticalPad_log, name.str(), labWorld_log,
			    false, counter, true); // Turn off the on-the-fly overlap check	    
	                //Then place the PMT
                        xOffset = LxPMT/2. + Lx/2. + opticalPadThickness; // y-z offsets are same
		        name.str("");
                        name << "PMT9302B_" << counter;	
		        // Now place the physical volume of the PMT
                        new G4PVPlacement(rotPMT, G4ThreeVector(xOffset, yOffset, zOffset),
                            pmt9302B->GetMainLogicalVolume(), name.str(), labWorld_log,
                            false, counter, true); // Turn off the on-the-fly overlap check	    
	                //Then place the PMT endcap
                    	xOffset = LxPMTEndCap/2. + Lx/2 + LxPMT + opticalPadThickness; // y-z offsets are same
		        name.str("");
                    	name << "PMTEndcap9302B_" << counter;	
		    	// Now place the physical volume of the PMT endcap
                    	new G4PVPlacement(rotPMT, G4ThreeVector(xOffset, yOffset, zOffset),
                            pmtEndCap9302B->GetMainLogicalVolume(), name.str(), labWorld_log,
                            false, counter, true); // Turn off the on-the-fly overlap check	    
		    }
	        }
	        else {
                    // In this case, the scintillator faces -x and PMT faces +x direction
                    // Now place the physical volume of the individual module
                    // ROTATE the scintillator modules
                    xOffset = 0.;
                    name.str("");
                    name << "ScintillatorSuperModule_" << counter;	
		    // Rotate the scintillator
                    // Now place the physical volume of the individual module
                    new G4PVPlacement(rotScint, G4ThreeVector(xOffset, yOffset, zOffset),
                        scintSuperModule->GetMainLogicalVolume(), name.str(), labWorld_log,
                        false, counter, true); // Turn off the on-the-fly overlap check
		    if (assemblePMTArray){
		        //Place the optical pad
                        xOffset = -Lx/2. - opticalPadThickness/2.; // y-z offsets are same
                        name.str("");
                        name <<"OpticalPad_" << counter;
                        // Optical pad physical volume
//                      new G4PVPlacement(rotPMTv2, G4ThreeVector(xOffset, yOffset, zOffset),
                        new G4PVPlacement(0, G4ThreeVector(xOffset, yOffset, zOffset),
                            opticalPad_log, name.str(), labWorld_log,
                            false, counter, true); // Turn off the on-the-fly overlap check
                        //Then place the PMT
                        xOffset = -LxPMT/2. - Lx/2. - opticalPadThickness; // y-z offsets are same
                        name.str("");
                        name << "PMT9302B_" << counter;
                        // Now place the physical volume of the PMT
		        // We have a different rotation for PMTs
                        new G4PVPlacement(rotPMTv2, G4ThreeVector(xOffset, yOffset, zOffset),
                            pmt9302B->GetMainLogicalVolume(), name.str(), labWorld_log,
                            false, counter, true); // Turn off the on-the-fly overlap check
                        //Then place the PMT endcap
                        xOffset = -LxPMTEndCap/2. - Lx/2. - LxPMT - opticalPadThickness; // y-z offsets are same
                        name.str("");
                        name << "PMTEndcap9302B_" << counter;
                        // Now place the physical volume of the PMT endcap
		        // We have a different rotation for PMTs
                        new G4PVPlacement(rotPMTv2, G4ThreeVector(xOffset, yOffset, zOffset),
                            pmtEndCap9302B->GetMainLogicalVolume(), name.str(), labWorld_log,
                            false, counter, true); // Turn off the on-the-fly overlap check
                    }
	        }
	        // Don't forget the counter
	        counter++;
            }
        }
    }	

    G4cout <<"Total number of scintillator supermodule+PMT pairs is " << counter << G4endl;

    if(shieldingOn)
        new G4PVPlacement(0, G4ThreeVector(0, 0, 0),
                   shielding->GetMainLogicalVolume(), "Shielding", labWorld_log,
                   false, 0, true); // Turn off the on-the-fly overlap check

    if(BGODetectorOn){        
        G4RotationMatrix* BGORotation=new G4RotationMatrix();
        BGORotation->rotateX(BGORotateX);
        BGORotation->rotateY(BGORotateY);

        new G4PVPlacement(BGORotation,BGOposition,
                   BGO->GetMainLogicalVolume(), "BGOdetectorAirGap", labWorld_log,
                   false, 0, true);
    }

     if (LabWallsOn){        
        new G4PVPlacement(0, LabWallPosition,
            LabWalls->GetMainLogicalVolume(), "LabWall", labWorld_log,
            false, 0, true);
    }
    
    if(gammaSourceOn){
/*
        // This snippet is for the circular Na22 disk source
        G4Tubs* gammaDiskSource_solid = new G4Tubs("gammaDiskSource_solid",
        0 * mm,
        25.*mm / 2.,
        3.*mm / 2,
        0. * deg, 360. * deg);	    
*/
	// Cs137 alike source is mainly a plexiglass box    
        G4Box* gammaDiskSource_solid = new G4Box("gammaDiskSource_solid",
	1.*cm/2,
	1.5*mm/2,
	2.2 *cm/2);
	    
        gammaSourceLogicalVolume = new G4LogicalVolume(gammaDiskSource_solid,
        ptrMaterials->GetMaterial("Plexiglass"),
        "GammaDiskSourceLogical");

        // Define a cylindrical active center
        G4Tubs* sourceCenter_solid = new G4Tubs("sourceCenter_solid",
        0.*mm,
        1*mm/2.,
        1*mm/2.,
	0. * deg, 360. * deg);

	gammaSourceCenterLogicalVolume = new G4LogicalVolume(sourceCenter_solid,
        ptrMaterials->GetMaterial("Plexiglass"),
        "GammaDiskSourceCenterLogical");

	new G4PVPlacement(0, G4ThreeVector(0, 0, 0), gammaSourceCenterLogicalVolume,
			"GammaSourceCenter", gammaSourceLogicalVolume, false, 0, true);

	// Use this default y-offset only for single module calibration
	// Otherwise, set the y-offset via a pre-run macro command
	if (nSuperModulesY == 1){
//        gammaSourcePositionY = (nSuperModulesY*Ly+(nSuperModulesY-1)*airGapBetweenSuperModulesY+3.*mm)/2.; // Na22
            gammaSourcePositionY = (nSuperModulesY*Ly+(nSuperModulesY-1)*airGapBetweenSuperModulesY+1.5*mm)/2.; // Cs137
        }
/*	
        // This part is needed for the circular Na22 source
        // Define second rotation for the PMTs
        G4RotationMatrix *rotGammaSource = new G4RotationMatrix();
        rotGammaSource->rotateX(90. * deg);
*/
//	new G4PVPlacement(rotGammaSource, G4ThreeVector(gammaSourcePositionX, gammaSourcePositionY, gammaSourcePositionZ), // Na22
	new G4PVPlacement(0, G4ThreeVector(gammaSourcePositionX, gammaSourcePositionY, gammaSourcePositionZ), // Cs137
                   gammaSourceLogicalVolume, "GammaDiskSource", labWorld_log,
                   false, 0, true); // Turn off the on-the-fly overlap check
    }

    if (AmBeSourceOn){
    //    G4double AmBeHeight=15*cm;
        G4double AmBeHeight=5.4*cm;
    //    G4double AmBeDia=17.4*mm;
    //    G4double AmBeDia=7.8*cm;
        G4double AmBeDia=2.8*cm;
    //    G4double AmBeWallThick=1.6*mm;
        G4double AmBeWallThick=0.16*cm;
        G4double AmBeRodTipHeight=7*cm;
        G4double AmBeRodBottomHeight=19*cm;
        G4double AmBeRodHeight=48.5*cm;
    //    G4double AmBeRodStickDia=5.1*cm;
        G4double AmBeRodStickDia=2*cm;

        G4Tubs*AmBeMainSolid_1=new G4Tubs("AmBeMainSolid_1",
            0.*mm,AmBeDia/2.,(AmBeHeight+AmBeRodBottomHeight)/2,0. * deg, 360. * deg);

        G4Tubs*AmBeMainSolid_2=new G4Tubs("AmBeMainSolid_2",
            0.*mm,AmBeRodStickDia/2,(AmBeRodHeight-AmBeRodBottomHeight)/2,0. * deg, 360. * deg);

        G4UnionSolid* AmBeMain_solid=new G4UnionSolid("AmBeMain_solid",
            AmBeMainSolid_1,AmBeMainSolid_2, 0, G4ThreeVector(0.,0.,AmBeHeight/2+AmBeRodHeight/2));

        AmBeMainLogicalVolume=new G4LogicalVolume(AmBeMain_solid,
            ptrMaterials->GetMaterial("Vacuum"),"AmBeMainLogical");

        AmBeMainLogicalVolume->SetVisAttributes(G4VisAttributes::GetInvisible());

        G4Tubs*AmBeSolid_1=new G4Tubs("AmBeSolid_1",
            0.*mm,AmBeDia/2.,(AmBeHeight+AmBeRodTipHeight)/2.,0. * deg, 360. * deg);

        G4Tubs*AmBeSolid_2=new G4Tubs("AmBeSolid_2",
            0.*mm,AmBeDia/2.-AmBeWallThick,AmBeHeight/2.-AmBeWallThick,0. * deg, 360. * deg);
        
        G4Tubs*AmBeSolid_3=new G4Tubs("AmBeSolid_3",
            0.*mm,AmBeDia/2.-AmBeWallThick,AmBeHeight/2.-AmBeWallThick,0. * deg, 360. * deg);

        G4SubtractionSolid*AmBeCapsula_solid=new G4SubtractionSolid("AmBeCapsula_solid",
            AmBeSolid_1,AmBeSolid_2, 0, G4ThreeVector(0.,0.,-AmBeRodTipHeight/2));

        G4RotationMatrix* AmBeRotation=new G4RotationMatrix();
        AmBeRotation->rotateX(AmBeRotateX);
        AmBeRotation->rotateY(AmBeRotateY);

        AmBeHousingLogicalVolume=new G4LogicalVolume(AmBeCapsula_solid,
            ptrMaterials->GetMaterial("Steel"),"AmBeHousingLogical");

        AmBeHousingLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("White"));

        new G4PVPlacement(0,G4ThreeVector(0,0,AmBeRodTipHeight/2-AmBeRodBottomHeight/2),
            AmBeHousingLogicalVolume, "AmBeSteelHousing", AmBeMainLogicalVolume,
            false, 0, true);

        AmBeSourceLogicalVolume=new G4LogicalVolume(AmBeSolid_3,
            ptrMaterials->GetMaterial("Beryllium"),"AmBeSourceLogical");

        AmBeSourceLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Green"));

        new G4PVPlacement(0,G4ThreeVector(0,0,-AmBeRodBottomHeight/2),
            AmBeSourceLogicalVolume, "AmBeSource", AmBeMainLogicalVolume,
            false, 0, true);

        G4Tubs*AmBeRodSolid_1=new G4Tubs("AmBeRodSolid_1",
            0.*mm,AmBeDia/2.,(AmBeRodBottomHeight-AmBeRodTipHeight)/2.,0. * deg, 360. * deg);

        G4Tubs*AmBeRodSolid_2=new G4Tubs("AmBeRodSolid_2",
            0.*mm,AmBeRodStickDia/2,(AmBeRodHeight-AmBeRodBottomHeight)/2,0. * deg, 360. * deg);

        G4UnionSolid* AmBeRod_solid=new G4UnionSolid("AmBeRod_solid",
            AmBeRodSolid_1,AmBeRodSolid_2, 0, G4ThreeVector(0.,0.,-AmBeRodTipHeight/2+AmBeRodHeight/2));

        AmBeRodLogicalVolume=new G4LogicalVolume(AmBeRod_solid,
            ptrMaterials->GetMaterial("Polyethylene"),"AmBeRodLogical");
        
        AmBeRodLogicalVolume->SetVisAttributes(ptrMaterials->GetVisAttributes("Blue"));

        new G4PVPlacement(0,G4ThreeVector(0,0,AmBeHeight/2+AmBeRodTipHeight/2),
            AmBeRodLogicalVolume, "AmBePlsticRod", AmBeMainLogicalVolume,
            false, 0, true);
        
        new G4PVPlacement(AmBeRotation,AmBePosition,
            AmBeMainLogicalVolume, "AmBeSourceAirGap", labWorld_log,
            false, 0, true);
        
    }


    if (checkOverlap) ThoroughOverlapCheck(); // Perform thorough overlap checks here
    return labWorld_phys;

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          ThoroughOverlapCheck()
//------++++++------++++++------++++++------++++++------++++++------++++++------

// A deeper overlap check between physical volumes, based on SecondOverlapCheck()
// function in Darwin source code
void LNGSNeutronDetectorConstruction::ThoroughOverlapCheck()
{

    G4PhysicalVolumeStore* thePVStore = G4PhysicalVolumeStore::GetInstance();
    G4cout << "****************DEEP OVERLAP CHECK HAS BEGUN***************" << G4endl;

    G4cout << thePVStore->size() << " physical volumes are defined" << G4endl;
    // Loop through all the physical volumes and check overlaps
    for (size_t i=0; i<thePVStore->size();i++)
        (*thePVStore)[i]->CheckOverlaps(50000);
    G4cout << "****************DEEP OVERLAP CHECK HAS ENDED***************" << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetScintBarLengthX()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorConstruction::SetScintBarLengthX(G4double val)
{
    scintBarX = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetScintBarLengthY()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorConstruction::SetScintBarLengthY(G4double val)
{
    scintBarY = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetScintBarLengthZ()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorConstruction::SetScintBarLengthZ(G4double val)
{
    scintBarZ = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetGdThickness()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorConstruction::SetGdThickness(G4double val)
{
    thicknessGd = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetReflectorThickness()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorConstruction::SetReflectorThickness(G4double val)
{
    thicknessReflector = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetNumberOfModulesY()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the y-dimension of the pixels in the supermodule
void LNGSNeutronDetectorConstruction::SetNumberOfModulesY(G4int val)
{
    nModulesY = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetNumberOfModulesZ()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the z-dimension of the pixels in the supermodule
void LNGSNeutronDetectorConstruction::SetNumberOfModulesZ(G4int val)
{
    nModulesZ = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetNumberOfSuperModulesY()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the y-dimension of the supermodule array
void LNGSNeutronDetectorConstruction::SetNumberOfSuperModulesY(G4int val)
{
    nSuperModulesY = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetNumberOfSuperModulesZ()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the z-dimension of the supermodule
void LNGSNeutronDetectorConstruction::SetNumberOfSuperModulesZ(G4int val)
{
    nSuperModulesZ = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetAirGapBetweenSuperModulesY()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the air gap between the supermodules along y-axis
void LNGSNeutronDetectorConstruction::SetAirGapBetweenSuperModulesY(G4double val)
{
    airGapBetweenSuperModulesY = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetAirGapBetweenSuperModulesZ()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the air gap between the supermodules along z-axis
void LNGSNeutronDetectorConstruction::SetAirGapBetweenSuperModulesZ(G4double val)
{
    airGapBetweenSuperModulesZ = val;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetScintillatorAbsLength()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the absorption length for the plastic scintillator
void LNGSNeutronDetectorConstruction::SetScintillatorAbsLength(G4double val)
{
    ptrMaterials->SetPVTAbsorptionLength(val);
}	

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetESRReflectivity()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the reflectivity for the ESR reflectivity
void LNGSNeutronDetectorConstruction::SetESRReflectivity(G4double val)
{
    ptrMaterials->SetESRReflectivity(val);	
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetESRSigmaAlpha()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the roughness of the specular reflector (in other words, angular resolution of lobe reflection)
void LNGSNeutronDetectorConstruction::SetESRSigmaAlpha(G4double val)
{
    // val is in radians and should be between 0 and pi/2.	
    sigmaAlpha = val;
    G4cout << "LNGSNeutronDetectorMaterials::Setting the ESR sigma alpha to " << val << " rad" << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetShielding()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Deciding whether the shielding is on/off
void LNGSNeutronDetectorConstruction::SetShielding(G4bool val)
{
    shieldingOn = val;
    G4cout << "LNGSNeutronDetectorMaterials::Shielding option is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetShieldingBottomOnly()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Deciding whether the is only on the bottom of ALMOND (on/off)
void LNGSNeutronDetectorConstruction::SetShieldingBottomOnly(G4bool val)
{
    shieldingBottomOnlyOn = val;
    G4cout << "LNGSNeutronDetectorMaterials::Shielding option is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetShieldingThickness()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the thickness of the shielding
void LNGSNeutronDetectorConstruction::SetShieldingThickness(G4double val)
{
    shieldingThickness = val;
    G4cout << "LNGSNeutronDetectorMaterials::Shielding thickness is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetShieldingMaterial()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the material of the shielding
void LNGSNeutronDetectorConstruction::SetShieldingMaterial(G4String val)
{
    shieldingMaterial = val;
    G4cout << "LNGSNeutronDetectorMaterials::Shielding material is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetOpticalPadThickness()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the thickness of the optical pad
void LNGSNeutronDetectorConstruction::SetOpticalPadThickness(G4double val)
{
    opticalPadThickness = val;
    G4cout << "LNGSNeutronDetectorConstruction::Optical pad thickness is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetOpticalPadRefIndex()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the refractive index of the optical pad
void LNGSNeutronDetectorConstruction::SetOpticalPadRefIndex(G4double val)
{
    ptrMaterials->SetSiliconeRubberRIndex(val);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetOpticalPadAbsLength()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the absorption length of the optical pad
void LNGSNeutronDetectorConstruction::SetOpticalPadAbsLength(G4double val)
{
    ptrMaterials->SetSiliconeRubberAbsorptionLength(val);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          ResetPVTScintillationYield()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Rescaling the PVT scintillation yield
void LNGSNeutronDetectorConstruction::ResetPVTScintillationYield(G4double val)
{
    ptrMaterials->RescalePVTScintillationYield(val);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetGammaSourcePositionX()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Set the x-position of the gamma source
void LNGSNeutronDetectorConstruction::SetGammaSourcePositionX(G4double val)
{
    gammaSourcePositionX = val;
    G4cout << "LNGSNeutronDetectorConstruction::Gamma source disk x-offset is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetGammaSourcePositionY()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Set the y-position of the gamma source
void LNGSNeutronDetectorConstruction::SetGammaSourcePositionY(G4double val)
{
    gammaSourcePositionY = val;
    G4cout << "LNGSNeutronDetectorConstruction::Gamma source disk y-offset is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetGammaSourcePositionZ()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Set the z-position of the gamma source
void LNGSNeutronDetectorConstruction::SetGammaSourcePositionZ(G4double val)
{
    gammaSourcePositionZ = val;
    G4cout << "LNGSNeutronDetectorConstruction::Gamma source disk z-offset is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetGammaSource()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Deciding whether the gamma source is on/off
void LNGSNeutronDetectorConstruction::SetGammaSource(G4bool val)
{
    gammaSourceOn = val;
    G4cout << "LNGSNeutronDetectorConstruction::Gamma source option is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetPVTElectronBirksConstant()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Setting the electron Birks' constant for the plastic scintillator
void LNGSNeutronDetectorConstruction::SetPVTElectronBirksConstant(G4double val)
{
    ptrMaterials->SetPVTElectronBirksConstant(val);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetBGO()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorConstruction::SetBGO(G4bool val)
{
    BGODetectorOn = val;
    G4cout << "LNGSNeutronDetectorConstruction::BGODetectorOn option is set to " << val << G4endl;
}

void LNGSNeutronDetectorConstruction::SetBGOposition(G4ThreeVector val)
{
    BGOposition = val;
    G4cout << "LNGSNeutronDetectorConstruction::BGOposition is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetAmBe()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorConstruction::SetAmBeSource(G4bool val)
{
    AmBeSourceOn = val;
    G4cout << "LNGSNeutronDetectorConstruction::AmBeSourceOn option is set to " << val << G4endl;
}

void LNGSNeutronDetectorConstruction::SetAmBePosition(G4ThreeVector val)
{
    AmBePosition = val;
    G4cout << "LNGSNeutronDetectorConstruction::AmBePosition is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetLabWallPosition()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorConstruction::SetLabWallPosition(G4ThreeVector val)
{
    LabWallPosition = val;
    G4cout << "LNGSNeutronDetectorConstruction::LabWallPosition is set to " << val << G4endl;
}

void LNGSNeutronDetectorConstruction::SetLabDimentions(G4ThreeVector val)
{
    LabDimentions = val;
    G4cout << "LNGSNeutronDetectorConstruction::LabDimentions is set to " << val << G4endl;
}

void LNGSNeutronDetectorConstruction::SetLabWallThickness(G4double val)
{
    LabWallThickness = val;
    G4cout << "LNGSNeutronDetectorConstruction::LabWallThickness is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetTOF()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorConstruction::SetTOFSetup(G4bool val)
{
    TOFSetupOn = val;
    G4cout << "LNGSNeutronDetectorConstruction::TOFSetupOn option is set to " << val << G4endl;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                          SetTOFParaffinBox()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorConstruction::SetTOFParaffinBox(G4bool val)
{
    TOFParaffinBoxOn = val;
    G4cout << "LNGSNeutronDetectorConstruction::TOFParaffinBoxOn option is set to " << val << G4endl;
}
