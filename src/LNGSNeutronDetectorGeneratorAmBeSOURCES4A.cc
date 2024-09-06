////////////////////////////////////////////////////////////////////////////////
/*   LNGSNeutronDetectorGeneratorAmBeSOURCES4A.cc

This is the code file for the AmBe generator based on SOURCES4A.
********************************************************************************
Change log
  2018/10/29 - Initial submission (M.Solmaz)
  2020/02/10 - The angular correlation feature added for the multiple gamma emission (M.Solmaz aka TurkishMS)	
  2020/06/24 - The double-gamma emission accompanying the neutron is suppressed owing to
			   the negligible branching ratio (M.Solmaz aka TurkishMS)	
*/
////////////////////////////////////////////////////////////////////////////////

//
//   General notes on this generator
//
/*

DISCLAIMER:
This altenative AmBe generator is
based on neutron energy spectra obtained by SOURCES4A software.

The standard AmBe generator has cutoffs in neutron energy for
each neutron group, namely n0, n1 and n2. (Note that the indices
indicate how many gammas are produced during neutron emission.)
In reality, one does not expect that to occur. Using the binned neutron energy
spectra obtained by SOURCES4A and the Python 1D interpolator, smooth and
continuous neutron energy spectra were derived.

The neutron spectra of standard AmBe generator and those of SOURCES4A
were compared at https://gitlab.com/luxzeplin/sim/LNGSNeutronDetectorARAT/issues/270
Please follow the link for a slightly longer discussion.

SOURCES4A calculates the relative probabilities to be 27%, 62.7% and 10.3% for n0, n1 and n2 groups, respectively.
Note that the contribution from the break-up neutrons as a result
of inelastic alpha scatterings on Be nucleus (E_n < 0.5 MeV) is negligible.
These probabilities agree with the ones referred by the paper, https://www.sciencedirect.com/science/article/pii/0029554X73901997
Nuclear Instruments and Methods, Volume 111, Issue 3, 1 September 1973, Pages 435-440
Besides, n1(with 4.4 MeV)/(n0+n1+n2) was measured to be ~60% in literature (i.e, Applied Radiation and Isotopes 65 (2007) 1318–1321
and Applied Radiation and Isotopes 60 (2004) 959–962). So, it all sounds reasonable.
In the standard generator, n2 probability is overestimated (about 16%).

For the tagging purposes, n1 state is the main interest, though n2 state is particularly interesting as
the most neutrons have energies lower than 2.45 MeV (DD neutrons) and n0
state might interest the high energy NR people (6 MeV < E_n < 11 MeV).

The gamma energies were taken from the NuDat data base at
http://www.nndc.bnl.gov/nudat2/getdataset.jsp?nucleus=12C&unc=nds
In state 1, the C12 nucleus de-excites by emitting single 4439 keV gamma
In state 2, the C12 nucleus is at 7654 keV excitation level and it de-excites
via alpha emision 99.96% of the time. Rarely (~0.04% of the time), it decays
with a double-gamma emission.
Due to the selection rules, the two gammas are angularly correlated. 
The probability of angle theta between the two gammas is described by
a function, which basically is the superposition of even Legendre polynomials.
The coefficients for this function is given in Evans, The Atomic Nucleus (McGraw-Hill, New York, 1955) (Table 8.1).
////////W(theta) = 1-3*cos^2(theta)+4*cos^4(theta)\\\\\\\\\
A cumulative PDF was constructed based on this function to help sample a theta angle. 

However, since the double-gamma emission probability is extremely low (10^{-5} per neutron),
the angular correlation function will not be employed. I believe that it is completely fine
to leave the sampling function here for future reference. 
  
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
#include "LNGSNeutronDetectorGeneratorAmBeSOURCES4A.hh"
#include "LNGSNeutronDetectorGeneratorAmBeMessenger.hh"
//------++++++------++++++------++++++------++++++------++++++------++++++------
//               LNGSNeutronDetectorGeneratorAmBeSOURCES4A()
//------++++++------++++++------++++++------++++++------++++++------++++++------

LNGSNeutronDetectorGeneratorAmBeSOURCES4A::LNGSNeutronDetectorGeneratorAmBeSOURCES4A()
{
    ParticleSource = new G4SingleParticleSource();
    gamma=G4Gamma::Definition();
    neutron=G4Neutron::Definition();
    theMessenger = new LNGSNeutronDetectorGeneratorAmBeMessenger(this);
    theMessenger->SetParticleSource(ParticleSource);
    LoadSpectrumData();
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                    ~LNGSNeutronDetectorGeneratorAmBeSOURCES4A()
//------++++++------++++++------++++++------++++++------++++++------++++++------
LNGSNeutronDetectorGeneratorAmBeSOURCES4A::~LNGSNeutronDetectorGeneratorAmBeSOURCES4A()
{
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//                    GenerateFromEventList()
//------++++++------++++++------++++++------++++++------++++++------++++++------
void LNGSNeutronDetectorGeneratorAmBeSOURCES4A::GeneratePrimaryVertex(G4Event* event)
{

    G4double probability_state;
//    G4double time = (firstNode->timeOfEvent) / ns;
//    G4ThreeVector pos = G4ThreeVector(firstNode->pos);
//    G4double singleNeutronEnergy = 0.0;

    // Need to be changed by including messenger
    G4double time = 0.;
    G4ThreeVector pos = G4ThreeVector(0,0,0);
    G4double singleNeutronEnergy = 0.0;


    //n0->27%, n1->62.7% and n2->10.3% (individual probabilities)
    // Down below are the cumulative probabilities
    G4double AmBe_n0 = 0.270;
    G4double AmBe_n1 = 0.897;
//    G4double AmBe_n1 = 0.627;

    // First determine the neutron group
    probability_state = G4UniformRand();
    G4int state = 0;

    if (probability_state < AmBe_n0)
    {
        state = 0;
    }
    else if (probability_state < AmBe_n1)
    {
        state = 1;
    }
    else
    {
        state = 2;
    }

    // Choose the neutron energy for the particular state
    singleNeutronEnergy = GetNeutronEnergy(state);
    G4cout<<"\n Generating Event from  Group n"<<state<<" with a Neutron Energy of "<<singleNeutronEnergy<<" MeV\n";

    // now generate a neutron (Adopted from AmBe generator)
    ParticleSource->SetParticleDefinition(neutron);
//    ParticleSource->GetPosDist()->SetCentreCoords(pos);
//    ParticleSource->GetAngDist()->SetParticleMomentumDirection(G4ThreeVector(0,0,1));
    ParticleSource->GetAngDist()->SetAngDistType("iso");
//    ParticleSource->GetEneDist()->SetMonoEnergy(singleNeutronEnergy * MeV);
    ParticleSource->GetEneDist()->SetMonoEnergy(singleNeutronEnergy);
    // Set the time (adopted from Sally's AlphaN generator)
//    SetParentTime(time);
//    if (LNGSNeutronDetectorManager->GetGenTimeZero())
//    {
//        ParticleSource->GetCurrentSource()->SetParticleTime(0 * ns);
//    }
//    else
//    {
//        ParticleSource->GetCurrentSource()->SetParticleTime(time * ns);
//    }
    ParticleSource->GeneratePrimaryVertex(event);
//    LNGSNeutronDetectorManager->AddPrimaryParticle(GetParticleInfo(ParticleSource));

    //Generate correlated gamma only for 1st excited state (two gamma emission for the 2nd state is very low, and thus ignored)
    if (state == 1)
    {

        ParticleSource->SetParticleDefinition(gamma);
//        ParticleSource->GetPosDist()->SetCentreCoords(pos);
        ParticleSource->GetEneDist()->SetMonoEnergy(4439. * keV);
//        ParticleSource->GetAngDist()->SetParticleMomentumDirection(G4ThreeVector(0,0,1));
        ParticleSource->GetAngDist()->SetAngDistType("iso");
        ParticleSource->GeneratePrimaryVertex(event);
//        LNGSNeutronDetectorManager->AddPrimaryParticle(GetParticleInfo(ParticleSource));
    }
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//               GetNeutronEnergy()
//------++++++------++++++------++++++------++++++------++++++------++++++------
G4double LNGSNeutronDetectorGeneratorAmBeSOURCES4A::GetNeutronEnergy(G4int state)
{
    G4double energy = 0.;
    if (state == 0)
    {
        energy = EnergySampler(neutronCDFState0.begin(), neutronEnergyState0.begin(), neutronCDFState0.size());
    }
    else if (state == 1)
    {
        energy = EnergySampler(neutronCDFState1.begin(), neutronEnergyState1.begin(), neutronCDFState1.size());
    }
    else
    {
        energy = EnergySampler(neutronCDFState2.begin(), neutronEnergyState2.begin(), neutronCDFState2.size());
    }
    return energy;
}

//------++++++------++++++------++++++------++++++------++++++------++++++------
//               EnergySampler()
//------++++++------++++++------++++++------++++++------++++++------++++++------
G4double LNGSNeutronDetectorGeneratorAmBeSOURCES4A::EnergySampler(const G4double* ptr_NeutronCDF, const G4double* ptr_NeutronEnergy, unsigned int size)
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
void LNGSNeutronDetectorGeneratorAmBeSOURCES4A::LoadSpectrumData()
{
    std::vector<G4double> Data;

    G4cout<<"++++ Start Reading Neutron Spetrum Data for AmBe Source ++++ \n";

    // Neutron group n0
    std::string neutronCDF0File = "../generator/AmBe_SOURCES4A_n0_neutronCDF.dat";
    std::string neutronEnergy0File = "../generator/AmBe_SOURCES4A_n0_neutronEnergy.dat";

    Data =readFile(neutronCDF0File);
    std::move(Data.begin(), Data.begin() + CDFSize0, neutronCDFState0.begin());

    Data =readFile(neutronEnergy0File);
    std::move(Data.begin(), Data.begin() + CDFSize0, neutronEnergyState0.begin()); 

    G4cout<<"Group n0 finished successfully\n";
    
    // Neutron group n1
    std::string neutronCDF1File = "../generator/AmBe_SOURCES4A_n1_neutronCDF.dat";
    std::string neutronEnergy1File = "../generator/AmBe_SOURCES4A_n1_neutronEnergy.dat";

    Data =readFile(neutronCDF1File);
    std::move(Data.begin(), Data.begin() + CDFSize1, neutronCDFState1.begin());

    Data =readFile(neutronEnergy1File);
    std::move(Data.begin(), Data.begin() + CDFSize1, neutronEnergyState1.begin());

    G4cout<<"Group n1 finished successfully\n";

    // Neutron group n2
    std::string neutronCDF2File = "../generator/AmBe_SOURCES4A_n2_neutronCDF.dat";
    std::string neutronEnergy2File = "../generator/AmBe_SOURCES4A_n2_neutronEnergy.dat";

    Data =readFile(neutronCDF2File);
    std::move(Data.begin(), Data.begin() + CDFSize2, neutronCDFState2.begin());

    Data =readFile(neutronEnergy2File);
    std::move(Data.begin(), Data.begin() + CDFSize2, neutronEnergyState2.begin());

    G4cout<<"Group n2 finished successfully\n";

    G4cout<<"++++ Neutron Spetrum Data Read Successfully ++++ \n";

}

std::vector <G4double> LNGSNeutronDetectorGeneratorAmBeSOURCES4A::readFile(std::string fileName)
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