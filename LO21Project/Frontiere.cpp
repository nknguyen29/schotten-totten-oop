#include "Frontiere.h"
#include <iostream>

namespace SchottenTotten {
    int Frontiere::choisirBorne() {
        int currentBorne{ 0 };
        int dacc{ 0 };
        while (dacc != 1) {
            std::cout << "Veuillez choisir une borne: ";
            std::cin >> currentBorne;
            std::cout << "|            Borne choisie: " << currentBorne << std::endl;
            currentBorne--; // car currentBorne est un array qui commence par 0 et pas par 1.
            bornes[currentBorne].printBorne();
            std::cout << "Si vous etes d'accord avec cette borne, veuillez tapez 1: ";
            std::cin >> dacc;
        }
        return currentBorne;
    }
    const CarteClan& Frontiere::getCarte(int indexJoueur, int indexBorne, int indexCarte) {
        return bornes[indexBorne].getCarte(indexJoueur, indexCarte);
    }
    void Frontiere::removeCarte(int indexJoueur, int indexBorne, int indexCarte) {
        bornes[indexBorne].removeCarte(indexJoueur, indexCarte);
    }
	
}