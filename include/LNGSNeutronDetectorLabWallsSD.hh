#ifndef LNGSNeutronDetectorLabWallsSD_HH
#define LNGSNeutronDetectorLabWallsSD_HH 1

#include <G4VSensitiveDetector.hh>

#include "LNGSNeutronDetectorLabWallsHit.hh"

class G4Step;
class G4HCofThisEvent;

class LNGSNeutronDetectorLabWallsSD: public G4VSensitiveDetector
{
    public:
        //Constructor
        LNGSNeutronDetectorLabWallsSD(G4String pName);
        //Destructor
        ~LNGSNeutronDetectorLabWallsSD();

        //mandatory base class
        G4bool ProcessHits(G4Step *pStep, G4TouchableHistory *pHistory);

        //optional functions
        void Initialize(G4HCofThisEvent *pHitsCollectionOfThisEvent);
        void EndOfEvent(G4HCofThisEvent *pHitsCollectionOfThisEvent);

    private:
        LNGSNeutronDetectorLabWallsHitsCollection *pLNGSNeutronDetectorLabWallsHitsCollection;
//        std::map<int,G4String> pParticleName;
};

#endif

