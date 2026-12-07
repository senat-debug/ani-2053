// Temoin : EnqueuePriority fait-il passer une tache haute (+2) avant une basse (-2) ?
// Un seul ouvrier, bloque par un feu : les deux taches attendent ensemble dans la file.
#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"
#include <cstdio>
#include <cstring>

using namespace nkentseu::threading;

static const char* Essai(bool hauteDabord) {
	static char ordre[3];
	int n = 0;
	NkSemaphore feu(0);
	NkThreadPool pool(1);

	pool.Enqueue([&feu] { feu.Acquire(); });
	auto haute = [&] { ordre[n++] = 'H'; };
	auto basse = [&] { ordre[n++] = 'B'; };
	if (hauteDabord) {
		pool.EnqueuePriority(haute, +2);
		pool.EnqueuePriority(basse, -2);
	} else {
		pool.EnqueuePriority(basse, -2);
		pool.EnqueuePriority(haute, +2);
	}
	(void)feu.Release();
	pool.Join();
	ordre[n] = '\0';
	return ordre;
}

static int Afficher(const char* entete, const char* ordre) {
	const bool ok = std::strcmp(ordre, "HB") == 0;
	std::printf("%s : obtenu %s puis %s, attendu haute puis basse %s\n", entete,
	            ordre[0] == 'H' ? "haute" : "basse", ordre[1] == 'H' ? "haute" : "basse",
	            ok ? "OK" : "ECHEC");
	return ok ? 0 : 1;
}

int main() {
	int echecs = Afficher("basse soumise en premier", Essai(false));
	echecs += Afficher("haute soumise en premier", Essai(true));
	return echecs;
}
