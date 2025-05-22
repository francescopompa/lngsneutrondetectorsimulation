////////////////////////////////////////////////////////////////////////////////
/*
The purpose of this class is to define the run action messenger macro commands
********************************************************************************
Change log
  Oct-29-2021 - Initial submission 
*/
////////////////////////////////////////////////////////////////////////////////

// Geant4 Header Files
#include "G4UIcmdWithABool.hh"
#include "G4UIcmdWithADouble.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UIcmdWith3VectorAndUnit.hh"
#include "G4UIdirectory.hh"

// Project Header Files
#include "LNGSNeutronDetectorGeneratorAmBoron.hh"
#include "LNGSNeutronDetectorGeneratorAmBoronMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorGeneratorAmBoronMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorGeneratorAmBoronMessenger::LNGSNeutronDetectorGeneratorAmBoronMessenger(LNGSNeutronDetectorGeneratorAmBoron*)
{

    AmBoronCmdDir = new G4UIdirectory("/LNGS/GeneratorAmBoron/");
    AmBoronCmdDir->SetGuidance("Commands pertaining to AmBoron Source");

    AmBoronPositionCmd = new G4UIcmdWith3VectorAndUnit("/LNGS/GeneratorAmBoron/position", this);
    AmBoronPositionCmd->SetGuidance("Set the initial number provided to the randomization engine.");
    AmBoronPositionCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    AmBoronConfineCmd = new G4UIcmdWithAString("/LNGS/GeneratorAmBoron/confine",this);
    AmBoronConfineCmd->SetGuidance("Confine source to volume (NULL to unset).");
    AmBoronConfineCmd->SetGuidance("usage: confine VolName");
    AmBoronConfineCmd->SetParameterName("VolName",false,false);
    AmBoronConfineCmd->SetDefaultValue("NULL");

    AmBoronShapeCmd = new G4UIcmdWithAString("/LNGS/GeneratorAmBoron/shape",this);
    AmBoronShapeCmd->SetGuidance("Sets source shape type. (Omly Sphere and Circle availabe for now)");
    AmBoronShapeCmd->SetParameterName("Shape",false,false);
    AmBoronShapeCmd->SetDefaultValue("NULL");
//    AmBoronShapeCmd->SetCandidates("Circle Annulus Ellipse Square Rectangle Sphere Ellipsoid Cylinder Para");
    AmBoronShapeCmd->SetCandidates("Circle Sphere");

    AmBoronRadiusCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/GeneratorAmBoron/radius",this);
    AmBoronRadiusCmd->SetGuidance("Set radius of source.(obsolete! copied from AmBoron)");
    AmBoronRadiusCmd->SetParameterName("Radius",false,false);
    AmBoronRadiusCmd->SetDefaultUnit("cm");

    AmBoronCentreCmd = new G4UIcmdWith3VectorAndUnit("/LNGS/GeneratorAmBoron/centre",this);
    AmBoronCentreCmd->SetGuidance("Set centre coordinates of source.");
    AmBoronCentreCmd->SetParameterName("X","Y","Z",false,false);
    AmBoronCentreCmd->SetDefaultUnit("cm");

    AmBoronTypeCmd = new G4UIcmdWithAString("/LNGS/GeneratorAmBoron/type",this);
    AmBoronTypeCmd->SetGuidance("Sets source distribution type.");
    AmBoronTypeCmd->SetGuidance("Either Point, Beam, Plane, Surface or Volume");
    AmBoronTypeCmd->SetParameterName("DisType",false,false);
    AmBoronTypeCmd->SetDefaultValue("Point");
    AmBoronTypeCmd->SetCandidates("Point Beam Plane Surface Volume");
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorGeneratorAmBoronMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorGeneratorAmBoronMessenger::~LNGSNeutronDetectorGeneratorAmBoronMessenger()
{

    delete AmBoronCmdDir;
    delete AmBoronPositionCmd;
    delete AmBoronConfineCmd;
    delete AmBoronShapeCmd;
    delete AmBoronRadiusCmd;
    delete AmBoronCentreCmd;
    delete AmBoronTypeCmd;

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorGeneratorAmBoronMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command == AmBoronPositionCmd)
    {
        fParticleSource->GetPosDist()->SetPosDisType("Point");    
        fParticleSource->GetPosDist()->SetCentreCoords(AmBoronPositionCmd->GetNew3VectorValue(newValue));
    } 
    if (command == AmBoronShapeCmd)
    {
        fParticleSource->GetPosDist()->SetPosDisShape(newValue);
    }
    if (command == AmBoronRadiusCmd)
    {
        fParticleSource->GetPosDist()->SetRadius(AmBoronRadiusCmd->GetNewDoubleValue(newValue));
    }
    if (command == AmBoronCentreCmd)
    {
        fParticleSource->GetPosDist()->SetCentreCoords(AmBoronCentreCmd->GetNew3VectorValue(newValue));
    }
    if (command == AmBoronConfineCmd)
    {
        fParticleSource->GetPosDist()->ConfineSourceToVolume(newValue);
    }
    if (command == AmBoronTypeCmd)
    {
        fParticleSource->GetPosDist()->SetPosDisType(newValue);
    }
    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetParticleSource()
//------++++++------++++++------++++++------++++++------++++++------++++++------
 void LNGSNeutronDetectorGeneratorAmBoronMessenger::SetParticleSource(G4SingleParticleSource* fps)
 {
    fParticleSource=fps;
 }