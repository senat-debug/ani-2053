// Les onze tests de l'historique (chap. 21) : ni fenetre, ni image.
#include "NkRefHistorique.h"
#include <cstdio>
using namespace nkref;

static int gEchecs = 0;
static void Verifie(int n, const char *nom, bool ok) {
	std::printf("%2d. %-50s %s\n", n, nom, ok ? "OK" : "ECHEC");
	if (!ok) {
		++gEchecs;
	}
}

static bool MemeItem(const NkRefItem &a, const NkRefItem &b) {
	return a.id == b.id && a.pos.x == b.pos.x && a.pos.y == b.pos.y && a.scale == b.scale &&
		   a.rotationDeg == b.rotationDeg && a.opacity == b.opacity && a.mirrorX == b.mirrorX &&
		   a.mirrorY == b.mirrorY && a.texW == b.texW && a.texH == b.texH &&
		   a.selected == b.selected && a.sourcePath == b.sourcePath;
}

static bool MemeEtat(const NkRefBoard &a, const NkRefBoard &b) {
	if (a.active != b.active || a.items.Size() != b.items.Size()) {
		return false;
	}
	for (usize i = 0; i < a.items.Size(); ++i) {
		if (!MemeItem(a.items[i], b.items[i])) {
			return false;
		}
	}
	return true;
}

// Trois images, aucune selection.
static NkRefBoard TroisImages() {
	NkRefBoard b;
	b.AddItem({0.0f, 0.0f}, 640, 480, NkString("a.png"));
	b.AddItem({700.0f, 0.0f}, 800, 600, NkString("b.png"));
	b.AddItem({0.0f, 500.0f}, 320, 240, NkString());
	return b;
}

// Supprime l'image `index` comme le fait la glue : Avant, puis Select et RemoveSelected.
static void Supprimer(NkRefBoard &b, NkRefHistorique &h, int32 index) {
	h.Avant(b);
	b.Select(index, false);
	NkVector<int32> retires;
	b.RemoveSelected(retires);
}

// Un glisser de `pas` deplacements d'un pixel, tous sous le meme numero de geste.
static void Glisser(NkRefBoard &b, NkRefHistorique &h, int32 geste, int pas) {
	for (int i = 0; i < pas; ++i) {
		h.Avant(b, geste);
		b.MoveSelected({1.0f, 0.0f});
	}
	h.FinDuGeste();
}

int main() {
	{
		NkRefBoard b = TroisImages();
		NkRefHistorique h;
		NkRefBoard avant = b;
		Verifie(1, "rien a annuler au depart", !h.PeutAnnuler() && !h.PeutRefaire() && !h.Annuler(b) && MemeEtat(b, avant));
	}
	{
		NkRefBoard b = TroisImages();
		NkRefHistorique h;
		Supprimer(b, h, 1);
		Verifie(2, "la suppression a bien retire une image", b.items.Size() == 2 && b.items[1].id == 3 && h.PeutAnnuler());
	}
	{
		NkRefBoard b = TroisImages();
		NkRefBoard depart = b;
		NkRefHistorique h;
		Supprimer(b, h, 1);
		bool annule = h.Annuler(b);
		Verifie(3, "l'annulation rend les trois images", annule && b.items.Size() == 3 && MemeEtat(b, depart));
	}
	{
		NkRefBoard b = TroisImages();
		NkRefHistorique h;
		Supprimer(b, h, 1);
		NkRefBoard apresSuppression = b;
		h.Annuler(b);
		bool refait = h.Refaire(b);
		Verifie(4, "refaire remet la suppression", refait && b.items.Size() == 2 && MemeEtat(b, apresSuppression));
	}
	{
		NkRefBoard b = TroisImages();
		NkRefHistorique h;
		Supprimer(b, h, 0);
		bool sansFutur = !h.PeutRefaire();
		h.Annuler(b);
		Verifie(5, "il y a un futur apres annulation", sansFutur && h.PeutRefaire());
	}
	{
		NkRefBoard b = TroisImages();
		NkRefHistorique h;
		Supprimer(b, h, 0);
		h.Annuler(b);
		Supprimer(b, h, 2);
		NkRefBoard apres = b;
		Verifie(6, "une action nouvelle efface le futur", !h.PeutRefaire() && !h.Refaire(b) && MemeEtat(b, apres));
	}
	{
		NkRefBoard b = TroisImages();
		b.Select(0, false);
		NkRefHistorique h;
		Glisser(b, h, 7, 100);
		bool une = h.Annuler(b);
		Verifie(7, "un glisser de 100 pas = une seule annulation", une && !h.PeutAnnuler());
	}
	{
		NkRefBoard b = TroisImages();
		b.Select(0, false);
		NkRefBoard depart = b;
		NkRefHistorique h;
		Glisser(b, h, 7, 100);
		bool deplace = b.items[0].pos.x == 100.0f;
		h.Annuler(b);
		Verifie(8, "annuler le glisser rend la position de depart", deplace && b.items[0].pos.x == 0.0f && MemeEtat(b, depart));
	}
	{
		NkRefBoard b = TroisImages();
		b.Select(0, false);
		NkRefHistorique h;
		Glisser(b, h, 7, 10);
		Glisser(b, h, 7, 10); // meme numero : seul FinDuGeste les separe
		bool premiere = h.Annuler(b) && b.items[0].pos.x == 10.0f;
		bool seconde = h.Annuler(b) && b.items[0].pos.x == 0.0f;
		Verifie(9, "deux gestes = deux annulations", premiere && seconde && !h.PeutAnnuler());
	}
	{
		NkRefBoard b = TroisImages();
		b.Select(0, false);
		NkRefHistorique h(5);
		for (int i = 0; i < 8; ++i) {
			h.Avant(b);
			b.MoveSelected({1.0f, 0.0f});
		}
		int annulations = 0;
		while (h.Annuler(b)) {
			++annulations;
		}
		// on a oublie les trois plus vieux : on s'arrete a x = 3, pas a 0
		Verifie(10, "la pile est bornee a la profondeur demandee", annulations == 5 && b.items[0].pos.x == 3.0f);
	}
	{
		NkRefBoard b = TroisImages();
		NkRefHistorique h;
		b.Select(2, false);
		h.Avant(b);
		b.items[2].rotationDeg = 30.0f;
		b.items[2].scale = 2.5f;
		b.items[2].opacity = 0.4f;
		b.MirrorSelected(true);
		b.Select(0, true);
		Glisser(b, h, 3, 25);
		NkRefBoard final = b;
		h.Annuler(b);
		h.Annuler(b);
		h.Refaire(b);
		h.Refaire(b);
		Verifie(11, "annuler puis refaire redonne exactement l'etat", MemeEtat(b, final) && !h.PeutRefaire());
	}

	if (gEchecs == 0) {
		std::printf("\nTOUS LES TESTS PASSENT\n");
	} else {
		std::printf("\n%d ECHEC(S)\n", gEchecs);
	}
	return gEchecs == 0 ? 0 : 1;
}
