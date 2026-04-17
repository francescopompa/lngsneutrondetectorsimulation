#ifndef LNGSNeutronDetectorAnalysisMessenger_HH
#define LNGSNeutronDetectorAnalysisMessenger_HH 1

//
//Geant4 Includes
//
#include <globals.hh>
#include <G4UImessenger.hh>

//
// Geant4 Class Forwarding
//
class G4UIcommand;
class G4UIdirectory;
class G4UIcmdWithAnInteger;
class G4UIcmdWithoutParameter;
class G4UIcmdWithAString;
class G4UIcmdWithABool;
class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWithADouble; 

//
// Project Class Forwarding
//
class LNGSNeutronDetectorAnalysisManager;


class LNGSNeutronDetectorAnalysisMessenger: public G4UImessenger
{

    public:
        LNGSNeutronDetectorAnalysisMessenger(LNGSNeutronDetectorAnalysisManager* pAnalysisManager);
        ~LNGSNeutronDetectorAnalysisMessenger();
        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:
	LNGSNeutronDetectorAnalysisManager* analysisManager;
        G4UIdirectory *analysisCmdDir;
	G4UIcmdWithAString* analysisOutputDirCmd;
	G4UIcmdWithAString* analysisOutputFileCmd;
	G4UIcmdWithABool* analysisSaveNonZeroEnergyStepsOnlyCmd;
	G4UIcmdWithABool* analysisSavePositionInScintillatorCmd;
	G4UIcmdWithABool* analysisSaveLabWallHitsCmd;
	G4UIcmdWithABool* analysisSaveParaffinBoxHitsCmd;

};

#endif
