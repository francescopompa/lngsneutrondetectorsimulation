#ifndef LNGSNeutronDetectorShielding_HH
#define LNGSNeutronDetectorShielding_HH 1

#include "globals.hh"
#include "LNGSNeutronDetectorMaterials.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;

class LNGSNeutronDetectorShielding
{

    public:
    
        LNGSNeutronDetectorShielding(G4double, G4double, G4double, G4double, G4String, G4bool);       
        ~LNGSNeutronDetectorShielding();

        G4LogicalVolume* GetMainLogicalVolume();	
    	
    private:
	
        G4LogicalVolume* mainLogicalVolume;

};	
#endif
