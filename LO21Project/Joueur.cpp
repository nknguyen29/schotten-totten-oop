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
    const Carte* Joueur::getCarte(int index) {
        // les cartes tactiques sont tjrs en bas des cartes Clan
        // Nous essayons d'abord de retourner les cartes Clan.
        if (index < cartesClan.size()) {
            return cartesClan[index];
        }
        // Si c'est hors limites de cartes Clan, mais qui est toujours < à la taille de cartesClan + cartesTactique
        // , nous savons alors que le joueur veut accéder à une carte Tactique.
        else if (index > cartesClan.size() && index <= cartesClan.size() + cartesTactique.size()) {
            index -= cartesClan.size();
            return cartesTactique[index];
        }
        else {
            // L'index est hors limites
            return nullptr;
        }
    }
}