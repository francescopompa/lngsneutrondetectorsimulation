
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
    Jan-15-2022 - Optical properties added
    Jan-25-2022 - True EJ-200 spectrum implemented
    Mar-8-2022 - Reflector made purely specular
    Mar-9-2022 - The name "Aluminized Mylar" replaced by "ESR"
    Mar-16-2022 - EJ-200 spectrum smoothened with a few artificial data points
    Mar-17-2022 - Scintillation yield is now defined by particle
    May-5-2022 - Aluminum and silicone rubber added and some functions to edit the optical
                 properties of the silicone rubber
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
    //Add optical properties
    G4double airEnergy[2] = {1.5*eV, 6.*eV};
    G4double airRefractiveIndex[2] = {1., 1.};
    G4double airAbsorption[2] = { 1700*m, 1700*m}; // Make it really large
    G4MaterialPropertiesTable *airMPT = new G4MaterialPropertiesTable();
    airMPT->AddProperty("RINDEX", airEnergy, airRefractiveIndex, 2);
    airMPT->AddProperty("ABSLENGTH", airEnergy, airAbsorption, 2);
    Air->SetMaterialPropertiesTable(airMPT);

    Lead = pNistManager->FindOrBuildMaterial("G4_Pb");

    Gadolinium = pNistManager->FindOrBuildMaterial("G4_Gd");

    Polyethylene = pNistManager->FindOrBuildMaterial("G4_POLYETHYLENE");

    Vacuum = pNistManager->FindOrBuildMaterial("G4_Galactic");
    //Add optical properties
    G4double vacEnergy[2] = {1.5*eV, 6.*eV}; // Copy of airMPT
    G4double vacRefractiveIndex[2] = {1., 1.};
    G4double vacAbsorption[2] = { 1700*m, 1700*m}; // Make it really large
    G4MaterialPropertiesTable *vacMPT = new G4MaterialPropertiesTable();
    vacMPT->AddProperty("RINDEX", vacEnergy, vacRefractiveIndex, 2);
    vacMPT->AddProperty("ABSLENGTH", vacEnergy, vacAbsorption, 2);
    Vacuum->SetMaterialPropertiesTable(vacMPT);

    Steel = pNistManager->FindOrBuildMaterial("G4_STAINLESS-STEEL");

    Aluminum = pNistManager->FindOrBuildMaterial("G4_Al");

    Hydrogen = new G4Element("TS_H_of_Polyethylene", "H", 1., 1.0079 * g / mole); // Need a trick to incorporate the thermal scattering effect. Note the nomenclature (TS)
//    Hydrogen = new G4Element("TS_H_of_Water", "H", 1., 1.0079 * g / mole); // Need a trick to incorporate the thermal scattering effect. Note the nomenclature (TS)

    Carbon = pNistManager->FindOrBuildElement("C");
    Oxygen = pNistManager->FindOrBuildElement("O");
   

    // Plastic scintillator material with basis material of polyvinyltoluene (PVT)
    PVT = new G4Material("Polyvinyltoluene", 1.023 * g / cm3, 2, kStateSolid);
    PVT->AddElement(Carbon, 9);
    PVT->AddElement(Hydrogen, 10);
    // Add optical properties
    G4double pvtEnergy[5] = {1.5*eV, 2.5*eV, 3.5*eV, 4.5*eV, 6.*eV};
    G4double pvtRefractiveIndex[5] = {1.58, 1.58, 1.58, 1.58, 1.58};
    G4double pvtAbsorption[5] = {380*cm, 380*cm, 380*cm, 380*cm, 380*cm};
