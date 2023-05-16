#pragma once
#include "CarteClan.h"
#include "CarteTactique.h"

// Design pattern Factory
namespace SchottenTotten {
    class CarteFactory {
    public:
        enum ChoixCarte { CLAN, TACTIQUE };
        static CarteClan* creerCarte(Puissance p, Couleur c) {
            CarteClan* carte = new CarteClan(p, c);
            return carte;
        }
        static CarteTactique* creerCarte(NomTactique n) {
            CarteTactique* carte = new CarteTactique(n);
            return carte;
        }
        static Carte* creerCarte(ChoixCarte choixCarte) {
            Carte* carte = nullptr;
            switch (choixCarte) {
            case CLAN:
                carte = new CarteClan();
                break;
            case TACTIQUE:
                carte = new CarteTactique();
                break;
            default:
                break;
            }
            return carte;
        }
    };
}
