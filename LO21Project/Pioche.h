#pragma once
#include <vector>
#include "CarteClan.h"
#include "CarteTactique.h"

namespace SchottenTotten {
    class Pioche {
    private:
        const CarteClan** initialPioche; // liste des cartes à supprimer, car les cartes sont en composition avec les pioche et doivent être supprimées
        std::vector<CarteClan*> pioche;
    public:
        Pioche();
        ~Pioche();

        void shufflePioche();
        const CarteClan& back();
        void pop_back();
        size_t getSize() { return pioche.size(); }
    };
}