#ifndef LNGSNeutronDetectorPMTEndCap9302B_HH
#define LNGSNeutronDetectorPMTEndCap9302B_HH 1

#include "globals.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "G4OpticalSurface.hh"
#include "G4LogicalSkinSurface.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;


class LNGSNeutronDetectorPMTEndCap9302B
{

public:
    LNGSNeutronDetectorPMTEndCap9302B();
    ~LNGSNeutronDetectorPMTEndCap9302B();

    G4LogicalVolume* GetMainLogicalVolume();

    G4double GetPMTEndCapHeight(){return endCapTotalHeight;}

private:

    G4double endCapTotalHeight;

    G4LogicalVolume* mainLogicalVolume; // End cap overall volume, made out of air
    G4LogicalVolume* baseCap_log;
    G4LogicalVolume* basePort_log;
    G4LogicalVolume* basePin_log;
    G4LogicalVolume* shellPCB_log;
    G4LogicalVolume* shellDivider_log;

    G4VPhysicalVolume* PMTBaseCap;
    G4VPhysicalVolume* PMTBasePort;
    G4VPhysicalVolume* PMTShellPCB;
    G4VPhysicalVolume* PMTShellDivider;

//    G4OpticalSurface* pmtOpticalSurface;
};

#endif
