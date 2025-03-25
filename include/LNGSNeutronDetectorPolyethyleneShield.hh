#ifndef LNGSNeutronDetectorPolyethyleneShield_HH
#define LNGSNeutronDetectorPolyethyleneShield_HH 1

#include "globals.hh"
#include "LNGSNeutronDetectorMaterials.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;

class LNGSNeutronDetectorPolyethyleneShield
{

    public:
    
        LNGSNeutronDetectorPolyethyleneShield(G4double, G4double, G4double, G4double);       
        ~LNGSNeutronDetectorPolyethyleneShield();

        G4LogicalVolume* GetMainLogicalVolume();	
    	
    private:
	
        G4LogicalVolume* mainLogicalVolume;

};	
#endif
