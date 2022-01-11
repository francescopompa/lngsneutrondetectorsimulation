#ifndef LNGSNeutronDetectorPrimaryGeneratorAction_HH
#define LNGSNeutronDetectorPrimaryGeneratorAction_HH 1

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4GeneralParticleSource.hh"
#include "globals.hh"
#include "G4SystemOfUnits.hh"

class G4GeneralParticleSource;
class G4Event;


class LNGSNeutronDetectorPrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
  public:
    LNGSNeutronDetectorPrimaryGeneratorAction();
    ~LNGSNeutronDetectorPrimaryGeneratorAction();

  public:
    void GeneratePrimaries(G4Event* anEvent);


  private:
    G4GeneralParticleSource* particleGun;

};

#endif
