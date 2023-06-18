#ifndef PARTIE_H
#define PARTIE_H

#include "enums.h"
#include "joueur.h"
#include "tuile.h"
#include "pioche.h"
#include "defausse.h"

namespace SchottenTotten
{
constexpr int nombreTuilesParPartie{ 9 };

class Partie
{
protected: //debug
    Joueur joueur_1;
    Joueur joueur_2;
    int nbCartesChaqueJoueur{ 0 };
    PiocheClan piocheClan;
    std::vector<Borne*> tuiles;
public:
    Partie(int nbCartesParJoueur);
    ~Partie() = default;
    Partie(const Partie& p) = default;
    Partie& operator=(const Partie& p) = default;

    int getNbCartesParJoueur() const
    {
        return nbCartesChaqueJoueur;
    }

    std::vector<Borne*> getTuiles()
    {
        return tuiles;
    }

    int getNbTuiles() const
    {
        return static_cast<int>(tuiles.size());
    }

    Joueur* getJoueur1()
    {
        return &joueur_1;
    }

    Joueur* getJoueur2()
    {
        return &joueur_2;
    }

    PiocheClan* getPiocheClan()
    {
        return &piocheClan;
    }

    void distribuerCartesClan();

    void getIndicesBornesJoueesUnCote(JoueurEnum joueur, std::vector<int>& bornesJoueesUnCote);
    void getIndicesBornesPasRevendiquees(std::vector<int>& bornesNonRevendiquees);
    void getIndicesBornesPasRemplieUnCote(JoueurEnum joueur, std::vector<int>& getBornesPasRemplieUnCote);
    JoueurEnum quiGagneCinqBornesDispersees();
    JoueurEnum quiGagneTroisBornesAdjacentes();


    void quandBorneRemplie(int indiceCurrentBorne);

/*
        virtual void gererCarte(int& indiceCurrentBorne, int& indiceCarte, int indiceJoueur); //voir si carte jouable sur une borne et la deposer
        //int pass par reference parce qu'on permet joueur a rejouer

        void quandBorneRemplie(int indiceCurrentBorne); //quand une borne est remplie et pret a etre reclamee
        */
};
}

#endif
