#include <iostream>
#include <set>
#include <string>
#include <vector>

// Où vit le composant : la première règle qui s'applique l'emporte.
std::string Lieu(const std::vector<std::string>& besoins)
{
    static const std::set<std::string> glue = {"FENETRE", "SOURIS", "CLAVIER", "GPU"};
    static const std::set<std::string> aDecouper = {"DISQUE", "HORLOGE", "RESEAU"};

    for (const std::string& besoin : besoins)
        if (glue.count(besoin))
            return "GLUE";
    for (const std::string& besoin : besoins)
        if (aDecouper.count(besoin))
            return "DECOUPER";
    return "FICHIER_PUR";
}

std::vector<std::string> LireMots(std::istream& entree)
{
    int nombre = 0;
    entree >> nombre;
    std::vector<std::string> mots;
    std::string mot;
    for (int i = 0; i < nombre && entree >> mot; ++i)
        mots.push_back(mot);
    return mots;
}

int main()
{
    std::string entete;
    std::cin >> entete;
    std::vector<std::string> liste = LireMots(std::cin);
    std::set<std::string> intouchables(liste.begin(), liste.end());

    int n = 0;
    std::cin >> n;

    int purs = 0, aRevoir = 0, filetsAPoser = 0;
    std::vector<std::string> prets;

    for (int i = 0; i < n; ++i)
    {
        std::string nom;
        if (!(std::cin >> nom))
            break;
        std::vector<std::string> besoins = LireMots(std::cin);
        std::vector<std::string> modifiees = LireMots(std::cin);
        int tests = 0;
        std::cin >> tests;

        std::string lieu = Lieu(besoins);
        if (lieu == "FICHIER_PUR")
            ++purs;

        // Seules les parties modifiées comptent : en avoir besoin ne les touche pas.
        std::string touche = "INTACT";
        for (const std::string& partie : modifiees)
        {
            if (intouchables.count(partie))
            {
                touche = "REVOIR " + partie;
                ++aRevoir;
                break;
            }
        }

        std::string filet = tests == 0 ? "FILET_D_ABORD" : "FILET_EXISTANT";
        if (tests == 0)
            ++filetsAPoser;
        else if (touche == "INTACT")
            prets.push_back(nom);

        std::cout << nom << ' ' << lieu << ' ' << touche << ' ' << filet << '\n';
    }

    std::cout << "PURS " << purs << '\n';
    std::cout << "A_REVOIR " << aRevoir << '\n';
    std::cout << "FILETS_A_POSER " << filetsAPoser << '\n';
    std::cout << "PRETS";
    if (prets.empty())
        std::cout << " AUCUN";
    for (const std::string& nom : prets)
        std::cout << ' ' << nom;
    std::cout << '\n';
    return 0;
}
