#pragma once
#include "Carte.h"

// Design pattern Factory
namespace SchottenTotten {
    class CarteFactory {
    public:
        static CarteClan* creerCarte(Puissance p, Couleur c) {
            CarteClan* carte = new CarteClan(p, c);
            return carte;
        }
        static CarteTactique* creerCarte(TypeCarteTactique n) {
            CarteTactique* carte = new CarteTactique(n);
            return carte;
        }
    };
}
