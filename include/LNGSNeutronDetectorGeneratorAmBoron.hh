////////////////////////////////////////////////////////////////////////////////
/*   LNGSNeutronDetectorGeneratorAmBeSOURCES4A.hh

This is the code file for the AmB source.
********************************************************************************
Change log
  2018/10/29 - Initial submission (M.Solmaz)
*/

#ifndef LNGSNeutronDetectorGeneratorAmBoron_HH
#define LNGSNeutronDetectorGeneratorAmBoron_HH 1


#include "G4SingleParticleSource.hh"
class G4ParticleDefinition;

class LNGSNeutronDetectorGeneratorAmBoronMessenger;

//------++++++------++++++------++++++------++++++------++++++------++++++------
class LNGSNeutronDetectorGeneratorAmBoron : public G4VPrimaryGenerator
{

public:
    LNGSNeutronDetectorGeneratorAmBoron();
    ~LNGSNeutronDetectorGeneratorAmBoron();

public:
    //    using LNGSNeutronDetectorSource::GenerateFromEventList;
    G4SingleParticleSource *ParticleSource;
    void GeneratePrimaryVertex(G4Event *);
    enum
    {
        CDFSize = 100
    };
    G4double EnergySampler(const G4double *, const G4double *, unsigned int);

private:
    G4ParticleDefinition *neutron;

    LNGSNeutronDetectorGeneratorAmBoronMessenger *theMessenger;

    G4double GetNeutronEnergy();
    void LoadSpectrumData();
    void LoadDataFromFile(std::string, double *);
    std::vector<G4double> readFile(std::string);

    std::array<G4double, CDFSize> neutronCDF;
    std::array<G4double, CDFSize> neutronEnergy;
};
#endif
