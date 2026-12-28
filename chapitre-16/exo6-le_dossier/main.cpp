#include <cctype>
#include <iostream>
#include <set>
#include <string>
#include <vector>

struct Fichier
{
    std::string chemin;
    int lignes;
};

static bool EstALaRacine(const std::string& chemin)
{
    return chemin.find('/') == std::string::npos;
}

static bool FinitPar(const std::string& texte, const std::string& fin)
{
    return texte.size() >= fin.size() && texte.compare(texte.size() - fin.size(), fin.size(), fin) == 0;
}

static bool EstUneSource(const std::string& chemin)
{
    const size_t barre = chemin.rfind('/');
    const std::string nom = barre == std::string::npos ? chemin : chemin.substr(barre + 1);
    for (const char* extension : {".cpp", ".h", ".hpp", ".inl"})
    {
        if (FinitPar(nom, extension))
            return true;
    }

    // Seuls les dossiers comptent : on regarde chaque segment avant le nom du fichier.
    size_t debut = 0;
    size_t fin;
    while ((fin = chemin.find('/', debut)) != std::string::npos)
    {
        if (chemin.compare(debut, fin - debut, "src") == 0)
            return true;
        debut = fin + 1;
    }
    return false;
}

// -1 si le fichier n'est pas à la racine du dossier.
static int LignesALaRacine(const std::vector<Fichier>& fichiers, const std::string& nom)
{
    for (const Fichier& fichier : fichiers)
    {
        if (fichier.chemin == nom)
            return fichier.lignes;
    }
    return -1;
}

int main()
{
    int n = 0;
    std::cin >> n;
    std::vector<Fichier> fichiers(n > 0 ? n : 0);
    for (Fichier& fichier : fichiers)
        std::cin >> fichier.chemin >> fichier.lignes;

    int m = 0;
    std::cin >> m;
    std::vector<std::string> besoins(m > 0 ? m : 0);
    for (std::string& besoin : besoins)
        std::cin >> besoin;

    bool livrable = true;

    std::string programme;
    for (const Fichier& fichier : fichiers)
    {
        if (EstALaRacine(fichier.chemin) && FinitPar(fichier.chemin, ".exe"))
        {
            programme = fichier.chemin;
            break;
        }
    }
    if (programme.empty())
    {
        std::cout << "PROGRAMME MANQUE\n";
        livrable = false;
    }
    else
    {
        std::string minuscules = programme;
        for (char& c : minuscules)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        const bool douteux = programme == "a.exe" || minuscules.find("debug") != std::string::npos;
        std::cout << "PROGRAMME " << (douteux ? "DOUTEUX " : "OK ") << programme << '\n';
        if (douteux)
            livrable = false;
    }

    std::set<std::string> chemins;
    for (const Fichier& fichier : fichiers)
        chemins.insert(fichier.chemin);
    std::vector<std::string> absents;
    for (const std::string& besoin : besoins)
    {
        if (chemins.count(besoin) == 0)
            absents.push_back(besoin);
    }
    if (absents.empty())
    {
        std::cout << "BESOINS OK\n";
    }
    else
    {
        std::cout << "BESOINS MANQUE";
        for (const std::string& absent : absents)
            std::cout << ' ' << absent;
        std::cout << '\n';
        livrable = false;
    }

    const std::string dossierExemples = "exemples/";
    bool exemple = false;
    for (const Fichier& fichier : fichiers)
    {
        if (fichier.chemin.size() > dossierExemples.size() && fichier.chemin.compare(0, dossierExemples.size(), dossierExemples) == 0)
            exemple = true;
    }
    std::cout << "EXEMPLE " << (exemple ? "OK" : "MANQUE") << '\n';
    if (!exemple)
        livrable = false;

    const int lisezmoi = LignesALaRacine(fichiers, "LISEZMOI.txt");
    std::string modeDEmploi = "OK";
    if (lisezmoi <= 0)
        modeDEmploi = "MANQUE";
    else if (lisezmoi > 11)
        modeDEmploi = "TROP_LONG";
    std::cout << "MODE_D_EMPLOI " << modeDEmploi << '\n';
    if (modeDEmploi != "OK")
        livrable = false;

    for (const char* texte : {"MANQUES", "CONTACT"})
    {
        const bool present = LignesALaRacine(fichiers, std::string(texte) + ".txt") > 0;
        std::cout << texte << (present ? " OK\n" : " MANQUE\n");
        if (!present)
            livrable = false;
    }

    std::vector<std::string> sources;
    for (const Fichier& fichier : fichiers)
    {
        if (EstUneSource(fichier.chemin))
            sources.push_back(fichier.chemin);
    }
    std::cout << "SOURCES " << sources.size() << '\n';
    std::cout << "A_RETIRER";
    if (sources.empty())
        std::cout << " AUCUN";
    for (const std::string& source : sources)
        std::cout << ' ' << source;
    std::cout << '\n';
    if (!sources.empty())
        livrable = false;

    std::cout << "VERDICT " << (livrable ? "LIVRABLE" : "A_REPRENDRE") << '\n';
    return 0;
}