/*
    // Scintillation emission spectrum as a placeholder
    // BC-408 spec as a proxy from :
    // https://github.com/alicelynch/PlasticScint_Fibre/blob/master/src/PSDetectorConstruction.cc
    const G4int nEntries2= 35;
    G4double pvtEnergy2[nEntries2]= { 3.55*eV, 3.47*eV, 3.393*eV, 3.315*eV, 3.256*eV, 3.195*eV, 3.141*eV,
       	3.103*eV, 3.077*eV, 3.056*eV, 3.031*eV, 3.011*eV, 2.997*eV, 2.983*eV, 2.965*eV, 2.956*eV,
	2.939*eV, 2.921*eV, 2.906*eV, 2.890*eV, 2.867*eV, 2.852*eV, 2.834*eV, 2.83*eV, 2.81*eV, 2.796*eV,
	2.766*eV, 2.72*eV, 2.686*eV, 2.653*eV, 2.60*eV, 2.55*eV, 2.49*eV, 2.38*eV, 2.25*eV};
    G4double pvtScintillation[nEntries2] = {0, 0.017, 0.03, 0.049, 0.071, 0.101, 0.152, 0.220, 0.288, 0.374,
	0.478, 0.585, 0.668, 0.735, 0.804, 0.846, 0.897, 0.947, 0.984, 1.0, 0.981, 0.945, 0.877, 0.796, 0.698,
	0.614, 0.534, 0.451, 0.366, 0.278, 0.191, 0.133, 0.076, 0.025, 0};
*/
    // EJ-200 scintillation spectrum
    // https://eljentechnology.com/products/plastic-scintillators/ej-200-ej-204-ej-208-ej-212
    // First and last data points are added by hand and set to zero to avoid any cut-off in the spectrum
    const G4int nEntries2= 46;
    G4double pvtEnergy2[nEntries2]= {2.431*eV, 2.440*eV, 2.450*eV, 2.460*eV, 2.479*eV, 2.482*eV, 2.498*eV, 2.516*eV, 2.534*eV, 2.552*eV, 2.570*eV, 2.589*eV,
        2.608*eV, 2.627*eV, 2.646*eV, 2.666*eV, 2.686*eV, 2.707*eV, 2.727*eV, 2.748*eV, 2.770*eV, 2.789*eV, 2.807*eV,
        2.824*eV, 2.841*eV, 2.859*eV, 2.881*eV, 2.905*eV, 2.928*eV, 2.945*eV, 2.954*eV, 2.962*eV, 2.968*eV, 2.975*eV,
        2.982*eV, 2.989*eV, 2.995*eV, 3.002*eV, 3.010*eV, 3.020*eV, 3.030*eV, 3.043*eV, 3.057*eV, 3.076*eV, 3.102*eV,	
        3.131*eV};
    G4double pvtScintillation[nEntries2] = {0, 0.012, 0.024, 0.036, 0.048, 0.0611, 0.0745, 0.0911, 0.1082, 0.1312, 0.1582, 0.1920, 0.2312,
        0.2811, 0.3410, 0.3902, 0.4222, 0.4539, 0.4922, 0.5379, 0.5940, 0.6566, 0.7191, 0.7826, 0.8441, 0.9004,
        0.9544, 0.9942, 0.9815, 0.9142, 0.84514, 0.7739, 0.7101, 0.64533, 0.5823, 0.5212, 0.4601, 0.4026, 0.3435,
        0.2833, 0.2254, 0.1607, 0.0964, 0.0345, 0.0053, 0};
    //Add optical properties
    pvtMPT = new G4MaterialPropertiesTable();
    pvtMPT->AddProperty("RINDEX", pvtEnergy, pvtRefractiveIndex, 5);
    pvtMPT->AddProperty("ABSLENGTH", pvtEnergy, pvtAbsorption, 5);
    pvtMPT->AddProperty("FASTCOMPONENT", pvtEnergy2, pvtScintillation, nEntries2);

    pvtMPT->AddConstProperty("SCINTILLATIONYIELD", 10000./MeV);
    pvtMPT->AddConstProperty("RESOLUTIONSCALE", 1.); // Intrinsic resolution
    pvtMPT->AddConstProperty("RISETIMECONSTANT", 0.9*ns);
    pvtMPT->AddConstProperty("FASTTIMECONSTANT", 2.1*ns);
    pvtMPT->AddConstProperty("YIELDRATIO", 1); // the strength of the fast component as a function of total scintillation yield

    // This part has been taken from NEXT simulation code.
    // The scintillation yields are divided into three parts (electron, proton and ion)
    // Proton and ion yields need to be cross-checked later and edited if necessary
    G4double pEF = 1; // Dummy scale number, which may be useful in the future
    G4double protonScalingFact = 1.35; // needs to be checked!!!

    //light yield - data taken form V.V. Verbinski et al, Nucl. Instrum. & Meth. 65 (1968) 8-25
    // Electron yield should be fine, but check the proton/ion yields
    // You may refer to the FaNS paper/thesis to find a recent measurement
    int energyPoints = 26;
    G4double particleEnergy[] = { 0.001*MeV, 0.1*MeV, 0.13*MeV, 0.17*MeV, 0.2*MeV,
                                  0.24*MeV, 0.3*MeV, 0.34*MeV, 0.4*MeV,
                                  0.48*MeV, 0.6*MeV, 0.72*MeV, 0.84*MeV,
                                  1.*MeV, 1.3*MeV, 1.7*MeV, 2.*MeV, 2.4*MeV,
                                  3.*MeV, 3.4*MeV, 4.*MeV, 4.8*MeV, 6.*MeV,
                                  7.2*MeV, 8.4*MeV, 10.*MeV };

    G4double electronYield[] = {0*pEF, 1000*pEF, 1300*pEF, 1700*pEF,
                                2000*pEF, 2400*pEF, 3000*pEF, 3400*pEF,
                                4000*pEF, 4800*pEF, 6000*pEF, 7200*pEF,
                                8400*pEF,10000*pEF, 13000*pEF, 17000*pEF,
                                20000*pEF, 24000*pEF, 30000*pEF, 34000*pEF,
                                40000*pEF, 48000*pEF, 60000*pEF, 72000*pEF,
                                84000*pEF, 100000*pEF };

    pvtMPT->AddProperty("ELECTRONSCINTILLATIONYIELD",
                                      particleEnergy, electronYield,
                                      energyPoints)->SetSpline(true);

    G4double psF = protonScalingFact;
    G4double protonYield[] = { 0.6*pEF*psF, 67.1*pEF*psF, 88.6*pEF*psF,
                               120.7*pEF*psF,
                               146.5*pEF*psF, 183.8*pEF*psF, 246*pEF*psF, 290*pEF*psF,
                               365*pEF*psF, 483*pEF*psF, 678*pEF*psF, 910*pEF*psF,
                               1175*pEF*psF, 1562*pEF*psF, 2385*pEF*psF, 3660*pEF*psF,
                               4725*pEF*psF,6250*pEF*psF, 8660*pEF*psF, 10420*pEF*psF,
                               13270*pEF*psF,17180*pEF*psF, 23100*pEF*psF,
                               29500*pEF*psF, 36200*pEF*psF, 45500*pEF*psF};

    pvtMPT->AddProperty("PROTONSCINTILLATIONYIELD",
                                      particleEnergy, protonYield,
                                      energyPoints)->SetSpline(true);

    G4double ionYield[] = { 0.2*pEF, 10.4*pEF, 12.7*pEF, 15.7*pEF,
                            17.9*pEF, 20.8*pEF, 25.1*pEF, 27.9*pEF,
                            31.9*pEF, 36.8*pEF, 43.6*pEF, 50.2*pEF,
                            56.9*pEF, 65.7*pEF, 81.3*pEF, 101.6*pEF,
                            116.5*pEF, 136.3*pEF, 166.15*pEF, 187.1*pEF,
                            218.6*pEF, 260.54*pEF, 323.5*pEF, 387.5*pEF,
                            451.54*pEF, 539.9*pEF };

    pvtMPT->AddProperty("IONSCINTILLATIONYIELD",
                                      particleEnergy, ionYield,
                                      energyPoints)->SetSpline(true);

    PVT->SetMaterialPropertiesTable(pvtMPT);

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

    // Alumunized mylar reflector is usually provided by Scionix along with the plastic scintillator assembly
    // G4 description taken from: https://gemc.jlab.org/work/doxy/1.8/cpp__materials_8cc_source.html
    // Alumunized mylar is a diffuse reflector. The initial sims indicate that specular reflectors
    // lead to superior light collection uniformity. ESR is our current choice.
    // The ingredients of ESR films are, however, unknown at the moment.
    // Thus, we will use the alumunized mylar material definition as a placeholder,
    // while setting the optical properties as a specular reflector. 
    ESR = new G4Material("ESR", 1.40* g / cm3, 4, kStateSolid);
    ESR->AddMaterial(pNistManager->FindOrBuildMaterial("G4_H"),  0.03);
    ESR->AddMaterial(pNistManager->FindOrBuildMaterial("G4_C"),  0.63);
    ESR->AddMaterial(pNistManager->FindOrBuildMaterial("G4_O"),  0.32);
    ESR->AddMaterial(pNistManager->FindOrBuildMaterial("G4_Al"),  0.02);
    // Add optical properties
    G4double esrRefIndex[5] = {1.64, 1.64, 1.64, 1.64, 1.64}; // This is a placeholder, but in general we don't need it
    G4double esrReflectivity[5] = {0.95, 0.95, 0.95, 0.95, 0.95};	    
    G4double esrEfficiency[5] = {1., 1., 1., 1., 1.}; // If the photon is neither transmitted nor reflected, it is absorbed (eff=1) 	    
    G4double esrSpecLobe[5] = {1., 1., 1., 1., 1.};  // To make the reflector purely specular lobe
    G4double esrSpecSpike[5] = {0., 0., 0., 0., 0.}; // This is subset of lobe reflection (when sigma alpha set to 0)
    G4double esrBackScat[5] = {0., 0., 0., 0., 0.}; // If all three add up to 1, Lambertian (diffuse) reflection is suppressed
    G4double esrTransmittance[5] = {0., 0., 0., 0., 0.}; // Allow no transmission of optical photons beyond the reflector
    esrMPT = new G4MaterialPropertiesTable();
    esrMPT->AddProperty("RINDEX", pvtEnergy, esrRefIndex, 5);
    esrMPT->AddProperty("REFLECTIVITY", pvtEnergy, esrReflectivity, 5);
    esrMPT->AddProperty("EFFICIENCY", pvtEnergy, esrEfficiency, 5);
    esrMPT->AddProperty("SPECULARLOBECONSTANT", pvtEnergy, esrSpecLobe, 5);
    esrMPT->AddProperty("SPECULARSPIKECONSTANT", pvtEnergy, esrSpecSpike, 5);
    esrMPT->AddProperty("BACKSCATTERCONSTANT", pvtEnergy, esrBackScat, 5);
    esrMPT->AddProperty("TRANSMITTANCE", pvtEnergy, esrTransmittance, 5);
    ESR->SetMaterialPropertiesTable(esrMPT);

    // PMT Borosilicate glass, constituting the PMT window
    BorosilicateGlass = new G4Material("BorosilicateGlass", 2.23* g / cm3, 6, kStateSolid);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("B"), 0.040064);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("O"), 0.539562);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("Na"), 0.028191);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("Al"), 0.011644);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("Si"), 0.377220);
    BorosilicateGlass->AddElement(pNistManager->FindOrBuildElement("K"), 0.003319);
    // Add optical properties
    G4double boroSiGlassRefractiveIndex[5] = {1.51, 1.51, 1.51, 1.51, 1.51};
    G4double boroSiGlassAbsorption[5] = {3000*m, 3000*m, 3000*m, 3000*m, 3000*m};

    G4MaterialPropertiesTable* boroSiGlassMPT = new G4MaterialPropertiesTable();
    boroSiGlassMPT->AddProperty("RINDEX", pvtEnergy, boroSiGlassRefractiveIndex, 5);
    boroSiGlassMPT->AddProperty("ABSLENGTH", pvtEnergy, boroSiGlassAbsorption, 5);

    BorosilicateGlass->SetMaterialPropertiesTable(boroSiGlassMPT);

    // Bialkali photocathode
    Bialkali = new G4Material("Bialkali", 3* g / cm3, 3, kStateSolid);
    Bialkali->AddElement(pNistManager->FindOrBuildElement("Sb"), 1);
    Bialkali->AddElement(pNistManager->FindOrBuildElement("Rb"), 1);
    Bialkali->AddElement(pNistManager->FindOrBuildElement("Cs"), 1);
    // Add optical properties
    // At the moment, we don't define an optical surface for the photocathode
    // We can reactivate some of the commented-out lines below
    bialkaliMPT = new G4MaterialPropertiesTable();
