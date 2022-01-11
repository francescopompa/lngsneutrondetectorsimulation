
////////////////////////////////////////////////////////////////////////////////
/*
Based on lAr_Calorimeter example in Geant4 source code, I create a material
class and make a collection
of material and color definitions here. The static pointer created as an
instance of this class can then be used across various subdetector classes.
For more information, follow the comments in the following file:
https://github.com/Geant4/geant4/blob/v10.6.2/examples/advanced/lAr_calorimeter/src/FCALMaterialConsultant.cc
********************************************************************************
Change Log
    Aug-31-2021 - Initial submission
*/
////////////////////////////////////////////////////////////////////////////////

#include "LNGSNeutronDetectorMaterials.hh"

//#include "globals.hh" // Already exists in the header file
#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "G4NistManager.hh"

LNGSNeutronDetectorMaterials *LNGSNeutronDetectorMaterials::ptrMaterials = NULL;


LNGSNeutronDetectorMaterials::LNGSNeutronDetectorMaterials()
{

    // Define materials and colors here in this constructor

    // Pointer to G4 Material Database
    G4NistManager *pNistManager = G4NistManager::Instance();

    // Materials and elements to retrieve directly from G4 database
    Air = pNistManager->FindOrBuildMaterial("G4_AIR");
    Lead = pNistManager->FindOrBuildMaterial("G4_Pb");
    Gadolinium = pNistManager->FindOrBuildMaterial("G4_Gd");
    Polyethylene = pNistManager->FindOrBuildMaterial("G4_POLYETHYLENE");
    Vacuum = pNistManager->FindOrBuildMaterial("G4_Galactic");
    Steel = pNistManager->FindOrBuildMaterial("G4_STAINLESS-STEEL");

    Hydrogen = new G4Element("TS_H_of_Polyethylene", "H", 1., 1.0079 * g / mole); // Need a trick to incorporate the thermal scattering effect. Note the nomenclature (TS)

    Carbon = pNistManager->FindOrBuildElement("C");
    Oxygen = pNistManager->FindOrBuildElement("O");
   

    // Plastic scintillator material with basis material of polyvinyltoluene (PVT)
    PVT = new G4Material("Polyvinyltoluene", 1.023 * g / cm3, 2, kStateSolid);
    PVT->AddElement(Carbon, 9);
    PVT->AddElement(Hydrogen, 10);

    // For experimental studies, a Gd-doped PVT is defined here
    // The Gd concentration can be varied as one likes it (default 1.%).
    PVTGdDoped = new G4Material("Gd-Doped_Polyvinyltoluene", 1.023 * g / cm3, 2, kStateSolid);
    PVTGdDoped->AddMaterial(PVT, 99.* perCent);
    PVTGdDoped->AddMaterial(Gadolinium, 1.* perCent);

    // Tyvek reflector
    // Formula needs to be checked later!!!!!!!!!
    Tyvek = new G4Material("Tyvek", 2.16 * g / cm3, 2, kStateSolid);
    Tyvek->AddElement(Carbon, 2);
    Tyvek->AddElement(Hydrogen, 4);

    // Aluminized mylar reflector that will be provided by Scionix along with the plastic scintillator assembly
    // G4 description taken from: https://gemc.jlab.org/work/doxy/1.8/cpp__materials_8cc_source.html
    AluminizedMylar = new G4Material("AluminizedMylar", 1.40* g / cm3, 4, kStateSolid);
    AluminizedMylar->AddMaterial(pNistManager->FindOrBuildMaterial("G4_H"),  0.03);
    AluminizedMylar->AddMaterial(pNistManager->FindOrBuildMaterial("G4_C"),  0.63);
    AluminizedMylar->AddMaterial(pNistManager->FindOrBuildMaterial("G4_O"),  0.32);
    AluminizedMylar->AddMaterial(pNistManager->FindOrBuildMaterial("G4_Al"),  0.02);

    // PMT Borosilicate glass, constituting the PMT window
    BorosilicateGlass = new G4Material("BorosilicateGlass", 2.23* g / cm3, 6, kStateSolid);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("B"), 0.040064);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("O"), 0.539562);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("Na"), 0.028191);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("Al"), 0.011644);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("Si"), 0.377220);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("K"), 0.003319);

    // Bialkali photocathode
    Bialkali = new G4Material("Bialkali", 3* g / cm3, 3, kStateSolid);
    Bialkali->AddElement(pNistManager->FindOrBuildElement("Sb"), 1);
    Bialkali->AddElement(pNistManager->FindOrBuildElement("Rb"), 1);
    Bialkali->AddElement(pNistManager->FindOrBuildElement("Cs"), 1);

    // Kovar
    Kovar = new G4Material("Kovar", 8.33 * g / cm3, 6, kStateSolid);
    Kovar->AddElement(pNistManager->FindOrBuildElement("Fe"), 0.5358);
    Kovar->AddElement(pNistManager->FindOrBuildElement("Ni"), 0.29);
    Kovar->AddElement(pNistManager->FindOrBuildElement("Co"), 0.17);
    Kovar->AddElement(pNistManager->FindOrBuildElement("C"), 0.0002);
    Kovar->AddElement(pNistManager->FindOrBuildElement("Si"), 0.001);
    Kovar->AddElement(pNistManager->FindOrBuildElement("Mn"), 0.003);

    //Ceramic
    Ceramic = new G4Material("Ceramic", 4. * g / cm3, 2, kStateSolid);
    Ceramic->AddElement(pNistManager->FindOrBuildElement("Al"), 2);
    Ceramic->AddElement(pNistManager->FindOrBuildElement("O"), 3);

    // Ni-Fe Alloy for PMT's magnetic shielding case
    // Assume that the density is that of Kovar
    // Material composition is taken from the Hamamatsu website
    // https://www.hamamatsu.com/resources/pdf/etd/PMT_120_en.pdf
    NiFeAlloy = new G4Material("NiFeAlloy", 8.33 * g / cm3, 2, kStateSolid);
    NiFeAlloy->AddElement(pNistManager->FindOrBuildElement("Ni"), 0.78);
    NiFeAlloy->AddElement(pNistManager->FindOrBuildElement("Fe"), 0.22);

    //G4VisAttributes (It used to be G4Colour object, but that was problematic.)

    White = new G4VisAttributes();
    // The last one is for the transparency, make it half-transparent at the moment.
    // First three are red, green and blue contents, respectively.
    White->SetColor(1.0, 1.0, 1.0, 0.5);
    White->SetVisibility(true);

    Blue = new G4VisAttributes();
    Blue->SetColor(0.0, 0.0, 1.0, 0.5);
    Blue->SetVisibility(true);

    Green = new G4VisAttributes();
    Green->SetColor(0.0, 1.0, 0.0, 0.5);
    Green->SetVisibility(true);

    Grey = new G4VisAttributes();
    Grey->SetColor(0.5, 0.5, 0.5, 0.5);
    Grey->SetVisibility(true);

    LGrey = new G4VisAttributes();
    LGrey->SetColor(.85, .85, .85, 0.5);
    LGrey->SetVisibility(true);

    Red = new G4VisAttributes();
    Red->SetColor(1.0, 0.0, 0.0, 0.5);
    Red->SetVisibility(true);

    Cyan = new G4VisAttributes();
    Cyan->SetColor(0.0, 1.0, 1.0, 0.5);
    Cyan->SetVisibility(true);

    Magenta = new G4VisAttributes();
    Magenta->SetColor(1.0, 0.0, 1.0, 0.5);
    Magenta->SetVisibility(true);

    Yellow = new G4VisAttributes();
    Yellow->SetColor(1.0, 1.0, 0.0, 0.5);
    Yellow->SetVisibility(true);

    Orange = new G4VisAttributes();
    Orange->SetColor(.75, .55, 0.0, 0.);
    Orange->SetVisibility(true);

    LBlue = new G4VisAttributes();
    LBlue->SetColor(0.0, 0.0, .75, 0.5);
    LBlue->SetVisibility(true);

    LGreen = new G4VisAttributes();
    LGreen->SetColor(0.0, .75, 0.0, 0.5);
    LGreen->SetVisibility(true);

    Brown = new G4VisAttributes();
    Brown->SetColor(0.7, 0.4, 0.1, 0.5);
    Brown->SetVisibility(true);

