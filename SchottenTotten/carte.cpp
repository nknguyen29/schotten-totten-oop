#include "carte.h"
#include <iostream>

namespace SchottenTotten
{
std::ostream& operator<<(std::ostream& chaine, Couleur couleur)
{
    std::string couleurAffichee;
    switch (couleur)
    {
    case Couleur::rouge:
    {
        couleurAffichee = "rouge";
        break;
    }
    case Couleur::jaune:
    {
        couleurAffichee = "jaune";
        break;
    }
    case Couleur::vert:
    {
        couleurAffichee = "verte";
        break;
    }
    case Couleur::bleu:
    {
        couleurAffichee = "bleue";
        break;
    }
    case Couleur::violet:
    {
        couleurAffichee = "violette";
        break;
    }
    case Couleur::brun:
    {
        couleurAffichee = "brune";
        break;
    }
    case Couleur::c_inconnue:
    {
        couleurAffichee = "inconnue";
        break;
    }
    }
    chaine << couleurAffichee;
    return chaine;
}

std::ostream& operator<<(std::ostream& chaine, Puissance puissance)
{
    std::string puissanceAffichee;
    switch (puissance)
    {
    case Puissance::zero:
    {
        puissanceAffichee = "0";
        break;
    }
    case Puissance::un:
    {
        puissanceAffichee = "1";
        break;
    }
    case Puissance::deux:
    {
        puissanceAffichee = "2";
        break;
    }
    case Puissance::trois:
    {
        puissanceAffichee = "3";
        break;
    }
    case Puissance::quatre:
    {
        puissanceAffichee = "4";
        break;
    }
    case Puissance::cinq:
    {
        puissanceAffichee = "5";
        break;
    }
    case Puissance::six:
    {
        puissanceAffichee = "6";
        break;
    }
    case Puissance::sept:
    {
        puissanceAffichee = "7";
        break;
    }
    case Puissance::huit:
    {
        puissanceAffichee = "8";
        break;
    }
    case Puissance::neuf:
    {
        puissanceAffichee = "9";
        break;
    }
    case Puissance::dix:
    {
        puissanceAffichee = "10";
        break;
    }
    case Puissance::onze:
    {
        puissanceAffichee = "11";
        break;
    }
    case Puissance::p_inconnue:
    {
        puissanceAffichee = "inconnue";
        break;
    }
    }
    chaine << puissanceAffichee;
    return chaine;

}

std::ostream& operator<<(std::ostream& chaine, Capacite capacite)
{
    std::string capaciteAffichee;
    switch (capacite)
    {
    case Capacite::joker:
    {
        capaciteAffichee = "Joker";
        break;
    }
    case Capacite::espion:
    {
        capaciteAffichee = "Espion";
        break;
    }
    case Capacite::porteBouclier:
    {
        capaciteAffichee = "Porte-Bouclier";
        break;
    }
    case Capacite::colinMaillard:
    {
        capaciteAffichee = "Colin-Maillard";
        break;
    }
    case Capacite::combatBoue:
    {
        capaciteAffichee = "Combat de boue";
        break;
    }
    case Capacite::stratege:
    {
        capaciteAffichee = "Stratege";
        break;
    }
    case Capacite::banshee:
    {
        capaciteAffichee = "Banshee";
        break;
    }
    case Capacite::chasseurTete:
    {
        capaciteAffichee = "Chasseur de t�te";
        break;
    }
    case Capacite::traitre:
    {
        capaciteAffichee = "Traitre";
        break;
    }
    }
    chaine << capaciteAffichee;
    return chaine;
}

std::string capaciteToString(Capacite capacite)
{
    std::string retour;
    switch (capacite)
    {
    case joker:
    {
        retour = "Joker";
        break;
    }
    case espion:
    {
        retour = "Espion";
        break;
    }
    case porteBouclier:
    {
        retour = "Porte-\nbouclier";
        break;
    }
    case colinMaillard:
    {
        retour = "Colin-\nMaillard";
        break;
    }
    case combatBoue:
    {
        retour = "Combat\nde\nboue";
        break;
    }
    case chasseurTete:
    {
        retour = "Chasseur\nde tete";
        break;
    }
    case stratege:
    {
        retour = "Stratege";
        break;
    }
    case banshee:
    {
        retour = "Banshee";
        break;
    }
    case traitre:
    {
        retour = "Traitre";
        break;
    }
    default:
    {
        retour = "Inconnue";
        break;
    }
    }
    return retour;
}

TroupeElite::TroupeElite(Capacite c, Couleur couleurInit, Puissance puissanceInit)
    : CarteTactique(c),
    CarteClan(couleurInit, puissanceInit)
{
    if (c != Capacite::joker && c != Capacite::espion && c != Capacite::porteBouclier)
    {
        std::cerr << "Capacite non valide.\n";
        return;
    }
}

ModeCombat::ModeCombat(Capacite c) : CarteTactique(c)
{
    if (c != Capacite::colinMaillard && c != Capacite::combatBoue)
    {
        std::cerr << "Valeur incorrecte pour mode de combat.\n";
    }
}

Ruse::Ruse(Capacite c) : CarteTactique(c)
{
    switch (c)
    {
    case Capacite::joker:
    case Capacite::espion:
    case Capacite::porteBouclier:
    case Capacite::colinMaillard:
    case Capacite::combatBoue: std::cerr << "Valeur invalide pour ruse.\n";
    }
}

bool comparerPuissanceCarte(CarteClan* c1, CarteClan* c2)
{
    return c1->getPuissance() < c2->getPuissance();
}
}
