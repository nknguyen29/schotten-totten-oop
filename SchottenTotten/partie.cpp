#include "partie.h"
#include <QDebug>

namespace SchottenTotten
{
Partie::Partie(int nbCartesParJoueur)
    : nbCartesChaqueJoueur{ nbCartesParJoueur }
    , piocheClan{}
    , joueur_1{ JoueurEnum::joueur1, nbCartesChaqueJoueur }
    , joueur_2{ JoueurEnum::joueur2, nbCartesChaqueJoueur }
{
    for (int i{ 0 }; i < nombreTuilesParPartie; ++i)
    {
        Borne* b = new Borne{i, 3};
        tuiles.push_back(b);
    }
}

void Partie::distribuerCartesClan()
{
    if (piocheClan.getNbCartes() <= 0) {
        qDebug() << "Il ne reste plus de cartes dans la pioche Clan.";
        return;
    }
    else {
        while (joueur_1.getNombreCartesTotal() < nbCartesChaqueJoueur) {
            joueur_1.ajouterCarte(piocheClan.piocher()); //checkpoint
        }
        while (joueur_2.getNombreCartesTotal() < nbCartesChaqueJoueur) {
            joueur_2.ajouterCarte(piocheClan.piocher()); //checkpoint
        }
    }
}

void Partie::getIndicesBornesJoueesUnCote(JoueurEnum joueur, std::vector<int>& bornesJoueesUnCote)
{
    for (int indice{0}; indice < 9; indice++) {
        if (!(tuiles[indice]->estVide(joueur))) {
            bornesJoueesUnCote.push_back(indice);
        }
    }
}
void Partie::getIndicesBornesPasRevendiquees(std::vector<int>& bornesNonRevendiquees)
{
    for (int indiceBorne = 0; indiceBorne < 9; indiceBorne++) {
        if (!(tuiles[indiceBorne]->estComplete())) {
            bornesNonRevendiquees.push_back(indiceBorne);
        }
    }

}
void Partie::getIndicesBornesPasRemplieUnCote(JoueurEnum joueur, std::vector<int>& getBornesPasRemplieUnCote)
{
    for (int indiceBorne = 0; indiceBorne < 9; indiceBorne++)
    {
        if ((joueur == JoueurEnum::joueur1 && !(tuiles[indiceBorne]->completeParJoueur1()))
            || (joueur == JoueurEnum::joueur2 && !(tuiles[indiceBorne]->completeParJoueur2())))
        {
            getBornesPasRemplieUnCote.push_back(indiceBorne);
        }
    }
}

JoueurEnum Partie::quiGagneCinqBornesDispersees()
{
    int compteurNbBornesGagneesJoueur1{ 0 };
    int compteurNbBornesGagneesJoueur2{ 0 };
    for (int i = 0; i < tuiles.size(); i++) {
        if (tuiles[i]->quiGagne() == JoueurEnum::joueur1) compteurNbBornesGagneesJoueur1++;
        else if (tuiles[i]->quiGagne() == JoueurEnum::joueur2) compteurNbBornesGagneesJoueur2++;
    }
    if (compteurNbBornesGagneesJoueur1 >= 5) return JoueurEnum::joueur1; // joueur 1 a gagne
    else if (compteurNbBornesGagneesJoueur2 >= 5) return JoueurEnum::joueur2; // joueur 2 a gagne
    else return JoueurEnum::inconnu;

}
JoueurEnum Partie::quiGagneTroisBornesAdjacentes()
{
    for (int i = 0; i < tuiles.size() - 2; i++) {
        if (tuiles[i]->quiGagne() == tuiles[i + 1]->quiGagne()\
            && tuiles[i + 1]->quiGagne() == tuiles[i + 2]->quiGagne()) {
            if (tuiles[i]->quiGagne() == JoueurEnum::joueur1) return JoueurEnum::joueur1;
            else if (tuiles[i]->quiGagne() == JoueurEnum::joueur2) return JoueurEnum::joueur2;
        }
    }
    return JoueurEnum::inconnu;
}

void Partie::quandBorneRemplie(int indiceCurrentBorne)
{
    Joueur* gagnantBorne{nullptr};
    JoueurEnum indiceJoueurGagnant = tuiles[indiceCurrentBorne]->quiGagne();
    if (indiceJoueurGagnant == JoueurEnum::joueur1) gagnantBorne = &joueur_1;
    else if (indiceJoueurGagnant == JoueurEnum::joueur2) gagnantBorne = &joueur_2;
    if (gagnantBorne != nullptr) {
        gagnantBorne->augmenterScore();
    }
}

}
