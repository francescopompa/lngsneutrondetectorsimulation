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

#include "LNGSNeutronDetectorPmtSD.hh"

LNGSNeutronDetectorPmtSD::LNGSNeutronDetectorPmtSD(G4String pName): G4VSensitiveDetector(pName)
{
    collectionName.insert("PmtHitsCollection");
}

LNGSNeutronDetectorPmtSD::~LNGSNeutronDetectorPmtSD()
{

}

void LNGSNeutronDetectorPmtSD::Initialize(G4HCofThisEvent* pHitsCollectionOfThisEvent)
{
    pLNGSNeutronDetectorPmtHitsCollection = new LNGSNeutronDetectorPmtHitsCollection(SensitiveDetectorName, collectionName[0]);

    static G4int iHitsCollectionID = -1;

    if(iHitsCollectionID < 0)
        iHitsCollectionID = G4SDManager::GetSDMpointer()->GetCollectionID(collectionName[0]);

    pHitsCollectionOfThisEvent->AddHitsCollection(iHitsCollectionID, pLNGSNeutronDetectorPmtHitsCollection);

}

G4bool LNGSNeutronDetectorPmtSD::ProcessHits(G4Step* pStep, G4TouchableHistory *)
{
  // G4cerr << "LNGSNeutronDetectorPmtSD::ProcessHits()" << G4endl;
    G4Track *pTrack = pStep->GetTrack();

    if(pTrack->GetDefinition()->GetParticleName() == "opticalphoton")
    {
        LNGSNeutronDetectorPmtHit* pHit = new LNGSNeutronDetectorPmtHit();
//        G4cout << "PMT hit in module " << pTrack->GetTouchable()->GetVolume(4)->GetCopyNo() << G4endl;
        pHit->SetPmtNumber(pTrack->GetTouchable()->GetVolume(4)->GetCopyNo()); // Cathode=4, Window=3
        pHit->SetTime(pStep->GetPreStepPoint()->GetGlobalTime()); // time when photon hits the surface of the sensitive volume
        pHit->SetEnergy(pStep->GetPreStepPoint()->GetKineticEnergy()); // Store the kinetic energy and convert to a wavelength later
        pLNGSNeutronDetectorPmtHitsCollection->insert(pHit);

        pTrack->SetTrackStatus(fStopAndKill);
        return true;
    }
    else 
    {
        return false;
    }
}

void LNGSNeutronDetectorPmtSD::EndOfEvent(G4HCofThisEvent *)
{
/*
   // For debuging purposes, print out all the hits
   G4int NbHits = pLNGSNeutronDetectorPmtHitsCollection->entries();
   G4cout << "\n-------->Hits Collection: in this event there are " << NbHits
            << " hits in the PMTs: " << G4endl;
   for (G4int i=0;i<NbHits;i++) (*pLNGSNeutronDetectorPmtHitsCollection)[i]->Print();
*/
}

