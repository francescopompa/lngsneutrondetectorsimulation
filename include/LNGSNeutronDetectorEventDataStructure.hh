#ifndef LNGSNeutronDetectorEventDataStructure_HH
#define LNGSNeutronDetectorEventDataStructure_HH 1

#include <string>
#include <vector>
#include <globals.hh>

using std::string;
using std::vector;

class LNGSNeutronDetectorEventDataStructure
{

    public:
        LNGSNeutronDetectorEventDataStructure();
	~LNGSNeutronDetectorEventDataStructure();

    public:
        void Clear(); // To clear up all the vector

    public:
	
        int eventNumber; // Self-explanatory
//	int totalNumberOfEvents; // # of events per run
//	int runID; // run ID assigned by G4

	// Scintillator
	int numberOfScintSteps;
	vector<string> *hitParticleName;
	vector<string> *hitProcessName;
        vector<string> *hitCreatorProcessName;
	vector<string> *hitVolumeName;
	vector<float> *hitPositionX_mm;
        vector<float> *hitPositionY_mm;
        vector<float> *hitPositionZ_mm;
        vector<float> *hitTime_ns;
        vector<float> *hitEnergyDeposit_keV;
	vector<float> *hitEnergyDepositBirksCorrected_keV;
        vector<float> *hitEnergyKinetic_keV;
	vector<int> *hitModuleNumber;
	vector<int> *hitSuperModuleNumber;
	vector<int> *hitTrackID;
	vector<int> *hitParentID;

        // PMT
	int numberOfPmtHits;
	vector<float> *hitPmtTime_ns;
	vector<float> *hitPmtEnergy_eV;
	vector<int> *hitPmtNumber;
	vector<float> *hitPmtWavelength_nm;
	vector<int> *hitPmtPhe;
	vector<int> *hitPmtParentID;

        // Shielding
        int numberOfShieldingSteps;
        vector<string> *hitShieldingParticleName;
        vector<string> *hitShieldingProcessName;
        vector<string> *hitShieldingCreatorProcessName;
//        vector<string> *hitShieldingVolumeName;
        vector<float> *hitShieldingTime_ns;
        vector<float> *hitShieldingEnergyDeposit_keV;
        vector<float> *hitShieldingEnergyKinetic_keV;
        vector<int> *hitShieldingTrackID;
        vector<int> *hitShieldingParentID;
        
        // AmB Shielding
        int numberOfAmBShieldingSteps;
        vector<string> *hitAmBShieldingParticleName;
        vector<string> *hitAmBShieldingProcessName;
        vector<string> *hitAmBShieldingCreatorProcessName;
//        vector<string> *hitShieldingVolumeName;
        vector<float> *hitAmBShieldingTime_ns;
        vector<float> *hitAmBShieldingEnergyDeposit_keV;
        vector<float> *hitAmBShieldingEnergyKinetic_keV;
        vector<int> *hitAmBShieldingTrackID;
        vector<int> *hitAmBShieldingParentID;

	// BGO
        int numberOfBGOSteps;
        vector<string> *hitBGOParticleName;
        vector<string> *hitBGOProcessName;
        vector<string> *hitBGOCreatorProcessName;
        vector<float> *hitBGOTime_ns;
        vector<float> *hitBGOEnergyDeposit_keV;
        vector<float> *hitBGOEnergyKinetic_keV;
        vector<int> *hitBGOTrackID;
        vector<int> *hitBGOParentID;

        // LabWalls
        int numberOfLabWallsSteps;
        vector<string> *hitLabWallsParticleName;
        vector<string> *hitLabWallsProcessName;
        vector<string> *hitLabWallsCreatorProcessName;
        vector<float> *hitLabWallsTime_ns;
        vector<float> *hitLabWallsEnergyDeposit_keV;
        vector<float> *hitLabWallsEnergyKinetic_keV;
        vector<int> *hitLabWallsTrackID;
        vector<int> *hitLabWallsParentID;

        // Primary particle information
	int numberOfPrimaries;
        vector<string> *primaryParticleName;
        vector<string> *primaryVolumeName;
	vector<float> *primaryTime_ns;
	vector<float> *primaryEnergy_keV;
	vector<float> *primaryPositionX_mm;
	vector<float> *primaryPositionY_mm;
	vector<float> *primaryPositionZ_mm;
	vector<float> *primaryDirectionX;
	vector<float> *primaryDirectionY;
	vector<float> *primaryDirectionZ;

        // LCE map hits
	int numberOfLCEHits;
	vector<int> *hitLCESuperModuleNumber;
	vector<int> *hitLCEParentID;
//	vector<float> *hitLCEWavelength_nm; // This array breaks everything and causes seg fault. Get back to this later if you will.
	vector<int> *hitLCEPhe;

};
#endif
