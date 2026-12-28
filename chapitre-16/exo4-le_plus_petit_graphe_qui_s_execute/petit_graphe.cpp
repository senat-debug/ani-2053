#include "NKGraph/NkGraphDocument.h"

#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::graph;

// Ce qu'une entree recoit : la sortie de l'etape qui la produit, sinon sa
// valeur par defaut, sinon 0.
static float32 ValeurEntree(const NkNode& noeud, const NkEvalInput& entree,
                            const NkVector<NkVector<float32>>& sorties)
{
    if (entree.srcStep != NK_EVAL_NO_SOURCE)
        return sorties[entree.srcStep][(uint32)entree.srcSocket];
    const NkGraphValue& defaut = noeud.sockets[(uint32)entree.dstSocket].defaultValue;
    return defaut.IsSet() && defaut.numbers.Size() > 0 ? defaut.numbers[0] : 0.f;
}

int main()
{
    NkGraphDocument doc;
    const uint32 racine = doc.AddGraph("principal");
    doc.SetRoot(racine);
    NkNodeGraph& g = doc.GraphAt(racine);

    const NkTypeId reel = g.RegisterType("reel");
    const NkTypeId texte = g.RegisterType("texte");
    // Le coeur n'invente aucune conversion : sans celle-ci, resultat -> texte est refuse.
    g.AllowConversion(reel, texte);

    const NkSocketDir entree = NkSocketDir::NK_SocketDir_Input;
    const NkSocketDir sortie = NkSocketDir::NK_SocketDir_Output;
    const NkSocketFamily exec = NkSocketFamily::NK_SocketFamily_Exec;

    const NkNodeId evenement = g.AddNode("evenement");
    g.AddSocket(evenement, "apres", reel, sortie, exec);

    const NkNodeId addition = g.AddNode("addition");
    g.AddSocket(addition, "A", reel, entree);
    g.AddSocket(addition, "B", reel, entree);
    g.AddSocket(addition, "resultat", reel, sortie);
    g.SetSocketDefault(addition, "A", entree, NkValueReal(reel, 2.f));
    g.SetSocketDefault(addition, "B", entree, NkValueReal(reel, 3.f));

    const NkNodeId afficher = g.AddNode("afficher");
    g.AddSocket(afficher, "avant", reel, entree, exec);
    g.AddSocket(afficher, "texte", texte, entree);

    // Un code de retour que personne ne lit est une erreur muette : on les montre tous.
    std::printf("Connect apres -> avant : %s\n",
                NkLinkErrorName(g.Connect(evenement, "apres", afficher, "avant")));
    std::printf("Connect resultat -> texte : %s\n",
                NkLinkErrorName(g.Connect(addition, "resultat", afficher, "texte")));

    NkEvalPlan plan;
    std::printf("BuildPlan : %s\n", NkPlanErrorName(doc.BuildPlan(plan)));
    std::printf("etapes du plan : %u\n", plan.Size());

    // Le coeur n'execute rien : chaque etape range ses sorties, par index de prise.
    NkVector<NkVector<float32>> sorties;
    sorties.Resize(plan.Size());
    float32 affiche = 0.f;
    for (uint32 i = 0; i < plan.Size(); ++i) {
        const NkEvalStep& etape = plan.steps[i];
        const NkNode& noeud = *doc.GraphAt(etape.graph).Find(etape.node);
        NkVector<float32> entrees;
        entrees.Resize(noeud.sockets.Size(), 0.f);
        for (uint32 k = 0; k < etape.inputs.Size(); ++k)
            entrees[(uint32)etape.inputs[k].dstSocket] = ValeurEntree(noeud, etape.inputs[k], sorties);

        sorties[i].Resize(noeud.sockets.Size(), 0.f);
        if (noeud.type == "addition") {
            const int32 a = noeud.FindSocket("A", entree);
            const int32 b = noeud.FindSocket("B", entree);
            sorties[i][(uint32)noeud.FindSocket("resultat", sortie)] = entrees[(uint32)a] + entrees[(uint32)b];
        } else if (noeud.type == "afficher") {
            affiche = entrees[(uint32)noeud.FindSocket("texte", entree)];
        }
    }
    std::printf("par le graphe : %g\n", affiche);

    // Le temoin : la meme addition, sans le graphe.
    const float32 seul = g.SocketDefault(addition, "A", entree)->numbers[0] +
                         g.SocketDefault(addition, "B", entree)->numbers[0];
    std::printf("le noeud seul : %g\n", seul);
    return 0;
}
