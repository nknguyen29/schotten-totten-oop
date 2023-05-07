#pragma once
#include <string>
#include "Cartes.h"

class Joueur {
public:
    std::string nom;
    Cartes cartes;
    int score{ 0 };
};


