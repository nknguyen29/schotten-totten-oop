#include "Pioche.h"
#include <algorithm>
#include <random>

namespace SchottenTotten {
    Pioche::Pioche() {
        for (int puissance = UN; puissance <= NEUF; puissance++) {
            for (int couleur = VERT; couleur <= BRUN; couleur++) {
                pioche.push_back({ static_cast<Puissance>(puissance), static_cast<Couleur>(couleur) });
            }
        }
    }
    void Pioche::shufflePioche() {
        static std::random_device rd;
        static std::mt19937 rng(rd());
        std::shuffle(pioche.begin(), pioche.end(), rng);
    }

    Carte Pioche::back() {
        return pioche.back();
    }
    void Pioche::pop_back() {
        pioche.pop_back();
    }
    size_t Pioche::size() {
        return pioche.size();
    }
}