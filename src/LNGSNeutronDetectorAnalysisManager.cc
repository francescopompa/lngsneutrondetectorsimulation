///////////////////////////////////////////////////////////////////////////////
/*
This is the analysis manager class for the LNGS neutron detector simulation,
which is based on Darwin simulations. Its main duty is to transfer the
physical quantities to an output ROOT file.
********************************************************************************
Change Log
    Sep-16-2021 - Initial submission
    Oct-26-2021 - Primary particle, eventID, trackID, parentID and kinetic energy
                  information are added.
    Oct-29-2021 - The run macros are stored in the output ROOT file.
    Jan-17-2022 - The PMT hit branches added
    Jan-28-2022 - The seed number appended to the output file name
    Mar-14-2022 - Wavelength and quantum efficiency info added to the PMT hit
    Apr-8-2022 - Process name for scintillator and parent ID for PMT added
    Apr-21-2022 - The shielding hit branches added, volume name omitted
    Oct-18-2023 - Scintillator hit position info added
    Feb-13-2024 - Birks-corrected energy branch added
    Feb-24-2024 - LCE map hit branches added
    Sep-27-2024 - BGO and Lab wall hits added (originally made by Felix)
    Apr-16-2026 - Paraffin box hits added 
*/
////////////////////////////////////////////////////////////////////////////////

//Project Header Files
#include "LNGSNeutronDetectorScintillatorModuleHit.hh"
#include "LNGSNeutronDetectorPmtHit.hh"
#include "LNGSNeutronDetectorShieldingHit.hh"
#include "LNGSNeutronDetectorBGOHit.hh"
#include "LNGSNeutronDetectorLabWallsHit.hh"
#include "LNGSNeutronDetectorParaffinBoxHit.hh"
#include "LNGSNeutronDetectorEventDataStructure.hh"
#include "LNGSNeutronDetectorAnalysisManager.hh"

//C++ Header Files
#include <numeric>
#include <vector>
#include <cmath>
#include <sstream>

//Root Header Files
#include <TROOT.h>
#include <TFile.h>
#include <TTree.h>

