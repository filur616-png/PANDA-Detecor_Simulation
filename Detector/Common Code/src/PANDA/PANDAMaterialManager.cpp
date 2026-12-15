// ##################################################################
// The primary task of this code is to ensure that all materials required 
// for the simulation are defined before the detector geometry is constructed.
// ##################################################################

#include "PANDA/PANDAMaterialManager.h"

#include "G4Exception.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4Element.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"

void PANDAMaterialManager::DefineMaterials()
{
    auto* nist = G4NistManager::Instance();

    // --------------------------------------------------
    // Standard Geant4 materials
    // --------------------------------------------------

    nist->FindOrBuildMaterial("G4_Galactic");
    nist->FindOrBuildMaterial("G4_STAINLESS-STEEL");
    nist->FindOrBuildMaterial("G4_Si");
    nist->FindOrBuildMaterial("G4_Al");
    nist->FindOrBuildMaterial("G4_POLYETHYLENE");
    nist->FindOrBuildMaterial("G4_lH2");
    nist->FindOrBuildMaterial("G4_Ar");
    nist->FindOrBuildMaterial("G4_CARBON_DIOXIDE");
    nist->FindOrBuildMaterial("G4_Cu");
    nist->FindOrBuildMaterial("G4_KAPTON");
    nist->FindOrBuildMaterial("G4_SILICON_DIOXIDE");
    nist->FindOrBuildMaterial("G4_PLASTIC_SC_VINYLTOLUENE");

    // --------------------------------------------------
    // Elements
    // --------------------------------------------------

    auto* elC = nist->FindOrBuildElement("C");
    auto* elH = nist->FindOrBuildElement("H");

    // --------------------------------------------------
    // BC-408 Plastic Scintillator
    // --------------------------------------------------

    if (!G4Material::GetMaterial("BC408", false))
    {
        auto* BC408 = new G4Material(
            "BC408",
            1.032 * g/cm3,
            2
        );

        BC408->AddElement(elC, 9);
        BC408->AddElement(elH, 10);
    }

    // --------------------------------------------------
    // Solid Hydrogen
    // --------------------------------------------------

    if (!G4Material::GetMaterial("SolidHydrogen", false))
    {
        auto* solidH2 = new G4Material(
            "SolidHydrogen",
            0.086 * g/cm3,
            1,
            kStateSolid,
            14.0 * kelvin,
            1.0 * atmosphere
        );

        solidH2->AddElement(elH, 2);
    }

    // --------------------------------------------------
    // ArCO2 gas mixture (90/10)
    // --------------------------------------------------

    if (!G4Material::GetMaterial("ArCO2", false))
    {
        auto* argon = nist->FindOrBuildMaterial("G4_Ar");
        auto* carbonDioxide =
            nist->FindOrBuildMaterial("G4_CARBON_DIOXIDE");

        auto* arCO2 = new G4Material(
            "ArCO2",
            1.75 * mg/cm3,
            2,
            kStateGas,
            293. * kelvin,
            1. * atmosphere
        );

        arCO2->AddMaterial(argon, 90. * perCent);
        arCO2->AddMaterial(carbonDioxide, 10. * perCent);
    }

    // --------------------------------------------------
    // Lead Tungstate (PbWO4)
    // --------------------------------------------------

    if (!G4Material::GetMaterial("PbWO4", false))
    {
        auto* lead = new G4Element(
            "Lead", "Pb", 82., 207.2 * g/mole
        );

        auto* tungsten = new G4Element(
            "Tungsten", "W", 74., 183.84 * g/mole
        );

        auto* oxygen = new G4Element(
            "Oxygen", "O", 8., 16.00 * g/mole
        );

        auto* pbwo4 = new G4Material(
            "PbWO4",
            8.28 * g/cm3,
            3
        );

        pbwo4->AddElement(lead, 1);
        pbwo4->AddElement(tungsten, 1);
        pbwo4->AddElement(oxygen, 4);
    }
}

// --------------------------------------------------
// 
// --------------------------------------------------

G4Material* PANDAMaterialManager::GetMaterial(const char* name)
{
    auto* material = G4Material::GetMaterial(name, false);

    if (!material)
    {
        G4Exception(
            "PANDAMaterialManager::GetMaterial",
            "MaterialNotFound",
            FatalException,
            "Requested material has not been defined."
        );
    }

    return material;
}
