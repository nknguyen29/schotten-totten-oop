#include "outils.h"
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
    int choixVariante{ askUserInput<int>(1, 4, "Votre choix: ") };
    int joueContreIA{ 0 };
    if (choixVariante != 4) joueContreIA = askUserInput<int>(0,1,"Voulez vous jouer contre un IA? 1 pour oui, 0 pour non: ");
    else std::cout << "4. Mode secret: 2 IAs jouent contre eux meme, pour debuggage uniquement\n";
    StrategieJoueur* machine = new StrategieRandom();
    if (joueContreIA == 1) std::cout << "\nl'IA JOUE APRES VOTRE TOUR.\n";
    // Design pattern Template Method
    switch (choixVariante) {
    case 1:
        partie = new Partie();
        if (joueContreIA == 1) partie->setStrategieJoueur(2, machine);
        partie->lancer();
        break;
    case 2:
        partie = new PartieTactique();
        if (joueContreIA == 1) partie->setStrategieJoueur(2, machine);
        partie->lancer();
        break;
    case 3:
        partie = new PartieExperts();
        if (joueContreIA == 1) partie->setStrategieJoueur(2, machine);
        partie->lancer();
        break;
    case 4:
        partie = new Partie();
        partie->setStrategieJoueur(1, machine);
        partie->setStrategieJoueur(2, machine);
        partie->lancer();
        break;
    }
           
    return 0;


}