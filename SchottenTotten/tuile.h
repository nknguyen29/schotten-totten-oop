#ifndef TUILE_H
#define TUILE_H

#include "enums.h"
#include "ensemble_cartes.h"
#include <algorithm>

namespace SchottenTotten
{
class Tuile
{
protected:
    int numero{ 0 };
    int nbCartesMax{ 0 };
    EnsembleCartes cartesJoueur1;
    EnsembleCartes cartesJoueur2;
    std::vector<Combinaison> combinaisonsPossibles;
    JoueurEnum completeAvant;
public:
    Tuile(int numero, int nbMax)
        : numero{ numero }
        , nbCartesMax{ nbMax }
        , cartesJoueur1{}
        , cartesJoueur2{}
        , completeAvant{ JoueurEnum::inconnu } {}
    virtual ~Tuile() = default;
    Tuile(const Tuile& t) = default;
    Tuile& operator=(const Tuile& t) = default;

    int getNumero() const
    {
        return numero;
    }

    int getNbMax() const
    {
        return nbCartesMax;
    }

    void setNbMax(int n)
    {
        nbCartesMax = n;
    }

    bool estVide(JoueurEnum j) const
    {
        if (j == joueur1) return cartesJoueur1.getNbCartes() == 0;
        else if (j == joueur2) return cartesJoueur2.getNbCartes() == 0;
    }

    bool completeParJoueur1() const
    {
        return cartesJoueur1.getNbCartes() == nbCartesMax;
    }

    bool completeParJoueur2() const
    {
        return cartesJoueur2.getNbCartes() == nbCartesMax;
    }

    bool estComplete() const
    {
        return completeParJoueur1() && completeParJoueur2();
    }

    int getNbCartesJoueur1() const
    {
        return cartesJoueur1.getNbCartes();
    }
    int getNbCartesJoueur2() const
    {
        return cartesJoueur2.getNbCartes();
    }

    int nbCartesAJouerCote1() const
    {
        return nbCartesMax - getNbCartesJoueur1();
    }
    int nbCartesAJouerCote2() const
    {
        return nbCartesMax - getNbCartesJoueur2();
    }

    std::vector<Combinaison> getCombinaisons() const
    {
        return combinaisonsPossibles;
    }

    JoueurEnum comparerParRapidite() const
    {
        return completeAvant;
    }

    JoueurEnum comparerParSomme() const
    {
        if (cartesJoueur1.somme() > cartesJoueur2.somme()) return joueur1;
        else if (cartesJoueur1.somme() < cartesJoueur2.somme()) return joueur2;
        else return comparerParRapidite();
    }

    virtual bool ColinMaillardActif() const { return false; }
    virtual bool CombatBoueActif() const { return false; }
    virtual JoueurEnum evaluer() { return JoueurEnum::inconnu; }
    virtual JoueurEnum quiGagne() { return JoueurEnum::inconnu; }
};

class Borne : public Tuile
{
private:
    JoueurEnum joueurQuiRevendique;
    std::vector<const CarteTactique*> cartesTactiques;
public:
    Borne(int numero, int nbMax);
    ~Borne() = default;
    Borne(const Borne& b) = default;
    Borne& operator=(const Borne& b) = default;

    bool estRevendiquee() const
    {
        return joueurQuiRevendique != JoueurEnum::inconnu;
    }

    void setRevendiquer(JoueurEnum j)
    {
        joueurQuiRevendique = j;
    }

    JoueurEnum quiGagne() const
    {
        return joueurQuiRevendique;
    }

    CarteClan* getCarte(JoueurEnum joueur, size_t indexCarte);
    CarteClan* enleverCarte(JoueurEnum joueur, size_t indexCarte);
    void ajouterCarteClan(JoueurEnum joueur, CarteClan* carte);

    void appliquerColinMaillard();
    void appliquerCombatBoue();
    void ajouterCarteTactique(const CarteTactique* carte);
    bool ColinMaillardActif() const override
    {
        return combinaisonsPossibles.size() <= 1;
    }
    bool CombatBoueActif() const override
    {
        return nbCartesMax == 4;
    }

    JoueurEnum evaluer() override;
};
}

#endif

