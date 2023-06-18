#ifndef ENUMS_H
#define ENUMS_H

namespace SchottenTotten
{
enum class TypeCarte
{
    CarteClan,
    CarteTactique
};

enum Couleur
{
    rouge,
    jaune,
    vert,
    bleu,
    violet,
    brun,
    c_inconnue
};

enum Puissance
{
    zero,		// 0
    un,			// 1
    deux,		// 2
    trois,		// 3
    quatre,		// 4
    cinq,		// 5
    six,		// 6
    sept,		// 7
    huit,		// 8
    neuf,		// 9
    dix,		// 10
    onze,		// 11
    p_inconnue	// 12
};

enum Capacite
{
    joker,			// 0
    espion,			// 1
    porteBouclier,	// 2
    colinMaillard,	// 3
    combatBoue,		// 4
    chasseurTete,	// 5
    stratege,		// 6
    banshee,		// 7
    traitre,		// 8
    cap_inconnue
};

enum Combinaison
{
    somme,			// 0
    suite,			// 1
    couleur,		// 2
    brelan,			// 3
    suiteCouleur,	// 4
    nbCombinaisons	// 5
};

enum JoueurEnum
{
    joueur1,	// 0
    joueur2,	// 1
    nbJoueurs,	// 2
    inconnu		// 3
};

enum class EditionEnum
{
    SchottenTotten1,
    SchottenTotten2
};
}

#endif

