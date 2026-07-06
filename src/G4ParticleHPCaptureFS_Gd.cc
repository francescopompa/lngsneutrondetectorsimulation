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
// neutron_hp -- source file
// J.P. Wellisch, Nov-1996
// A prototype of the low energy neutron transport model.
//
// 12-April-06 Enable IC electron emissions T. Koi 
// 26-January-07 Add G4NEUTRONHP_USE_ONLY_PHOTONEVAPORATION flag
// 081024 G4NucleiPropertiesTable:: to G4NucleiProperties::
// 101203 Bugzilla/Geant4 Problem 1155 Lack of residual in some case 
// 110430 Temporary solution in the case of being MF6 final state in Capture reaction (MT102)
//
// P. Arce, June-2014 Conversion neutron_hp to particle_hp
//

// Geant4 Includes
#include "G4ParticleHPCaptureFS_Gd.hh"
#include "G4ParticleHPManager.hh"
#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "G4Gamma.hh"
#include "G4ReactionProduct.hh"
#include "G4Nucleus.hh"
#include "G4PhotonEvaporation.hh"
#include "G4Fragment.hh"
#include "G4IonTable.hh" 
#include "G4ParticleHPDataUsed.hh"

  G4HadFinalState * G4ParticleHPCaptureFS_Gd::ApplyYourself(const G4HadProjectile & theTrack)
  {

   if ( theResult.Get() == NULL ) theResult.Put( new G4HadFinalState );
   theResult.Get()->Clear();

    G4int i;

    physicsListManager = LNGSNeutronDetectorPhysicsListManager::GetInstance();

// prepare neutron
    G4double eKinetic = theTrack.GetKineticEnergy();
    const G4HadProjectile *incidentParticle = &theTrack;
    G4ReactionProduct theNeutron( const_cast<G4ParticleDefinition *>(incidentParticle->GetDefinition() ) );
    theNeutron.SetMomentum( incidentParticle->Get4Momentum().vect() );
    theNeutron.SetKineticEnergy( eKinetic );

    // Prepare target
    G4ReactionProduct theTarget; 
    G4Nucleus aNucleus;
    G4double eps = 0.0001;
    // XRay Flourescence light emission (For Gd-Dicebox Model Only) (TurkishMA 09/15/17)
    std::vector<G4double> XRayEmission; // X-rays following IC electrons are added by hand at the end (TurkishMS 09/15/17)
    // Find the atomic mass number and proton number so that we recognize whether it is Gd155 or Gd157 neutron capture....(TurkishMS 09/15/17)
    G4int A_ = static_cast<G4int>(theBaseA + eps);
    G4int Z_ = static_cast<G4int>(theBaseZ + eps);    
    if (targetMass < 500*MeV) targetMass =
      (G4NucleiProperties::GetNuclearMass(static_cast<G4int>(theBaseA+eps), static_cast<G4int>(theBaseZ+eps) )) /
          G4Neutron::Neutron()->GetPDGMass();
    G4ThreeVector neutronVelocity = 1./G4Neutron::Neutron()->GetPDGMass()*theNeutron.GetMomentum();
    G4double temperature = theTrack.GetMaterial()->GetTemperature();
    theTarget = aNucleus.GetBiasedThermalNucleus(targetMass, neutronVelocity, temperature);
    theTarget.SetDefinitionAndUpdateE( G4IonTable::GetIonTable()->GetIon(G4int(theBaseZ), G4int(theBaseA), 0.0) );
    
    // Put neutron in nucleus rest system
    theNeutron.Lorentz(theNeutron, theTarget);
    eKinetic = theNeutron.GetKineticEnergy();

    // Sample the photons
    G4ReactionProductVector * thePhotons = 0;
//    if ( HasFSData() && !G4ParticleHPManager::GetInstance()->GetUseOnlyPhotoEvaporation() ) 
    if ( HasFSData() && !(physicsListManager->GetDiceboxGd() && (Z_ == 64 && (A_ == 155 || A_ == 157))) && !(physicsListManager->GetPhotonEvaporation()) )
    //This if statement tells you if we turn off Dicebox for Gd155, Gd157 any other nuclei, that is final state model
    // Check this if loop 
    { 
       //NDL has final state data
       if ( hasExactMF6 ) {
	  theMF6FinalState.SetTarget(theTarget);
	  theMF6FinalState.SetProjectileRP(theNeutron);
          thePhotons = theMF6FinalState.Sample( eKinetic );
       } else {
          thePhotons = theFinalStatePhotons.GetPhotons(eKinetic);
       }
       if ( thePhotons == NULL ) {
          throw G4HadronicException(__FILE__, __LINE__, "Final state data for photon is not properly allocated");
       }
    }
    // Gd Dicebox Method for Gd155 and Gd157 n-capture
    // Special case for Gd155 and Gd157 capture
    else if (((Z_ == 64 && (A_ == 155 || A_ == 157)) && physicsListManager->GetDiceboxGd()))
    {
        G4ThreeVector aCMSMomentum = theNeutron.GetMomentum() + theTarget.GetMomentum();
        G4LorentzVector p4(aCMSMomentum, theTarget.GetTotalEnergy() + theNeutron.GetTotalEnergy());
        G4Fragment nucleus(static_cast<G4int>(theBaseA + 1), static_cast<G4int>(theBaseZ), p4);
        G4Fragment* deexcitedNucleus = new G4Fragment(nucleus);
        std::unique_ptr<G4FragmentVector> diceboxproducts(new G4FragmentVector());
        // This is where the actual hack starts.... We are reading the dicebox database from here
        G4int NGamma; // This is number of steps in the de-excitation cascade
        std::vector<G4double> GammaEnergies; // Energies released in these steps
        std::vector<G4int> ShellNumber; // Whether gamma or K/L/M/N shell electron is emitted

        // str and str2 strings are needed to choose a Dicebox database files
        // str-> atomic mass number of the excited nucleus
        std::stringstream ss;
        ss << (A_ + 1);
        G4String str;
        ss >> str;
        ss.clear();
        // str2->Database file number should be [1, 400]
        G4String str2;
        G4int file_number = static_cast<G4int>(400 * G4UniformRand() + 1);
        if (file_number < 1 || file_number > 400)
        {
            file_number = 400; // To make sure the file number does not go out of [1, 400] range
        }
        ss << file_number;
        ss >> str2;
        ss.clear();
        G4String lookuptable_Kalinka = "/kalinka/scratch/cz7466/LNGSNeutronDetector/DiceboxDatabase/Dec5-2021/Gd"+str+"/TruncatedOutput/25K_EventEnergies"+str2+".txt";
        G4String lookuptable_ULITE = "/nfs/almond/DiceboxDatasets/Gd"+str+"/TruncatedOutput/25K_EventEnergies"+str2+".txt";
//        G4cout <<"lookup table = " <<lookuptable << G4endl;
        std::ifstream dicebox_file(lookuptable_Kalinka);

        if (!dicebox_file.is_open()) {
            dicebox_file.open(lookuptable_ULITE);
        }

        if (!dicebox_file.is_open()) {
            G4cerr << "Error: Could not open either lookup table for Gd." << G4endl;
            std::exit(EXIT_FAILURE);  // or G4Exception(...)
        }
        std::string line;
        std::vector<std::string> parsed_string;

        G4double excitation;
        if (A_ == 155)
        {
            excitation = 8536.39 * keV; // Gd156...
        }
        else if (A_ == 157)
        {
            excitation = 7937.39 * keV; // Gd158...
        }
        else
        {
            G4cout << "C'e un problema Signor!!!. Not sure what this nucleus is!!!!" << G4endl;
            return nullptr;
        }

        // Choose a random line between 1 and 25K
        // Note that this part is a little bit hardcoded
        G4int line_number;
        G4int total_line_number;
        total_line_number = 25000;
        line_number = static_cast<G4int>(total_line_number * G4UniformRand() + 1);
//        G4cout << "Line Number = " <<line_number <<G4endl;
        // To make sure that line number is within the range
        if (line_number < 1)
        {
            line_number = 1;
        }
        if (line_number > total_line_number)
        {
            line_number = total_line_number;
        }
        // Ignore first line_number-1 L I N E S
        for (G4int k = 0; k < line_number - 1; ++k)
        {
            getline(dicebox_file, line);
        }
        // Now get the "line_number"th entry
        if (getline(dicebox_file, line))
        {
            event_dump(&parsed_string, line); // Get the information into the strings
        }
        else
        {
            G4cout << "An entry in Gadollinium De-Excitation Database not found!" << G4endl;
        }
        if (parsed_string.empty())
        {
            G4cout << "ERROR::Dicebox Database Vector is Empty" << G4endl;
            return nullptr;
        }
        else
        {
            dicebox_file.close();
        }
        NGamma = atoi(parsed_string[0].c_str());
        for (size_t j = 1; j < parsed_string.size(); j++)
        {
            if (j % 2 == 0)
            { // Odd indices energies and Even indices particles type, 0-> Gamma, 1/2/3->K/L/M shell electrons 4/5-> N or higher
                GammaEnergies.push_back(atof(parsed_string[j-1].c_str()));
                ShellNumber.push_back(atoi(parsed_string[j].c_str()));
            }
        }

        G4double eGamma;
        G4int shell;
        G4LorentzVector lv;
        G4double Mass;
        G4double GdBindingEn[] = { 50.24 * keV, 8.376 * keV, 1.88 * keV, 0.378 * keV }; // Binding energies for 1s/2s/3s/4s shells (p orbits ignored for simplicity)
        for (G4int l = 0; l < NGamma; l++)
        {
            eGamma = GammaEnergies[l] * keV;
            //      G4cout <<"eGamma = " <<eGamma<<G4endl;
            shell = ShellNumber[l];
            //      G4cout <<"shellnumber = " <<shell<<G4endl;
            excitation = excitation - eGamma;
            if (excitation < 0.0)
            {
                excitation = 0.0 * keV;
            } // Safety measure
            // Do complete Lorentz computation
            lv = deexcitedNucleus->GetMomentum();
            Mass = deexcitedNucleus->GetGroundStateMass() + excitation;
            G4double Ecm = lv.mag();
            G4ThreeVector bst = lv.boostVector();
            // Secondary Particle Selection
            G4ParticleDefinition* gamma = G4Gamma::Gamma();
            if (shell != 0)
            {
                gamma = G4Electron::Electron();
                // Dicebox convention: if shell=0, it is gamma. The step energy is transferred to the gamma. You should come here
                // if and only is shell>0, meaning the de-excitation energy in this step is transferred to IC electron
                //shell=1,2,3 and others correspond to K,L,M and N shell electrons, respectively.
                //Electron energy is then GammaEnergy[l]-GdBindingEnergy[shell-1]
                //Xray energy following IC electron emission equals to GdBindingEnergy[shell-1]
                //with the assumption that an electron in the outermost shell(~0 binding energy) fills up the vacancy
                if (shell <= 3)
                {
                    //                  lv += G4LorentzVector(0.0,0.0,0.0,CLHEP::electron_mass_c2 - GdBindingEn[shell-1]);// K-L-M shells (G4.9)
                    Ecm += (CLHEP::electron_mass_c2 - GdBindingEn[shell - 1]); // K-L-M shells (G4.10)
                    // In case of K-shell (shell=1) emit two X-rays, one from K-L transition and other
                    //from L-Outer Shell transition by M.Solmaz, Oct 27, 2018
                    if (shell == 1)
                    {
                        XRayEmission.push_back(GdBindingEn[shell - 1] - GdBindingEn[shell]);
                        XRayEmission.push_back(GdBindingEn[shell]);
                    }
                    else
                    {
                        XRayEmission.push_back(GdBindingEn[shell - 1]);
                    }
                }
                else
                {
                    //                  lv += G4LorentzVector(0.0,0.0,0.0,CLHEP::electron_mass_c2 - GdBindingEn[shell-1]);// N shell (G4.9)
                    Ecm += (CLHEP::electron_mass_c2 - GdBindingEn[3]); // N and higher shells (G4.10)
                    XRayEmission.push_back(GdBindingEn[3]);
                }
            }
            // check consistency within lab frame....
            G4double eMass = gamma->GetPDGMass();
            //              G4double Ecm       = lv.mag(); // G4.9
            //          G4ThreeVector bst  = lv.boostVector(); // G4.9
            Ecm = std::max(Ecm, Mass + eMass);
            G4double GammaEnergy = 0.5 * ((Ecm - Mass) * (Ecm + Mass) + eMass * eMass) / Ecm;
            //          if(GammaEnergy <= eMass) { return 0; } // G4.9
            G4double cosTheta = 1. - 2. * G4UniformRand();
            G4double sinTheta = std::sqrt(1. - cosTheta * cosTheta);
            G4double phi = twopi * G4UniformRand();
            G4double mom = std::sqrt((GammaEnergy - eMass) * (GammaEnergy + eMass));
            G4LorentzVector Gamma4P(mom * sinTheta * std::cos(phi),
                mom * sinTheta * std::sin(phi),
                mom * cosTheta,
                GammaEnergy);
            Gamma4P.boost(bst);
            // modified primary fragment
            lv -= Gamma4P;
            //          deexcitedNucleus->SetMomentum(lv); // G4.9
            deexcitedNucleus->SetExcEnergyAndMomentum(excitation, lv); // G4.10
            // gamma or e- are produced
            G4Fragment* theParticle = new G4Fragment(Gamma4P, gamma);
            diceboxproducts->push_back(theParticle);
        }
        // Finally the deexcitednucleus
        diceboxproducts->push_back(deexcitedNucleus);
        // Clear all the vectors
        parsed_string.clear();
        GammaEnergies.clear();
        ShellNumber.clear();
        // The rest is trivial stuff (TurkishMS 09/15/17)
        G4FragmentVector::iterator iter;
        thePhotons = new G4ReactionProductVector;
        for (iter = diceboxproducts->begin(); iter != diceboxproducts->end(); iter++)
        {
            G4ReactionProduct* theOne = new G4ReactionProduct;
            if ((*iter)->GetParticleDefinition() != nullptr)
            {
                theOne->SetDefinition((*iter)->GetParticleDefinition());
            }
            else
            {
                theOne->SetDefinition(G4Gamma::Gamma()); // this definiion will be over writen
            }
            //      G4ParticleTable* theTable = G4ParticleTable::GetParticleTable();
            G4IonTable* theTable = G4IonTable::GetIonTable();
            if ((*iter)->GetMomentum().mag() > 10 * MeV)
            {
                theOne->SetDefinition(theTable->GetIon(static_cast<G4int>(theBaseZ), static_cast<G4int>(theBaseA + 1), 0));
            }
            if ((*iter)->GetExcitationEnergy() > 1.0e-2 * eV)
            {
                G4double ex = (*iter)->GetExcitationEnergy();
                G4ReactionProduct* aPhoton = new G4ReactionProduct;
                aPhoton->SetDefinition(G4Gamma::Gamma());
                aPhoton->SetMomentum((*iter)->GetMomentum().vect().unit() * ex);
                thePhotons->push_back(aPhoton);
            }
            theOne->SetMomentum((*iter)->GetMomentum().vect() * ((*iter)->GetMomentum().t() - (*iter)->GetExcitationEnergy()) / (*iter)->GetMomentum().t());
            //theOne->SetTotalEnergy( (*i)->GetMomentum().t() - (*i)->GetExcitationEnergy() ); //will be calculated from momentum
            thePhotons->push_back(theOne);
            delete *iter;
        }	
    }	    
    else
    // This is photon evaporation loop
    {
      //NDL does not have final state data or forced to use PhotoEvaporation model
      G4ThreeVector aCMSMomentum = theNeutron.GetMomentum()+theTarget.GetMomentum();
      G4LorentzVector p4(aCMSMomentum, theTarget.GetTotalEnergy() + theNeutron.GetTotalEnergy());
      G4Fragment nucleus(static_cast<G4int>(theBaseA+1), static_cast<G4int>(theBaseZ) ,p4);
      G4PhotonEvaporation photonEvaporation;
      // T. K. add
      photonEvaporation.SetICM( TRUE );
      G4FragmentVector* products = photonEvaporation.BreakItUp(nucleus);
      G4FragmentVector::iterator it;
      thePhotons = new G4ReactionProductVector;
      for(it=products->begin(); it!=products->end(); it++)
      {
        G4ReactionProduct * theOne = new G4ReactionProduct;
        // T. K. add 
        if ( (*it)->GetParticleDefinition() != 0 ) 
           theOne->SetDefinition( (*it)->GetParticleDefinition() );
        else
           theOne->SetDefinition( G4Gamma::Gamma() ); // this definiion will be over writen
        
        // T. K. comment out below line
        //theOne->SetDefinition( G4Gamma::Gamma() );
        G4IonTable* theTable = G4IonTable::GetIonTable();
        if ( (*it)->GetMomentum().mag() > 10*MeV)
          theOne->SetDefinition(theTable->GetIon(static_cast<G4int>(theBaseZ), static_cast<G4int>(theBaseA+1), 0) );

        if ( (*it)->GetExcitationEnergy() > 1.0e-2*eV) {
           G4double ex = (*it)->GetExcitationEnergy();
           G4ReactionProduct* aPhoton = new G4ReactionProduct;
           aPhoton->SetDefinition( G4Gamma::Gamma() ); 
           aPhoton->SetMomentum( (*it)->GetMomentum().vect().unit() * ex );
           //aPhoton->SetTotalEnergy( ex ); //will be calculated from momentum 
           thePhotons->push_back(aPhoton);
        }

        theOne->SetMomentum( (*it)->GetMomentum().vect() * ( (*it)->GetMomentum().t() - (*it)->GetExcitationEnergy() ) / (*it)->GetMomentum().t() ) ;
        thePhotons->push_back(theOne);
        delete *it;
      } 
      delete products;
    }

    // Add them to the final state
    G4int nPhotons = 0;
    nPhotons=thePhotons->size();

///*
   if ( DoNotAdjustFinalState() ) {
//Make at least one photon  
//101203 TK
    if ( nPhotons == 0 )
    {
       G4ReactionProduct* theOne = new G4ReactionProduct;
       theOne->SetDefinition( G4Gamma::Gamma() ); 
       // Bug #1745 DHW G4double theta = pi*G4UniformRand();
       G4double costheta = 2.*G4UniformRand()-1.;
       G4double theta = std::acos(costheta);
       G4double phi = twopi*G4UniformRand();
       G4double sinth = std::sin(theta);
       G4ThreeVector direction(sinth*std::cos(phi), sinth*std::sin(phi), costheta);
       theOne->SetMomentum(direction);
       thePhotons->push_back(theOne);
       nPhotons++; // 0 -> 1
    }
//One photon case: energy set to Q-value 
//101203 TK
    //if ( nPhotons == 1 )
    if ( nPhotons == 1 && thePhotons->operator[](0)->GetDefinition()->GetBaryonNumber() == 0 )
    {
       G4ThreeVector direction = thePhotons->operator[](0)->GetMomentum().unit();

       G4double Q = G4IonTable::GetIonTable()->GetIonMass(static_cast<G4int>(theBaseZ), static_cast<G4int>(theBaseA), 0) + G4Neutron::Neutron()->GetPDGMass()
         - G4IonTable::GetIonTable()->GetIonMass(static_cast<G4int>(theBaseZ), static_cast<G4int>(theBaseA+1), 0);

       thePhotons->operator[](0)->SetMomentum( Q*direction );
    } 
//
    }

    // back to lab system
    for(i=0; i<nPhotons; i++)
    {
      thePhotons->operator[](i)->Lorentz(*(thePhotons->operator[](i)), -1*theTarget);
    }
    
    // Recoil, if only one gamma
    //if (1==nPhotons)
    if ( nPhotons == 1 && thePhotons->operator[](0)->GetDefinition()->GetBaryonNumber() == 0 )
    {
       G4DynamicParticle * theOne = new G4DynamicParticle;
       G4ParticleDefinition * aRecoil = G4IonTable::GetIonTable()
                                        ->GetIon(static_cast<G4int>(theBaseZ), static_cast<G4int>(theBaseA+1), 0);
       theOne->SetDefinition(aRecoil);
       // Now energy; 
       // Can be done slightly better @
       G4ThreeVector aMomentum =  theTrack.Get4Momentum().vect()
                                 +theTarget.GetMomentum()
				 -thePhotons->operator[](0)->GetMomentum();

       //TKDB 140520 
       //G4ThreeVector theMomUnit = aMomentum.unit();
       //G4double aKinEnergy =  theTrack.GetKineticEnergy()
       //                      +theTarget.GetKineticEnergy(); // gammas come from Q-value
       //G4double theResMass = aRecoil->GetPDGMass();
       //G4double theResE = aRecoil->GetPDGMass()+aKinEnergy;
       //G4double theAbsMom = std::sqrt(theResE*theResE - theResMass*theResMass);
       //G4ThreeVector theMomentum = theAbsMom*theMomUnit;
       //theOne->SetMomentum(theMomentum);
       
       theOne->SetMomentum(aMomentum);
       theResult.Get()->AddSecondary(theOne);
    }

    // Now fill in the gammas.
    for(i=0; i<nPhotons; i++)
    {
      // back to lab system
      G4DynamicParticle * theOne = new G4DynamicParticle;
      theOne->SetDefinition(thePhotons->operator[](i)->GetDefinition());
      theOne->SetMomentum(thePhotons->operator[](i)->GetMomentum());
      theResult.Get()->AddSecondary(theOne);
      delete thePhotons->operator[](i);
    }
    delete thePhotons; 
    // Check if Dicebox database has been used, then add Xray photons due to Internal Conversion by hand (TurkishMS 09/15/17)
    //    if ((Z_==64 &&(A_==155 || A_==157)) && !G4ParticleHPManager::GetInstance()->GetUseOnlyPhotoEvaporation()){
    if ((Z_ == 64 && (A_ == 155 || A_ == 157)) && physicsListManager->GetDiceboxGd())
    {
        for (size_t a = 0; a < XRayEmission.size(); a++)
        {
            G4DynamicParticle* theOne = new G4DynamicParticle;
            theOne->SetDefinition(G4Gamma::Gamma());
            //Shoot the gammas isptropically...
            G4double theta = pi * G4UniformRand();
            G4double phi = twopi * G4UniformRand();
            G4double sinth = std::sin(theta);
            G4double en = XRayEmission[a];
            G4ThreeVector tempVector(en * sinth * std::cos(phi), en * sinth * std::sin(phi), en * std::cos(theta));
            theOne->SetMomentum(tempVector);
            theResult.Get()->AddSecondary(theOne);
        }
    }
//101203TK
    G4bool residual = false;
    G4ParticleDefinition * aRecoil = G4IonTable::GetIonTable()
                                   ->GetIon(static_cast<G4int>(theBaseZ), static_cast<G4int>(theBaseA+1), 0);
    for ( G4int j = 0 ; j != theResult.Get()->GetNumberOfSecondaries() ; j++ )
    {
       if ( theResult.Get()->GetSecondary(j)->GetParticle()->GetDefinition() == aRecoil ) residual = true;
    }

    if ( residual == false )
    {
       G4int nNonZero = 0;
       G4LorentzVector p_photons(0,0,0,0);
       for ( G4int j = 0 ; j != theResult.Get()->GetNumberOfSecondaries() ; j++ )
       {
          p_photons += theResult.Get()->GetSecondary(j)->GetParticle()->Get4Momentum();
          // To many 0 momentum photons -> Check PhotonDist 
          if ( theResult.Get()->GetSecondary(j)->GetParticle()->Get4Momentum().e() > 0 ) nNonZero++;
       }

       // Can we include kinetic energy here?
       G4double deltaE = ( theTrack.Get4Momentum().e() + theTarget.GetTotalEnergy() )
                       - ( p_photons.e() + aRecoil->GetPDGMass() );

//Add photons
       if ( nPhotons - nNonZero > 0 ) 
       {
              //G4cout << "TKDB G4ParticleHPCaptureFS::ApplyYourself we will create additional " << nPhotons - nNonZero << " photons" << G4endl;
          std::vector<G4double> vRand;
          vRand.push_back( 0.0 );
          for ( G4int j = 0 ; j != nPhotons - nNonZero - 1 ; j++ )
          { 
             vRand.push_back( G4UniformRand() );
          }
          vRand.push_back( 1.0 );
          std::sort( vRand.begin(), vRand.end() );

          std::vector<G4double> vEPhoton;
          for ( G4int j = 0 ; j < (G4int)vRand.size() - 1 ; j++ )
          {
             vEPhoton.push_back( deltaE * ( vRand[j+1] - vRand[j] ) );
          }
          std::sort( vEPhoton.begin(), vEPhoton.end() );

          for ( G4int j = 0 ; j < nPhotons - nNonZero - 1 ; j++ )
          {
             //Isotopic in LAB OK?
             // Bug # 1745 DHW G4double theta = pi*G4UniformRand();
             G4double costheta = 2.*G4UniformRand()-1.;
             G4double theta = std::acos(costheta);
             G4double phi = twopi*G4UniformRand();
             G4double sinth = std::sin(theta);
             G4double en = vEPhoton[j];
             G4ThreeVector tempVector(en*sinth*std::cos(phi), en*sinth*std::sin(phi), en*costheta);
              
             p_photons += G4LorentzVector ( tempVector, tempVector.mag() );
             G4DynamicParticle * theOne = new G4DynamicParticle;
             theOne->SetDefinition( G4Gamma::Gamma() );
             theOne->SetMomentum( tempVector );
             theResult.Get()->AddSecondary(theOne);
          }

//        Add last photon 
          G4DynamicParticle * theOne = new G4DynamicParticle;
          theOne->SetDefinition( G4Gamma::Gamma() );
//        For better momentum conservation 
          G4ThreeVector lastPhoton = -p_photons.vect().unit()*vEPhoton.back();
          p_photons += G4LorentzVector( lastPhoton , lastPhoton.mag() );
          theOne->SetMomentum( lastPhoton );
          theResult.Get()->AddSecondary(theOne);
       }

//Add residual 
       G4DynamicParticle * theOne = new G4DynamicParticle;
       G4ThreeVector aMomentum = theTrack.Get4Momentum().vect() + theTarget.GetMomentum()
			       - p_photons.vect();
       theOne->SetDefinition(aRecoil);
       theOne->SetMomentum( aMomentum );
       theResult.Get()->AddSecondary(theOne);

    }
//101203TK END

// clean up the primary neutron
    theResult.Get()->SetStatusChange(stopAndKill);
    return theResult.Get();
  }

