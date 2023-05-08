#pragma once
#include <string>
#include <vector>
#include "Combinaison.h"
#include "CarteTactique.h"

namespace SchottenTotten {
    class Joueur {
        int numJoueur{ 0 }; //joueur "1" ou joueur "2"
        std::vector<const Carte*> cartes;
        std::vector<const CarteTactique*> cartesTactiques;
        int score{ 0 };
    public:
        size_t getSize() { return cartes.size() + cartesTactiques.size(); }
        size_t getSizeClan() { return cartes.size(); }
        size_t getSizeTactique() { return cartesTactiques.size(); }

        int getNumJoueur() const { return numJoueur; }
        int getScore() const { return score; }
        void augScore() { score += 1; }

        void addCarte(const Carte& carte) { 
            if (getSize() <= 6) cartes.push_back(&carte);
            else perror("Erreur fatale: cartes dun utilisateur > 6.");
        }

        void addCarte(const CarteTactique& carte) {
            if (getSize() <= 6) cartesTactiques.push_back(&carte);
            else perror("Erreur fatale: cartes dun utilisateur > 6.");
        }

        auto getCarte(int index) const { return cartes[index]; }
        auto getCarteTactique(int index) const { return cartesTactiques[index]; }
        auto setCarte(int index) { return cartes[index]; }

        void removeCarte(int index) { cartes.erase(cartes.begin() + index); }
        void removeCarteTactique(int index) { cartesTactiques.erase(cartesTactiques.begin() + index); }
        void printCartes();

        Joueur(int name) : numJoueur(name), score(0) {} //prend "1" ou "2" comme joueur 1 ou joueur 2 en argument.
        Joueur() : score(0) {}
    };
}

