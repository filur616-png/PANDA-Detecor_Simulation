// #########################################################
// This is the project's main program. It serves as the starting point and 
// is responsible for configuring, initializing, and running the PANDA simulation within Geant4.
// 
// The code integrates the detector geometry, material definitions, physics 
// model, particle generator, and user interface. It also determines how the 
// simulation is launched: via a macro file, for a specified number of events, 
// or in an interactive visualization mode.
// #########################################################

#include "G4RunManagerFactory.hh"
#include "G4VUserDetectorConstruction.hh"
#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4VUserActionInitialization.hh"

#include "FTFP_BERT.hh"
#include "G4OpticalPhysics.hh"

#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4Event.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4ThreeVector.hh"

#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4SystemOfUnits.hh"
#include "G4UImanager.hh"
#include "G4Exception.hh"

#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

#include "Randomize.hh"

#include <string>
#include <cstdlib>
#include <cmath>

#include "PANDA/PANDAMaterialManager.h"


#include "BarrelTof/BarrelTofGeometry.h"


// ============================================================
// Detector construction
// ============================================================

struct Det : G4VUserDetectorConstruction
{

    BarrelTofGeometry l;


    G4VPhysicalVolume* Construct() override
    {
        G4cout << "====================================" << G4endl;
        G4cout << "Defining PANDA materials..." << G4endl;

        PANDAMaterialManager::DefineMaterials();

        G4cout << "PANDA materials defined." << G4endl;

        // World material
        auto* nist = G4NistManager::Instance();
        auto* vac = nist->FindOrBuildMaterial("G4_Galactic");

        // World geometry
        auto* solid = new G4Box(
            "World",
            6.0 * m,
            6.0 * m,
            12.0 * m
        );

        auto* worldLogical = new G4LogicalVolume(
            solid,
            vac,
            "World"
        );

        // Detector geometries
        G4cout << "Building detector geometries..." << G4endl;


        l.Construct(worldLogical);

        G4cout << "All detector geometries constructed." << G4endl;

        // Place world
        auto* worldPhysical = new G4PVPlacement(
            nullptr,
            G4ThreeVector(),
            worldLogical,
            "World",
            nullptr,
            false,
            0
        );

        return worldPhysical;
    }


    // Sensitive detectors
    void ConstructSDandField() override
    {

        l.ConstructSDandField();

        G4cout << "All sensitive detectors registered." << G4endl;
    }
};


// ============================================================
// Primary particle generator
// ============================================================

struct Gen : G4VUserPrimaryGeneratorAction
{
    G4ParticleGun gun{1};

    void GeneratePrimaries(G4Event* ev) override
    {
        static const char* particles[] =
        {
            "mu-",
            "pi-",
            "e-",
            "gamma"
        };

        const G4int eventID = ev->GetEventID();

        auto* particle =
            G4ParticleTable::GetParticleTable()->FindParticle(
                particles[eventID % 4]
            );

        if (particle == nullptr)
        {
            G4Exception(
                "Gen::GeneratePrimaries",
                "GEN001",
                FatalException,
                "Particle definition not found."
            );
            return;
        }

        gun.SetParticleDefinition(particle);
        gun.SetParticleEnergy(2.0 * GeV);

        const G4double ct =
            -0.5 + 1.49 * G4UniformRand();

        const G4double st =
            std::sqrt(1.0 - ct * ct);

        const G4double ph =
            6.2831853 * G4UniformRand();

        gun.SetParticleMomentumDirection(
            G4ThreeVector(
                st * std::cos(ph),
                st * std::sin(ph),
                ct
            )
        );

        gun.SetParticlePosition(
            G4ThreeVector(0.0, 0.0, 0.0)
        );

        gun.GeneratePrimaryVertex(ev);
    }
};


// ============================================================
// Action initialization
// ============================================================

struct Act : G4VUserActionInitialization
{
    void Build() const override
    {
        SetUserAction(new Gen);
    }
};


// ============================================================
// Main
// ============================================================

int main(int argc, char** argv)
{
    // Create Run Manager
    auto* rm =
        G4RunManagerFactory::CreateRunManager(
            G4RunManagerType::Serial
        );

    // Detector
    rm->SetUserInitialization(new Det);

    // Physics list
    auto* physics = new FTFP_BERT(0);

    physics->RegisterPhysics(
        new G4OpticalPhysics
    );

    rm->SetUserInitialization(physics);

    // Actions
    rm->SetUserInitialization(new Act);

    // Create visualization manager
    auto* visManager = new G4VisExecutive();
    visManager->Initialize();

    // Initialize Geant4
    G4cout << "Initializing Geant4..." << G4endl;

    rm->Initialize();

    G4cout << "Geant4 initialization completed." << G4endl;

    auto* uiManager = G4UImanager::GetUIpointer();

    // --------------------------------------------------------
    // MODE 1: Macro file
    // Example: ./build/test_main bin/run.mac
    // --------------------------------------------------------

    if (argc > 1)
    {
        std::string arg = argv[1];

        if (arg.size() >= 4 &&
            arg.substr(arg.size() - 4) == ".mac")
        {
            G4cout << "Executing macro: " << arg << G4endl;

            G4int status = uiManager->ApplyCommand(
                "/control/execute " + arg
            );

            if (status != 0)
            {
                G4cerr << "ERROR: Could not execute macro: "
                       << arg << G4endl;
            }
        }

        // ----------------------------------------------------
        // MODE 2: Number of events
        // Example: ./build/test_main 100
        // ----------------------------------------------------

        else
        {
            G4int nEvents = std::atoi(argv[1]);

            G4cout << "Starting simulation with "
                   << nEvents << " events." << G4endl;

            rm->BeamOn(nEvents);
        }
    }

    // --------------------------------------------------------
    // MODE 3: Interactive visualization
    // Example: ./build/test_main
    // --------------------------------------------------------

    else
    {
        auto* ui = new G4UIExecutive(argc, argv);

        G4cout << "Starting interactive visualization..." << G4endl;

        G4int status = uiManager->ApplyCommand(
            "/control/execute bin/vis.mac"
        );

        if (status != 0)
        {
            G4cerr << "Could not execute bin/vis.mac." << G4endl;
            G4cerr << "Check that the file exists and that "
                   << "Geant4 visualization is available." << G4endl;
        }

        ui->SessionStart();

        delete ui;
    }

    // Cleanup
    delete visManager;
    delete rm;

    return 0;
}