#include <sstream> 
  void G4ParticleHPCaptureFS_Gd::Init (G4double A, G4double Z, G4int M, G4String & dirName, G4String &, G4ParticleDefinition* )
  {

     //TK110430 BEGIN
     std::stringstream ss;
     ss << static_cast<G4int>(Z);
     G4String sZ;
     ss >> sZ;
     ss.clear();
     ss << static_cast<G4int>(A);
     G4String sA;
     ss >> sA;

     ss.clear();
     G4String sM;
     if ( M > 0 ) 
     {
        ss << "m";
        ss << M;
        ss >> sM;
        ss.clear();
     }

     G4String element_name = theNames.GetName( static_cast<G4int>(Z)-1 );
     G4String filenameMF6 = dirName+"/FSMF6/"+sZ+"_"+sA+sM+"_"+element_name;
     //std::ifstream dummyIFS(filenameMF6, std::ios::in);
     //if ( dummyIFS.good() == true ) hasExactMF6=true;
   std::istringstream theData(std::ios::in);
   G4ParticleHPManager::GetInstance()->GetDataStream(filenameMF6,theData);

     //TK110430 Only use MF6MT102 which has exactly same A and Z 
     //Even _nat_ do not select and there is no _nat_ case in ENDF-VII.0 
   if ( theData.good() == true ) { 
      hasExactMF6=true;
      theMF6FinalState.Init(theData);
      //theData.close();
      return;
   }
     //TK110430 END


    G4String tString = "/FS";
    G4bool dbool;
    G4ParticleHPDataUsed aFile = theNames.GetName(static_cast<G4int>(A), static_cast<G4int>(Z), M, dirName, tString, dbool);

    G4String filename = aFile.GetName();
    SetAZMs( A, Z, M, aFile ); 
    //theBaseA = A;
    //theBaseZ = G4int(Z+.5);
    if(!dbool || ( Z<2.5 && ( std::abs(theBaseZ - Z)>0.0001 || std::abs(theBaseA - A)>0.0001)))
    {
      hasAnyData = false;
      hasFSData = false; 
      hasXsec = false;
      return;
    }
   //std::ifstream theData(filename, std::ios::in);
   //std::istringstream theData(std::ios::in);
   theData.clear();
   G4ParticleHPManager::GetInstance()->GetDataStream(filename,theData);
    hasFSData = theFinalStatePhotons.InitMean(theData); 
    if(hasFSData)
    {
      targetMass = theFinalStatePhotons.GetTargetMass();
      theFinalStatePhotons.InitAngular(theData); 
      theFinalStatePhotons.InitEnergies(theData); 
    }
    //theData.close();
  }

void G4ParticleHPCaptureFS_Gd::event_dump(std::vector<std::string>* parsed_string, std::string line)
{
    std::string token;
    size_t previous;
    bool found;
    found = false;
    char a;
    for (size_t pos = 0; pos < line.size(); pos++)
    {
        a = line[pos];
        //      cout << "A = " << a << endl;
        if (!isspace(a))
        {
            //          cout << "Not Delimiter " << endl;
            if (!found)
            {
                previous = pos;
                found = true;
            }
        }
        else
        {
            if (found)
            {
                token = line.substr(previous, pos - previous);
                parsed_string->push_back(token);
                //              cout <<"Token = " << token << endl;
                found = false;
            }
        }
        // Special Case for the last line
        if (pos == line.size() - 1)
        {
            token = a;
            parsed_string->push_back(token);
            //          cout <<"Token = " <<token<< endl;
        }
    }
}	
