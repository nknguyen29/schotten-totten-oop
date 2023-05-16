#pragma once
#include <vector>
#include "CarteFactory.h"
#include "Pioche.h"

namespace SchottenTotten {
    class PiocheClan : public Pioche<CarteClan> {
    public:
        PiocheClan();
        ~PiocheClan();
    };
}