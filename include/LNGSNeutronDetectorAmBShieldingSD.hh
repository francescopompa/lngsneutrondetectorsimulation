#ifndef LNGSNeutronDetectorAmBShieldingSD_HH
#define LNGSNeutronDetectorAmBShieldingSD_HH 1

#include <G4VSensitiveDetector.hh>

#include "LNGSNeutronDetectorAmBShieldingHit.hh"

class G4Step;
class G4HCofThisEvent;

class LNGSNeutronDetectorAmBShieldingSD: public G4VSensitiveDetector
{
    public:
        //Constructor
        LNGSNeutronDetectorAmBShieldingSD(G4String pName);
        //Destructor
        ~LNGSNeutronDetectorAmBShieldingSD();

        //mandatory base class
        G4bool ProcessHits(G4Step *pStep, G4TouchableHistory *pHistory);

        //optional functions
        void Initialize(G4HCofThisEvent *pHitsCollectionOfThisEvent);
        void EndOfEvent(G4HCofThisEvent *pHitsCollectionOfThisEvent);

    private:
        LNGSNeutronDetectorAmBShieldingHitsCollection *pLNGSNeutronDetectorAmBShieldingHitsCollection;
//        std::map<int,G4String> pParticleName;
};

#endif

