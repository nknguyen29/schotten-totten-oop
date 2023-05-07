#pragma once
#include <string>
#include "ListeCartes.h"

namespace SchottenTotten {
    class Joueur {
    public:
        std::string nom;
        ListeCartes cartes;
        int score{ 0 };
    };
}

