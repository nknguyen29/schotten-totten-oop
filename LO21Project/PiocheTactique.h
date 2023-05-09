#pragma once
#include <vector>
#include "CarteTactique.h"

namespace SchottenTotten {
    class PiocheTactique {
    private:
        const CarteTactique** initialPioche; // liste des cartes à supprimer, car les cartes sont en composition avec les pioche et doivent être supprimées
        std::vector<const CarteTactique*> piocheTactique;

    public:
        PiocheTactique();
        ~PiocheTactique();
        void shufflePioche();
        void addToPioche(const CarteTactique& carte);
        const CarteTactique& back();
        void pop_back();
        size_t getSize() { return piocheTactique.size(); }
    };
}