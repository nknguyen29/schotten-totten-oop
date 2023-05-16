#pragma once
#include <vector>
#include "CarteFactory.h"
#include "Pioche.h"

namespace SchottenTotten {
    class PiocheTactique : public Pioche<CarteTactique> {
    public:
        PiocheTactique();
        ~PiocheTactique();
    };
}