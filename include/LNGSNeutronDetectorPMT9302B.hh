#ifndef LNGSNeutronDetectorPMT9302B_HH
#define LNGSNeutronDetectorPMT9302B_HH 1

#include "globals.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "G4OpticalSurface.hh"
#include "G4LogicalSkinSurface.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;


class LNGSNeutronDetectorPMT9302B
{

public:
    LNGSNeutronDetectorPMT9302B(G4double pmtGlassFaceHeight=49.4*CLHEP::mm);
    ~LNGSNeutronDetectorPMT9302B();

    G4LogicalVolume* GetMainLogicalVolume();

    G4double GetPMTHeight(){return pmtGlassTotalHeight;}
    G4double GetPMTOuterDiameter(){return pmtPVCSleeveFaceDiameter;}

private:

    G4double pmtGlassTotalHeight;
    G4double pmtPVCSleeveFaceDiameter;

    G4LogicalVolume* mainLogicalVolume; // PMT PVC Sleeve
    G4LogicalVolume* pmtMagneticShield_log;
    G4LogicalVolume* pmtBody_log;
    G4LogicalVolume* pmtVacuum_log;
    G4LogicalVolume* pmtWindow_log;
    G4LogicalVolume* pmtPhotoCathode_log;
    G4LogicalVolume* pmtDynode_log;
    G4LogicalVolume* pmtDynodeInsulator_log;

    G4VPhysicalVolume* PMTMagneticShield;
    G4VPhysicalVolume* PMTGlassBody;
    G4VPhysicalVolume* PMTVacuum;
    G4VPhysicalVolume* PMTWindow;
    G4VPhysicalVolume* PMTPhotoCathode;
    G4VPhysicalVolume* PMTDynode;
    G4VPhysicalVolume* PMTDynodeInsulator;

//    G4OpticalSurface* pmtOpticalSurface;
};

#endif
