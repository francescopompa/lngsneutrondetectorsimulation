////////////////////////////////////////////////////////////////////////////////
/*   LNGSNeutronDetectorGeneratorAmBoron.cc

This is the code file for the AmBoron generator.
Gamma associated with neutron emission is not included in this generator.
Spectrum based on https://doi.org/10.1140/epjp/s13360-024-05678-y by ENEA Frascati.
*/

//
//   GEANT4 includes
//
#include "G4Gamma.hh"
#include "G4Neutron.hh"
#include "G4SystemOfUnits.hh"
#include "G4Event.hh"
#include "globals.hh"
#include "Randomize.hh"
//#include "read_text.hh"
#include <iostream>

//
//   LNGSNeutronDetector includes
//
#include "LNGSNeutronDetectorGeneratorAmBoron.hh"
#include "LNGSNeutronDetectorGeneratorAmBoronMessenger.hh"
//------++++++------++++++------++++++------++++++------++++++------++++++------
//               LNGSNeutronDetectorGeneratorAmBoron()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorGeneratorAmBoron::LNGSNeutronDetectorGeneratorAmBoron()
{
    ParticleSource = new G4SingleParticleSource();
    neutron=G4Neutron::Definition();
    theMessenger = new LNGSNeutronDetectorGeneratorAmBoronMessenger(this);
    theMessenger->SetParticleSource(ParticleSource);
    LoadSpectrumData();
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                    ~LNGSNeutronDetectorGeneratorAmBoron()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorGeneratorAmBoron::~LNGSNeutronDetectorGeneratorAmBoron()
{
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                    GenerateFromEventList()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorGeneratorAmBoron::GeneratePrimaryVertex(G4Event* event)
{

    
    // Choose the neutron energy for the particular state
    G4double singleNeutronEnergy = GetNeutronEnergy();


    // now generate a neutron (Copied from AmBe generator)
    ParticleSource->SetParticleDefinition(neutron);
    ParticleSource->SetParticleTime(0.*ns);
    ParticleSource->GetAngDist()->SetAngDistType("iso");
    ParticleSource->GetEneDist()->SetMonoEnergy(singleNeutronEnergy);
  
    ParticleSource->GeneratePrimaryVertex(event);

    
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//               GetNeutronEnergy()
//------++++++------++++++------++++++------++++++------++++++------++++++------
G4double LNGSNeutronDetectorGeneratorAmBoron::GetNeutronEnergy()
{

    G4double energy = 0.;
    
    energy = EnergySampler(neutronCDF.begin(), neutronEnergy.begin(), neutronCDF.size());
    return energy;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//               EnergySampler()
//------++++++------++++++------++++++------++++++------++++++------++++++------
G4double LNGSNeutronDetectorGeneratorAmBoron::EnergySampler(const G4double* ptr_NeutronCDF, const G4double* ptr_NeutronEnergy, unsigned int size)
{

    G4double prob = G4UniformRand();
    G4int indexLow = 0;
    G4int indexHigh = size - 1;

    G4int Iterations=0;

    while (!(*(ptr_NeutronCDF + indexLow + 1) > prob && *(ptr_NeutronCDF + indexHigh - 1) < prob))
    {
        if (*(ptr_NeutronCDF + (indexLow + indexHigh) / 2) < prob)
        {
            indexLow = (indexLow + indexHigh) / 2;
        }
        else
        {
            indexHigh = (indexLow + indexHigh) / 2;
        }
        Iterations++;
        if (Iterations>1000) break;
    }

    G4double split = (prob - *(ptr_NeutronCDF + indexLow)) / (*(ptr_NeutronCDF + indexHigh) - *(ptr_NeutronCDF + indexLow));
    G4double energy = *(ptr_NeutronEnergy + indexLow) + split * (*(ptr_NeutronEnergy + indexHigh) - *(ptr_NeutronEnergy + indexLow));

    return (energy);
}
//------++++++------++++++------++++++------++++++------++++++------++++++------
//               LoadSpectrumData()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorGeneratorAmBoron::LoadSpectrumData()
{
    std::vector<G4double> Data;

    G4cout<<"++++ Start Reading Neutron Spectrum Data for AmBoron Source ++++ \n";

    std::string neutronCDFFile = "./generator/AmBoronSourceCDF.dat";
    std::string neutronEnergyFile = "./generator/AmBoronSourceEnergy.dat";

    Data =readFile(neutronCDFFile);
    std::move(Data.begin(), Data.begin() + CDFSize, neutronCDF.begin());

    Data =readFile(neutronEnergyFile);
    std::move(Data.begin(), Data.begin() + CDFSize, neutronEnergy.begin()); 

    G4cout<<"++++ Neutron Spectrum Data Read Successfully ++++ \n";

}

std::vector <G4double> LNGSNeutronDetectorGeneratorAmBoron::readFile(std::string fileName)
{
    std::ifstream source;
    source.open(fileName);

    if (!source)
    {
        G4cout<<"Error: Datafile doesn't exist. Its should be in build/generator"<<G4endl;
    }
    std::string line;
    std::vector <G4double> data;

    while(std::getline(source, line))
    {
        data.push_back(std::atof(line.c_str()));
    } 
    
    return data;
}
