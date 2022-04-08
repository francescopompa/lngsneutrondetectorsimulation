#include <G4SystemOfUnits.hh>
#include <G4UnitsTable.hh>

#include "LNGSNeutronDetectorPmtHit.hh"

G4Allocator<LNGSNeutronDetectorPmtHit> LNGSNeutronDetectorPmtHitAllocator;

LNGSNeutronDetectorPmtHit::LNGSNeutronDetectorPmtHit() {}

LNGSNeutronDetectorPmtHit::~LNGSNeutronDetectorPmtHit() {}

LNGSNeutronDetectorPmtHit::LNGSNeutronDetectorPmtHit(const LNGSNeutronDetectorPmtHit &pLNGSNeutronDetectorPmtHit):G4VHit()
{
    pmtNumber=pLNGSNeutronDetectorPmtHit.pmtNumber;
    energy=pLNGSNeutronDetectorPmtHit.energy;
    time=pLNGSNeutronDetectorPmtHit.time;
    wavelength=pLNGSNeutronDetectorPmtHit.wavelength;
    pheCount=pLNGSNeutronDetectorPmtHit.pheCount;
    parentID=pLNGSNeutronDetectorPmtHit.parentID;
}

const LNGSNeutronDetectorPmtHit & LNGSNeutronDetectorPmtHit::operator=(const LNGSNeutronDetectorPmtHit &pLNGSNeutronDetectorPmtHit)
{
    pmtNumber=pLNGSNeutronDetectorPmtHit.pmtNumber;
    energy=pLNGSNeutronDetectorPmtHit.energy;
    time=pLNGSNeutronDetectorPmtHit.time;
    wavelength=pLNGSNeutronDetectorPmtHit.wavelength;
    pheCount=pLNGSNeutronDetectorPmtHit.pheCount;
    parentID=pLNGSNeutronDetectorPmtHit.parentID;

    return *this;
}

G4int LNGSNeutronDetectorPmtHit::operator==(const LNGSNeutronDetectorPmtHit &pLNGSNeutronDetectorPmtHit) const
{
        return ((this == &pLNGSNeutronDetectorPmtHit) ? (1) : (0));
}

void LNGSNeutronDetectorPmtHit::Draw()
{
}

void LNGSNeutronDetectorPmtHit::Print()
{
    G4cout << "--------------------Pmt Hit--------------------" << G4endl
        << "PMT Number: " << pmtNumber << G4endl
        << "Energy: " << energy/keV << " keV" << G4endl
        << "Time: " << time/ns << " ns" << G4endl
        << "Wavelength: " << wavelength/nm << " nm" << G4endl
        << "Photoelectron Count: " << pheCount << G4endl
        << "Parent ID: " << parentID << G4endl;

}
