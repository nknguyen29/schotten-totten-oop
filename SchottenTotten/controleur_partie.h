#ifndef CONTROLEUR_PARTIE_H
#define CONTROLEUR_PARTIE_H

#include "enums.h"
#include "vue_partie.h"
#include "vue_tuile.h"
#include "vue_joueur.h"
#include "vue_pioche.h"

namespace SchottenTotten
{
    class ControleurPartie
{
private:
    JoueurEnum quiJoue{JoueurEnum::joueur1};
    Partie* partie;
    std::vector<VueTuile*> vuesTuiles;
    std::vector<VueCarte*> vuesCartesJ1;
    std::vector<VueCarte*> vuesCartesJ2;
    ImageScore* labelScoreJ1;
    ImageScore* labelScoreJ2;
    VuePiocheClan* vuePiocheClan;
public:
    ControleurPartie(Partie* p, std::vector<VueTuile*> vuesT, std::vector<VueCarte*> vuesJ1, std::vector<VueCarte*> vuesJ2, VuePiocheClan* vPioche, ImageScore* scoreJ1, ImageScore* scoreJ2);

    int choisirIndiceCarte(JoueurEnum j, int nbCartes);

    int choisirContraint(JoueurEnum j, const std::vector<int>& options);

    void gererCarte(int& indiceCurrentBorne, int& indiceCarte, JoueurEnum indiceJoueur);

    void afficherGagnant();

    void lancer();

};
}

#endif // CONTROLEUR_PARTIE_H