//G4 Header Files
#include <G4SDManager.hh>
#include <G4Run.hh>
#include <G4Event.hh>
#include <G4Step.hh>
#include <G4HCofThisEvent.hh>
#include <G4SystemOfUnits.hh>
#include <G4Navigator.hh>
#include <G4PrimaryParticle.hh>
#include <G4PrimaryVertex.hh>
#include <G4TransportationManager.hh>

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        LNGSNeutronDetectorAnalysisManager()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorAnalysisManager::LNGSNeutronDetectorAnalysisManager()
{

    outputFileName="output";
    outputFileDir=".";
    saveNonZeroEnergyDepositsOnly=true;
    saveLabWallHits=false;
    saveParaffinBoxHits=false;
    savePositionInScintillator=false;
    iScintillatorModuleHitsCollectionID = -1;
    iPmtHitsCollectionID = -1;
    iShieldingHitsCollectionID = -1;
    iBGOHitsCollectionID = -1;
    iLabWallsHitsCollectionID = -1;
    iParaffinBoxHitsCollectionID = -1;
    eventDataStructure = new LNGSNeutronDetectorEventDataStructure();        
    pAnalysisMessenger = new LNGSNeutronDetectorAnalysisMessenger(this);

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorAnalysisManager()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorAnalysisManager::~LNGSNeutronDetectorAnalysisManager()
{
    delete pAnalysisMessenger;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        BeginOfRun()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorAnalysisManager::BeginOfRun(const G4Run *pRun, G4long seed)
{

    SetNumberOfEvents(pRun->GetNumberOfEventToBeProcessed());
    SetSeedNumber(seed);

    // In order to give a unique name to each output file,
    // seed number is appended to the file name.
    std::stringstream seedStream;
    seedStream << seedNumber;
    G4String seedStr = seedStream.str();

    G4String rootFileName = rootOutputFileName(seedStr);
    G4cout << "Saving the output in " << rootFileName << G4endl;

    outputFile = new TFile(rootFileName.c_str(), "RECREATE"); // Output ROOT file definition

    runDir = outputFile->mkdir("run");
    runDir->cd();

    numberOfEventsParam = new TParameter<int>("nEvents", numberOfEvents);
    numberOfEventsParam->Write();

    seedNumberParam = new TParameter<long>("seedNum", seedNumber);
    G4cout << "Seed number in Analysis Manager = " << seedNumber << G4endl;
    seedNumberParam->Write();

    for(unsigned int i=0; i<macroList.size(); i++)
        macroList[i]->Write(); // The macro files are saved under run directory.

    outputFile->cd();

    eventsDir = outputFile->mkdir("events");
    eventsDir->cd();

    outputEventTree = new TTree("events", "Tree containing event data for LNGS Neutron Detector");

    gROOT->ProcessLine("#include <vector>"); // We have vectors to read out

    // Event information
    outputEventTree->Branch("eventNumber", &eventDataStructure->eventNumber, "eventNumber/I");

    // Scintillator hit information
    outputEventTree->Branch("numberOfScintSteps", &eventDataStructure->numberOfScintSteps, "numberOfScintSteps/I");
    outputEventTree->Branch("stepParticleName", "vector<string>",  &eventDataStructure->hitParticleName);
    outputEventTree->Branch("stepProcessName", "vector<string>",  &eventDataStructure->hitProcessName);
    outputEventTree->Branch("stepCreatorProcessName", "vector<string>",  &eventDataStructure->hitCreatorProcessName);
    outputEventTree->Branch("stepVolumeName", "vector<string>",  &eventDataStructure->hitVolumeName);
    outputEventTree->Branch("stepTime_ns", "vector<float>",  &eventDataStructure->hitTime_ns);
    outputEventTree->Branch("stepPositionX_mm", "vector<float>",  &eventDataStructure->hitPositionX_mm);
    outputEventTree->Branch("stepPositionY_mm", "vector<float>",  &eventDataStructure->hitPositionY_mm);
    outputEventTree->Branch("stepPositionZ_mm", "vector<float>",  &eventDataStructure->hitPositionZ_mm);
    outputEventTree->Branch("stepEnergyDeposit_keV", "vector<float>",  &eventDataStructure->hitEnergyDeposit_keV);
    outputEventTree->Branch("stepEnergyDepositBirksCorrected_keV", "vector<float>",  &eventDataStructure->hitEnergyDepositBirksCorrected_keV);
    outputEventTree->Branch("stepEnergyKinetic_keV", "vector<float>",  &eventDataStructure->hitEnergyKinetic_keV);
    outputEventTree->Branch("stepModuleNumber", "vector<int>", &eventDataStructure->hitModuleNumber);
    outputEventTree->Branch("stepSuperModuleNumber", "vector<int>", &eventDataStructure->hitSuperModuleNumber);
    outputEventTree->Branch("stepTrackID", "vector<int>", &eventDataStructure->hitTrackID);
    outputEventTree->Branch("stepParentID", "vector<int>", &eventDataStructure->hitParentID);

    // PMT hit information
    outputEventTree->Branch("numberOfPmtHits", &eventDataStructure->numberOfPmtHits, "numberOfPmtHits/I");
    outputEventTree->Branch("pmtHitTime_ns", "vector<float>", &eventDataStructure->hitPmtTime_ns);
    outputEventTree->Branch("pmtHitEnergy_eV", "vector<float>", &eventDataStructure->hitPmtEnergy_eV);
    outputEventTree->Branch("pmtNumber", "vector<int>", &eventDataStructure->hitPmtNumber);
    outputEventTree->Branch("pmtHitWavelength_nm", "vector<float>", &eventDataStructure->hitPmtWavelength_nm);
    outputEventTree->Branch("pmtHitPhe", "vector<int>", &eventDataStructure->hitPmtPhe);
    outputEventTree->Branch("pmtHitParentID", "vector<int>", &eventDataStructure->hitPmtParentID);

    // Shielding hit information
    outputEventTree->Branch("numberOfShieldingSteps", &eventDataStructure->numberOfShieldingSteps, "numberOfShieldingSteps/I");
    outputEventTree->Branch("stepShieldingParticleName", "vector<string>",  &eventDataStructure->hitShieldingParticleName);
    outputEventTree->Branch("stepShieldingProcessName", "vector<string>",  &eventDataStructure->hitShieldingProcessName);
    outputEventTree->Branch("stepShieldingCreatorProcessName", "vector<string>",  &eventDataStructure->hitShieldingCreatorProcessName);
//    outputEventTree->Branch("stepShieldingVolumeName", "vector<string>",  &eventDataStructure->hitShieldingVolumeName);
    outputEventTree->Branch("stepShieldingTime_ns", "vector<float>",  &eventDataStructure->hitShieldingTime_ns);
    outputEventTree->Branch("stepShieldingEnergyDeposit_keV", "vector<float>",  &eventDataStructure->hitShieldingEnergyDeposit_keV);
    outputEventTree->Branch("stepShieldingEnergyKinetic_keV", "vector<float>",  &eventDataStructure->hitShieldingEnergyKinetic_keV);
    outputEventTree->Branch("stepShieldingTrackID", "vector<int>", &eventDataStructure->hitShieldingTrackID);
    outputEventTree->Branch("stepShieldingParentID", "vector<int>", &eventDataStructure->hitShieldingParentID);

//    // BGO hit information
    outputEventTree->Branch("numberOfBGOSteps", &eventDataStructure->numberOfBGOSteps, "numberOfBGOSteps/I");
    outputEventTree->Branch("stepBGOParticleName", "vector<string>",  &eventDataStructure->hitBGOParticleName);
    outputEventTree->Branch("stepBGOProcessName", "vector<string>",  &eventDataStructure->hitBGOProcessName);
    outputEventTree->Branch("stepBGOCreatorProcessName", "vector<string>",  &eventDataStructure->hitBGOCreatorProcessName);
    outputEventTree->Branch("stepBGOTime_ns", "vector<float>",  &eventDataStructure->hitBGOTime_ns);
    outputEventTree->Branch("stepBGOEnergyDeposit_keV", "vector<float>",  &eventDataStructure->hitBGOEnergyDeposit_keV);
    outputEventTree->Branch("stepBGOEnergyKinetic_keV", "vector<float>",  &eventDataStructure->hitBGOEnergyKinetic_keV);
    outputEventTree->Branch("stepBGOTrackID", "vector<int>", &eventDataStructure->hitBGOTrackID);
    outputEventTree->Branch("stepBGOParentID", "vector<int>", &eventDataStructure->hitBGOParentID);

    // LabWall hit information
    outputEventTree->Branch("numberOfLabWallSteps", &eventDataStructure->numberOfLabWallsSteps, "numberOfLabWallSteps/I");
    outputEventTree->Branch("stepLabWallParticleName", "vector<string>",  &eventDataStructure->hitLabWallsParticleName);
    outputEventTree->Branch("stepLabWallProcessName", "vector<string>",  &eventDataStructure->hitLabWallsProcessName);
    outputEventTree->Branch("stepLabWallCreatorProcessName", "vector<string>",  &eventDataStructure->hitLabWallsCreatorProcessName);
    outputEventTree->Branch("stepLabWallTime_ns", "vector<float>",  &eventDataStructure->hitLabWallsTime_ns);
    outputEventTree->Branch("stepLabWallEnergyDeposit_keV", "vector<float>",  &eventDataStructure->hitLabWallsEnergyDeposit_keV);
    outputEventTree->Branch("stepLabWallEnergyKinetic_keV", "vector<float>",  &eventDataStructure->hitLabWallsEnergyKinetic_keV);
    outputEventTree->Branch("stepLabWallTrackID", "vector<int>", &eventDataStructure->hitLabWallsTrackID);
    outputEventTree->Branch("stepLabWallParentID", "vector<int>", &eventDataStructure->hitLabWallsParentID);

    // ParaffinBox hit information
    outputEventTree->Branch("numberOfParaffinBoxSteps", &eventDataStructure->numberOfParaffinBoxSteps, "numberOfParaffinBoxSteps/I");
    outputEventTree->Branch("stepParaffinBoxParticleName", "vector<string>",  &eventDataStructure->hitParaffinBoxParticleName);
    outputEventTree->Branch("stepParaffinBoxProcessName", "vector<string>",  &eventDataStructure->hitParaffinBoxProcessName);
    outputEventTree->Branch("stepParaffinBoxCreatorProcessName", "vector<string>",  &eventDataStructure->hitParaffinBoxCreatorProcessName);
    outputEventTree->Branch("stepParaffinBoxTime_ns", "vector<float>",  &eventDataStructure->hitParaffinBoxTime_ns);
    outputEventTree->Branch("stepParaffinBoxEnergyDeposit_keV", "vector<float>",  &eventDataStructure->hitParaffinBoxEnergyDeposit_keV);
    outputEventTree->Branch("stepParaffinBoxEnergyKinetic_keV", "vector<float>",  &eventDataStructure->hitParaffinBoxEnergyKinetic_keV);
    outputEventTree->Branch("stepParaffinBoxTrackID", "vector<int>", &eventDataStructure->hitParaffinBoxTrackID);
    outputEventTree->Branch("stepParaffinBoxParentID", "vector<int>", &eventDataStructure->hitParaffinBoxParentID);

    // Primary particle information
    outputEventTree->Branch("numberOfPrimaries", &eventDataStructure->numberOfPrimaries, "numberOfPrimaries/I");
    outputEventTree->Branch("primaryParticleName", "vector<string>", eventDataStructure->primaryParticleName);
    outputEventTree->Branch("primaryVolumeName", "vector<string>", eventDataStructure->primaryVolumeName);
    outputEventTree->Branch("primaryTime_ns", "vector<float>", eventDataStructure->primaryTime_ns);
    outputEventTree->Branch("primaryEnergy_keV", "vector<float>", eventDataStructure->primaryEnergy_keV);
    outputEventTree->Branch("primaryPositionX_mm", "vector<float>", eventDataStructure->primaryPositionX_mm);
    outputEventTree->Branch("primaryPositionY_mm", "vector<float>", eventDataStructure->primaryPositionY_mm);
    outputEventTree->Branch("primaryPositionZ_mm", "vector<float>", eventDataStructure->primaryPositionZ_mm);
    outputEventTree->Branch("primaryDirectionX", "vector<float>", eventDataStructure->primaryDirectionX);
    outputEventTree->Branch("primaryDirectionY", "vector<float>", eventDataStructure->primaryDirectionY);
    outputEventTree->Branch("primaryDirectionZ", "vector<float>", eventDataStructure->primaryDirectionZ);

    // LCE map hits
    outputEventTree->Branch("numberOfLCEHits", &eventDataStructure->numberOfLCEHits, "numberOfLCEHits/I");
    outputEventTree->Branch("LCEHitSuperModuleNumber", "vector<int>", &eventDataStructure->hitLCESuperModuleNumber);
    outputEventTree->Branch("LCEHitParentID", "vector<int>", &eventDataStructure->hitLCEParentID);
//    outputEventTree->Branch("LCEHitWavelength_nm", "vector<float>", &eventDataStructure->hitLCEWavelength_nm); // Ignore this array for now, it causes seg fault.
    outputEventTree->Branch("LCEHitPhe", "vector<int>", &eventDataStructure->hitLCEPhe);

    outputFile->cd();

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        EndOfRun()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorAnalysisManager::EndOfRun(const G4Run *)
{

    outputFile->cd();
    outputFile->Write();
    outputFile->Close();

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        BeginOfEvent()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorAnalysisManager::BeginOfEvent(const G4Event *)
{

    if(iScintillatorModuleHitsCollectionID == -1){
        G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
        iScintillatorModuleHitsCollectionID = pSDManager->GetCollectionID("ScintillatorModuleHitsCollection");
    }
    if(iPmtHitsCollectionID == -1){
        G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
        iPmtHitsCollectionID = pSDManager->GetCollectionID("PmtHitsCollection");
    }
    if(iShieldingHitsCollectionID == -1){
        G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
        iShieldingHitsCollectionID = pSDManager->GetCollectionID("ShieldingHitsCollection");
    }
    if(iBGOHitsCollectionID == -1){
        G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
        iBGOHitsCollectionID = pSDManager->GetCollectionID("BGOHitsCollection");
    }
    if(iLabWallsHitsCollectionID == -1){
        G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
        iLabWallsHitsCollectionID = pSDManager->GetCollectionID("LabWallsHitsCollection");
    }
    if(iParaffinBoxHitsCollectionID == -1){
        G4SDManager *pSDManager = G4SDManager::GetSDMpointer();
        iParaffinBoxHitsCollectionID = pSDManager->GetCollectionID("ParaffinBoxHitsCollection");
    }

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        EndOfEvent()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorAnalysisManager::EndOfEvent(const G4Event *pEvent)
{

    eventsDir->cd();
//    outputFile->cd();
    G4HCofThisEvent* pHCofThisEvent = pEvent->GetHCofThisEvent();
    LNGSNeutronDetectorScintillatorModuleHitsCollection *pScintModuleHitsCollection = 0;
    LNGSNeutronDetectorPmtHitsCollection *pPmtHitsCollection = 0;
    LNGSNeutronDetectorShieldingHitsCollection *pShieldingHitsCollection = 0;
    LNGSNeutronDetectorBGOHitsCollection *pBGOHitsCollection = 0;
    LNGSNeutronDetectorLabWallsHitsCollection *pLabWallsHitsCollection = 0;
    LNGSNeutronDetectorParaffinBoxHitsCollection *pParaffinBoxHitsCollection = 0;

    G4int nScintHits = 0;
    G4int nScintSteps = 0;
    G4int nPmtHits = 0;
    G4int nShieldingHits = 0;
    G4int nShieldingSteps = 0;
    G4int nBGOHits = 0;
    G4int nBGOSteps = 0;
    G4int nLabWallsHits = 0;
    G4int nLabWallsSteps = 0;
    G4int nParaffinBoxHits = 0;
    G4int nParaffinBoxSteps = 0;

    // These variables are for the special trick to save only the first neutron-induced hit in the lab wall volume
    G4int indexLabWallsHits = -100;
    G4float timeLabWallHits = 1000000.;
    G4float tempTimeLabWallHits;
    G4int indexParaffinBoxHits = -100;
    G4float timeParaffinBoxHits = 1000000.;
    G4float tempTimeParaffinBoxHits;

    if(pHCofThisEvent){
 
        if(iScintillatorModuleHitsCollectionID != -1){
            pScintModuleHitsCollection = (LNGSNeutronDetectorScintillatorModuleHitsCollection *)(pHCofThisEvent->GetHC(iScintillatorModuleHitsCollectionID));
            nScintHits = (pScintModuleHitsCollection)?(pScintModuleHitsCollection->entries()):(0);
        }

        if(iPmtHitsCollectionID != -1){
            pPmtHitsCollection = (LNGSNeutronDetectorPmtHitsCollection *)(pHCofThisEvent->GetHC(iPmtHitsCollectionID));
            nPmtHits = (pPmtHitsCollection)?(pPmtHitsCollection->entries()):(0);
        }

	if(iShieldingHitsCollectionID != -1){
            pShieldingHitsCollection = (LNGSNeutronDetectorShieldingHitsCollection *)(pHCofThisEvent->GetHC(iShieldingHitsCollectionID));
            nShieldingHits = (pShieldingHitsCollection)?(pShieldingHitsCollection->entries()):(0);
        }

	if(iBGOHitsCollectionID != -1){
            pBGOHitsCollection = (LNGSNeutronDetectorBGOHitsCollection *)(pHCofThisEvent->GetHC(iBGOHitsCollectionID));
            nBGOHits = (pBGOHitsCollection)?(pBGOHitsCollection->entries()):(0);
        }
        
        if(iLabWallsHitsCollectionID != -1){
            pLabWallsHitsCollection = (LNGSNeutronDetectorLabWallsHitsCollection *)(pHCofThisEvent->GetHC(iLabWallsHitsCollectionID));
            nLabWallsHits = (pLabWallsHitsCollection)?(pLabWallsHitsCollection->entries()):(0);
        }
        if(iParaffinBoxHitsCollectionID != -1){
            pParaffinBoxHitsCollection = (LNGSNeutronDetectorParaffinBoxHitsCollection *)(pHCofThisEvent->GetHC(iParaffinBoxHitsCollectionID));
            nParaffinBoxHits = (pParaffinBoxHitsCollection)?(pParaffinBoxHitsCollection->entries()):(0);
        }

    }

    // Fill up the data structure
    G4double energyDep = 0.;
    
    if (nScintHits || nPmtHits || nShieldingHits || nBGOHits || nLabWallsHits || nParaffinBoxHits){

        // Loop over scintillator module hits
	for (G4int i=0; i<nScintHits; i++){
            LNGSNeutronDetectorScintillatorModuleHit *pHit = (*pScintModuleHitsCollection)[i];
	    energyDep = pHit->GetEnergyDeposit()/keV; // energy deposit in this hit
            if ( saveNonZeroEnergyDepositsOnly && !energyDep ) continue; // ignore zero energy deposits
            eventDataStructure->hitParticleName->push_back(pHit->GetParticleName());
            eventDataStructure->hitProcessName->push_back(pHit->GetProcessName());
            eventDataStructure->hitCreatorProcessName->push_back(pHit->GetCreatorProcessName());
            eventDataStructure->hitVolumeName->push_back(pHit->GetVolumeName());
	    if (savePositionInScintillator){
            	eventDataStructure->hitPositionX_mm->push_back(pHit->GetPosition().x()/mm);
            	eventDataStructure->hitPositionY_mm->push_back(pHit->GetPosition().y()/mm);
            	eventDataStructure->hitPositionZ_mm->push_back(pHit->GetPosition().z()/mm);
            }
	    eventDataStructure->hitEnergyDeposit_keV->push_back(pHit->GetEnergyDeposit()/keV);
	    eventDataStructure->hitEnergyDepositBirksCorrected_keV->push_back(pHit->GetEnergyDepositBirksCorrected()/keV);
            eventDataStructure->hitEnergyKinetic_keV->push_back(pHit->GetEnergyKinetic()/keV);
            eventDataStructure->hitTime_ns->push_back(pHit->GetTime()/ns);
	    eventDataStructure->hitModuleNumber->push_back(pHit->GetModuleNumber());
	    eventDataStructure->hitSuperModuleNumber->push_back(pHit->GetSuperModuleNumber());
	    eventDataStructure->hitTrackID->push_back(pHit->GetTrackID());
	    eventDataStructure->hitParentID->push_back(pHit->GetParentID());
	    nScintSteps++;
	}

	// Loop over PMT hits
	for (G4int i=0; i<nPmtHits; i++){
	    LNGSNeutronDetectorPmtHit *pHit = (*pPmtHitsCollection)[i];
            eventDataStructure->hitPmtTime_ns->push_back(pHit->GetTime()/ns);
            eventDataStructure->hitPmtEnergy_eV->push_back(pHit->GetEnergy()/eV);
            eventDataStructure->hitPmtNumber->push_back(pHit->GetPmtNumber());
            eventDataStructure->hitPmtWavelength_nm->push_back(pHit->GetWavelength()/nm);
            eventDataStructure->hitPmtPhe->push_back(pHit->GetPheCount());
            eventDataStructure->hitPmtParentID->push_back(pHit->GetParentID());
	}	

        // Loop over shielding hits
        for (G4int i=0; i<nShieldingHits; i++){
            LNGSNeutronDetectorShieldingHit *pHit = (*pShieldingHitsCollection)[i];
            energyDep = pHit->GetEnergyDeposit()/keV; // energy deposit in this hit
            if ( saveNonZeroEnergyDepositsOnly && !energyDep ) continue; // ignore zero energy deposits
            eventDataStructure->hitShieldingParticleName->push_back(pHit->GetParticleName());
            eventDataStructure->hitShieldingProcessName->push_back(pHit->GetProcessName());
            eventDataStructure->hitShieldingCreatorProcessName->push_back(pHit->GetCreatorProcessName());
//            eventDataStructure->hitShieldingVolumeName->push_back(pHit->GetVolumeName());
            eventDataStructure->hitShieldingEnergyDeposit_keV->push_back(pHit->GetEnergyDeposit()/keV);
            eventDataStructure->hitShieldingEnergyKinetic_keV->push_back(pHit->GetEnergyKinetic()/keV);
            eventDataStructure->hitShieldingTime_ns->push_back(pHit->GetTime()/ns);
            eventDataStructure->hitShieldingTrackID->push_back(pHit->GetTrackID());
            eventDataStructure->hitShieldingParentID->push_back(pHit->GetParentID());
            nShieldingSteps++;
        }
        // Loop over BGO hits
        for (G4int i=0; i<nBGOHits; i++){
            LNGSNeutronDetectorBGOHit *pHit = (*pBGOHitsCollection)[i];
            energyDep = pHit->GetEnergyDeposit()/keV; // energy deposit in this hit
            if ( saveNonZeroEnergyDepositsOnly && !energyDep ) continue; // ignore zero energy deposits
            eventDataStructure->hitBGOParticleName->push_back(pHit->GetParticleName());
            eventDataStructure->hitBGOProcessName->push_back(pHit->GetProcessName());
            eventDataStructure->hitBGOCreatorProcessName->push_back(pHit->GetCreatorProcessName());
            eventDataStructure->hitBGOEnergyDeposit_keV->push_back(pHit->GetEnergyDeposit()/keV);
            eventDataStructure->hitBGOEnergyKinetic_keV->push_back(pHit->GetEnergyKinetic()/keV);
            eventDataStructure->hitBGOTime_ns->push_back(pHit->GetTime()/ns);
            eventDataStructure->hitBGOTrackID->push_back(pHit->GetTrackID());
            eventDataStructure->hitBGOParentID->push_back(pHit->GetParentID());
            nBGOSteps++;
        }
        // Loop over LabWalls hits
	// Then determine the earliest hit and only save that hit
        if(saveLabWallHits){
            for (G4int i=0; i<nLabWallsHits; i++){
                LNGSNeutronDetectorLabWallsHit *pHit = (*pLabWallsHitsCollection)[i];
                energyDep = pHit->GetEnergyDeposit()/keV; // energy deposit in this hit
                if ( saveNonZeroEnergyDepositsOnly && !energyDep ) continue; // ignore zero energy deposits
		tempTimeLabWallHits = pHit->GetTime()/ns;
		if (tempTimeLabWallHits < timeLabWallHits){
	            indexLabWallsHits = i;
    		    timeLabWallHits = tempTimeLabWallHits;		    
		}
            }
	    if (indexLabWallsHits > -100){
//	    if (nLabWallsHits > 0){
	        LNGSNeutronDetectorLabWallsHit *pHit = (*pLabWallsHitsCollection)[indexLabWallsHits];
    	        eventDataStructure->hitLabWallsParticleName->push_back(pHit->GetParticleName());
                eventDataStructure->hitLabWallsProcessName->push_back(pHit->GetProcessName());
                eventDataStructure->hitLabWallsCreatorProcessName->push_back(pHit->GetCreatorProcessName());
                eventDataStructure->hitLabWallsEnergyDeposit_keV->push_back(pHit->GetEnergyDeposit()/keV);
                eventDataStructure->hitLabWallsEnergyKinetic_keV->push_back(pHit->GetEnergyKinetic()/keV);
                eventDataStructure->hitLabWallsTime_ns->push_back(pHit->GetTime()/ns);
                eventDataStructure->hitLabWallsTrackID->push_back(pHit->GetTrackID());
                eventDataStructure->hitLabWallsParentID->push_back(pHit->GetParentID());
                nLabWallsSteps=1;
//		G4cout << "STORED LAB WALL HIT" << G4endl;
//		G4cout << "Particle Name = " << pHit->GetParticleName() << G4endl;
//		G4cout << "Energy deposit = " << pHit->GetEnergyDeposit()/keV << G4endl;
//		G4cout << "Time = " << pHit->GetTime()/ns << G4endl;
//	        G4cout << "Track ID = " << pHit->GetTrackID() << G4endl;
//		G4cout << "Parent ID = " << pHit->GetParentID() << G4endl;	
	    }
//	    else if (nLabWallsHits == 0) {
//		G4cout << "NO ELLIGIBLE LAB WALL HIT FOUND" << G4endl;     
//	    }
//	    else {}
        }
        // Loop over ParaffinBox hits
	// Then determine the earliest hit and only save that hit
        if(saveParaffinBoxHits){
            for (G4int i=0; i<nParaffinBoxHits; i++){
                LNGSNeutronDetectorParaffinBoxHit *pHit = (*pParaffinBoxHitsCollection)[i];
                energyDep = pHit->GetEnergyDeposit()/keV; // energy deposit in this hit
                if ( saveNonZeroEnergyDepositsOnly && !energyDep ) continue; // ignore zero energy deposits
		tempTimeParaffinBoxHits = pHit->GetTime()/ns;
		if (tempTimeParaffinBoxHits < timeParaffinBoxHits){
	            indexParaffinBoxHits = i;
    		    timeParaffinBoxHits = tempTimeParaffinBoxHits;		    
		}
            }
	    if (indexParaffinBoxHits > -100){
//	    if (nLabWallsHits > 0){
	        LNGSNeutronDetectorParaffinBoxHit *pHit = (*pParaffinBoxHitsCollection)[indexParaffinBoxHits];
    	        eventDataStructure->hitParaffinBoxParticleName->push_back(pHit->GetParticleName());
                eventDataStructure->hitParaffinBoxProcessName->push_back(pHit->GetProcessName());
                eventDataStructure->hitParaffinBoxCreatorProcessName->push_back(pHit->GetCreatorProcessName());
                eventDataStructure->hitParaffinBoxEnergyDeposit_keV->push_back(pHit->GetEnergyDeposit()/keV);
                eventDataStructure->hitParaffinBoxEnergyKinetic_keV->push_back(pHit->GetEnergyKinetic()/keV);
                eventDataStructure->hitParaffinBoxTime_ns->push_back(pHit->GetTime()/ns);
                eventDataStructure->hitParaffinBoxTrackID->push_back(pHit->GetTrackID());
                eventDataStructure->hitParaffinBoxParentID->push_back(pHit->GetParentID());
                nParaffinBoxSteps=1;
//		G4cout << "STORED PARAFFIN BOX HIT" << G4endl;
//		G4cout << "Particle Name = " << pHit->GetParticleName() << G4endl;
//		G4cout << "Energy deposit = " << pHit->GetEnergyDeposit()/keV << G4endl;
//		G4cout << "Time = " << pHit->GetTime()/ns << G4endl;
//	        G4cout << "Track ID = " << pHit->GetTrackID() << G4endl;
//		G4cout << "Parent ID = " << pHit->GetParentID() << G4endl;	
	    }
//	    else if (nParaffinBoxHits == 0) {
//		G4cout << "NO ELLIGIBLE PARAFFIN BOX HIT FOUND" << G4endl;     
//	    }
//	    else {}
        }
    }

    // Step number information
    eventDataStructure->numberOfScintSteps=nScintSteps;
    eventDataStructure->numberOfPmtHits=nPmtHits;    
    eventDataStructure->numberOfShieldingSteps=nShieldingSteps;
    eventDataStructure->numberOfBGOSteps=nBGOSteps;
    eventDataStructure->numberOfLabWallsSteps=nLabWallsSteps;
    eventDataStructure->numberOfParaffinBoxSteps=nParaffinBoxSteps;
    // Event information
    eventDataStructure->eventNumber = pEvent->GetEventID();

    // Primary particle information
    G4int numberOfPrimaryVertex = pEvent->GetNumberOfPrimaryVertex();
    for (G4int i = 0; i < numberOfPrimaryVertex; ++i)
    {
        G4PrimaryVertex* primaryVertex(pEvent->GetPrimaryVertex(i));
        G4int numberOfParticle = primaryVertex->GetNumberOfParticle();
	eventDataStructure->numberOfPrimaries = numberOfParticle;
        for (G4int j = 0; j < numberOfParticle; ++j)
        {
            G4PrimaryParticle* primary(primaryVertex->GetPrimary(j));
	    eventDataStructure->primaryParticleName->push_back(primary->GetParticleDefinition()->GetParticleName());
	    // Volume name
            G4Navigator* g4Navigator = G4TransportationManager::GetTransportationManager()->GetNavigatorForTracking();
            const G4VPhysicalVolume* pv = g4Navigator->LocateGlobalPointAndSetup(primaryVertex->GetPosition(), nullptr, false, true);
	    eventDataStructure->primaryVolumeName->push_back(pv->GetName());
	    eventDataStructure->primaryTime_ns->push_back(primaryVertex->GetT0() / ns);
	    eventDataStructure->primaryEnergy_keV->push_back(primary->GetKineticEnergy() / keV);
	    eventDataStructure->primaryPositionX_mm->push_back(primaryVertex->GetX0() / mm);
	    eventDataStructure->primaryPositionY_mm->push_back(primaryVertex->GetY0() / mm);
	    eventDataStructure->primaryPositionZ_mm->push_back(primaryVertex->GetZ0() / mm);
	    eventDataStructure->primaryDirectionX->push_back(primary->GetMomentumDirection().x());
	    eventDataStructure->primaryDirectionY->push_back(primary->GetMomentumDirection().y());
	    eventDataStructure->primaryDirectionZ->push_back(primary->GetMomentumDirection().z());
        }	
    }

    // Fill up the ROOT tree
    outputEventTree->Fill();

    eventDataStructure->Clear();
    outputFile->cd();
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        Step()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorAnalysisManager::Step(const G4Step *)
{
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        SaveLCEMapHit()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorAnalysisManager::SaveLCEMapHit(G4int superModule, G4int parentID, G4double wavelength, G4int pheNumber)
{

    eventDataStructure->hitLCESuperModuleNumber->push_back(superModule);	
    eventDataStructure->hitLCEParentID->push_back(parentID);	
//    eventDataStructure->hitLCEWavelength_nm->push_back(wavelength);	
    eventDataStructure->hitLCEPhe->push_back(pheNumber);
    eventDataStructure->numberOfLCEHits++;    

}	

