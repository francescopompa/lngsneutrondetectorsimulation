#ifndef LNGSNeutronDetectorAnalysisManager_HH
#define LNGSNeutronDetectorAnalysisManager_HH 1

// 
// C++ Includes
//
#include <vector>
#include <string>
//
// ROOT Includes
//
#include "TROOT.h"
#include "TFile.h"
#include "TTree.h"
#include "TParameter.h"
#include "TDirectory.h"
#include "TMacro.h"
//
// Geant4 Includes and Class Forwarding
//
#include <globals.hh>
class G4Run;
class G4Event;
class G4Step;

//
// Project Includes and Class Forwarding
//
#include "LNGSNeutronDetectorAnalysisManagerBase.hh"
#include "LNGSNeutronDetectorAnalysisMessenger.hh"
class LNGSNeutronDetectorEventDataStructure;

class LNGSNeutronDetectorAnalysisManager  : public LNGSNeutronDetectorAnalysisManagerBase
{

    public:
        LNGSNeutronDetectorAnalysisManager();
	virtual ~LNGSNeutronDetectorAnalysisManager();

    public:
        virtual void BeginOfRun(const G4Run *pRun, G4long seed);
        virtual void EndOfRun(const G4Run *pRun);
        virtual void BeginOfEvent(const G4Event *pEvent);
        virtual void EndOfEvent(const G4Event *pEvent);
        virtual void Step(const G4Step *pStep);

    // The parameter editing functions accessed by AnalysisManagerMessenger	
    public:

	void SetOutputDir (const G4String& dir){
	    outputFileDir = dir;
	}

        void SetOutputFileName(const G4String& name){
	    outputFileName = name;
	}

    // Run parameters are set via functions below
    public:
    
        void SetNumberOfEvents (G4int nEvents) {numberOfEvents = nEvents;}	
        void SetSeedNumber (G4long runSeed) {seedNumber = runSeed;}
	void SaveEnergyDepositsOnly(G4bool save){saveNonZeroEnergyDepositsOnly = save;}
	void SavePositionInScintillator(G4bool save){savePositionInScintillator = save;}
        void SaveLCEMapHit(G4int superModule, G4int parentID, G4double wavelength, G4int pheNumber);
        void SaveLabWallHits(G4bool save){saveLabWallHits = save;}
        void SaveParaffinBoxHits(G4bool save){saveParaffinBoxHits = save;}

    // The function below creates one coherent output file name	
    private:
	
        G4String rootOutputFileName(const G4String& seedStr){
            G4String rootFileName = "";
            rootFileName += outputFileDir + "/";
            rootFileName += outputFileName + "_";
            rootFileName += seedStr + ".root";
            return rootFileName;	    
	}	

    private:
        G4String outputFileName;
	G4String outputFileDir;
        G4int iScintillatorModuleHitsCollectionID;
        G4int iPmtHitsCollectionID;
        G4int iShieldingHitsCollectionID;
        G4int iBGOHitsCollectionID;
        G4int iLabWallsHitsCollectionID;
        G4int iParaffinBoxHitsCollectionID;

	TFile *outputFile;
	TTree *outputEventTree;
	TTree *outputRunTree;
        TDirectory *eventsDir;
	TDirectory *runDir;

	std::vector<TMacro*> macroList;

        TParameter<int> *numberOfEventsParam;
	TParameter<long> *seedNumberParam;

    private:

        G4int numberOfEvents;
        G4long seedNumber;
	G4bool saveNonZeroEnergyDepositsOnly;
	G4bool savePositionInScintillator;
	G4bool saveLabWallHits;
	G4bool saveParaffinBoxHits;

	LNGSNeutronDetectorEventDataStructure *eventDataStructure;
	LNGSNeutronDetectorAnalysisMessenger *pAnalysisMessenger;

    public:

	void AddMacro(std::string macroName)
	{
	    macroList.push_back(new TMacro(macroName.c_str()));
	}

};
#endif
