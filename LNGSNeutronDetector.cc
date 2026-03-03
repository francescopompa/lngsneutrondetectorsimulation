//
// C++ Includes
//
#include <string>
#include <sstream>
#include <unistd.h>
#include <time.h>
#include <getopt.h>
#include <memory>

//
// Geant4 Includes
//
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4UIterminal.hh"
#include "G4UItcsh.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"
#include "G4ios.hh"
#include "G4Types.hh"
#include "Randomize.hh"

//
// Project Includes
//
#include "LNGSNeutronDetectorConstruction.hh"
#include "LNGSNeutronDetectorPhysicsList.hh"
#include "LNGSNeutronDetectorPrimaryGeneratorAction.hh"
#include "LNGSNeutronDetectorRunAction.hh"
#include "LNGSNeutronDetectorEventAction.hh"
#include "LNGSNeutronDetectorStackingAction.hh"
#include "LNGSNeutronDetectorSteppingAction.hh"
#include "LNGSNeutronDetectorAnalysisManager.hh"
#include "LNGSNeutronDetectorPhysicsListManager.hh"

//------++++++------++++++------++++++------++++++
//                  PrintUsage()
//------++++++------++++++------++++++------++++++

void PrintUsage()
{

    G4cout << "\n Usage : \n" << G4endl;
    G4cout << "./build/bin/LNGSNeutronDetector [-m mainMacroFile] [-v visMacroFile] [-p preRunMacroFile] " << G4endl;
    G4cout << "Overview of available options: " << G4endl;
    G4cout << "-m:     The main macro that establishes the number of events and the type of particles generated. \n" 
           << "-v:     The macro that visualizes the detector and/or physics events.  \n"
           << "-p:     The pre-run macro that sets the detector/run/physics features." << G4endl;
    exit(EXIT_FAILURE);
}

//------++++++------++++++------++++++------++++++
//                  MainFunction()
//------++++++------++++++------++++++------++++++
// Based on Darwin project's main file

int main(int argc, char** argv)//
{

    int c = 0; // switch
    bool mainMacroFileUsed = false;
    bool visMacroFileUsed = false;
    bool preRunMacroFileUsed = false;

    std::string mainMacroFileName, visMacroFileName, preRunMacroFileName;
    std::string hCommand;

    while((c = getopt(argc,argv,"m:v:p:")) != -1)
    {
        switch(c)
        {
            case 'm':
                mainMacroFileUsed = true;
                mainMacroFileName = optarg;
		G4cout << "Main macro file name : " << mainMacroFileName << G4endl;
                break;
	 
	    case 'v':
		visMacroFileUsed = true;
		visMacroFileName = optarg;
		G4cout << "Visual macro file name : " << visMacroFileName << G4endl;
		break;

	    case 'p':
	        preRunMacroFileUsed = true;
	        preRunMacroFileName = optarg;
		G4cout << "Pre run macro file name : " << preRunMacroFileName << G4endl;
	        break;
            
	    default:
	        PrintUsage();	
        }
    }    
  
    // Detect interactive mode (if no arguments) and define UI session
    //
    G4UIExecutive* ui = 0;
    if ( visMacroFileUsed ) {
        ui = new G4UIExecutive(argc, argv);
    }

    // Choose the Random engine
    G4Random::setTheEngine(new CLHEP::MTwistEngine); // Ranecu was chosen by Darwin

    G4RunManager* runManager = new G4RunManager;
    
    // UserInitialization classes - mandatory
 
    // Detector construction
    LNGSNeutronDetectorConstruction* detectorConstruction = new LNGSNeutronDetectorConstruction();
    runManager->SetUserInitialization(detectorConstruction);

    // Physics List Manager
    auto physicsListManager = LNGSNeutronDetectorPhysicsListManager::GetInstance();

    // Physics List 
    G4VUserPhysicsList* physicsList = new LNGSNeutronDetectorPhysicsList();
//    physicsList->SetVerboseLevel(1);   
    runManager->SetUserInitialization(physicsList);
    
    // Visualization manager
    G4VisManager* visManager = new G4VisExecutive;
    visManager->SetVerboseLevel(1);   
    visManager->Initialize();
    
    // Analysis manager
    LNGSNeutronDetectorAnalysisManager *analysisManager = new LNGSNeutronDetectorAnalysisManager(); 

    // UserAction classes
   
    // Run Action
    LNGSNeutronDetectorRunAction* runAction = new LNGSNeutronDetectorRunAction(analysisManager);
    runManager->SetUserAction(runAction);

    // Event Action
    LNGSNeutronDetectorEventAction* eventAction = new LNGSNeutronDetectorEventAction(analysisManager);
    runManager->SetUserAction(eventAction);

    // Stacking Action
    LNGSNeutronDetectorStackingAction* stackingAction = new LNGSNeutronDetectorStackingAction(analysisManager);
    runManager->SetUserAction(stackingAction);

    // Stepping Action
    LNGSNeutronDetectorSteppingAction* steppingAction = new LNGSNeutronDetectorSteppingAction();
    runManager->SetUserAction(steppingAction);

    // Primary Generator Action
    LNGSNeutronDetectorPrimaryGeneratorAction* genAction = new LNGSNeutronDetectorPrimaryGeneratorAction();
    runManager->SetUserAction(genAction);


    // Get the pointer to the User Interface manager
    G4UImanager* UImanager = G4UImanager::GetUIpointer();

    // Load the pre-initial macro if it is specificed
    // It is essential that this is done before initializing the G4 kernel
    if (preRunMacroFileUsed){
        if (!preRunMacroFileName.empty()){	    
            hCommand = "/control/execute " + preRunMacroFileName;
            analysisManager->AddMacro(preRunMacroFileName);
            UImanager->ApplyCommand(hCommand);
	}    
    }	 

    // Initialize G4 kernel
    runManager->Initialize();  

    // Batch mode
    if (!visMacroFileUsed){
        if (!mainMacroFileName.empty()){	
            hCommand = "/control/execute " + mainMacroFileName;
            analysisManager->AddMacro(mainMacroFileName);
	    UImanager->ApplyCommand(hCommand);
	}
    }
    // Interactive mode
    else {
	if (!visMacroFileName.empty()){
	    hCommand = "/control/execute " + visMacroFileName;
            analysisManager->AddMacro(visMacroFileName);
	    UImanager->ApplyCommand(hCommand);
	    ui->SessionStart();
	    delete ui;
	}
    }

    // Job termination
    // Free the store: user actions, physics_list and detector_description are
    // owned and deleted by the run manager, so they should not be deleted
    // in the main() program !

    delete analysisManager;
    delete visManager;
    delete runManager;

    return 0;
}
