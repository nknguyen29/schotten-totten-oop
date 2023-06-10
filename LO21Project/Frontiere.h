#pragma once
#include "Borne.h"

namespace SchottenTotten {
    class Frontiere {
        std::vector<Borne> bornes;
    public:
        Borne* getBorne(int i) { return &bornes[i]; } 
        bool estBorneRemplie(int indiceBorne) const  { return bornes[indiceBorne].isComplete(); }
        bool estBorneRemplieUnCote(int indiceJoueur, int indiceBorne) const { return bornes[indiceBorne].isCompleteUnJoueur(indiceJoueur); }

        //bool estBorneRemplieJoueur1(int indiceBorne) const { return bornes[indiceBorne].isCompleteJoueur1(); }
        //bool estBorneRemplieJoueur2(int indiceBorne) const { return bornes[indiceBorne].isCompleteJoueur2(); }

        bool estBorneVide(int indiceJoueur, int indiceBorne) const { return bornes[indiceBorne].estVide(indiceJoueur); }
        void getIndicesBornesJoueesUnCote(int indiceJoueur, std::vector<int>& bornesJoueesUnCote);
        void getIndicesBornesPasRevendiquees(std::vector<int>& bornesNonRevendiquees);

        void getIndicesBornesPasRemplieUnCote(int indiceJoueur, std::vector<int>& getBornesPasRemplieUnCote);

        int getNumGagnant(int indiceBorne) const { return bornes[indiceBorne].getNumGagnant(); }
        int nbCartesAJouerJ1(int indiceBorne) const { return bornes[indiceBorne].nbCartesAJouerJ1(); }
        int nbCartesAJouerJ2(int indiceBorne) const { return bornes[indiceBorne].nbCartesAJouerJ2(); }
        int getNbCartesClan(int indiceJoueur, int indiceBorne) const { return bornes[indiceBorne].getNbCartesClan(indiceJoueur); }
        void addCarteClan(int numJoueur, int indiceBorne, const CarteClan* carte) { bornes[indiceBorne].addCarteClan(numJoueur, carte); }
        const CarteClan* getCarte(int indexJoueur, int indexBorne, int indexCarte);
        void removeCarte(int indexJoueur, int indexBorne, int indexCarte);
        void activerColinMaillard(int indexBorne) { bornes[indexBorne].activerColinMaillard(); }
        void desactiverColinMaillard(int indexBorne) { bornes[indexBorne].desactiverColinMaillard(); }
        bool statusColinMaillard(int indiceBorne) const { return bornes[indiceBorne].statusColinMaillard(); }

        void activerCombatDeBoue(int indexBorne) { bornes[indexBorne].activerCombatDeBoue(); }
        void desactiverCombatDeBoue(int indexBorne) { bornes[indexBorne].desactiverCombatDeBoue(); }
        int quiGagneCinqBornesDispersees(); // retourne numJoueurGagnant 
        int quiGagneTroisBornesAdjacentes(); // retourne numJoueurGagnant 

        Frontiere() { bornes = std::vector<Borne>(9, Borne()); }

    };
}



