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
// $Id: ExN01DetectorConstruction.hh,v 1.6 2006-06-29 17:47:13 gunter Exp $
// GEANT4 tag $Name: geant4-09-04-patch-01 $
//

#ifndef ProtboxDetectorConstruction_H
#define ProtboxDetectorConstruction_H 1

class G4LogicalVolume;
class G4VPhysicalVolume;

class G4Box;
class G4PhantomParameterisation;
class G4PVParameterised;

#include "G4VUserDetectorConstruction.hh"
#include "ProtboxDetectorMessenger.hh"
#include "G4UserLimits.hh"
#include "Phantom.hh"

class ProtboxDetectorConstruction : public G4VUserDetectorConstruction
{
  public:
    ProtboxDetectorConstruction();
    ~ProtboxDetectorConstruction();

    void SetMaterial(const G4String&);
    void InitPhantom(const G4String);
    G4VPhysicalVolume* Construct();
    Phantom phant;
  private:
    G4VPhysicalVolume* protbox_phys;
    G4LogicalVolume* protbox_log;

    G4Box* cont_vol;
    G4LogicalVolume* cont_log;
    G4VPhysicalVolume* cont_phys;

    G4LogicalVolume* phantomVoxel_log;
    G4PVParameterised* phantom_phys;
    G4PhantomParameterisation* param;

    G4UserLimits* stepLimit;
    ProtboxDetectorMessenger* fMessenger;
};

#endif

