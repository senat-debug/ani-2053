#pragma once
// NkRefAutosaveModif.h : copie de NkRefAutosave.h ou l'intervalle se compte
// depuis la derniere modification. Seul Touch() differe de l'original.
// Le composant ne voit ni le disque ni l'horloge : la glue lui signale les
// modifications (Touch), lui donne le temps ecoule (Tick) et le previent quand
// une sauvegarde a reussi (Saved) ou a echoue (Failed).
#include "NKContainers/String/NkString.h"

namespace nkref {

	using nkentseu::float32;
	using nkentseu::NkString;

	class NkRefAutosaveModif {
		public:
			explicit NkRefAutosaveModif(float32 intervalSeconds = 60.0f)
				: mInterval(intervalSeconds > 0.0f ? intervalSeconds : 0.0f) {}

			void Touch() {
				mPending = true;
				mSinceSave = 0.0f;
			}

			// Vrai quand la planche a change ET que l'intervalle depuis la
			// derniere sauvegarde est ecoule. Un temps negatif est ignore :
			// il ne doit pas repousser une sauvegarde deja due.
			bool Tick(float32 dt) {
				if (dt > 0.0f) {
					mSinceSave += dt;
				}
				return mPending && mSinceSave >= mInterval;
			}

			// Sauvegarde reussie, automatique ou manuelle.
			void Saved() {
				mPending = false;
				mSinceSave = 0.0f;
			}

			// Ecriture ratee : la planche reste a sauver, mais on attend un
			// intervalle complet avant de reessayer, au lieu de retenter a
			// chaque image (decision forcee par le test 10).
			void Failed() { mSinceSave = 0.0f; }

			// Le secours vit a cote du document, jamais a sa place.
			static NkString BackupPath(const NkString &documentPath) {
				if (documentPath.Empty()) {
					return NkString("planche-sans-nom.nkref.auto");
				}
				NkString backup(documentPath);
				backup += ".auto";
				return backup;
			}

		private:
			float32 mInterval;
			float32 mSinceSave = 0.0f;
			bool mPending = false;
	};

} // namespace nkref
