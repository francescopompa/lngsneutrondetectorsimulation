///////////////////////////////////////////////////////////////////////////////
/*
This Geant4 ROOT ouput formatting class is basedn on Darwin simulations.
This class hosts the reduced quantities inferred from G4 hits.
Later these quantities will be called by Analysis Manager class, which will
save them to a ROOT file on event-by-event basis.
Eventually, this event tree will contain hit information not only from
scintillator modules but also from PMTs.
********************************************************************************
Change Log
    Sep-16-2021 - Initial submission
    Oct-25-2021 - Primary particle and module number (with hits) added
    Oct-26-2021 - TrackID and ParentID information added
    Dec-3-2021  - Supermodule number added
    Jan-17-2022 - Basic PMT hit information added
    Mar-14-2022 - Wavelength and quantum efficiency info added to the PMT hit
    Apr-8-2022 - Parent ID information added
    Apr-21-2022 - Shielding hit information added
    		  Volume name in the shielding hit removed, since it is redundant
    Feb-13-2024 - Birks-corrected energy information added		  
    Feb-23-2024 - LCE map hits now added
    Sep-27-2024 - BGO and Lab Wall hits added    
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorEventDataStructure.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        LNGSNeutronDetectorEventDataStructure()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorEventDataStructure::LNGSNeutronDetectorEventDataStructure()
{

    // Event Information
    eventNumber=0;	

    // Scintillator hit information	
    numberOfScintSteps=0;
    hitParticleName = new vector<string>;
    hitVolumeName = new vector<string>;
    hitProcessName = new vector<string>;
    hitCreatorProcessName = new vector<string>;
    hitTime_ns = new vector<float>; 
    hitEnergyDeposit_keV = new vector<float>;
    hitEnergyDepositBirksCorrected_keV = new vector<float>;
    hitEnergyKinetic_keV = new vector<float>;
    hitModuleNumber = new vector<int>;
    hitSuperModuleNumber = new vector<int>;
    hitTrackID = new vector<int>;
    hitParentID = new vector<int>;
    // Usually the position information are not saved
    // still  need to initialize
    // in order to avoid seg-fault error
    hitPositionX_mm = new vector<float>;
    hitPositionY_mm = new vector<float>;
    hitPositionZ_mm = new vector<float>;

    // PMT hit information
    numberOfPmtHits=0;
    hitPmtTime_ns = new vector<float>;
    hitPmtEnergy_eV = new vector<float>;
    hitPmtNumber = new vector<int>;
    hitPmtWavelength_nm = new vector<float>;
    hitPmtPhe = new vector<int>;
    hitPmtParentID = new vector<int>;

    // Shielding hit information
    numberOfShieldingSteps=0;
    hitShieldingParticleName = new vector<string>;
//    hitShieldingVolumeName = new vector<string>;
    hitShieldingProcessName = new vector<string>;
    hitShieldingCreatorProcessName = new vector<string>;
    hitShieldingTime_ns = new vector<float>;
    hitShieldingEnergyDeposit_keV = new vector<float>;
    hitShieldingEnergyKinetic_keV = new vector<float>;
    hitShieldingTrackID = new vector<int>;
    hitShieldingParentID = new vector<int>;  
    
    // AmB Shielding hit information
    numberOfAmBShieldingSteps=0;
    hitAmBShieldingParticleName = new vector<string>;
//    hitShieldingVolumeName = new vector<string>;
    hitAmBShieldingProcessName = new vector<string>;
    hitAmBShieldingCreatorProcessName = new vector<string>;
    hitAmBShieldingTime_ns = new vector<float>;
    hitAmBShieldingEnergyDeposit_keV = new vector<float>;
    hitAmBShieldingEnergyKinetic_keV = new vector<float>;
    hitAmBShieldingTrackID = new vector<int>;
    hitAmBShieldingParentID = new vector<int>;  

    // BGO hit information
    numberOfBGOSteps=0;
    hitBGOParticleName = new vector<string>;
    hitBGOProcessName = new vector<string>;
    hitBGOCreatorProcessName = new vector<string>;
    hitBGOTime_ns = new vector<float>;
    hitBGOEnergyDeposit_keV = new vector<float>;
    hitBGOEnergyKinetic_keV = new vector<float>;
    hitBGOTrackID = new vector<int>;
    hitBGOParentID = new vector<int>;    

    // LabWalls hit information
    numberOfLabWallsSteps=0;
    hitLabWallsParticleName = new vector<string>;
    hitLabWallsProcessName = new vector<string>;
    hitLabWallsCreatorProcessName = new vector<string>;
    hitLabWallsTime_ns = new vector<float>;
    hitLabWallsEnergyDeposit_keV = new vector<float>;
    hitLabWallsEnergyKinetic_keV = new vector<float>;
    hitLabWallsTrackID = new vector<int>;
    hitLabWallsParentID = new vector<int>;  

    //Primary information
    numberOfPrimaries=0;
    primaryParticleName = new vector<string>;
    primaryVolumeName = new vector<string>;
    primaryTime_ns = new vector<float>;
    primaryEnergy_keV = new vector<float>;
    primaryPositionX_mm = new vector<float>;
    primaryPositionY_mm = new vector<float>;
    primaryPositionZ_mm = new vector<float>;
    primaryDirectionX = new vector<float>;
    primaryDirectionY = new vector<float>;
    primaryDirectionZ = new vector<float>;

    // LCE map hits
    numberOfLCEHits=0;
    hitLCESuperModuleNumber = new vector<int>;
    hitLCEParentID = new vector<int>;
//    hitLCEWavelength_nm = new vector<float>;
    hitLCEPhe = new vector<int>;

}


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorEventDataStructure()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorEventDataStructure::~LNGSNeutronDetectorEventDataStructure()
{

    delete hitParticleName;
    delete hitVolumeName;
    delete hitProcessName;
    delete hitCreatorProcessName;
    delete hitTime_ns;
    delete hitEnergyDeposit_keV;
    delete hitEnergyKinetic_keV;
    delete hitEnergyDepositBirksCorrected_keV;
    delete hitModuleNumber;
    delete hitSuperModuleNumber;
    delete hitTrackID;
    delete hitParentID;
    delete hitPositionX_mm;
    delete hitPositionY_mm;
    delete hitPositionZ_mm;

    delete hitPmtTime_ns;
    delete hitPmtEnergy_eV;
    delete hitPmtNumber;
    delete hitPmtWavelength_nm;
    delete hitPmtPhe;
    delete hitPmtParentID;

    delete hitShieldingParticleName;
//    delete hitShieldingVolumeName;
    delete hitShieldingProcessName;
    delete hitShieldingCreatorProcessName;
    delete hitShieldingTime_ns;
    delete hitShieldingEnergyDeposit_keV;
    delete hitShieldingEnergyKinetic_keV;
    delete hitShieldingTrackID;
    delete hitShieldingParentID;

    delete hitAmBShieldingParticleName;
//    delete hitShieldingVolumeName;
    delete hitAmBShieldingProcessName;
    delete hitAmBShieldingCreatorProcessName;
    delete hitAmBShieldingTime_ns;
    delete hitAmBShieldingEnergyDeposit_keV;
    delete hitAmBShieldingEnergyKinetic_keV;
    delete hitAmBShieldingTrackID;
    delete hitAmBShieldingParentID;

    delete hitBGOParticleName;
    delete hitBGOProcessName;
    delete hitBGOCreatorProcessName;
    delete hitBGOTime_ns;
    delete hitBGOEnergyDeposit_keV;
    delete hitBGOEnergyKinetic_keV;
    delete hitBGOTrackID;
    delete hitBGOParentID;

    delete hitLabWallsParticleName;
    delete hitLabWallsProcessName;
    delete hitLabWallsCreatorProcessName;
    delete hitLabWallsTime_ns;
    delete hitLabWallsEnergyDeposit_keV;
    delete hitLabWallsEnergyKinetic_keV;
    delete hitLabWallsTrackID;
    delete hitLabWallsParentID;

    delete primaryParticleName;
    delete primaryVolumeName;
    delete primaryTime_ns;
    delete primaryEnergy_keV;
    delete primaryPositionX_mm;
    delete primaryPositionY_mm;
    delete primaryPositionZ_mm;
    delete primaryDirectionX;
    delete primaryDirectionY;
    delete primaryDirectionZ;

    delete hitLCESuperModuleNumber;
    delete hitLCEParentID;
//    delete hitLCEWavelength_nm;
    delete hitLCEPhe;

}


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        Clear()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorEventDataStructure::Clear()
{

    eventNumber=0;

    numberOfScintSteps=0;
    hitParticleName->clear();
    hitVolumeName->clear();
    hitProcessName->clear();
    hitCreatorProcessName->clear();
    hitTime_ns->clear();
    hitEnergyDeposit_keV->clear();
    hitEnergyDepositBirksCorrected_keV->clear();
    hitEnergyKinetic_keV->clear();
    hitModuleNumber->clear();
    hitSuperModuleNumber->clear();
    hitTrackID->clear();
    hitParentID->clear();
    hitPositionX_mm->clear();
    hitPositionY_mm->clear();
    hitPositionZ_mm->clear();

    numberOfPmtHits=0;
    hitPmtTime_ns->clear();
    hitPmtEnergy_eV->clear();
    hitPmtNumber->clear();
    hitPmtWavelength_nm->clear();
    hitPmtPhe->clear();
    hitPmtParentID->clear();

    numberOfShieldingSteps=0;
    hitShieldingParticleName->clear();
//    hitShieldingVolumeName->clear();
    hitShieldingProcessName->clear();
    hitShieldingCreatorProcessName->clear();
    hitShieldingTime_ns->clear();
    hitShieldingEnergyDeposit_keV->clear();
    hitShieldingEnergyKinetic_keV->clear();
    hitShieldingTrackID->clear();
    hitShieldingParentID->clear();

    numberOfAmBShieldingSteps=0;
    hitAmBShieldingParticleName->clear();
//    hitShieldingVolumeName->clear();
    hitAmBShieldingProcessName->clear();
    hitAmBShieldingCreatorProcessName->clear();
    hitAmBShieldingTime_ns->clear();
    hitAmBShieldingEnergyDeposit_keV->clear();
    hitAmBShieldingEnergyKinetic_keV->clear();
    hitAmBShieldingTrackID->clear();
    hitAmBShieldingParentID->clear();

    numberOfBGOSteps=0;
    hitBGOParticleName->clear();
    hitBGOProcessName->clear();
    hitBGOCreatorProcessName->clear();
    hitBGOTime_ns->clear();
    hitBGOEnergyDeposit_keV->clear();
    hitBGOEnergyKinetic_keV->clear();
    hitBGOTrackID->clear();
    hitBGOParentID->clear();

    numberOfLabWallsSteps=0;
    hitLabWallsParticleName->clear();
    hitLabWallsProcessName->clear();
    hitLabWallsCreatorProcessName->clear();
    hitLabWallsTime_ns->clear();
    hitLabWallsEnergyDeposit_keV->clear();
    hitLabWallsEnergyKinetic_keV->clear();
    hitLabWallsTrackID->clear();
    hitLabWallsParentID->clear();

    numberOfPrimaries=0;
    primaryParticleName->clear();
    primaryVolumeName->clear();
    primaryTime_ns->clear();
    primaryEnergy_keV->clear();
    primaryPositionX_mm->clear();
    primaryPositionY_mm->clear();
    primaryPositionZ_mm->clear();
    primaryDirectionX->clear();
    primaryDirectionY->clear();
    primaryDirectionZ->clear();

    numberOfLCEHits=0;
    hitLCESuperModuleNumber->clear();
    hitLCEParentID->clear();
//    hitLCEWavelength_nm->clear();
    hitLCEPhe->clear();
    
}

