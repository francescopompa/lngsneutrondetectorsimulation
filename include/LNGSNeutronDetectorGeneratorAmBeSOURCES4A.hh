////////////////////////////////////////////////////////////////////////////////
/*   LNGSNeutronDetectorGeneratorAmBeSOURCES4A.hh

This is the code file for the AmBe generator based on SOURCES4A.
********************************************************************************
Change log
  2018/10/29 - Initial submission (M.Solmaz)
*/

#ifndef LNGSNeutronDetectorGeneratorAmBeSOURCES4A_HH
#define LNGSNeutronDetectorGeneratorAmBeSOURCES4A_HH 1

//
//    LNGSNeutronDetectorARAT includes
//

#include "G4SingleParticleSource.hh"
class G4ParticleDefinition;

class LNGSNeutronDetectorGeneratorAmBeMessenger;

//------++++++------++++++------++++++------++++++------++++++------++++++------
class LNGSNeutronDetectorGeneratorAmBeSOURCES4A : public G4VPrimaryGenerator
{

public:
    LNGSNeutronDetectorGeneratorAmBeSOURCES4A();
    ~LNGSNeutronDetectorGeneratorAmBeSOURCES4A();

public:
//    using LNGSNeutronDetectorSource::GenerateFromEventList;
    G4SingleParticleSource* ParticleSource;
    void GeneratePrimaryVertex(G4Event*);
    enum
    {
        CDFSize0 = 580,
        CDFSize1 = 492,
        CDFSize2 = 299,
        GammaCDFSize = 500
    };
    G4double EnergySampler(const G4double*, const G4double*, unsigned int);

private:
    G4ParticleDefinition* neutron;
    G4ParticleDefinition* gamma;

    LNGSNeutronDetectorGeneratorAmBeMessenger* theMessenger;

    G4double GetNeutronEnergy(G4int);
    void LoadSpectrumData();
    void LoadDataFromFile(std::string,double*);
    std::vector <G4double> readFile(std::string);

    std::array<G4double, CDFSize0> neutronCDFState0;
    std::array<G4double, CDFSize0> neutronEnergyState0;
    
    std::array<G4double, CDFSize1> neutronCDFState1;
    std::array<G4double, CDFSize1> neutronEnergyState1;

    std::array<G4double, CDFSize2> neutronCDFState2;
    std::array<G4double, CDFSize2> neutronEnergyState2;

    std::array<G4double, GammaCDFSize> gammaCDF;
    std::array<G4double, GammaCDFSize> gammaAngle;

//    std::array<G4double, CDFSize0> neutronCDFState0;
//    std::array<G4double, CDFSize0> neutronEnergyState0;
//
//    std::array<G4double, CDFSize1> neutronCDFState1;
//    std::array<G4double, CDFSize1> neutronEnergyState1;
//
//    std::array<G4double, CDFSize2> neutronCDFState2;
//    std::array<G4double, CDFSize2> neutronEnergyState2;
//
//    std::array<G4double, GammaCDFSize> gammaCDF;
//    std::array<G4double, GammaCDFSize> gammaAngle;
};
#endif
