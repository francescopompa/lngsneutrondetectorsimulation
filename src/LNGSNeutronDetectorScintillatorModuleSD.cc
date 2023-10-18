#include <G4HCofThisEvent.hh>
#include <G4Step.hh>
#include <G4VProcess.hh>
#include <G4ThreeVector.hh>
#include <G4SDManager.hh>
#include <G4ios.hh>
#include <G4VPhysicalVolume.hh>
#include <G4PVReplica.hh>

#include <map>

using std::map;

#include "LNGSNeutronDetectorScintillatorModuleSD.hh"

LNGSNeutronDetectorScintillatorModuleSD::LNGSNeutronDetectorScintillatorModuleSD(G4String pName): G4VSensitiveDetector(pName)
{
    collectionName.insert("ScintillatorModuleHitsCollection");
}

LNGSNeutronDetectorScintillatorModuleSD::~LNGSNeutronDetectorScintillatorModuleSD()
{

}

void LNGSNeutronDetectorScintillatorModuleSD::Initialize(G4HCofThisEvent* pHitsCollectionOfThisEvent)
{
    pLNGSNeutronDetectorScintillatorModuleHitsCollection = new LNGSNeutronDetectorScintillatorModuleHitsCollection(SensitiveDetectorName, collectionName[0]);

    static G4int iHitsCollectionID = -1;

    if(iHitsCollectionID < 0)
        iHitsCollectionID = G4SDManager::GetSDMpointer()->GetCollectionID(collectionName[0]);
    
    pHitsCollectionOfThisEvent->AddHitsCollection(iHitsCollectionID, pLNGSNeutronDetectorScintillatorModuleHitsCollection);

//   pParticleName.clear();
}

G4bool LNGSNeutronDetectorScintillatorModuleSD::ProcessHits(G4Step* pStep, G4TouchableHistory *)
{
    G4double dEnergyDeposited = pStep->GetTotalEnergyDeposit();
    G4Track *pTrack = pStep->GetTrack();
//    if ( dEnergyDeposited == 0.) return false;
   
    // Ignore optical photons for now, this step speeds up the optical sims by almost 30%
    if (strcmp(pTrack->GetDefinition()->GetParticleName(), "opticalphoton") == 0) return false;
    
    LNGSNeutronDetectorScintillatorModuleHit* pHit = new LNGSNeutronDetectorScintillatorModuleHit();

    pHit->SetParticleName(pTrack->GetDefinition()->GetParticleName());
    pHit->SetProcessName(pStep->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName());
/*
    if (pStep->GetPreStepPoint()->GetProcessDefinedStep())	    
        pHit->SetInitProcessName(pStep->GetPreStepPoint()->GetProcessDefinedStep()->GetProcessName());
    else 
        pHit->SetInitProcessName(G4String("Null"));
*/
    if(pTrack->GetCreatorProcess())
        pHit->SetCreatorProcessName(pTrack->GetCreatorProcess()->GetProcessName());
    else
        pHit->SetCreatorProcessName(G4String("Null"));
	
    // Get volume of the current step
//    G4VPhysicalVolume* volume = pStep->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
//    pHit->SetVolumeName(volume->GetName());
    G4TouchableHistory* theTouchable = (G4TouchableHistory*)(pStep->GetPreStepPoint()->GetTouchable());
    pHit->SetVolumeName(theTouchable->GetVolume()->GetName());

    // Get the module and supermodule numbers in
    if (strcmp(theTouchable->GetVolume()->GetName(), "PlasticScintillator") == 0){
        pHit->SetModuleNumber(theTouchable->GetVolume()->GetCopyNo());
        pHit->SetSuperModuleNumber(theTouchable->GetVolume(1)->GetCopyNo());
    }
    else {
	// If the volume is GdFoil, get the copy number of "parent" plastic scintillator volume.
	pHit->SetModuleNumber(theTouchable->GetVolume(1)->GetCopyNo());    
        pHit->SetSuperModuleNumber(theTouchable->GetVolume(2)->GetCopyNo());
    }
    //Put position info
    pHit->SetPosition(pStep->GetPostStepPoint()->GetPosition());    
    //Put energy information therein
    pHit->SetEnergyDeposit(dEnergyDeposited);
    pHit->SetEnergyKinetic(pStep->GetPreStepPoint()->GetKineticEnergy()); // Kinetic energy prior to the energy deposition
    //Set time
    pHit->SetTime(pTrack->GetGlobalTime());
    // Set trackID and parentID
    pHit->SetTrackID(pTrack->GetTrackID());
    pHit->SetParentID(pTrack->GetParentID());

    pLNGSNeutronDetectorScintillatorModuleHitsCollection->insert(pHit);   	    
    return true;
}

void LNGSNeutronDetectorScintillatorModuleSD::EndOfEvent(G4HCofThisEvent *)
{
/*	
   // For debuging purposes, print out all the hits
   G4int NbHits = pLNGSNeutronDetectorScintillatorModuleHitsCollection->entries();
   G4cout << "\n-------->Hits Collection: in this event there are " << NbHits
            << " hits in the scintillator modules: " << G4endl;
   for (G4int i=0;i<NbHits;i++) (*pLNGSNeutronDetectorScintillatorModuleHitsCollection)[i]->Print();
*/
}