/*    
    White = new G4Colour(1.0, 1.0, 1.0) ;
    Blue  = new G4Colour(0.0, 0.0, 1.0) ;
    Green = new G4Colour(0.0, 1.0, 0.0) ;
    Grey  = new G4Colour(0.5, 0.5, 0.5) ;
    LGrey = new G4Colour(.85, .85, .85) ;
    Red   = new G4Colour(1.0, 0.0, 0.0) ;
    Cyan  = new G4Colour(0.0, 1.0, 1.0) ;
    Magenta = new G4Colour(1.0, 0.0, 1.0) ;
    Yellow = new G4Colour(1.0, 1.0, 0.0) ;
    Orange = new G4Colour(.75, .55, 0.0) ;
    LBlue = new G4Colour(0.0, 0.0, .75) ;
    LGreen = new G4Colour(0.0, .75, 0.0) ;
    Brown = new G4Colour(0.7, 0.4, 0.1) ;
*/
}


LNGSNeutronDetectorMaterials * LNGSNeutronDetectorMaterials::GetInstance()
{

    if (ptrMaterials == NULL){
        ptrMaterials = new LNGSNeutronDetectorMaterials();
    }
    return ptrMaterials;
}


G4Material * LNGSNeutronDetectorMaterials::GetMaterial(G4String name)
{

    G4Material* material = 0;

    if (name == "Air")	material = Air;
    else if (name == "Vacuum")	material = Vacuum;
    else if (name == "Lead")	material = Lead;
    else if (name == "Gadolinium")    material = Gadolinium;
    else if (name == "Polyethylene")    material = Polyethylene;
    else if (name == "PVT")	material = PVT;
    else if (name == "Tyvek") material = Tyvek;
    else if (name == "AluminizedMylar") material = AluminizedMylar;
    else if (name == "PVTGdDoped") material = PVTGdDoped;
    else if (name == "BorosilicateGlass") material = BorosilicateGlass;
    else if (name == "Bialkali") material = Bialkali;
    else if (name == "Kovar") material = Kovar;
    else if (name == "NiFeAlloy") material = NiFeAlloy;
    else if (name == "Ceramic") material = Ceramic;
    else if (name == "Steel") material = Steel;
    else {
	G4cout <<"The requested material is not found. Air is used by default." << G4endl;
        material = Air;
    }
    return material;
}

G4VisAttributes * LNGSNeutronDetectorMaterials::GetVisAttributes(G4String name)
{

    G4VisAttributes* vis = 0;
    
    if (name == "White") vis = White;
    else if (name == "Blue") vis = Blue;
    else if (name == "Green") vis = Green;
    else if (name == "Grey") vis = Grey;
    else if (name == "LGrey") vis = LGrey;
    else if (name == "Red") vis = Red;
    else if (name == "Cyan") vis = Cyan;
    else if (name == "Magenta") vis = Magenta;
    else if (name == "Yellow") vis = Yellow;
    else if (name == "Orange") vis = Orange;
    else if (name == "LBlue") vis = LBlue;
    else if (name == "LGreen") vis = LGreen;
    else if (name == "Brown") vis = Brown;
    else {
	G4cout <<"The requested color not found. White color is used by default." << G4endl;
        vis = White;
    }
    return vis;

}

void LNGSNeutronDetectorMaterials::PrintMaterials()
{

    // Print out the materials registered so far
    G4cout << *(G4Material::GetMaterialTable()) << G4endl;

}
