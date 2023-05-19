#include "Joueur.h"
#include "Partie.h"
#include <iostream>

namespace SchottenTotten {
    void Joueur::printCartes() {
        std::cout << "Cartes: \n";
        int i = 1;
        for (const Carte* carte : cartesEnMain) {
            std::cout << i << ".  ";
            carte->print();
            ++i;
        }
    }
    void Joueur::addCarte(const Carte* carte) {
        cartesEnMain.push_back(carte);
        nbCartesEnMain[carte->quelTypeCarte()]++;
    }
    void Joueur::removeCarte(int index) {
        int typeCarte = cartesEnMain[index]->quelTypeCarte();
        cartesEnMain.erase(cartesEnMain.begin() + index); 
        nbCartesEnMain[typeCarte]--;
    }
    void Joueur::removeCarte(Carte* carte) {
        cartesEnMain.erase(std::remove(cartesEnMain.begin(), cartesEnMain.end(), carte), cartesEnMain.end());
        nbCartesEnMain[carte->quelTypeCarte()]--;
    }
    const Carte* Joueur::getCarte(int index) {
        return cartesEnMain[index];
    }
}