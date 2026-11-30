// Dix tests de NkRefAutosave : pas de fenetre, pas de disque, pas d'horloge.
// Le temps est donne a Tick par pas d'une seconde entiere, exacts en float32.
#include "NkRefAutosave.h"
#include <cstdio>

using nkref::NkRefAutosave;
using nkentseu::float32;
using nkentseu::NkString;

static int gFailures = 0;

static void Check(int number, const char *what, bool ok) {
	std::printf("%2d. %-62s %s\n", number, what, ok ? "OK" : "ECHEC");
	if (!ok) {
		++gFailures;
	}
}

// Avance de `seconds` secondes, une par une ; rend le nombre de fois ou
// Tick a demande une sauvegarde.
static int Advance(NkRefAutosave &autosave, int seconds) {
	int requests = 0;
	for (int i = 0; i < seconds; ++i) {
		if (autosave.Tick(1.0f)) {
			++requests;
		}
	}
	return requests;
}

static bool SameText(const NkString &a, const char *b) {
	return a.Compare(b) == 0;
}

int main() {
	{
		NkRefAutosave autosave(60.0f);
		Check(1, "sans modification, aucune sauvegarde en une heure", Advance(autosave, 3600) == 0);
	}
	{
		NkRefAutosave autosave(60.0f);
		autosave.Touch();
		Check(2, "une modification n'est pas sauvee avant l'intervalle", Advance(autosave, 59) == 0);
	}
	{
		NkRefAutosave autosave(60.0f);
		autosave.Touch();
		Advance(autosave, 59);
		Check(3, "elle l'est a l'intervalle", autosave.Tick(1.0f));
	}
	{
		NkRefAutosave autosave(60.0f);
		autosave.Touch();
		Advance(autosave, 60);
		autosave.Saved();
		Check(4, "apres une sauvegarde, plus rien sans modification", Advance(autosave, 3600) == 0);
	}
	{
		NkRefAutosave autosave(60.0f);
		Advance(autosave, 600);
		autosave.Touch();
		Check(5, "apres une longue attente, la modification part tout de suite", autosave.Tick(1.0f));
	}
	{
		NkRefAutosave autosave(60.0f);
		autosave.Touch();
		Advance(autosave, 59);
		autosave.Saved();
		Check(6, "Saved() annule la sauvegarde en attente", Advance(autosave, 600) == 0);
	}
	const NkString document("C:/planches/perso.nkref");
	{
		const NkString backup = NkRefAutosave::BackupPath(document);
		Check(7, "le secours n'est pas le document", backup.Compare(document) != 0);
	}
	{
		const NkString backup = NkRefAutosave::BackupPath(document);
		Check(8, "le secours commence par le chemin du document",
		      backup.StartsWith(document.CStr()) && SameText(backup, "C:/planches/perso.nkref.auto"));
	}
	{
		Check(9, "une planche sans nom a quand meme un secours",
		      SameText(NkRefAutosave::BackupPath(NkString()), "planche-sans-nom.nkref.auto"));
	}
	{
		// L'ecriture echoue (disque plein, dossier en lecture seule) : la glue
		// appelle Failed() au lieu de Saved(). Pas de nouvel essai avant un
		// intervalle, mais la planche reste a sauver.
		NkRefAutosave autosave(60.0f);
		autosave.Touch();
		const bool due = Advance(autosave, 60) == 1;
		autosave.Failed();
		const bool quiet = Advance(autosave, 59) == 0;
		const bool retried = autosave.Tick(1.0f);
		Check(10, "ecriture ratee : un seul nouvel essai, un intervalle plus tard", due && quiet && retried);
	}

	if (gFailures == 0) {
		std::printf("\nTOUS LES TESTS PASSENT\n");
		return 0;
	}
	std::printf("\n%d ECHEC(S)\n", gFailures);
	return 1;
}
