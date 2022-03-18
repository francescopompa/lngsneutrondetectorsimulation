#ifndef LNGSNeutronDetectorPmtSD_HH
#define LNGSNeutronDetectorPmtSD_HH 1

#include <G4VSensitiveDetector.hh>

#include "LNGSNeutronDetectorPmtHit.hh"

class G4Step;
class G4HCofThisEvent;

class LNGSNeutronDetectorPmtSD: public G4VSensitiveDetector
{
    public:
        //Constructor
        LNGSNeutronDetectorPmtSD(G4String pName);
        //Destructor
        ~LNGSNeutronDetectorPmtSD();

        //mandatory base class
        G4bool ProcessHits(G4Step *pStep, G4TouchableHistory *pHistory);

        //optional functions
        void Initialize(G4HCofThisEvent *pHitsCollectionOfThisEvent);
        void EndOfEvent(G4HCofThisEvent *pHitsCollectionOfThisEvent);
	G4bool IsPheGenerated(G4double wavelength);

    private:
        LNGSNeutronDetectorPmtHitsCollection *pLNGSNeutronDetectorPmtHitsCollection;
};

#endif

