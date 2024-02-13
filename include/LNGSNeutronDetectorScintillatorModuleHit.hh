#ifndef LNGSNeutronDetectorScintillatorModuleHit_HH
#define LNGSNeutronDetectorScintillatorModuleHit_HH 1

#include <G4VHit.hh>
#include <G4THitsCollection.hh>
#include <G4Allocator.hh>
#include <G4ThreeVector.hh>

class LNGSNeutronDetectorScintillatorModuleHit: public G4VHit
{
    public:
        LNGSNeutronDetectorScintillatorModuleHit();
        ~LNGSNeutronDetectorScintillatorModuleHit();
        LNGSNeutronDetectorScintillatorModuleHit(const LNGSNeutronDetectorScintillatorModuleHit &);
        const LNGSNeutronDetectorScintillatorModuleHit & operator=(const LNGSNeutronDetectorScintillatorModuleHit &);
        G4int operator==(const LNGSNeutronDetectorScintillatorModuleHit &) const;

        inline void* operator new(size_t);
        inline void  operator delete(void*);

        void Draw();
        void Print();

    public:
        void SetParticleName(const G4String iParticleName) { particleName = new G4String(iParticleName); }
        void SetProcessName(const G4String iProcessName) { processName = new G4String(iProcessName); }
        void SetCreatorProcessName(const G4String iCreatorProcessName) { creatorProcessName = new G4String(iCreatorProcessName); }
        void SetVolumeName(const G4String iVolumeName) { volumeName = new G4String(iVolumeName); }
        void SetPosition(G4ThreeVector iPosition) { position3D = iPosition; };
	void SetEnergyKinetic(G4double iEnergyKinetic) {energyKinetic = iEnergyKinetic;}
        void SetEnergyDeposit(G4double iEnergyDeposit) {energyDeposit = iEnergyDeposit;}
	void SetEnergyDepositBirksCorrected(G4double iEnergyDepositBirksCorrected) {energyDepositBirksCorrected = iEnergyDepositBirksCorrected;}
        void SetTime(G4double iTime) {time = iTime;}
        void SetModuleNumber(G4double iModuleNumber) {moduleNumber = iModuleNumber;}
        void SetSuperModuleNumber(G4double iSuperModuleNumber) {superModuleNumber = iSuperModuleNumber;}
	void SetTrackID(G4int iTrackID) {trackID = iTrackID;}
	void SetParentID(G4int iParentID) {parentID = iParentID;}

        const G4String &GetParticleName() {return *particleName;}
        const G4String &GetProcessName() {return *processName;}
        const G4String &GetCreatorProcessName() {return *creatorProcessName;}
        const G4String &GetVolumeName() {return *volumeName;}
	G4ThreeVector GetPosition() { return position3D; };
	G4double GetEnergyKinetic() {return energyKinetic;}
	G4double GetEnergyDeposit() {return energyDeposit;}
	G4double GetEnergyDepositBirksCorrected() {return energyDepositBirksCorrected;}
	G4double GetTime() {return time;}
	G4int GetModuleNumber() {return moduleNumber;}
	G4int GetSuperModuleNumber() {return superModuleNumber;}
	G4int GetTrackID() {return trackID;}
	G4int GetParentID() {return parentID;}

    private:
	G4String* particleName;
        G4String* processName;
        G4String* creatorProcessName;
        G4String* volumeName;
	G4ThreeVector position3D;
        G4double energyKinetic;
	G4double energyDeposit;
	G4double energyDepositBirksCorrected;
	G4double time;
	G4int moduleNumber;
	G4int superModuleNumber;
	G4int trackID;
	G4int parentID;
};

typedef G4THitsCollection<LNGSNeutronDetectorScintillatorModuleHit> LNGSNeutronDetectorScintillatorModuleHitsCollection;

extern G4Allocator<LNGSNeutronDetectorScintillatorModuleHit> LNGSNeutronDetectorScintillatorModuleHitAllocator;

inline void*
LNGSNeutronDetectorScintillatorModuleHit::operator new(size_t)
{
        return((void *) LNGSNeutronDetectorScintillatorModuleHitAllocator.MallocSingle());
}

inline void
LNGSNeutronDetectorScintillatorModuleHit::operator delete(void *pLNGSNeutronDetectorScintillatorModuleHit)
{
        LNGSNeutronDetectorScintillatorModuleHitAllocator.FreeSingle((LNGSNeutronDetectorScintillatorModuleHit*) pLNGSNeutronDetectorScintillatorModuleHit);
}

#endif
