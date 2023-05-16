#pragma once
#include "PartieTactique.h"

namespace SchottenTotten {
	class PartieExperts : public PartieTactique {
	public:
		void jouer() override;
	};
}