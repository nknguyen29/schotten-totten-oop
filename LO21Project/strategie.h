#ifndef STRATEGIE_H
#define STRATEGIE_H

#include <vector>
#include <iostream>

namespace SchottenTotten
{
	class Strategie
	{
    public:
        virtual ~Strategie() {}
        virtual int choisirIndiceCarte(int nbCartesEnMain) = 0;
        virtual int choisirIndiceBorne() = 0;
        virtual int choisirPuissance() = 0; // pour troupes d'elites
        virtual int choisirCouleur() = 0; // pour Joker par ex
        virtual int choisirSiTirerCarteTactique() = 0;
        virtual int choisir(int debut, int fin, const std::string& message) = 0;
        virtual int choisirConstrained(const std::vector<int>& options) = 0;
	};

    
}

#endif
