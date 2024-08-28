#ifndef LNGSNeutronDetectorBGO_HH
#define LNGSNeutronDetectorBGO_HH 1

#include "globals.hh"
#include "LNGSNeutronDetectorMaterials.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;

class LNGSNeutronDetectorBGO
{

    public:
    
        LNGSNeutronDetectorBGO();
        ~LNGSNeutronDetectorBGO();

        G4LogicalVolume* GetMainLogicalVolume();	
    	
    private:
	
        G4LogicalVolume* mainLogicalVolume;

        G4LogicalVolume* BGOLogicalVolume;
        G4LogicalVolume* MuMetalShieldLogicalVolume;
        G4LogicalVolume* AluHousingTopLogicalVolume;
        G4LogicalVolume* AluHousingBottomLogicalVolume;

        G4VPhysicalVolume* BGOPhysicalVolume;
        G4VPhysicalVolume* MuMetalShieldPhysicalVolume;
        G4VPhysicalVolume* AluHousingTopPhysicalVolume;
        G4VPhysicalVolume* AluHousingBottomPhysicalVolume;

};	
#endif
