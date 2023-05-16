#include "PiocheTactique.h"
#include <algorithm>
#include <random>

namespace SchottenTotten {

    PiocheTactique::PiocheTactique() {
        const size_t taillePioche = 10; // taille de la pioche Tactique
        initialPioche = new const CarteTactique * [taillePioche];
        int i = 0;
        for (int nomTactique = JOKER1; nomTactique <= TRAITRE; nomTactique++) {
            CarteTactique* carte = CarteFactory::creerCarte(static_cast<NomTactique>(nomTactique));
            pioche.push_back(carte);
            initialPioche[i] = carte;
            ++i;
        }
    }
    PiocheTactique::~PiocheTactique() {
        delete[] initialPioche;
    }
}