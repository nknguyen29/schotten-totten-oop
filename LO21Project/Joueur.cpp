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
    TypeCarte Joueur::idTypeCarte(const Carte* carte) {
        if (dynamic_cast<const CarteClan*>(carte) != nullptr) {
            return CLAN;
        }
        else if (dynamic_cast<const CarteTactique*>(carte) != nullptr) {
            return TACTIQUE;
        }
    }
    void Joueur::addCarte(const Carte* carte) {
        cartesEnMain.push_back(carte);
        nbCartesEnMain[idTypeCarte(carte)]++;
    }
    void Joueur::removeCarte(int index) {
        int typeCarte = idTypeCarte(cartesEnMain[index]);
        cartesEnMain.erase(cartesEnMain.begin() + index); 
        nbCartesEnMain[typeCarte]--;
    }
    void Joueur::removeCarte(Carte* carte) {
        cartesEnMain.erase(std::remove(cartesEnMain.begin(), cartesEnMain.end(), carte), cartesEnMain.end());
        nbCartesEnMain[idTypeCarte(carte)]--;
    }
    const Carte* Joueur::getCarte(int index) {
        return cartesEnMain[index];
    }
    int Joueur::choisirIndiceCarte() {
        int indiceCarte{ 0 };
        this->printCartes();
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