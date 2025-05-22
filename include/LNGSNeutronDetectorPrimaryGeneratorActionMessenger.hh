#ifndef LNGSNeutronDetectorPrimaryGeneratorActionMessenger_HH
#define LNGSNeutronDetectorPrimaryGeneratorActionMessenger_HH 1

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
class LNGSNeutronDetectorPrimaryGeneratorAction;


class LNGSNeutronDetectorPrimaryGeneratorActionMessenger: public G4UImessenger
{

    public:
        LNGSNeutronDetectorPrimaryGeneratorActionMessenger(LNGSNeutronDetectorPrimaryGeneratorAction* pPrimaryGeneratorAction);
        ~LNGSNeutronDetectorPrimaryGeneratorActionMessenger();
        void SetNewValue(G4UIcommand* command, G4String newValue);

    private:
        LNGSNeutronDetectorPrimaryGeneratorAction* PrimaryGeneratorAction;
        G4UIdirectory *PrimaryGeneratorCmdDir;
        G4UIcmdWithABool* PrimaryGeneratorUseAmBeSourceCmd;
        G4UIcmdWithABool* PrimaryGeneratorUseAmBoronSourceCmd;
//        G4UIcmdWithABool* PrimaryGeneratorUseGPSCmd;

};

#endif


