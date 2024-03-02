//
// C++ Includes
//
#include <map>
using std::map;
//
// Geant4 Includes
//
#include "globals.hh"
#include <G4Step.hh>
#include <G4ThreeVector.hh>
#include <G4ios.hh>
#include <G4VPhysicalVolume.hh>
#include <G4VTouchable.hh>
#include <G4SystemOfUnits.hh>
#include <G4ParticleTypes.hh>
#include <G4NavigationHistory.hh>
#include <Randomize.hh>
//
// Project Includes
//
#include "LNGSNeutronDetectorStackingAction.hh"
#include "LNGSNeutronDetectorAnalysisManagerBase.hh"


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        LNGSNeutronDetectorStackingAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorStackingAction::LNGSNeutronDetectorStackingAction(LNGSNeutronDetectorAnalysisManagerBase *pAnalysisManager)
{
    pointerAnalysisManagerBase = pAnalysisManager;
    pStackingActionMessenger = new LNGSNeutronDetectorStackingActionMessenger(this);
    useLCEMap = false;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ~LNGSNeutronDetectorStackingAction()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorStackingAction::~LNGSNeutronDetectorStackingAction()
{
    delete pStackingActionMessenger;	
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        NewStage()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorStackingAction::NewStage()
{
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        PrepareNewEvent()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorStackingAction::PrepareNewEvent()
{
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        ClassifyNewTrack()
//------++++++------++++++------++++++------++++++------++++++------++++++------
G4ClassificationOfNewTrack LNGSNeutronDetectorStackingAction::ClassifyNewTrack(const G4Track *pTrack)
{
    G4ClassificationOfNewTrack classification = fUrgent;
    if (useLCEMap){
	G4VTouchable *theTouchable = (G4VTouchable*) pTrack->GetTouchable();    
        if (strcmp(pTrack->GetDefinition()->GetParticleName(), "opticalphoton") == 0 && strcmp(theTouchable->GetVolume()->GetName(), "PlasticScintillator") == 0){
            classification = fKill;
	    G4ThreeVector localPoint;
            localPoint = theTouchable->GetHistory()->GetTopTransform().TransformPoint(pTrack->GetPosition());
	    if (IsPmtHit(localPoint)){
                G4int superModuleNumber = theTouchable->GetVolume(1)->GetCopyNo();	    
	        G4int parentID = pTrack->GetParentID();
		G4double energykeV = (pTrack->GetKineticEnergy()/keV);
		G4double wavelength = 1.2398/energykeV;
		G4int pheNumber = PheNumber(wavelength);
	        pointerAnalysisManagerBase->SaveLCEMapHit(superModuleNumber, parentID, wavelength, pheNumber);	    
    	    }
	}	        
    }    
    return classification;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        GetXIndex()
//------++++++------++++++------++++++------++++++------++++++------++++++------
G4int LNGSNeutronDetectorStackingAction::GetXIndex(G4float x)
{
    // X side runs from -124.3 mm to 125.7 mm.
    // 125.7 mm is where PMT face ise
    // x index increases with x values
    G4float a = x+124.3;
    G4int b = G4int(a/5.);
    if (x < -124.3 || x > 125.71) {
        G4cout << "We have a problem Houston:: X value is way too large" << G4endl;
        G4cout << "X = " << x << G4endl;
    }	
    if (b < 0) b=0;
    if (b > 49) b=49; // Make sure the indices are fine
    return b;		
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        GetYZIndex()
//------++++++------++++++------++++++------++++++------++++++------++++++------
G4int LNGSNeutronDetectorStackingAction::GetYZIndex(G4float x)
{
    // yz indices increases as yz values increase
    // YZ sides run from -25. mm to 25. mm
    G4float a;
    G4int b;
    a = x+25.0;
    b = G4int(a/5.);
    if (x < -25.0 || x > 25.0){
        G4cout << "We have a problem Houston:: Y or Z value is way too large" << G4endl;
        G4cout << "Y or Z = " << x << G4endl;
    }
    if (b < 0) b=0;
    if (b > 9) b = 9;
    return b;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        IsPmtHit()
//------++++++------++++++------++++++------++++++------++++++------++++++------
G4bool LNGSNeutronDetectorStackingAction::IsPmtHit(G4ThreeVector localPos)
{
    G4float x = localPos.x()/mm; G4float y = localPos.y()/mm; G4float z = localPos.z()/mm;
    G4int cellX = GetXIndex(x);
    G4int cellY = GetYZIndex(y);
    G4int cellZ = GetYZIndex(z);

    G4double LCE = LCEMapArray[cellX][cellY][cellZ];
//    G4cout << "LCE = " << LCE << G4endl;
    G4double rand = G4UniformRand();
//    G4cout << "rand = " << rand << G4endl;
    if (rand > LCE) return false;
    else return true;

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                        PheNumber()
//------++++++------++++++------++++++------++++++------++++++------++++++------
G4int LNGSNeutronDetectorStackingAction::PheNumber(G4double x)
{	
    // I fit a 3rd order polynomial to the PMT QE curves presented
    // in the Hamamatsu and ET Enterprises datasheets. The fit function is accurate only
    // in 380-550 nm range. Our scintillation spectrum is between 400-520 nm.
    // The function takes the wavelength as an input parameter
    // and returns the quantum efficiency in the unit of percentage (20%, 15%, etc)

    if (x < 380 || x > 550 ){
        G4cout << "LNGSNeutronDetectorStackingAction::PheNumber::Invalid wavelength range!!!" << G4endl;
        return 0;
    }
    G4double QE = -273.555 + 2.03476*x - 0.004332621*x*x + 0.00000283258*x*x*x; // ET Enterprises 9302B
    if (QE < 0. || QE > 100.){
        G4cout << "LNGSNeutronDetectorStackingAction::PheNumber::Invalid QE!!!" << G4endl;
        return 0;
    }
    // Rescale QE
    QE = QE / 100.;
//    G4cout <<"QE = " << QE << G4endl;

    // Choose a random number. If it is greater than QE, no photoelectrons.
    G4double rand = G4UniformRand();
//    G4cout << "randQE = " << rand << G4endl;
    if (rand > QE) return 0;
    else return 1;
}
