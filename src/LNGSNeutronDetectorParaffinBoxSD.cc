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

#include "LNGSNeutronDetectorParaffinBoxSD.hh"

LNGSNeutronDetectorParaffinBoxSD::LNGSNeutronDetectorParaffinBoxSD(G4String pName): G4VSensitiveDetector(pName)
{
    collectionName.insert("ParaffinBoxHitsCollection");
}

LNGSNeutronDetectorParaffinBoxSD::~LNGSNeutronDetectorParaffinBoxSD()
{

}

void LNGSNeutronDetectorParaffinBoxSD::Initialize(G4HCofThisEvent* pHitsCollectionOfThisEvent)
{
    pLNGSNeutronDetectorParaffinBoxHitsCollection = new LNGSNeutronDetectorParaffinBoxHitsCollection(SensitiveDetectorName, collectionName[0]);

    static G4int iHitsCollectionID = -1;

    if(iHitsCollectionID < 0)
        iHitsCollectionID = G4SDManager::GetSDMpointer()->GetCollectionID(collectionName[0]);
    
    pHitsCollectionOfThisEvent->AddHitsCollection(iHitsCollectionID, pLNGSNeutronDetectorParaffinBoxHitsCollection);

//   pParticleName.clear();
}

G4bool LNGSNeutronDetectorParaffinBoxSD::ProcessHits(G4Step* pStep, G4TouchableHistory *)
{
    // This class is manipulated to decrease the size of the simulation output significantly
    // The essential idea is to only store the very first hit in the paraffin box volume induced by neutron interaction
    // As a result, the number of paraffin box hits will either be 0 or 1.
    // The time of the paraffin box hit will be compared to the scintillator hit to determine
    // whether the neutron is direct or indirect.	
    G4double dEnergyDeposited = pStep->GetTotalEnergyDeposit();
    G4Track *pTrack = pStep->GetTrack();
    if ( dEnergyDeposited == 0.) return false; // Discard hits that don't deposit any energy
   
    // Ignore optical photons for now
    if (strcmp(pTrack->GetDefinition()->GetParticleName(), "opticalphoton") == 0) return false;
    // Ignore hits due to electrons, positrons and gammas
    if (strcmp(pTrack->GetDefinition()->GetParticleName(), "e-") == 0) return false;
    if (strcmp(pTrack->GetDefinition()->GetParticleName(), "e+") == 0) return false;
    if (strcmp(pTrack->GetDefinition()->GetParticleName(), "gamma") == 0) return false;
    // If there is already an entry in the hit collection, do not add any more hits
//    G4int NbHits = pLNGSNeutronDetectorParaffinBoxHitsCollection->entries();
//    if (NbHits > 0) return false;
    
    LNGSNeutronDetectorParaffinBoxHit* pHit = new LNGSNeutronDetectorParaffinBoxHit();

    pHit->SetParticleName(pTrack->GetDefinition()->GetParticleName());
    pHit->SetProcessName(pStep->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName());

    if(pTrack->GetCreatorProcess())
        pHit->SetCreatorProcessName(pTrack->GetCreatorProcess()->GetProcessName());
    else
        pHit->SetCreatorProcessName(G4String("Null"));
/*	
    // Get volume of the current step
    G4TouchableHistory* theTouchable = (G4TouchableHistory*)(pStep->GetPreStepPoint()->GetTouchable());
    pHit->SetVolumeName(theTouchable->GetVolume()->GetName());
*/
    //Put energy information therein
    pHit->SetEnergyDeposit(dEnergyDeposited);
    pHit->SetEnergyKinetic(pStep->GetPreStepPoint()->GetKineticEnergy()); // Kinetic energy prior to the energy deposition
    //Set time
    pHit->SetTime(pTrack->GetGlobalTime());
    // Set trackID and parentID
    pHit->SetTrackID(pTrack->GetTrackID());
    pHit->SetParentID(pTrack->GetParentID());

    pLNGSNeutronDetectorParaffinBoxHitsCollection->insert(pHit);   	    
    return true;
}

void LNGSNeutronDetectorParaffinBoxSD::EndOfEvent(G4HCofThisEvent *)
{
/*	
   // For debuging purposes, print out all the hits
   G4int NbHits = pLNGSNeutronDetectorParaffinBoxHitsCollection->entries();
   G4cout << "\n-------->Hits Collection: in this event there are " << NbHits
            << " hits in the lab wall: " << G4endl;
   for (G4int i=0;i<NbHits;i++) (*pLNGSNeutronDetectorParaffinBoxHitsCollection)[i]->Print();
*/
}
