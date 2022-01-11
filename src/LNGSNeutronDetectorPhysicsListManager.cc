////////////////////////////////////////////////////////////////////////////////
/*
This class is to  define the neutron capture model manager, which sets the capture
models in the G4ParticleHPCaptureFS_Gd class.
********************************************************************************
Change log
    Dec-10-2021 - Initial submission
*/
////////////////////////////////////////////////////////////////////////////////

// Project Includes
#include "LNGSNeutronDetectorPhysicsListManager.hh"

//LNGSNeutronDetectorPhysicsListManager *LNGSNeutronDetectorPhysicsListManager::ptrPhysicsListManager = NULL;

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorPhysicsListManager()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorPhysicsListManager::LNGSNeutronDetectorPhysicsListManager()
{

    useDiceboxGd = false;	
    usePhotonEvaporation = false;
    useFinalState = false;
    pPhysicsListMessenger = new LNGSNeutronDetectorPhysicsListMessenger(this);
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                      GetInstance()
//------++++++------++++++------++++++------++++++------++++++------++++++------

std::shared_ptr<LNGSNeutronDetectorPhysicsListManager> LNGSNeutronDetectorPhysicsListManager::GetInstance()
{
/*
    if (ptrPhysicsListManager == NULL){
        ptrPhysicsListManager = new LNGSNeutronDetectorPhysicsListManager();
    }
    return ptrPhysicsListManager;
*/

    static std::shared_ptr<LNGSNeutronDetectorPhysicsListManager> instance(new LNGSNeutronDetectorPhysicsListManager());
    return instance;    
	
}


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorPhysicsListManager()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorPhysicsListManager::~LNGSNeutronDetectorPhysicsListManager()
{
//    delete pPhysicsListMessenger;	
}	
