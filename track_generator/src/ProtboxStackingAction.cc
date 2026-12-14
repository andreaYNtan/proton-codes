#include "ProtboxStackingAction.hh"
#include "G4SDManager.hh"
#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4HCofThisEvent.hh"
#include "G4Track.hh"
#include "G4TrackStatus.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTypes.hh"
#include "G4ios.hh"

#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"

ProtboxStackingAction::ProtboxStackingAction()

{}

ProtboxStackingAction::~ProtboxStackingAction()
{}



G4ClassificationOfNewTrack
ProtboxStackingAction::ClassifyNewTrack(const G4Track * aTrack)
{
  G4ClassificationOfNewTrack classification = fUrgent;
  if(aTrack->GetParentID()!=0){
	  classification = fKill;
  }

  // G4double Emin = 19.99; 
  // G4double Ekin = aTrack->GetKineticEnergy()/MeV;
  // G4cout << " --- Ekin is: " << Ekin; 
  // if (Ekin < Emin) {
  //   G4cout << Ekin << "and" << Emin;
  //   G4cout << "--- Energy below limit ---"; 
  //   // aTrack->SetTrackStatus(fStopAndKill);
  //   classification = fKill;
  // }
  
  return classification;
}

