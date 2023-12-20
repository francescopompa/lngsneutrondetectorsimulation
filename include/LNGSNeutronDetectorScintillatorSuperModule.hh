#ifndef LNGSNeutronDetectorScintillatorSuperModule_HH
#define LNGSNeutronDetectorScintillatorSuperModule_HH 1

#include "globals.hh"
#include "G4OpticalSurface.hh"
#include "G4LogicalSkinSurface.hh"
#include "LNGSNeutronDetectorMaterials.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;


class LNGSNeutronDetectorScintillatorSuperModule
{

public:
    LNGSNeutronDetectorScintillatorSuperModule(G4double, G4double, G4double, G4double, G4double, G4double, G4int, G4int);
    ~LNGSNeutronDetectorScintillatorSuperModule();

    G4LogicalVolume* GetMainLogicalVolume();

    G4double GetSuperModuleLengthX(){return superModuleLengthX;}
    G4double GetSuperModuleLengthY(){return superModuleLengthY;}
    G4double GetSuperModuleLengthZ(){return superModuleLengthZ;}

private:
    G4LogicalVolume* mainLogicalVolume;

    G4LogicalVolume* plasticLogicalVolume;
    G4LogicalVolume* gdLogicalVolume;
    G4LogicalVolume* aluLogicalVolume;
    G4LogicalVolume* reflectorLogicalVolume;
    G4LogicalVolume* airGapLogicalVolume;

    G4VPhysicalVolume* gdPhysicalVolume;
    G4VPhysicalVolume* aluPhysicalVolume;
    G4VPhysicalVolume* reflectorPhysicalVolume;
    G4VPhysicalVolume* airGapPhysicalVolume;

    G4double superModuleLengthX;
    G4double superModuleLengthY;
    G4double superModuleLengthZ;

    G4OpticalSurface* esrOpticalSurface;
};

#endif
