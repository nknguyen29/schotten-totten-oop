#ifndef CARTE_H
#define CARTE_H

#include "enums.h"
#include <iostream>
#include <vector>

namespace SchottenTotten
{
std::ostream& operator<<(std::ostream& chaine, Couleur couleur);
std::ostream& operator<<(std::ostream& chaine, Puissance puissance);
std::ostream& operator<<(std::ostream& chaine, Capacite capacite);
std::string capaciteToString(Capacite capacite);

class Carte
{
public:
    virtual TypeCarte getTypeCarte() const = 0;
    virtual Puissance getPuissance() const { return p_inconnue; }
    virtual Capacite getCapacite() const { return cap_inconnue; }
    virtual Couleur getCouleur() const { return c_inconnue; }
};

class CarteClan : public Carte
{
protected:
    Couleur couleur;
    Puissance puissance;
public:
    CarteClan(Couleur c, Puissance p) : couleur{ c }, puissance{ p }
    {}
    ~CarteClan() = default;
    CarteClan(const CarteClan& c) = default;
    CarteClan& operator=(const CarteClan& c) = default;

    Couleur getCouleur() const
    {
        return couleur;
    }
    void setCouleur(Couleur c)
    {
        couleur = c;
    }

    Puissance getPuissance() const
    {
        return puissance;
    }
    void setPuissance(Puissance p)
    {
        puissance = p;
    }

    TypeCarte getTypeCarte() const override
    {
        return TypeCarte::CarteClan;
    }
};

class CarteTactique : public Carte
{
protected:
    Capacite capacite;
public:
    CarteTactique(Capacite c) : capacite{ c } {}
    ~CarteTactique() = default;
    CarteTactique(const CarteTactique& c) = default;
    CarteTactique& operator=(const CarteTactique& c) = default;

    Capacite getCapacite() const
    {
        return capacite;
    }

    void setCapacite(Capacite c)
    {
        capacite = c;
    }

    TypeCarte getTypeCarte() const override
    {
        return TypeCarte::CarteTactique;
    }

    virtual Couleur getCouleur() const
    {
        return Couleur::c_inconnue;
    }

    virtual Puissance getPuissance() const
    {
        return Puissance::p_inconnue;
    }
};

class TroupeElite : public CarteTactique, public CarteClan
{
public:
    TroupeElite(Capacite c, Couleur couleurInit, Puissance puissanceInit);

    Couleur getCouleur() const
    {
        return couleur;
    }
    void setCouleur(Couleur c)
    {
        couleur = c;
    }

    Puissance getPuissance() const
    {
        return puissance;
    }
    void setPuissance(Puissance p)
    {
        puissance = p;
    }

    void transformer(Couleur c, Puissance p)
    {
        setCouleur(c);
        setPuissance(p);
    }

    TypeCarte getTypeCarte() const override
    {
        return TypeCarte::CarteTactique;
    }
};

class ModeCombat : public CarteTactique
{
public:
    ModeCombat(Capacite c);
};

class Ruse : public CarteTactique
{
public:
    Ruse(Capacite c);
};

bool comparerPuissanceCarte(CarteClan* c1, CarteClan* c2);
}

#endif

