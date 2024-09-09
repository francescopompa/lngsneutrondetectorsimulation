#ifndef LNGSNeutronDetectorPrimaryGeneratorAction_HH
#define LNGSNeutronDetectorPrimaryGeneratorAction_HH 1

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4GeneralParticleSource.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"
#include "G4ParticleGun.hh"

class G4GeneralParticleSource;
class G4Event;
class LNGSNeutronDetectorGeneratorAmBeSOURCES4A;
class LNGSNeutronDetectorPrimaryGeneratorActionMessenger;


class LNGSNeutronDetectorPrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
  public:
    LNGSNeutronDetectorPrimaryGeneratorAction();
    ~LNGSNeutronDetectorPrimaryGeneratorAction();

  public:
    void GeneratePrimaries(G4Event* anEvent);

    void SetAmBeSource(G4bool val){useAmBe=val;};
    void SetGPS(G4bool val){useGPS=val;};


  private:
    G4GeneralParticleSource* gps;
//    G4ParticleGun* gun;
    G4ParticleDefinition* neutron;
    G4ParticleTable* particleTable;
    LNGSNeutronDetectorGeneratorAmBeSOURCES4A* AmBe;

    LNGSNeutronDetectorPrimaryGeneratorActionMessenger* pPrimaryGeneratorActionMessenger;

    G4bool useAmBe;
    G4bool useGPS;
};

#endif
