// Physique.cpp : définit le point d'entrée de l'application.
//

#include "framework.h"
#include "simulation/Scene.h"
#include "raylib.h"
#include "simulation/SceneBasics.h"
#include "simulation/ScenePopBallon.h"
#include "simulation/SceneSlope.h"
#include "simulation/SceneSolarSystem.h"
#include "simulation/SceneTestCollisions.h"

using namespace std;

int main()
{

    // Scene Balancier de Newton
     // SceneTestCollisions scene;

    // Scene pente
    // Avec une boule qui roule sur un cube
    // Et possiblité de tirer des balles avec 'P'
    // SceneSlope scene;

    // Scene pop ballon
    // Scene de rendu avec le jeu de tire sur des ballons !
    // ScenePopBallon scene;

    SceneBasics scene;

    scene.Launch();

    return 0;
}
