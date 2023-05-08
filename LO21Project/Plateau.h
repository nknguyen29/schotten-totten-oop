#pragma once
#include "Borne.h"

namespace SchottenTotten {
    class Plateau {
        Borne bornes[9];
    public:
        int printPlateau();
        Borne& getBorne(int i) { return bornes[i]; }
    };
}



