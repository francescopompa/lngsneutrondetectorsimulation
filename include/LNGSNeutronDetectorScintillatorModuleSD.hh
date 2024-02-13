#ifndef LNGSNeutronDetectorScintillatorModuleSD_HH
#define LNGSNeutronDetectorScintillatorModuleSD_HH 1

#include <G4VSensitiveDetector.hh>

#include "LNGSNeutronDetectorScintillatorModuleHit.hh"

class G4Step;
class G4HCofThisEvent;

class LNGSNeutronDetectorScintillatorModuleSD: public G4VSensitiveDetector
{
    public:
        //Constructor
        LNGSNeutronDetectorScintillatorModuleSD(G4String pName);
        //Destructor
        ~LNGSNeutronDetectorScintillatorModuleSD();

        //mandatory base class
        G4bool ProcessHits(G4Step *pStep, G4TouchableHistory *pHistory);

        //optional functions
        void Initialize(G4HCofThisEvent *pHitsCollectionOfThisEvent);
        void EndOfEvent(G4HCofThisEvent *pHitsCollectionOfThisEvent);

	G4double BirksCorrection(const G4Step* aStep);

    private:
        LNGSNeutronDetectorScintillatorModuleHitsCollection *pLNGSNeutronDetectorScintillatorModuleHitsCollection;
//        std::map<int,G4String> pParticleName;
};

#endif

