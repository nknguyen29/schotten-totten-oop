#pragma once
#include <iostream>
#include "Carte.h"

// Pour l'instant cette classe represente la classe CarteClan.
namespace SchottenTotten {
    enum Puissance {
        UN, DEUX, TROIS, QUATRE, CINQ, SIX, SEPT, HUIT, NEUF
    };
    std::ostream& operator<< (std::ostream& strm, Puissance puiss);

    enum Couleur {
        VERT, BLEU, ROUGE, JAUNE, VIOLET, BRUN
    };
    std::ostream& operator<< (std::ostream& strm, Couleur couleur);

    class CarteClan: public Carte {
        Puissance puissance;
        Couleur couleur;
    public:
        void print() const;
        CarteClan() = default;
        CarteClan(Puissance p, Couleur c) : puissance(p), couleur(c) {}
        Puissance getPuissance() const { return puissance; }
        Couleur getCouleur() const { return couleur; }
        std::string testPrint() {
            std::string nouveau = puissance + " " + couleur;
            return nouveau;
        }
    };
}