//    G4double bialkaliAbsorption[5] = {0.1*nm, 0.1*nm, 0.1*nm, 0.1*nm, 0.1*nm};
    G4double bialkaliAbsorption[5] = {3000.*m, 3000.*m, 3000.*m, 3000.*m, 3000.*m};
//    G4double bialkaliReflectivity[5] = {0., 0., 0., 0., 0.};
//    G4double bialkaliTransmittance[5] = {1., 1., 1., 1., 1.};
//    G4double bialkaliEfficiency[5] = {.0, .0, .0, .0, .0};
    bialkaliMPT->AddProperty("RINDEX", pvtEnergy, boroSiGlassRefractiveIndex, 5); // Same as borosilicate
    bialkaliMPT->AddProperty("ABSLENGTH", pvtEnergy, bialkaliAbsorption, 5); // Same as borosilicate
//    bialkaliMPT->AddProperty("REFLECTIVITY", pvtEnergy, bialkaliReflectivity, 5);
//    bialkaliMPT->AddProperty("EFFICIENCY", pvtEnergy, bialkaliEfficiency, 5);
//    bialkaliMPT->AddProperty("TRANSMITTANCE", pvtEnergy, bialkaliTransmittance, 5);
    Bialkali->SetMaterialPropertiesTable(bialkaliMPT);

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

    // The chemical composition is taken from Wikipedia page below
    // https://en.wikipedia.org/wiki/Silicone
    // The density, index of refraction and absorption length inferred from EJ website
    // https://eljentechnology.com/products/accessories/ej-560
    // Refractive index and absorption length can be varied via two functions, respectively.  

    SiliconeRubber = new G4Material("SiliconeRubber", 1.03 * g / cm3, 4, kStateSolid);
    SiliconeRubber->AddElement(pNistManager->FindOrBuildElement("Si"), 1);
    SiliconeRubber->AddElement(pNistManager->FindOrBuildElement("O"), 1);
    SiliconeRubber->AddElement(pNistManager->FindOrBuildElement("C"), 2);
    SiliconeRubber->AddElement(pNistManager->FindOrBuildElement("H"), 2);

    siliconeRubberMPT = new G4MaterialPropertiesTable();
    G4double siliconeRubberRIndex[5] = {1.43, 1.43, 1.43, 1.43, 1.43};
    G4double siliconeRubberAbsorption[5] = {3.9*cm, 3.9*cm, 3.9*cm, 3.9*cm, 3.9*cm};
    siliconeRubberMPT->AddProperty("RINDEX", pvtEnergy, siliconeRubberRIndex, 5);
    siliconeRubberMPT->AddProperty("ABSLENGTH", pvtEnergy, siliconeRubberAbsorption, 5);
    SiliconeRubber->SetMaterialPropertiesTable(siliconeRubberMPT);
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
    Orange->SetColor(.75, .55, 0.0, 0.5);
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
    else if (name == "ESR") material = ESR;
    else if (name == "PVTGdDoped") material = PVTGdDoped;
    else if (name == "BorosilicateGlass") material = BorosilicateGlass;
    else if (name == "Bialkali") material = Bialkali;
    else if (name == "Kovar") material = Kovar;
    else if (name == "NiFeAlloy") material = NiFeAlloy;
    else if (name == "Ceramic") material = Ceramic;
    else if (name == "Steel") material = Steel;
    else if (name == "Aluminum") material = Aluminum;
    else if (name == "SiliconeRubber") material = SiliconeRubber;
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

