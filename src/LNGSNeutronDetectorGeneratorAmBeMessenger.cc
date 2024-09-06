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
#include "LNGSNeutronDetectorGeneratorAmBeSOURCES4A.hh"
#include "LNGSNeutronDetectorGeneratorAmBeMessenger.hh"

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  LNGSNeutronDetectorGeneratorAmBeMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorGeneratorAmBeMessenger::LNGSNeutronDetectorGeneratorAmBeMessenger(LNGSNeutronDetectorGeneratorAmBeSOURCES4A*)
{

    AmBeCmdDir = new G4UIdirectory("/LNGS/GeneratorAmBe/");
    AmBeCmdDir->SetGuidance("Commands pertaining to AmBe Source");

    AmBePositionCmd = new G4UIcmdWith3VectorAndUnit("/LNGS/GeneratorAmBe/position", this);
    AmBePositionCmd->SetGuidance("Set the initial number provided to the randomization engine.");
    AmBePositionCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    AmBeConfineCmd = new G4UIcmdWithAString("/LNGS/GeneratorAmBe/confine",this);
    AmBeConfineCmd->SetGuidance("Confine source to volume (NULL to unset).");
    AmBeConfineCmd->SetGuidance("usage: confine VolName");
    AmBeConfineCmd->SetParameterName("VolName",false,false);
    AmBeConfineCmd->SetDefaultValue("NULL");

    AmBeShapeCmd = new G4UIcmdWithAString("/LNGS/GeneratorAmBe/shape",this);
    AmBeShapeCmd->SetGuidance("Sets source shape type. (Omly Sphere and Circle availabe for now)");
    AmBeShapeCmd->SetParameterName("Shape",false,false);
    AmBeShapeCmd->SetDefaultValue("NULL");
//    AmBeShapeCmd->SetCandidates("Circle Annulus Ellipse Square Rectangle Sphere Ellipsoid Cylinder Para");
    AmBeShapeCmd->SetCandidates("Circle Sphere");

    AmBeRadiusCmd = new G4UIcmdWithADoubleAndUnit("/LNGS/GeneratorAmBe/radius",this);
    AmBeRadiusCmd->SetGuidance("Set radius of source.(obsolete!)");
    AmBeRadiusCmd->SetParameterName("Radius",false,false);
    AmBeRadiusCmd->SetDefaultUnit("cm");

    AmBeCentreCmd = new G4UIcmdWith3VectorAndUnit("/LNGS/GeneratorAmBe/centre",this);
    AmBeCentreCmd->SetGuidance("Set centre coordinates of source.");
    AmBeCentreCmd->SetParameterName("X","Y","Z",false,false);
    AmBeCentreCmd->SetDefaultUnit("cm");

    AmBeTypeCmd = new G4UIcmdWithAString("/LNGS/GeneratorAmBe/type",this);
    AmBeTypeCmd->SetGuidance("Sets source distribution type.");
    AmBeTypeCmd->SetGuidance("Either Point, Beam, Plane, Surface or Volume");
    AmBeTypeCmd->SetParameterName("DisType",false,false);
    AmBeTypeCmd->SetDefaultValue("Point");
    AmBeTypeCmd->SetCandidates("Point Beam Plane Surface Volume");
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  ~LNGSNeutronDetectorGeneratorAmBeMessenger()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorGeneratorAmBeMessenger::~LNGSNeutronDetectorGeneratorAmBeMessenger()
{

    delete AmBeCmdDir;
    delete AmBePositionCmd;
    delete AmBeConfineCmd;
    delete AmBeShapeCmd;
    delete AmBeRadiusCmd;
    delete AmBeCentreCmd;
    delete AmBeTypeCmd;

}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetNewValue()
//------++++++------++++++------++++++------++++++------++++++------++++++------

void LNGSNeutronDetectorGeneratorAmBeMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{

    if (command == AmBePositionCmd)
    {
        fParticleSource->GetPosDist()->SetPosDisType("Point");    
        fParticleSource->GetPosDist()->SetCentreCoords(AmBePositionCmd->GetNew3VectorValue(newValue));
    } 
    if (command == AmBeShapeCmd)
    {
        fParticleSource->GetPosDist()->SetPosDisShape(newValue);
    }
    if (command == AmBeRadiusCmd)
    {
        fParticleSource->GetPosDist()->SetRadius(AmBeRadiusCmd->GetNewDoubleValue(newValue));
    }
    if (command == AmBeCentreCmd)
    {
        fParticleSource->GetPosDist()->SetCentreCoords(AmBeCentreCmd->GetNew3VectorValue(newValue));
    }
    if (command == AmBeConfineCmd)
    {
        fParticleSource->GetPosDist()->ConfineSourceToVolume(newValue);
    }
    if (command == AmBeTypeCmd)
    {
        fParticleSource->GetPosDist()->SetPosDisType(newValue);
    }
    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                  SetParticleSource()
//------++++++------++++++------++++++------++++++------++++++------++++++------
 void LNGSNeutronDetectorGeneratorAmBeMessenger::SetParticleSource(G4SingleParticleSource* fps)
 {
    fParticleSource=fps;
 }