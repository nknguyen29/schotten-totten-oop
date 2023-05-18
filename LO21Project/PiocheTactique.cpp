#include "PiocheTactique.h"
#include <algorithm>
#include <random>

namespace SchottenTotten {
    PiocheTactique::PiocheTactique() {
        const size_t taillePioche = 10; // taille de la pioche Tactique
        initialPioche = new const CarteTactique * [taillePioche];
        int i = 0;
        for (int typeTactique = JOKER1; typeTactique <= TRAITRE; typeTactique++) {
            CarteTactique* carte = CarteFactory::creerCarte(static_cast<TypeCarteTactique>(typeTactique));
            pioche.push_back(carte);
            initialPioche[i] = carte;
            ++i;
        }
    }
    PiocheTactique::~PiocheTactique() {
        delete[] initialPioche;
    }
}