#include "Pioche.h"
#include <algorithm>
#include <random>

namespace SchottenTotten {
    Pioche::Pioche() {
        const size_t taillePioche = 54; // taille de la pioche du jeu classique
        initialPioche = new const CarteClan * [taillePioche];
        int i = 0;
        for (int puissance = UN; puissance <= NEUF; puissance++) {
            for (int couleur = VERT; couleur <= BRUN; couleur++) {
                CarteClan* carte = new CarteClan(static_cast<Puissance>(puissance), static_cast<Couleur>(couleur));
                pioche.push_back(carte);
                initialPioche[i] = carte;
                ++i;
            }
        }
    }
    Pioche::~Pioche() {
        delete[] initialPioche;
    }

    void Pioche::addToPioche(const CarteClan& carte) {
        pioche.push_back(&carte);
    }

    void Pioche::shufflePioche() {
        static std::random_device rd;
        static std::mt19937 rng(rd());
        std::shuffle(pioche.begin(), pioche.end(), rng);
    }

    const CarteClan& Pioche::back() {
        return *pioche.back();
    }
    void Pioche::pop_back() {
        pioche.pop_back();
    }

}