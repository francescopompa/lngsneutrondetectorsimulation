#ifndef LNGSNeutronDetectorAmBShielding_HH
#define LNGSNeutronDetectorAmBShielding_HH 1

#include "globals.hh"
#include "LNGSNeutronDetectorMaterials.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;

class LNGSNeutronDetectorAmBShielding
{

    public:
    
        LNGSNeutronDetectorAmBShielding();       
        ~LNGSNeutronDetectorAmBShielding();

        G4LogicalVolume* GetMainLogicalVolume();	
    	
    private:
	
        G4LogicalVolume* mainLogicalVolume;

};	
#endif
