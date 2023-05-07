#pragma once
#include <string>
#include "Cartes.h"

namespace SchottenTotten {
    class Joueur {
    public:
        std::string nom;
        Cartes cartes;
        int score{ 0 };
    };
}

