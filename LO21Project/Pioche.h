#pragma once
#include <vector>
#include "Carte.h"
#include "CarteTactique.h"

namespace SchottenTotten {
    class Pioche {
    private:
        const Carte** initialPioche; // liste des cartes à supprimer, car les cartes sont en composition avec les pioche et doivent être supprimées
        std::vector<Carte*> pioche;
    public:
        Pioche();
        ~Pioche();

        void shufflePioche();
        const Carte& back();
        void pop_back();
        size_t getSize() { return pioche.size(); }
    };
}