#ifndef LNGSNeutronDetectorPMTR6091_HH
#define LNGSNeutronDetectorPMTR6091_HH 1

#include "globals.hh"
#include "LNGSNeutronDetectorMaterials.hh"
#include "G4OpticalSurface.hh"
#include "G4LogicalSkinSurface.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;


class LNGSNeutronDetectorPMTR6091
{

public:
    LNGSNeutronDetectorPMTR6091();
    ~LNGSNeutronDetectorPMTR6091();

    G4LogicalVolume* GetMainLogicalVolume();

    G4double GetPMTHeight(){return pmtCaseTotalHeight;}
    G4double GetPMTOuterDiameter(){return pmtCaseOuterDiameter;}

private:
    G4LogicalVolume* mainLogicalVolume; // PMT Magnetic Shield Case

    G4double pmtTotalHeight;
    G4double pmtOuterDiameter;

    G4double pmtCaseTotalHeight;
    G4double pmtCaseOuterDiameter;

    G4LogicalVolume* pmtCaseAir_log;
    G4LogicalVolume* pmtBody_log;
    G4LogicalVolume* pmtVacuum_log;
    G4LogicalVolume* pmtWindow_log;
    G4LogicalVolume* pmtPhotoCathode_log;
    G4LogicalVolume* pmtCeramic_log;
    G4LogicalVolume* pmtDynode_log;
    G4LogicalVolume* pmtDynodeInsulator_log;
    G4LogicalVolume* socketBody_log;
    G4LogicalVolume* socketPoly_log;
    G4LogicalVolume* socketHousing_log;

    G4VPhysicalVolume* PMTCaseAir;
    G4VPhysicalVolume* PMTBody;
    G4VPhysicalVolume* PMTVacuum;
    G4VPhysicalVolume* PMTWindow;
    G4VPhysicalVolume* PMTPhotoCathode;
    G4VPhysicalVolume* PMTCeramic;
    G4VPhysicalVolume* PMTDynode;
    G4VPhysicalVolume* PMTDynodeInsulator;
    G4VPhysicalVolume* SocketBody;
    G4VPhysicalVolume* SocketPoly;
    G4VPhysicalVolume* SocketHousing;

//    G4OpticalSurface* pmtOpticalSurface;
};

#endif
