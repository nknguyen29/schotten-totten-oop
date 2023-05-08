#pragma once
#include <string>
#include <vector>
#include "Combinaison.h"

namespace SchottenTotten {
    class Joueur {
        int numJoueur{ 0 }; //joueur 1 ou joueur 2
        std::vector<const Carte*> cartes;
        int score{ 0 };
    public:

        size_t getSize() { return cartes.size(); }
        int getNumJoueur() const { return numJoueur; }
        int getScore() const { return score; }
        void augScore() { score += 1; }

        void addCarte(const Carte& carte) { 
            if (cartes.size() <= 6) cartes.push_back(&carte);
            else perror("Erreur fatale: cartes dun utilisateur > 6.");
        }
        size_t getCarteCount() const { return cartes.size(); }
        auto getCarte(int index) const { return cartes[index]; }
        auto setCarte(int index) { return cartes[index]; }
        size_t getSize() const { return cartes.size(); }
        void removeCarte(int index) { cartes.erase(cartes.begin() + index); }
        void printCartes();

        Joueur(int name) : numJoueur(name), score(0) {} //prend "1" ou "2" comme joueur 1 ou joueur 2 en argument.
        Joueur() : score(0) {}
    };
}

