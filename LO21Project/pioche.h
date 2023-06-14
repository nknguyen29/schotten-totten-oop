#ifndef PIOCHE_H
#define PIOCHE_H

#include "carte.h"

namespace SchottenTotten
{
    constexpr int taillePiocheClan{ 54 };
    constexpr int taillePiocheTactique{ 10 };

	enum class EditionEnum
	{
		SchottenTotten1,
		SchottenTotten2
	};

    template <typename TypeCarte> // class template
    class Pioche {
    protected:
        TypeCarte** initialPioche; // liste des cartes à supprimer, car les cartes sont en composition avec les pioche et doivent être supprimées
        std::vector<TypeCarte*> pioche;
    public:
        void ajouterCarte(const TypeCarte* carte) { pioche.push_back(carte); }
        void melanger()
        {
            static std::random_device rd;
            static std::mt19937 rng(rd());
            std::shuffle(pioche.begin(), pioche.end(), rng);
        }
        Carte* piocher()
        {
            if (!pioche.empty()) {
                Carte* carte = pioche.back();
                pioche.pop_back();
                return carte;
            }
            else return nullptr;
        }
        int getNbCartes()
        {
            int nbCartes{ static_cast<int>(pioche.size()) };
            return nbCartes;
        }
        ~Pioche()
        {
            delete[] initialPioche;
        }
    };

    class PiocheClan : public Pioche<CarteClan> {
    public:
        PiocheClan();
        ~PiocheClan();
    };

    class PiocheTactique : public Pioche<CarteTactique> {
    public:
        PiocheTactique();
        ~PiocheTactique();
    };
}

#endif

