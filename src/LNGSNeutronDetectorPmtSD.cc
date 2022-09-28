#include <G4HCofThisEvent.hh>
#include <G4Step.hh>
#include <G4VProcess.hh>
#include <G4ThreeVector.hh>
#include <G4PhysicalConstants.hh>
#include <G4SystemOfUnits.hh>
#include <G4UnitsTable.hh>
#include <G4SDManager.hh>
#include <G4ios.hh>
#include <G4VPhysicalVolume.hh>
#include <G4PVReplica.hh>
#include <Randomize.hh>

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
    	G4double dEnergyKinetic = pStep->GetPreStepPoint()->GetKineticEnergy();
	G4double wavelength_nm = (1.2398/(dEnergyKinetic/keV));
//	G4cout <<"Wavelength in nm = " << wavelength_nm << G4endl;
	G4double wavelength = wavelength_nm*nm;
        LNGSNeutronDetectorPmtHit* pHit = new LNGSNeutronDetectorPmtHit();
//        G4cout << "PMT hit in module " << pTrack->GetTouchable()->GetVolume(4)->GetCopyNo() << G4endl;
        pHit->SetPmtNumber(pTrack->GetTouchable()->GetVolume(4)->GetCopyNo()); // Cathode=4, Window=3
        pHit->SetTime(pStep->GetPreStepPoint()->GetGlobalTime()); // time when photon hits the surface of the sensitive volume
        pHit->SetEnergy(dEnergyKinetic); // Store the kinetic energy and convert to a wavelength later
	pHit->SetWavelength(wavelength);
	pHit->SetParentID(pTrack->GetParentID());
	if (IsPheGenerated(wavelength_nm)) pHit->SetPheCount(1);
	else pHit->SetPheCount(0);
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

// This function is used to simulate the PMT quantum efficiency
G4bool LNGSNeutronDetectorPmtSD::IsPheGenerated(G4double x)
{
	
    // I fit a 3rd order polynomial to the PMT QE curves presented
    // in the Hamamatsu and ET Enterprises datasheets. The fit function is accurate only
    // in 380-550 nm range. Our scintillation spectrum is between 400-520 nm.
    // The function takes the wavelength as an input parameter
    // and returns the quantum efficiency in the unit of percentage (20%, 15%, etc)

    if (x < 380 || x > 550 ){
        G4cout << "LNGSNeutronDetectorPmtSD::Invalid wavelength range!!!" << G4endl;
        return false;	
    }
//    G4double QE = -252.513 + 1.79433*x - 0.003691*x*x + 0.00000235033*x*x*x; // Hamamatsu R6091
    G4double QE = -273.555 + 2.03476*x - 0.004332621*x*x + 0.00000283258*x*x*x; // ET Enterprises 9302B
//    G4cout <<"QE = " << QE << G4endl;
    if (QE < 0. || QE > 100.){
        G4cout << "LNGSNeutronDetectorPmtSD::Invalid QE!!!" << G4endl;
	return false;
    }
    // Rescale QE
    QE = QE / 100.;
//    G4cout <<"New QE = " << QE << G4endl;

    // Choose a random number. If it is greater than QE, no photoelectrons.    
    G4double rand = G4UniformRand();
//    G4cout << "rand = " << rand << G4endl;
    if (rand > QE) return false;
    else return true;
}	

