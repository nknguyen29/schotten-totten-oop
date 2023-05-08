#include "Joueur.h"
#include <iostream>

namespace SchottenTotten {
    void Joueur::printCartes() {
        for (int i = 0; i < cartes.size(); i++) {
            std::cout << i + 1 << ". ";
            cartes[i]->print();
        }
    }
}