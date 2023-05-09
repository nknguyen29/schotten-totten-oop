#pragma once
#include <string>
#include <vector>
#include "Combinaison.h"
#include "CarteTactique.h"

namespace SchottenTotten {
    class Joueur {
        int numJoueur{ 0 }; //joueur "1" ou joueur "2"
        std::vector<const CarteClan*> cartesClan;
        std::vector<const CarteTactique*> cartesTactique;
        int nbCartesTactiqueJouees{ 0 };
        int score{ 0 };
    public:
        size_t getSize() { return cartesClan.size() + cartesTactique.size(); }
        size_t getSizeClan() { return cartesClan.size(); }
        size_t getSizeTactique() { return cartesTactique.size(); }

        int getNumJoueur() const { return numJoueur; }
        int getScore() const { return score; }
        void augScore() { score += 1; }
        int getNbCartesTactiqueJouees() const { return nbCartesTactiqueJouees; }
        void augNbCartesTactiqueJouees() { nbCartesTactiqueJouees += 1; }

        void addCarte(const CarteClan& carte) {
            if (getSize() <= 6) cartesClan.push_back(&carte);
            else perror("Erreur fatale: cartes dun utilisateur > 6.");
        }

        void addCarte(const CarteTactique& carte) {
            if (getSize() <= 6) cartesTactique.push_back(&carte);
            else perror("Erreur fatale: cartes dun utilisateur > 6.");
        }

        auto getCarteClan(int index) const { return cartesClan[index]; }
        auto getCarteTactique(int index) const { return cartesTactique[index]; }
        auto setCarte(int index) { return cartesClan[index]; }

        void removeCarte(int index) { cartesClan.erase(cartesClan.begin() + index); }
        void removeCarteTactique(int index) { cartesTactique.erase(cartesTactique.begin() + index); }
        void printCartes();

        Joueur(int name) : numJoueur(name), score(0) {} //prend "1" ou "2" comme joueur 1 ou joueur 2 en argument.
        Joueur() : score(0) {}
    };
}

