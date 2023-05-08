#include "PiocheTactique.h"
#include <algorithm>
#include <random>

namespace SchottenTotten {

    PiocheTactique::PiocheTactique() {
        const size_t taillePioche = 10; // taille de la pioche Tactique
        initialPioche = new const CarteTactique * [taillePioche];
        int i = 0;
        for (int nomTactique = JOKER1; nomTactique <= TRAITE; nomTactique++) {
            CarteTactique* carte = new CarteTactique(static_cast<NomTactique>(nomTactique));
            piocheTactique.push_back(carte);
            initialPioche[i] = carte;
            ++i;
        }
    }
    PiocheTactique::~PiocheTactique() {
        delete[] initialPioche;
    }
    void PiocheTactique::shufflePioche() {
        static std::random_device rd;
        static std::mt19937 rng(rd());
        std::shuffle(piocheTactique.begin(), piocheTactique.end(), rng);
    }
    const CarteTactique& PiocheTactique::back() {
        return *piocheTactique.back();
    }
    void PiocheTactique::pop_back() {
        piocheTactique.pop_back();
    }
}