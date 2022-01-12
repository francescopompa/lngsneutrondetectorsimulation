////////////////////////////////////////////////////////////////////////////////
/*
This class is a movable physics list manager, which can set the capture
models in the G4ParticleHPCaptureFS_Gd class and also edit the defaults
in the LNGSNeutronDetectorPhysicsList.cc class. By nature,
the class is instantiated as a shared pointer across different classes.
The physics list messenger is connected to this manager,
rather than the physics list class itself.
********************************************************************************
Change log
    Dec-10-2021 - Initial submission
*/
////////////////////////////////////////////////////////////////////////////////

// Project Includes
#include "LNGSNeutronDetectorPhysicsListManager.hh"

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

    static std::shared_ptr<LNGSNeutronDetectorPhysicsListManager> instance(new LNGSNeutronDetectorPhysicsListManager());
    return instance;    
	
}


//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorPhysicsListManager()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorPhysicsListManager::~LNGSNeutronDetectorPhysicsListManager()
{
// Trying to delete the messenger gives seg-faults.
// Thus, the line below must be commented out.	
//    delete pPhysicsListMessenger;	
}	
