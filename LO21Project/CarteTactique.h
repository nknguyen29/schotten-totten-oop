#pragma once
#include <iostream>

namespace SchottenTotten {
    enum NomTactique {
        JOKER1, JOKER2, ESPION, PORTEBOUCLIER, COLINMAILLLARD, COMBATDEBOUE, CHASSEUR, STRATEGE, BANSHEE, TRAITRE
    };
    std::ostream& operator<< (std::ostream& strm, NomTactique tac);

    class CarteTactique {
        NomTactique nomTactique;
    public:
        void print() const { std::cout << nomTactique <<  "\n"; };
        NomTactique getNomTactique() const { return nomTactique; }
        CarteTactique() = default;
        CarteTactique(NomTactique n) : nomTactique(n) {}
    };
}


