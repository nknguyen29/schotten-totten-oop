#include <iostream>
#include "Partie.h"
using namespace SchottenTotten;

int main()
{
    std::cout << "Bienvenue au Schotten-Totten!\n";
    std::cout << "Choisissez la variante que vous voulez: \n";
    std::cout << "1. Variante par defaut\n";
    std::cout << "2. Variante Tactique avec des cartes Tactique\n";
    std::cout << "Votre choix: ";
    int choixVari{ 0 };
    std::cin >> choixVari;
    if (choixVari == 1) {
        Partie partie{ 1 };
        partie.jouer();
    }
    else if (choixVari == 2) {
        Partie partie{ 2 };
        partie.jouer();
    }


    //Debut partie debug:
    // 
    //CarteClan* carte = new CarteClan(static_cast<Puissance>(1), static_cast<Couleur>(2));
    //Combinaison combi;
    //combi.addCarte(*carte);
    //combi.removeCarte(0);
    //combi.print();

    //Borne borne;
    //borne.addCartej1(*carte);
    //borne.removeCarte(0, 1);
    //borne.printBorne();

    //Plateau plateau;
    //plateau.getBorne(0).addCartej1(*carte);
    //plateau.removeCarte(1, 0, 0);
    //plateau.choisirBorne();
    // 
    //Fin partie debug.
    
    return 0;
}