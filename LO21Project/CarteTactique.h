#pragma once
#include <iostream>
#include "Carte.h"

namespace SchottenTotten {
    enum NomTactique {
        JOKER1, JOKER2, ESPION, PORTEBOUCLIER, COLINMAILLLARD, COMBATDEBOUE, CHASSEUR, STRATEGE, BANSHEE, TRAITRE
    };
    std::ostream& operator<< (std::ostream& strm, NomTactique tac);

    class CarteTactique : public Carte {
        NomTactique nomTactique;
    public:
        void print() const { std::cout << nomTactique <<  "\n"; };
        NomTactique getNomTactique() const { return nomTactique; }
        CarteTactique() = default;
        CarteTactique(NomTactique n) : nomTactique(n) {}
    };
}


