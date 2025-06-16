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

#include "LNGSNeutronDetectorAmBShieldingSD.hh"

LNGSNeutronDetectorAmBShieldingSD::LNGSNeutronDetectorAmBShieldingSD(G4String pName): G4VSensitiveDetector(pName)
{
    collectionName.insert("AmBShieldingHitsCollection");
}

LNGSNeutronDetectorAmBShieldingSD::~LNGSNeutronDetectorAmBShieldingSD()
{

}

void LNGSNeutronDetectorAmBShieldingSD::Initialize(G4HCofThisEvent* pHitsCollectionOfThisEvent)
{
    pLNGSNeutronDetectorAmBShieldingHitsCollection = new LNGSNeutronDetectorAmBShieldingHitsCollection(SensitiveDetectorName, collectionName[0]);

    static G4int iHitsCollectionID = -1;

    if(iHitsCollectionID < 0)
        iHitsCollectionID = G4SDManager::GetSDMpointer()->GetCollectionID(collectionName[0]);
    
    pHitsCollectionOfThisEvent->AddHitsCollection(iHitsCollectionID, pLNGSNeutronDetectorAmBShieldingHitsCollection);

//   pParticleName.clear();
}

G4bool LNGSNeutronDetectorAmBShieldingSD::ProcessHits(G4Step* pStep, G4TouchableHistory *)
{
    G4double dEnergyDeposited = pStep->GetTotalEnergyDeposit();
    G4Track *pTrack = pStep->GetTrack();
//    if ( dEnergyDeposited == 0.) return false;
   
    // Ignore optical photons for now
    if (strcmp(pTrack->GetDefinition()->GetParticleName(), "opticalphoton") == 0) return false;
    
    LNGSNeutronDetectorAmBShieldingHit* pHit = new LNGSNeutronDetectorAmBShieldingHit();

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

    pLNGSNeutronDetectorAmBShieldingHitsCollection->insert(pHit);   	    
    return true;
}

void LNGSNeutronDetectorAmBShieldingSD::EndOfEvent(G4HCofThisEvent *)
{
/*	
   // For debuging purposes, print out all the hits
   G4int NbHits = pLNGSNeutronDetectorAmBShieldingHitsCollection->entries();
   G4cout << "\n-------->Hits Collection: in this event there are " << NbHits
            << " hits in the gamma shield: " << G4endl;
   for (G4int i=0;i<NbHits;i++) (*pLNGSNeutronDetectorAmBShieldingHitsCollection)[i]->Print();
*/
}
