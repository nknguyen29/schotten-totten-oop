#pragma once
#include <string>
#include <vector>
#include "Combinaison.h"

namespace SchottenTotten {
    class Joueur {
    public:
        std::string nom;
        std::vector<const Carte*> cartes; // on utilise directement des vecteurs de carte, en effet
        int score{ 0 };

        void printCartes();
    };
}

