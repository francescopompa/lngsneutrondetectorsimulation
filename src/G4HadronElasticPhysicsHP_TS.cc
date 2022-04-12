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
//---------------------------------------------------------------------------
//
// ClassName:   G4HadronElasticPhysicsHP
//
// Author: 3 June 2010 V. Ivanchenko
//
// Modified:
// 03.06.2011 V.Ivanchenko change design - now first default constructor 
//            is called, HP model and cross section are added on top
//
//----------------------------------------------------------------------------
//
// HP model for n with E < 20 MeV

#include "G4HadronElasticPhysicsHP_TS.hh"
#include "G4SystemOfUnits.hh"
#include "G4Neutron.hh"
#include "G4HadronicProcess.hh"
#include "G4HadronElastic.hh"
#include "G4ParticleHPElastic.hh"
#include "G4ParticleHPElasticData.hh"
#include "G4ParticleHPThermalScattering.hh"
#include "G4ParticleHPThermalScatteringData.hh"

// factory
#include "G4PhysicsConstructorFactory.hh"
//
G4_DECLARE_PHYSCONSTR_FACTORY(G4HadronElasticPhysicsHP_TS);

G4HadronElasticPhysicsHP_TS::G4HadronElasticPhysicsHP_TS(G4int ver)
  : G4HadronElasticPhysics(ver, "hElasticWEL_CHIPS_HP")
{
  if(verbose > 1) { 
    G4cout << "### G4HadronElasticPhysicsHP_TS: " << GetPhysicsName() 
	   << G4endl; 
  }
}

G4HadronElasticPhysicsHP_TS::~G4HadronElasticPhysicsHP_TS()
{}

void G4HadronElasticPhysicsHP_TS::ConstructProcess()
{
  G4HadronElasticPhysics::ConstructProcess();

  const G4ParticleDefinition* neutron = G4Neutron::Neutron();
  G4HadronElastic* he = GetElasticModel(neutron);
  G4HadronicProcess* hel = GetElasticProcess(neutron);
  if(he && hel) { 
    he->SetMinEnergy(19.5*MeV);
    G4ParticleHPElastic *modelHP = new G4ParticleHPElastic();
    modelHP->SetMinEnergy(4.*eV); 
//    hel->RegisterMe(new G4ParticleHPElastic());
    hel->RegisterMe(modelHP);
    hel->AddDataSet(new G4ParticleHPElasticData());
    G4ParticleHPThermalScattering *modelTS = new G4ParticleHPThermalScattering();
    modelTS->SetMaxEnergy(4.*eV);
    hel->RegisterMe(modelTS);
    hel->AddDataSet(new G4ParticleHPThermalScatteringData());
  }

  if(verbose > 0) {
    G4cout << "### HadronElasticPhysicsHP_TS is constructed " 
	   << G4endl;
  }
}


