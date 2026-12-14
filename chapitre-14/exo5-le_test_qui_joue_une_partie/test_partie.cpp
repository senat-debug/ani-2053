// Une partie entiere contre les vraies regles, sans fenetre : chaque camp
// joue le premier coup que donne CoupsLegaux, jusqu'a la fin de la partie.
#include "Dames/NkDamesRegles.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::jeux;

struct Fin {
	int32 coups = 0, blancs = 0, noirs = 0;
	NkDamesCamp gagnant = NkDamesCamp::NK_BLANC;
	bool ok = false;
};

static Fin JouerPartie() {
	NkDamesPartie p;
	Fin f;
	NkVector<NkDamesCoup> coups;
	while (!p.EstTerminee(f.gagnant)) {
		p.CoupsLegaux(coups);
		if (f.coups == 1000 || !p.Jouer(coups[0])) return f;
		++f.coups;
	}
	p.CoupsLegaux(coups);
	f.blancs = p.CompterPieces(NkDamesCamp::NK_BLANC);
	f.noirs = p.CompterPieces(NkDamesCamp::NK_NOIR);
	f.ok = coups.Size() == 0 && f.gagnant != p.Trait();
	return f;
}

int main() {
	const Fin a = JouerPartie(), b = JouerPartie();
	const bool rejouee = a.coups == b.coups && a.blancs == b.blancs && a.noirs == b.noirs && a.gagnant == b.gagnant;
	std::printf("partie : %d coups, blancs %d pieces, noirs %d pieces, gagnant %s %s\n", a.coups, a.blancs, a.noirs,
				a.gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR", a.ok ? "OK" : "ECHEC");
	std::printf("rejouee : %s\n", rejouee ? "identique OK" : "differente ECHEC");
	if (a.ok && rejouee) std::printf("TOUS LES TESTS PASSENT\n");
	return a.ok && rejouee ? 0 : 1;
}
