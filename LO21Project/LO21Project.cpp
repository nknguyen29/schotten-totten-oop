#include <iostream>
#include "Partie.h"
#include "PartieTactique.h"
#include "PartieExperts.h"
using namespace SchottenTotten;

int main()
{
    Partie* partie = nullptr;
    std::cout << "Bienvenue au Schotten-Totten!\n";
    std::cout << "Choisissez la variante que vous voulez: \n";
    std::cout << "1. Variante classique.\n";
    std::cout << "2. Variante Tactique avec des cartes Tactique.\n";
    std::cout << "3. Variante Experts, cartes Tactique, vous ne pouvez revendiquer une Borne qu'au debut de votre tour";
    std::cout << ", avant de jouer une carte. \n";
    std::cout << "Votre choix: ";
    int choixVariante{ 0 };
    std::cin >> choixVariante;
    // Design pattern Template Method
    switch (choixVariante) {
    case 1:
        partie = new Partie();
        partie->lancer();
        break;
    case 2:
        partie = new PartieTactique();
        partie->lancer();
        break;
    case 3:
        partie = new PartieExperts();
        partie->lancer();
        break;
    }
           
    return 0;


}