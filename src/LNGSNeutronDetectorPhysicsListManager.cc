////////////////////////////////////////////////////////////////////////////////
/*
This class is a movable physics list manager, which can set the capture
models in the G4ParticleHPCaptureFS_Gd class and also edit the defaults
in the LNGSNeutronDetectorPhysicsList.cc class. By nature,
the class is instantiated as a shared pointer across different classes.
Due to the previous problems, the physics list messenger is not tied to
this manager, but to the physics list class.
********************************************************************************
Change log
    Dec-10-2021 - Initial submission
    Jan-13-2021 - The messenger detached. It is now assosicated
                  with the physics list class.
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
}	
