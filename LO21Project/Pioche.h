#pragma once
#include <vector>
#include "Carte.h"

namespace SchottenTotten {
    class Pioche {
    public:
        std::vector<Carte> pioche;
        Pioche();

        void shufflePioche();
        Carte back();
        void pop_back();
        size_t size();
    };
}