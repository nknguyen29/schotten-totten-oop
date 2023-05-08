#include "Plateau.h"
#include <iostream>


namespace SchottenTotten {
    int Plateau::printPlateau() {
        int currentBorne{ 0 };
        int dacc{ 0 };
        while (dacc != 1) {
            std::cout << "Veuillez choisir une borne: ";
            std::cin >> currentBorne;
            std::cout << "|     Borne choisie: " << currentBorne << std::endl;
            currentBorne -= 1; // car currentBorne est un array qui commence par 0 et pas par 1.
            bornes[currentBorne].printBorne();
            std::cout << "Si vous etes d'accord avec cette borne, veuillez tapez 1: ";
            std::cin >> dacc;
        }
        return currentBorne;
    }

	
}