#ifndef LNGSNeutronDetectorParaffinBox_HH
#define LNGSNeutronDetectorParaffinBox_HH 1

#include "globals.hh"
#include "LNGSNeutronDetectorMaterials.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;

class LNGSNeutronDetectorParaffinBox
{

    public:
    
        LNGSNeutronDetectorParaffinBox();
        ~LNGSNeutronDetectorParaffinBox();

        G4LogicalVolume* GetMainLogicalVolume();	
    	
    private:
	
        G4LogicalVolume* mainLogicalVolume;

};	
#endif
