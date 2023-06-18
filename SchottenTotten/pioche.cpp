#include "pioche.h"

namespace SchottenTotten
{
PiocheClan::PiocheClan() {
    for (int puissance{ Puissance::un }; puissance <= Puissance::neuf; ++puissance) {
        for (int couleur{ Couleur::rouge }; couleur <= Couleur::brun; ++couleur) {
            CarteClan* carte = new CarteClan{ static_cast<Couleur>(couleur), static_cast<Puissance>(puissance) };
            pioche.push_back(carte);
        }
    }
}

PiocheClan::~PiocheClan() {
    for (auto& c : pioche)
    {
        delete c;
    }
    pioche.clear();
    int i{ 0 };
}

PiocheTactique::PiocheTactique() {
    CarteTactique* carteJ1 = new CarteTactique(static_cast<Capacite>(Capacite::joker));
    pioche.push_back(carteJ1);
    CarteTactique* carteJ2 = new CarteTactique(static_cast<Capacite>(Capacite::joker));
    pioche.push_back(carteJ2);

    int i{ 2 };
    for (int typeTactique{ espion }; typeTactique <= traitre; ++typeTactique) {
        CarteTactique* carte = new CarteTactique(static_cast<Capacite>(typeTactique));
        pioche.push_back(carte);
        ++i;
    }
}

PiocheTactique::~PiocheTactique() {
    for (auto& c : pioche)
    {
        delete c;
    }
    pioche.clear();
}
}