void LNGSNeutronDetectorMaterials::SetESRReflectivity(G4double refl)
{
    if (refl < 0. || refl > 1.0) G4cout << "LNGSNeutronDetectorMaterials::Abnormal reflectivity. This will cause problems!!!" << G4endl;	
    G4double energy[5] = {1.5*eV, 2.5*eV, 3.5*eV, 4.5*eV, 6.*eV};
    G4double newReflectivity[5] = {refl, refl, refl, refl, refl};

    esrMPT->RemoveProperty("REFLECTIVITY");
    esrMPT->AddProperty("REFLECTIVITY", energy, newReflectivity, 5);

    G4cout <<"LNGSNeutronDetectorMaterials::Setting the ESR reflectivity to " << refl << G4endl;    
}	

void LNGSNeutronDetectorMaterials::SetPVTAbsorptionLength(G4double abs)
{
    G4double energy[5] = {1.5*eV, 2.5*eV, 3.5*eV, 4.5*eV, 6.*eV};
    G4double newAbsorption[5] = {abs, abs, abs, abs, abs};

    pvtMPT->RemoveProperty("ABSLENGTH");
    pvtMPT->AddProperty("ABSLENGTH", energy, newAbsorption, 5);

    G4cout <<"LNGSNeutronDetectorMaterials::Setting the PVT absorption length to " << abs << G4endl;
}

