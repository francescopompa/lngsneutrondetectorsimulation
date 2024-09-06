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


class LNGSNeutronDetectorPrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
  public:
    LNGSNeutronDetectorPrimaryGeneratorAction();
    ~LNGSNeutronDetectorPrimaryGeneratorAction();

  public:
    void GeneratePrimaries(G4Event* anEvent);


  private:
    G4GeneralParticleSource* gps;
//    G4ParticleGun* gun;
    G4ParticleDefinition* neutron;
    G4ParticleTable* particleTable;
    LNGSNeutronDetectorGeneratorAmBeSOURCES4A* AmBe;
};

#endif
