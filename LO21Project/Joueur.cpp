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
    int Joueur::choisirIndiceCarte() {
        int indiceCarte{ 0 };
        this->printCartes();
        std::cout << std::endl;
        do {
            std::cout << "Choisissez une carte:  ";
            std::cin >> indiceCarte;
            indiceCarte--; //car c'est un enum qui commence par 0 et pas par 1.
        } while (indiceCarte < 0 || indiceCarte >= this->getNbCartes());
        return indiceCarte;
    }
    int Joueur::choisirIndiceBorne() {
        int currentBorne{ 0 };
        int dacc{ 0 };
        while (dacc != 1) {
            std::cout << "Veuillez choisir une borne: ";
            std::cin >> currentBorne;
            std::cout << "|            Borne choisie: " << currentBorne << std::endl;
            currentBorne--; // car currentBorne est un array qui commence par 0 et pas par 1.
            std::cout << "Si vous etes d'accord avec cette borne, veuillez tapez 1: ";
            std::cin >> dacc;
        }
        return currentBorne;
    }
    void Joueur::jouer(Partie& partie) {
    }
}