void LNGSNeutronDetectorMaterials::SetSiliconeRubberRIndex(G4double rIndex)
{
    G4double energy[5] = {1.5*eV, 2.5*eV, 3.5*eV, 4.5*eV, 6.*eV};
    G4double refIndex[5] = {rIndex, rIndex, rIndex, rIndex, rIndex};

    siliconeRubberMPT->RemoveProperty("RINDEX");
    siliconeRubberMPT->AddProperty("RINDEX", energy, refIndex, 5);

    G4cout <<"LNGSNeutronDetectorMaterials::Setting the silicone rubber's refractive index to " << rIndex << G4endl;
}	

void LNGSNeutronDetectorMaterials::SetSiliconeRubberAbsorptionLength(G4double abs)
{
    G4double energy[5] = {1.5*eV, 2.5*eV, 3.5*eV, 4.5*eV, 6.*eV};
    G4double newAbsorption[5] = {abs, abs, abs, abs, abs};

    siliconeRubberMPT->RemoveProperty("ABSLENGTH");
    siliconeRubberMPT->AddProperty("ABSLENGTH", energy, newAbsorption, 5);

    G4cout <<"LNGSNeutronDetectorMaterials::Setting the silicone rubber's absorption length to " << abs << G4endl;
}

void LNGSNeutronDetectorMaterials::PrintMaterials()
{

    // Print out the materials registered so far
    G4cout << *(G4Material::GetMaterialTable()) << G4endl;

}
