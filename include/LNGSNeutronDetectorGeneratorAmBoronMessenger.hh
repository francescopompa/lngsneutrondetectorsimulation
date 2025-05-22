#ifndef LNGSNeutronDetectorGeneratorAmBoronMessenger_HH
#define LNGSNeutronDetectorGeneratorAmBoronMessenger_HH 1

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
class G4UIcmdWith3VectorAndUnit;
//#include <G4UIcmdWith3VectorAndUnit.hh>

class G4SingleParticleSource;


class LNGSNeutronDetectorGeneratorAmBoronMessenger: public G4UImessenger
{

    public:
        LNGSNeutronDetectorGeneratorAmBoronMessenger(LNGSNeutronDetectorGeneratorAmBoron*);
        ~LNGSNeutronDetectorGeneratorAmBoronMessenger();
        void SetNewValue(G4UIcommand* command, G4String newValue);
        void SetParticleSource(G4SingleParticleSource* fps);

    private:
        G4SingleParticleSource* fParticleSource;
        
        G4UIdirectory *AmBoronCmdDir;
        
        G4UIcmdWith3VectorAndUnit* AmBoronPositionCmd;
        G4UIcmdWith3VectorAndUnit* AmBoronCentreCmd;
        G4UIcmdWithAString* AmBoronConfineCmd;
        G4UIcmdWithAString* AmBoronShapeCmd;
        G4UIcmdWithAString* AmBoronTypeCmd;
        G4UIcmdWithADoubleAndUnit* AmBoronRadiusCmd;

};

#endif


