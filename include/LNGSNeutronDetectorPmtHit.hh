#ifndef LNGSNeutronDetectorPmtHit_HH
#define LNGSNeutronDetectorPmtHit_HH 1

#include <G4VHit.hh>
#include <G4THitsCollection.hh>
#include <G4Allocator.hh>
#include <G4ThreeVector.hh>

class LNGSNeutronDetectorPmtHit: public G4VHit
{
    public:
        LNGSNeutronDetectorPmtHit();
        ~LNGSNeutronDetectorPmtHit();
        LNGSNeutronDetectorPmtHit(const LNGSNeutronDetectorPmtHit &);
        const LNGSNeutronDetectorPmtHit & operator=(const LNGSNeutronDetectorPmtHit &);
        G4int operator==(const LNGSNeutronDetectorPmtHit &) const;

        inline void* operator new(size_t);
        inline void  operator delete(void*);

        void Draw();
        void Print();

    public:
        void SetTime(G4double iTime){time=iTime;}
        void SetPmtNumber(G4int iPMTNumber){pmtNumber=iPMTNumber;}
        void SetEnergy(G4double iEnergy){energy=iEnergy;}

        G4double GetTime(){return time;}
        G4int GetPmtNumber(){return pmtNumber;}
        G4double GetEnergy(){return energy;}

    private:
        G4double time;
        G4int pmtNumber;
        G4double energy; // Perhaps convert it to wavelength later	

};

typedef G4THitsCollection<LNGSNeutronDetectorPmtHit> LNGSNeutronDetectorPmtHitsCollection;

extern G4Allocator<LNGSNeutronDetectorPmtHit> LNGSNeutronDetectorPmtHitAllocator;

inline void*
LNGSNeutronDetectorPmtHit::operator new(size_t)
{
        return((void *) LNGSNeutronDetectorPmtHitAllocator.MallocSingle());
}

inline void
LNGSNeutronDetectorPmtHit::operator delete(void *pLNGSNeutronDetectorPmtHit)
{
        LNGSNeutronDetectorPmtHitAllocator.FreeSingle((LNGSNeutronDetectorPmtHit*) pLNGSNeutronDetectorPmtHit);
}

#endif
