#ifndef LNGSNeutronDetectorMaterials_HH
#define LNGSNeutronDetectorMaterials_HH 1

#include "G4Material.hh"
#include "G4MaterialTable.hh"
#include "G4Element.hh"
#include "G4Isotope.hh"
#include "G4VisAttributes.hh"
#include "globals.hh"
#include "G4MaterialPropertiesTable.hh"
#include "G4OpticalSurface.hh"

class LNGSNeutronDetectorMaterials
{

    public:
        
        LNGSNeutronDetectorMaterials();
        ~LNGSNeutronDetectorMaterials();
        static LNGSNeutronDetectorMaterials * ptrMaterials;	
        static LNGSNeutronDetectorMaterials * GetInstance();
	G4Material * GetMaterial(G4String);
	G4VisAttributes * GetVisAttributes(G4String);
	G4MaterialPropertiesTable * ESRTable(){return esrMPT;}
	G4MaterialPropertiesTable * PVTTable(){return pvtMPT;}
	G4MaterialPropertiesTable * BialkaliTable(){return bialkaliMPT;}
	G4MaterialPropertiesTable * SiliconeRubberTable(){return siliconeRubberMPT;}
	void SetESRReflectivity(G4double);
	void SetPVTAbsorptionLength(G4double);
	void SetSiliconeRubberRIndex(G4double);
	void SetSiliconeRubberAbsorptionLength(G4double);
	void RescalePVTScintillationYield(G4double);
        void SetPVTElectronBirksConstant(G4double);
        G4double GetPVTElectronBirksConstant() {return kB_Electron;}
	void PrintMaterials();

    private:
        
        G4Element *Hydrogen, *Carbon, *Oxygen;
	G4Material *Air, *Lead, *Beryllium, *Gadolinium, *PVT, *Vacuum;
	G4Material *PVTGdDoped, *ESR, *Tyvek;
	G4Material *BorosilicateGlass, *Bialkali, *Kovar, *Ceramic;
	G4Material *Steel, *Aluminum, *NiFeAlloy, *Polyethylene, *BGO, *Concrete;
	G4Material *SiliconeRubber, *PVC, *Acetal, *MuMetal, *BeCu, *PCB, *Plexiglass;
	G4Material *Paraffin;
	G4VisAttributes *White, *Blue, *Green, *Grey, *LGrey, *Red;
	G4VisAttributes *Cyan, *Magenta, *Yellow, *Orange, *LBlue;
	G4VisAttributes *LGreen, *Brown;
        G4MaterialPropertiesTable *esrMPT, *pvtMPT, *bialkaliMPT;
        G4MaterialPropertiesTable *siliconeRubberMPT;
        G4double kB_Electron;	

};
#endif
