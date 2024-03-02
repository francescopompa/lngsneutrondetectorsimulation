#ifndef LNGSNeutronDetectorAnalysisManagerBase_HH
#define LNGSNeutronDetectorAnalysisManagerBase_HH 1
///////////////////////////////////////////////////////////////////////////////
/*
 This is a base class for AnalysisManager. The framework was taken
 from Darwin simulation.
********************************************************************************
Change Log
    Sep-15-2021 - Initial submission
    Oct-29-2021 - Seed number added as an argument to the BeginOfRun function
    Feb-23-2024 - Light collection efficiency map hits are now stored via a function
*/
///////////////////////////////////////////////////////////////////////////////
// G4 Classes and Includes
class G4Run;
class G4Event;
class G4Step;
#include <globals.hh>

class LNGSNeutronDetectorAnalysisManagerBase{

    public:
        virtual ~LNGSNeutronDetectorAnalysisManagerBase(){};
    public:
        virtual void BeginOfRun(const G4Run *, G4long ){};
        virtual void EndOfRun(const G4Run *){};
        virtual void BeginOfEvent(const G4Event *){};
        virtual void EndOfEvent(const G4Event *){};
        virtual void Step(const G4Step *){};
	virtual void SaveLCEMapHit(G4int, G4int, G4double, G4int){};

};

#endif
