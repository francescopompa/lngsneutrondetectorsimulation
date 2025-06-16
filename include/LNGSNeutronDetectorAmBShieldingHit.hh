#ifndef LNGSNeutronDetectorAmBShieldingHit_HH
#define LNGSNeutronDetectorAmBShieldingHit_HH 1

#include <G4VHit.hh>
#include <G4THitsCollection.hh>
#include <G4Allocator.hh>
#include <G4ThreeVector.hh>

class LNGSNeutronDetectorAmBShieldingHit: public G4VHit
{
    public:
        LNGSNeutronDetectorAmBShieldingHit();
        ~LNGSNeutronDetectorAmBShieldingHit();
        LNGSNeutronDetectorAmBShieldingHit(const LNGSNeutronDetectorAmBShieldingHit &);
        const LNGSNeutronDetectorAmBShieldingHit & operator=(const LNGSNeutronDetectorAmBShieldingHit &);
        G4int operator==(const LNGSNeutronDetectorAmBShieldingHit &) const;

        inline void* operator new(size_t);
        inline void  operator delete(void*);

        void Draw();
        void Print();

    public:
        void SetParticleName(const G4String iParticleName) { particleName = new G4String(iParticleName); }
        void SetProcessName(const G4String iProcessName) { processName = new G4String(iProcessName); }
        void SetCreatorProcessName(const G4String iCreatorProcessName) { creatorProcessName = new G4String(iCreatorProcessName); }
//        void SetVolumeName(const G4String iVolumeName) { volumeName = new G4String(iVolumeName); }
        void SetEnergyKinetic(G4double iEnergyKinetic) {energyKinetic = iEnergyKinetic;}
        void SetEnergyDeposit(G4double iEnergyDeposit) {energyDeposit = iEnergyDeposit;}
        void SetTime(G4double iTime) {time = iTime;}
	void SetTrackID(G4int iTrackID) {trackID = iTrackID;}
	void SetParentID(G4int iParentID) {parentID = iParentID;}

        const G4String &GetParticleName() {return *particleName;}
        const G4String &GetProcessName() {return *processName;}
        const G4String &GetCreatorProcessName() {return *creatorProcessName;}
//        const G4String &GetVolumeName() {return *volumeName;}
	G4double GetEnergyKinetic() {return energyKinetic;}
	G4double GetEnergyDeposit() {return energyDeposit;}
	G4double GetTime() {return time;}
	G4int GetTrackID() {return trackID;}
	G4int GetParentID() {return parentID;}

    private:
	G4String* particleName;
        G4String* processName;
        G4String* creatorProcessName;
//        G4String* volumeName;
        G4double energyKinetic;
	G4double energyDeposit;
	G4double time;
	G4int trackID;
	G4int parentID;
};

typedef G4THitsCollection<LNGSNeutronDetectorAmBShieldingHit> LNGSNeutronDetectorAmBShieldingHitsCollection;

extern G4Allocator<LNGSNeutronDetectorAmBShieldingHit> LNGSNeutronDetectorAmBShieldingHitAllocator;

inline void*
LNGSNeutronDetectorAmBShieldingHit::operator new(size_t)
{
        return((void *) LNGSNeutronDetectorAmBShieldingHitAllocator.MallocSingle());
}

inline void
LNGSNeutronDetectorAmBShieldingHit::operator delete(void *pLNGSNeutronDetectorAmBShieldingHit)
{
        LNGSNeutronDetectorAmBShieldingHitAllocator.FreeSingle((LNGSNeutronDetectorAmBShieldingHit*) pLNGSNeutronDetectorAmBShieldingHit);
}

#endif
