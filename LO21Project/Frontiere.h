#pragma once
#include "Borne.h"

namespace SchottenTotten {
    class Frontiere {
        std::vector<Borne> bornes;
    public:
        Borne* getBorne(int i) { return &bornes[i]; } 
        bool givenBorneComplete(int indiceBorne)  { return bornes[indiceBorne].isComplete(); }
        int getNumGagnant(int indiceBorne) { return bornes[indiceBorne].getNumGagnant(); }
        int nbCartesAJouerJ1(int indiceBorne) const { return bornes[indiceBorne].nbCartesAJouerJ1(); }
        int nbCartesAJouerJ2(int indiceBorne) const { return bornes[indiceBorne].nbCartesAJouerJ2(); }
        void addCarteClan(int indiceBorne, int numJoueur, const CarteClan* carte) { bornes[indiceBorne].addCarteClan(numJoueur, carte); }
        const CarteClan* getCarte(int indexJoueur, int indexBorne, int indexCarte);
        void removeCarte(int indexJoueur, int indexBorne, int indexCarte);
        void activerColinMaillard(int indexBorne) { bornes[indexBorne].activerColinMaillard(); }
        void desactiverColinMaillard(int indexBorne) { bornes[indexBorne].desactiverColinMaillard(); }
        void activerCombatDeBoue(int indexBorne) { bornes[indexBorne].activerCombatDeBoue(); }
        void desactiverCombatDeBoue(int indexBorne) { bornes[indexBorne].desactiverCombatDeBoue(); }
        bool cinqBornesDispersees();
        bool troisBornesAdjacentes();
        Frontiere() { bornes = std::vector<Borne>(9, Borne()); }

    };
}



