#ifndef LNGSNeutronDetectorLabWalls_HH
#define LNGSNeutronDetectorLabWalls_HH 1

#include "globals.hh"
#include "LNGSNeutronDetectorMaterials.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;

class LNGSNeutronDetectorLabWalls
{

    public:
    
        LNGSNeutronDetectorLabWalls(G4ThreeVector,G4double);
        ~LNGSNeutronDetectorLabWalls();

        G4LogicalVolume* GetMainLogicalVolume();	
    	
    private:
	
        G4LogicalVolume* mainLogicalVolume;

};	
#endif
