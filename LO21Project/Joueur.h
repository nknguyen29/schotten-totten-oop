#pragma once
#include <string>
#include <vector>
#include "Combinaison.h"

namespace SchottenTotten {
    class Joueur {
        std::string nom;
        std::vector<Carte> cartes;
        int score{ 0 };
    public:
        size_t getSize() { return cartes.size(); }
        std::string getNom() const { return nom; }
        int getScore() const { return score; }
        void augScore() { score += 1; }

        void addCarte(Carte carte) { cartes.push_back(carte); }
        size_t getCarteCount() const { return cartes.size(); }
        Carte getCarte(int index) const { return cartes[index]; }
        Carte& setCarte(int index) { return cartes[index]; }
        size_t getSize() const { return cartes.size(); }
        void removeCarte(int index) { cartes.erase(cartes.begin() + index); }
        void printCartes();



        Joueur(std::string name) : nom(name), score(0) {} //prend le nom du joueur en argument;
        Joueur() : score(0) {}
    };
}

