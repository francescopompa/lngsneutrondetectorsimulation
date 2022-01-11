//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
//
//
// P. Arce, June-2014 Conversion neutron_hp to particle_hp
//
#ifndef G4ParticleHPCaptureFS_Gd_h
#define G4ParticleHPCaptureFS_Gd_h 1

#include "globals.hh"
#include "LNGSNeutronDetectorPhysicsListManager.hh"
#include "G4HadProjectile.hh"
#include "G4HadFinalState.hh"
#include "G4ParticleHPFinalState.hh"
#include "G4ReactionProductVector.hh"
#include "G4ParticleHPNames.hh"
#include "G4ParticleHPPhotonDist.hh"
#include "G4ParticleHPEnAngCorrelation.hh"
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdlib.h>
#include <string>
#include <vector>
#include <memory>

class G4ParticleHPCaptureFS_Gd : public G4ParticleHPFinalState
{
  public:
  
  G4ParticleHPCaptureFS_Gd()
  {
    hasXsec = false; 
    hasExactMF6 = false;
    targetMass = 0;
  }
  
  ~G4ParticleHPCaptureFS_Gd()
  {
  }
  
  void Init (G4double A, G4double Z, G4int M, G4String & dirName, G4String & aFSType, G4ParticleDefinition* );
  G4HadFinalState * ApplyYourself(const G4HadProjectile & theTrack);
  G4ParticleHPFinalState * New() 
  {
   G4ParticleHPCaptureFS_Gd * theNew = new G4ParticleHPCaptureFS_Gd;
   return theNew;
  }
  
  // To read the event from Dicebox database
  inline void event_dump(std::vector<std::string>*, std::string);

//  void SetDiceboxGd(G4bool val){useDiceboxGd=val;}
//  void SetPhotonEvaporation(G4bool val){usePhotonEvaporation=val;}

  private:
  
  G4double targetMass;
  
  G4ParticleHPPhotonDist theFinalStatePhotons;

   G4ParticleHPEnAngCorrelation theMF6FinalState;
   G4bool hasExactMF6;
  
  G4ParticleHPNames theNames;

  std::shared_ptr<LNGSNeutronDetectorPhysicsListManager> physicsListManager;
//  G4double theCurrentA;
//  G4double theCurrentZ;
};
#endif
