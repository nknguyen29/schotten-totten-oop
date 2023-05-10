#include "Joueur.h"
#include <iostream>

namespace SchottenTotten {
    void Joueur::printCartes() {
        std::cout << "Cartes: \n";
        for (int i = 0; i < cartesClan.size(); i++) {
            std::cout << i + 1 << ". ";
            cartesClan[i]->print();
        }
        for (int i = 0; i < cartesTactique.size(); i++) {
            std::cout << i + cartesClan.size() + 1 << ". ";
            cartesTactique[i]->print();
        }
    }
}