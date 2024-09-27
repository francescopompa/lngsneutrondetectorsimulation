#ifndef LNGSNeutronDetectorBGOSD_HH
#define LNGSNeutronDetectorBGOSD_HH 1

#include <G4VSensitiveDetector.hh>

#include "LNGSNeutronDetectorBGOHit.hh"

class G4Step;
class G4HCofThisEvent;

class LNGSNeutronDetectorBGOSD: public G4VSensitiveDetector
{
    public:
        //Constructor
        LNGSNeutronDetectorBGOSD(G4String pName);
        //Destructor
        ~LNGSNeutronDetectorBGOSD();

        //mandatory base class
        G4bool ProcessHits(G4Step *pStep, G4TouchableHistory *pHistory);

        //optional functions
        void Initialize(G4HCofThisEvent *pHitsCollectionOfThisEvent);
        void EndOfEvent(G4HCofThisEvent *pHitsCollectionOfThisEvent);

	G4double BirksCorrection(const G4Step* aStep);

    private:
        LNGSNeutronDetectorBGOHitsCollection *pLNGSNeutronDetectorBGOHitsCollection;
//        std::map<int,G4String> pParticleName;
};

#endif

