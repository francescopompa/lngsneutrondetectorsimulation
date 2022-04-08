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
*/
////////////////////////////////////////////////////////////////////////////////

//Many useful headers are included previously in the scintillator super module class.
//No need to re-include them here, unless the compiler complains about it.

#include "LNGSNeutronDetectorConstruction.hh"

#include "G4Box.hh"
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
    detectorConfig="Checkers"; // Other option is "Diamond"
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
    if (detectorConfig == "Diamond") rotScint->rotateX(45. * deg);
    else rotScint->rotateZ(180. * deg); // Checkers case

    //PMT Instance
    pmt6091 = new LNGSNeutronDetectorPMTR6091();
    diaPMT = pmt6091->GetPMTOuterDiameter();
    LxPMT = pmt6091->GetPMTHeight();

    // Now define the rotation of the PMTs
    G4RotationMatrix *rotPMT = new G4RotationMatrix();
    rotPMT->rotateY(90. * deg);

    // Define second rotation for the PMTs
    G4RotationMatrix *rotPMTv2 = new G4RotationMatrix();
    rotPMTv2->rotateY(270. * deg);

    for (G4int i=1; i<=nSuperModulesZ; i++){
        // The nY x nZ scintillator array lies on y-z plane
        // The enumeration starts from 1st row on the
	// positive z-axis. The module number increases 
	// from left to right and from top to bottom.
        // The whole array is symmetric around x-axis.
        for (G4int j=1; j<=nSuperModulesY; j++){
	
            if (detectorConfig=="Diamond"){
	    	// The PMT diameter sets y-z offsets.
	    	// The x-offsets are determined separately by the scintillator bar/PMT lengths.
	    
		//Place the scintillator bars first	
    	    	zOffset = static_cast<double>(nSuperModulesZ-2*i+1)*(diaPMT+airGapBetweenSuperModulesZ)*0.5;
	    	yOffset = static_cast<double>(-nSuperModulesY+2*j-1)*(diaPMT+airGapBetweenSuperModulesY)*0.5;
                // For this configuration, x=0 at the middle of the scintillator if there are no PMTs
		// If the PMT array is in place, x=0 is where PMT and scintillator faces meet.
		if (assemblePMTArray) xOffset = -Lx/2.;
	    	else xOffset = 0.;
	    	name.str("");
            	name << "ScintillatorSuperModule_" << counter;
	    	// Now place the physical volume of the individual module
	    	new G4PVPlacement(rotScint, G4ThreeVector(xOffset, yOffset, zOffset),
	            scintSuperModule->GetMainLogicalVolume(), name.str(), labWorld_log,
	            false, counter, true); // Turn off the on-the-fly overlap check
         
	    	if (assemblePMTArray){
	       	    //Then place the PMT
	    	    xOffset = LxPMT/2.; // y-z offsets are same
	    	    name.str("");
            	    name << "PMTR6091_" << counter;
	    	    // Now place the physical volume of the individual module
            	    new G4PVPlacement(rotPMT, G4ThreeVector(xOffset, yOffset, zOffset),
                        pmt6091->GetMainLogicalVolume(), name.str(), labWorld_log,
                        false, counter, true); // Turn off the on-the-fly overlap check
            	}
	    }
	    else { // Checkers configuration
	        //The y-z offsets are determined by the bar size and air gap dimensions
		// The z-air gap must be set to 1 cm in the macro
                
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
			//Then place the PMT
                        xOffset = LxPMT/2. + Lx/2.; // y-z offsets are same
		        name.str("");
                        name << "PMTR6091_" << counter;	
		        // Now place the physical volume of the PMT
                        new G4PVPlacement(rotPMT, G4ThreeVector(xOffset, yOffset, zOffset),
                            pmt6091->GetMainLogicalVolume(), name.str(), labWorld_log,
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
                        //Then place the PMT
                        xOffset = -LxPMT/2. - Lx/2.; // y-z offsets are same
                        name.str("");
                        name << "PMTR6091_" << counter;
                        // Now place the physical volume of the PMT
			// We have a different rotation for PMTs
                        new G4PVPlacement(rotPMTv2, G4ThreeVector(xOffset, yOffset, zOffset),
                            pmt6091->GetMainLogicalVolume(), name.str(), labWorld_log,
                            false, counter, true); // Turn off the on-the-fly overlap check
                    }
		}

	    }

	    // Don't forget the counter
	    counter++;
        }
    }

    G4cout <<"Total number of scintillator supermodule+PMT pairs is " << counter << G4endl;
    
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
//                        SetDetectorConfiguration()
//------++++++------++++++------++++++------++++++------++++++------++++++------
// Switching between "Diamond" and "Checkers" type detector geometry
void LNGSNeutronDetectorConstruction::SetDetectorConfiguration(G4String val)
{
    G4cout <<"Detector type entered = " << val << G4endl;	
    if (!(val == "Diamond" || val == "Checkers")){
        G4String msg = "Unknown configuration type : " + val + " Choose between Diamond and Checkers." ;
        G4Exception("LNGSNeutronDetectorConstruction::SetDetectorConfiguration()","DetectorConfiguration",FatalException,msg);	    
    }
    else detectorConfig = val;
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
