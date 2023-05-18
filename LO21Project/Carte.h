#pragma once
#include <iostream>

// Pour l'instant cette classe represente la classe CarteClan.
namespace SchottenTotten {
    enum TypeCarte { CLAN, TACTIQUE };
    class Carte {
    public:
        virtual void print() const {}; // for debugging purposes, a enlever plus tard
    };

    enum Puissance {
        UN, DEUX, TROIS, QUATRE, CINQ, SIX, SEPT, HUIT, NEUF
    };
    std::ostream& operator<< (std::ostream& strm, Puissance puiss);
    enum Couleur {
        VERT, BLEU, ROUGE, JAUNE, VIOLET, BRUN
    };
    std::ostream& operator<< (std::ostream& strm, Couleur couleur);
    class CarteClan : public Carte {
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

    enum TypeCarteTactique {
        JOKER1, JOKER2, ESPION, PORTEBOUCLIER, COLINMAILLLARD, COMBATDEBOUE, CHASSEUR, STRATEGE, BANSHEE, TRAITRE
    };
    std::ostream& operator<< (std::ostream& strm, TypeCarteTactique tac);
    class CarteTactique : public Carte {
        TypeCarteTactique typeTactique;
    public:
        void print() const { std::cout << typeTactique << "\n"; };
        TypeCarteTactique getTypeCarteTactique() const { return typeTactique; }
        CarteTactique() = default;
        CarteTactique(TypeCarteTactique n) : typeTactique(n) {}
    };

}


