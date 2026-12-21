#pragma once
// NkRefHistorique.h — annulation par instantanes de la planche (chap. 21).
// Pur : ne connait que le modele (items et active). Les traits de crayon
// (strokes) ne sont pas copies ; ils ont deja leur propre UndoStroke.
//
// Trois regles :
//  1. un instantane nouveau vide le futur ;
//  2. deux Avant d'un meme geste non nul n'empilent qu'un instantane ;
//  3. au-dela de la profondeur, on oublie le plus vieux.
#include "NkRef/NkRefBoard.h"

namespace nkref {

	class NkRefHistorique {
		public:
			explicit NkRefHistorique(usize profondeurMax = 50) : mProfondeurMax(profondeurMax) {}

			/// A appeler AVANT de modifier la planche. geste = 0 : action isolee.
			void Avant(const NkRefBoard &planche, int32 geste = 0) {
				if (geste != 0 && geste == mGesteEnCours) {
					return;
				}
				mGesteEnCours = geste;
				mPasse.PushBack(Capturer(planche));
				mFutur.Clear();
				while (mPasse.Size() > mProfondeurMax) {
					mPasse.RemoveAt(0);
				}
			}

			/// Au relachement du bouton : le prochain Avant ouvre un nouveau geste.
			void FinDuGeste() { mGesteEnCours = 0; }

			bool PeutAnnuler() const { return !mPasse.Empty(); }
			bool PeutRefaire() const { return !mFutur.Empty(); }

			bool Annuler(NkRefBoard &planche) {
				if (!PeutAnnuler()) {
					return false;
				}
				mFutur.PushBack(Capturer(planche));
				Restaurer(planche, mPasse.Back());
				mPasse.PopBack();
				mGesteEnCours = 0;
				return true;
			}

			bool Refaire(NkRefBoard &planche) {
				if (!PeutRefaire()) {
					return false;
				}
				mPasse.PushBack(Capturer(planche));
				Restaurer(planche, mFutur.Back());
				mFutur.PopBack();
				mGesteEnCours = 0;
				return true;
			}

			/// Nouvelle planche ou chargement : l'historique repart de rien.
			void Vider() {
				mPasse.Clear();
				mFutur.Clear();
				mGesteEnCours = 0;
			}

		private:
			struct Instantane {
					NkVector<NkRefItem> items;
					int32 active = -1;
			};

			static Instantane Capturer(const NkRefBoard &planche) {
				Instantane s;
				s.items = planche.items;
				s.active = planche.active;
				return s;
			}

			static void Restaurer(NkRefBoard &planche, const Instantane &s) {
				planche.items = s.items;
				planche.active = s.active;
			}

			NkVector<Instantane> mPasse;
			NkVector<Instantane> mFutur;
			usize mProfondeurMax = 50;
			int32 mGesteEnCours = 0;
	};

} // namespace nkref
