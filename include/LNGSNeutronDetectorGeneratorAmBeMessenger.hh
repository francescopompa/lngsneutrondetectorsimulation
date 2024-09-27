#ifndef LNGSNeutronDetectorGeneratorAmBeMessenger_HH
#define LNGSNeutronDetectorGeneratorAmBeMessenger_HH 1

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

//
// Project Class Forwarding
//
// class LNGSNeutronDetectorGeneratorAmBeSOURCES4A;


class LNGSNeutronDetectorGeneratorAmBeMessenger: public G4UImessenger
{

    public:
        LNGSNeutronDetectorGeneratorAmBeMessenger(LNGSNeutronDetectorGeneratorAmBeSOURCES4A*);
        ~LNGSNeutronDetectorGeneratorAmBeMessenger();
        void SetNewValue(G4UIcommand* command, G4String newValue);
        void SetParticleSource(G4SingleParticleSource* fps);

    private:
        G4SingleParticleSource* fParticleSource;
        
        G4UIdirectory *AmBeCmdDir;
        
        G4UIcmdWith3VectorAndUnit* AmBePositionCmd;
        G4UIcmdWith3VectorAndUnit* AmBeCentreCmd;
        G4UIcmdWithAString* AmBeConfineCmd;
        G4UIcmdWithAString* AmBeShapeCmd;
        G4UIcmdWithAString* AmBeTypeCmd;
        G4UIcmdWithADoubleAndUnit* AmBeRadiusCmd;

};

#endif


