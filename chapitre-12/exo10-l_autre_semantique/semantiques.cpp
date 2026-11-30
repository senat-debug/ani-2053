// Deux semantiques de l'intervalle d'autosave, cote a cote :
// NkRefAutosave compte depuis la derniere sauvegarde, NkRefAutosaveModif
// depuis la derniere modification. Le temps avance par pas d'une seconde
// entiere, exacts en float32 (1/60 derive : 3600 pas font 59,99926 s).
#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"
#include <cstdio>

using nkref::NkRefAutosave;
using nkref::NkRefAutosaveModif;
using nkentseu::float32;

static const float32 kInterval = 60.0f;
static const int kTouchCall = 150;
static const int kLeaveAfterCall = 170;
static const int kCalls = 3600;

// Dix minutes sans rien changer, une modification, une seconde : faut-il
// sauver tout de suite ?
template <typename Autosave>
static bool SavesRightAfterLongIdle() {
	Autosave autosave(kInterval);
	for (int i = 0; i < 600; ++i) {
		autosave.Tick(1.0f);
	}
	autosave.Touch();
	return autosave.Tick(1.0f);
}

// L'artiste modifie juste avant l'appel 150 et part apres l'appel 170.
// Rend le numero du premier appel, 150 ou plus, ou Tick demande une sauvegarde
// (0 si aucun en une heure).
template <typename Autosave>
static int FirstBackupCall() {
	Autosave autosave(kInterval);
	int backup = 0;
	for (int call = 1; call <= kCalls; ++call) {
		if (call == kTouchCall) {
			autosave.Touch();
		}
		if (autosave.Tick(1.0f)) {
			autosave.Saved();
			if (backup == 0 && call >= kTouchCall) {
				backup = call;
			}
		}
	}
	return backup;
}

static void PrintScenario(const char *label, int backup) {
	std::printf("%s : touche %d, secours %d, fenetre %d, avant le depart : %s\n",
	            label, kTouchCall, backup, backup - kTouchCall,
	            backup != 0 && backup <= kLeaveAfterCall ? "oui" : "non");
}

int main() {
	const bool sinceSave = SavesRightAfterLongIdle<NkRefAutosave>();
	const bool sinceChange = SavesRightAfterLongIdle<NkRefAutosaveModif>();
	std::printf("distingue : sauvegarde %s, modification %s\n",
	            sinceSave ? "OK" : "ECHEC", sinceChange ? "OK" : "ECHEC");

	PrintScenario("depuis la sauvegarde", FirstBackupCall<NkRefAutosave>());
	PrintScenario("depuis la modification", FirstBackupCall<NkRefAutosaveModif>());
	return 0;
}
