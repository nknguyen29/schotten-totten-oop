#pragma once
#include <string>
#include <vector>
#include <unordered_map> // pour std::unordered_map<Carte*, int> sizeCartes
#include "Combinaison.h"
#include "Carte.h"
//factory?
namespace SchottenTotten {
    class Partie;
    class Frontiere;
    class Joueur {
        int numJoueur{ 0 }; //joueur "1" ou joueur "2"
        std::vector<const Carte*> cartesEnMain;
        int nbCartesEnMain[2] = { 0, 0 };
            // Sauvegarde le nombre de carte Clan & Tactique.
        int nbCartesTactiqueJouees{ 0 };
        int score{ 0 };
    public:
        void printCartes();
        TypeCarte idTypeCarte(const Carte* carte); //retourne CLAN ou TACTIQUE
        void addCarte(const Carte* carte);
        void removeCarte(Carte* carte);
        void removeCarte(int index); // enlever plus tard
        int getNbClan() const { return nbCartesEnMain[CLAN]; }
        int getNbTactique() const { return nbCartesEnMain[TACTIQUE]; }
        // a changer plus tard, est-ce qu'on utilise plutot un enum?
        int getNbCartes() const { return cartesEnMain.size(); }
        const Carte* getCarte(int index); // const ou pas?

        int choisirIndiceCarte();
        int choisirIndiceBorne();

        void jouer(Partie& partie);
        int getNumJoueur() const { return numJoueur; }
        int getScore() const { return score; }
        void augScore() { score += 1; }
        int getNbCartesTactiqueJouees() const { return nbCartesTactiqueJouees; }
        void augNbCartesTactiqueJouees() { nbCartesTactiqueJouees += 1; }

        
        

        Joueur(int name) : numJoueur(name), score(0) {} //prend "1" ou "2" comme joueur 1 ou joueur 2 en argument.
        Joueur() : score(0) {}
    };
}

