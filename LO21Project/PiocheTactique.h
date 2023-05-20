#pragma once
#include <vector>
#include "Carte.h"
#include "Pioche.h"

namespace SchottenTotten {
    class PiocheTactique : public Pioche<CarteTactique> {
    public:
        PiocheTactique();
        ~PiocheTactique();
    };
}