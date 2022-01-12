#ifndef LNGSNeutronDetectorPhysicsListManager_HH
#define LNGSNeutronDetectorPhysicsListManager_HH 1

#include <memory>
#include "globals.hh"
#include "LNGSNeutronDetectorPhysicsListMessenger.hh"

class LNGSNeutronDetectorPhysicsListManager
{

    private:
        // Singleton constructors have to be private
        LNGSNeutronDetectorPhysicsListManager();	    

    public:
        // Create a singleton
	LNGSNeutronDetectorPhysicsListManager(LNGSNeutronDetectorPhysicsListManager const&) = delete;
        void operator=(LNGSNeutronDetectorPhysicsListManager const&) = delete;
        ~LNGSNeutronDetectorPhysicsListManager();
	//  Get instance
        static std::shared_ptr<LNGSNeutronDetectorPhysicsListManager> GetInstance();

	G4bool GetDiceboxGd(){return useDiceboxGd;}
	void SetDiceboxGd(G4bool val){useDiceboxGd = val;}

	G4bool GetPhotonEvaporation(){return usePhotonEvaporation;}
	void SetPhotonEvaporation(G4bool val){usePhotonEvaporation=val;}

        G4bool GetFinalState(){return useFinalState;}
	void SetFinalState(G4bool val){useFinalState=val;}

    private:
    
        G4bool useDiceboxGd;
        G4bool usePhotonEvaporation;
        G4bool useFinalState; // This may be reduntant to define, but anyways
        LNGSNeutronDetectorPhysicsListMessenger *pPhysicsListMessenger;	

};
#endif
