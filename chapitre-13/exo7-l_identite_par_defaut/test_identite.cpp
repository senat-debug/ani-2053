// L'identite par defaut : la vue par defaut d'une cible W x H, etalee sur le
// viewport plein cadre (0, 0, W, H), doit rendre chaque point a sa place.
// La matrice vient du moteur (NkView2D::ToProjectionMatrix) ; seules la
// projection et l'etalement du backend logiciel sont recopies, tels quels,
// depuis NkSoftwareRenderer2D::SubmitBatches.
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include <cmath>
#include <cstdio>

using nkentseu::float32;
using nkentseu::renderer::NkView2D;

// Un millieme de pixel : bien en dessous de tout arrondi de rasterisation,
// bien au dessus de l'erreur d'arrondi float32 sur des coordonnees < 2048.
static const float32 kTolerance = 1e-3f;

static int gFailures = 0;

struct Ecart {
	float32 max = 0.f;
	long exacts = 0;
	long points = 0;
};

// Projette chaque point entier (x de 0 a W, y de 0 a H) comme le fait le
// backend logiciel, et mesure son ecart a la position d'origine.
static Ecart Mesurer(const NkView2D &view, int W, int H) {
	float32 m[16];
	view.ToProjectionMatrix(m);

	const float32 vx = 0.f;
	const float32 vy = 0.f;
	const float32 vw = static_cast<float32>(W);
	const float32 vh = static_cast<float32>(H);

	Ecart e;
	for (int yi = 0; yi <= H; ++yi) {
		for (int xi = 0; xi <= W; ++xi) {
			const float32 x = static_cast<float32>(xi);
			const float32 y = static_cast<float32>(yi);

			const float32 nx = m[0] * x + m[4] * y + m[12];
			const float32 ny = m[1] * x + m[5] * y + m[13];
			const float32 px = vx + (nx + 1.f) * 0.5f * vw;
			const float32 py = vy + (1.f - ny) * 0.5f * vh;

			const float32 ecart = std::fmax(std::fabs(px - x), std::fabs(py - y));
			if (ecart > e.max) {
				e.max = ecart;
			}
			if (ecart == 0.f) {
				++e.exacts;
			}
			++e.points;
		}
	}
	return e;
}

static NkView2D VueParDefaut(int W, int H) {
	NkView2D view;
	view.center = {W * 0.5f, H * 0.5f};
	view.size = {static_cast<float32>(W), static_cast<float32>(H)};
	return view;
}

static void Identite(int W, int H) {
	const Ecart e = Mesurer(VueParDefaut(W, H), W, H);
	const bool ok = e.max < kTolerance;
	std::printf("identite %dx%d : ecart max %.9g pixel, %ld exacts sur %ld %s\n", W, H, e.max, e.exacts, e.points,
				ok ? "OK" : "ECHEC");
	if (!ok) {
		++gFailures;
	}
}

// Un test qu'on n'a jamais vu echouer ne prouve rien : la meme mesure, sur
// une vue zoomee deux fois, doit trouver un ecart bien superieur a un pixel.
static void Temoin() {
	NkView2D view;
	view.center = {400.f, 300.f};
	view.size = {400.f, 300.f};
	const Ecart e = Mesurer(view, 800, 600);
	const bool ok = e.max > 1.f;
	std::printf("temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n", e.max, ok ? "OK" : "ECHEC");
	if (!ok) {
		++gFailures;
	}
}

int main() {
	Identite(800, 600);
	Identite(1280, 720);
	Identite(1920, 1080);
	Identite(333, 217);
	Temoin();

	if (gFailures == 0) {
		std::printf("\nTOUS LES TESTS PASSENT\n");
	}
	return gFailures == 0 ? 0 : 1;
}
