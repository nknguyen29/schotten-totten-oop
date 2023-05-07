#include "Pioche.h"
#include <algorithm>
#include <random>

namespace SchottenTotten {
    Pioche::Pioche() {
        const size_t taillePioche = 54; // taille de la pioche du jeu classique
        initialPioche = new const Carte*[taillePioche];
        int i = 0;
        for (int puissance = UN; puissance <= NEUF; puissance++) {
            for (int couleur = VERT; couleur <= BRUN; couleur++) {
                Carte* carte = new Carte(static_cast<Puissance>(puissance), static_cast<Couleur>(couleur));
                pioche.push_back(carte);
                
                initialPioche[i] = carte;
                ++i;
            }
        }
    }

    Pioche::~Pioche() {
        delete[] initialPioche;
    }

    void Pioche::shufflePioche() {
        static std::random_device rd;
        static std::mt19937 rng(rd());
        std::shuffle(pioche.begin(), pioche.end(), rng);
    }

    const Carte& Pioche::back() {
        return *pioche.back();
    }
    void Pioche::pop_back() {
        pioche.pop_back();
    }
    size_t Pioche::size() {
        return pioche.size();
    }
}