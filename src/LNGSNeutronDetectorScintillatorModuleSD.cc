#include <G4HCofThisEvent.hh>
#include <G4Step.hh>
#include <G4VProcess.hh>
#include <G4ThreeVector.hh>
#include <G4SDManager.hh>
#include <G4ios.hh>
#include <G4VPhysicalVolume.hh>
#include <G4PVReplica.hh>
#include <G4LossTableManager.hh>
#include <G4SystemOfUnits.hh>
#include <G4ParticleTypes.hh>

#include <map>

using std::map;

#include "LNGSNeutronDetectorScintillatorModuleSD.hh"
#include "LNGSNeutronDetectorMaterials.hh"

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
    G4double dEnergyDepositedBirksCorrected = 0.;
    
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
        dEnergyDepositedBirksCorrected = BirksCorrection(pStep);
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
    pHit->SetEnergyDepositBirksCorrected(dEnergyDepositedBirksCorrected);
    pHit->SetEnergyKinetic(pStep->GetPreStepPoint()->GetKineticEnergy()); // Kinetic energy prior to the energy deposition
    //Set time
    pHit->SetTime(pTrack->GetGlobalTime());
    // Set trackID and parentID
    pHit->SetTrackID(pTrack->GetTrackID());
    pHit->SetParentID(pTrack->GetParentID());

    pLNGSNeutronDetectorScintillatorModuleHitsCollection->insert(pHit);   	    
    return true;
}

G4double LNGSNeutronDetectorScintillatorModuleSD::BirksCorrection(const G4Step* pStep)
{

//    G4cout << "LNGSNeutronDetectorScintillatorModuleSD::BirksCorrection" << G4endl;
    // This part was taken from LZ simulation code
    G4double dE = pStep->GetTotalEnergyDeposit();
//    G4cout << "True energy deposit = " << dE/MeV <<" MeV" << G4endl;
//    G4cout << "True energy deposit = " << dE/keV <<" keV" << G4endl;
//    G4cout << "True energy deposit  = " << dE <<" (no unit)" << G4endl;
    if (!(dE > 0.)) return 0.;
    G4double dx = pStep->GetStepLength();
//    G4cout << "Step length = " << dx/cm <<" cm" << G4endl;
//    G4cout << "Step length = " << dx/mm <<" mm" << G4endl;
//    G4cout << "Step length = " << dx <<" (no unit)" << G4endl;
    G4double dE_dx = dE / dx;
    G4double dEvis = dE;
    G4Track *pTrack = pStep->GetTrack();
    G4String particle = pTrack->GetDefinition()->GetParticleName();
    if (!(particle=="gamma" || particle=="e-" || particle=="e+" || particle=="proton" || particle=="anti_proton")) return 0.;
    if (particle=="gamma"){
        G4LossTableManager* manager = G4LossTableManager::Instance();
        dE_dx = dE / manager->GetRange(G4Electron::Electron(), dE, pTrack->GetMaterialCutsCouple());
//      G4cout << "This is a x-ray" << G4endl;
    }
//    G4cout << "dE/dx = " << (dE/MeV)/(dx/cm) <<" MeV/cm" << G4endl;
//    G4cout << "dE/dx = " << (dE/dx) <<" (no unit)" << G4endl;
    LNGSNeutronDetectorMaterials *ptrMaterials = LNGSNeutronDetectorMaterials::GetInstance();
    G4double birkElectron = ptrMaterials->GetMaterial("PVT")->GetIonisation()->GetBirksConstant();
//    G4cout << "Birks constant = " << birkElectron/(cm/MeV) <<" cm/MeV" << G4endl;
//    G4cout << "Birks constant*dE_dx = " << birkElectron*dE_dx << " no unit" << G4endl;
    dEvis = dE/(1.+birkElectron*dE_dx);
//    G4cout <<"dEvis = " << dEvis/MeV << " MeV" << G4endl;
    return dEvis;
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
