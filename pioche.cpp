#include "pioche.h"

namespace SchottenTotten
{
    PiocheClan::PiocheClan() {
        initialPioche = new CarteClan* [taillePiocheClan];
        int i{ 0 };
        for (int puissance{ Puissance::un }; puissance <= Puissance::neuf; ++puissance) {
            for (int couleur{ Couleur::rouge }; couleur <= Couleur::brun; ++couleur) {
                CarteClan* carte = new CarteClan{ static_cast<Couleur>(couleur), static_cast<Puissance>(puissance)  };
                pioche.push_back(carte);
                initialPioche[i] = carte;
                ++i;
            }
        }
    }

    PiocheClan::~PiocheClan() {
        delete[] initialPioche;
    }

    PiocheTactique::PiocheTactique() {
        const int taillePioche = 10; // taille de la pioche Tactique
        initialPioche = new CarteTactique * [taillePioche];
        CarteTactique* carteJ1 = new CarteTactique(static_cast<Capacite>(Capacite::joker));
        pioche.push_back(carteJ1);
        initialPioche[0] = carteJ1;
        CarteTactique* carteJ2 = new CarteTactique(static_cast<Capacite>(Capacite::joker));
        pioche.push_back(carteJ2);
        initialPioche[0] = carteJ2;

        int i{ 2 };
        for (int typeTactique{ espion }; typeTactique <= traitre; ++typeTactique) {
            CarteTactique* carte = new CarteTactique(static_cast<Capacite>(typeTactique));
            pioche.push_back(carte);
            initialPioche[i] = carte;
            ++i;
        }
    }

    PiocheTactique::~PiocheTactique() {
        delete[] initialPioche;
    }
}