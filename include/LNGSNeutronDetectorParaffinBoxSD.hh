#ifndef LNGSNeutronDetectorParaffinBoxSD_HH
#define LNGSNeutronDetectorParaffinBoxSD_HH 1

#include <G4VSensitiveDetector.hh>

#include "LNGSNeutronDetectorParaffinBoxHit.hh"

class G4Step;
class G4HCofThisEvent;

class LNGSNeutronDetectorParaffinBoxSD: public G4VSensitiveDetector
{
    public:
        //Constructor
        LNGSNeutronDetectorParaffinBoxSD(G4String pName);
        //Destructor
        ~LNGSNeutronDetectorParaffinBoxSD();

        //mandatory base class
        G4bool ProcessHits(G4Step *pStep, G4TouchableHistory *pHistory);

        //optional functions
        void Initialize(G4HCofThisEvent *pHitsCollectionOfThisEvent);
        void EndOfEvent(G4HCofThisEvent *pHitsCollectionOfThisEvent);

    private:
        LNGSNeutronDetectorParaffinBoxHitsCollection *pLNGSNeutronDetectorParaffinBoxHitsCollection;
//        std::map<int,G4String> pParticleName;
};

#endif

