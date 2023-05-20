#pragma once
#include <vector>
#include "Carte.h"
#include "Pioche.h"

namespace SchottenTotten {
    class PiocheClan : public Pioche<CarteClan> {
    public:
        PiocheClan();
        ~PiocheClan();
    };
}