#include <iostream>
#include <set>
#include <string>

// Rapport entre a et b (a >= b > 0), arrondi à l'entier le plus proche,
// une moitié exacte vers le haut : 2,5 donne 3. Reste en entiers pour ne pas tronquer.
long long arrondi(long long a, long long b)
{
    return (2 * a + b) / (2 * b);
}

std::string dossierDe(const std::string& chemin)
{
    const std::size_t slash = chemin.rfind('/');
    return slash == std::string::npos ? "." : chemin.substr(0, slash);
}

int main()
{
    int n = 0;
    std::cin >> n;

    int fichiers = 0;
    long long regles = 0, glue = 0;
    std::set<std::string> dossiers;
    for (int i = 0; i < n; ++i)
    {
        std::string chemin, genre;
        long long lignes = 0;
        std::cin >> chemin >> lignes >> genre;

        // Un fichier PROJET n'est pas du code : il ne compte nulle part.
        if (genre == "PROJET")
            continue;

        ++fichiers;
        if (genre == "REGLES")
            regles += lignes;
        else
            glue += lignes;
        dossiers.insert(dossierDe(chemin));
    }

    std::string rapport;
    if (regles == 0 && glue == 0)
        rapport = "AUCUN";
    else if (regles == 0)
        rapport = "SANS_REGLES";
    else if (glue == 0)
        rapport = "SANS_GLUE";
    else if (glue >= regles)
        rapport = "1:" + std::to_string(arrondi(glue, regles));
    else
        rapport = std::to_string(arrondi(regles, glue)) + ":1";

    std::string lecture;
    if (fichiers == 0)
        lecture = "AUCUNE";
    else if (dossiers.size() >= 2)
        lecture = "PAR_DOSSIERS";
    else
        lecture = "BOUT_EN_BOUT";

    std::cout << "FICHIERS " << fichiers << '\n';
    std::cout << "LIGNES " << regles + glue << '\n';
    std::cout << "REGLES " << regles << '\n';
    std::cout << "GLUE " << glue << '\n';
    std::cout << "RAPPORT " << rapport << '\n';
    std::cout << "DOSSIERS " << dossiers.size() << '\n';
    std::cout << "LECTURE " << lecture << '\n';
    return 0;
}
