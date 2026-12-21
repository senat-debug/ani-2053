// Charge le même triangle annoncé en Z_UP puis en Y_UP, et affiche les
// sommets que rend LoadDAE : l'écart entre les deux donne la conversion.
#include "NKRenderer/Mesh/NkDAELoader.h"

#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;

static void Afficher(const char *chemin) {
	NkGLTFMeshData mesh;
	if (!LoadDAE(NkString(chemin), mesh)) {
		std::printf("%s : REFUSE\n", chemin);
		return;
	}
	std::printf("%s : %u sommets\n", chemin, static_cast<unsigned>(mesh.vertices.Size()));
	for (const NkVertex3D &v : mesh.vertices)
		std::printf("(%g, %g, %g)\n", v.pos.x, v.pos.y, v.pos.z);
}

int main() {
	Afficher("zup.dae");
	Afficher("yup.dae");
	return 0;
}
