#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// STL binaire : 80 octets d'en-tête, 4 de compte, puis 50 par triangle.
std::uint64_t tailleBinaire(std::uint64_t triangles)
{
    return 84 + 50 * triangles;
}

void afficherListe(const char* titre, const std::vector<std::string>& proprietes)
{
    std::cout << titre;
    if (proprietes.empty())
        std::cout << " AUCUNE";
    for (const std::string& propriete : proprietes)
        std::cout << ' ' << propriete;
    std::cout << '\n';
}

int main()
{
    std::uint64_t binaires = 0, textes = 0, sommets = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        std::istringstream lecture(ligne);
        std::string genre;
        if (!(lecture >> genre))
            continue;

        if (genre == "FICHIER")
        {
            std::string nom;
            std::uint64_t taille = 0, n = 0;
            lecture >> nom >> taille >> n;
            // Seule la taille tranche : un texte peut contenir n'importe quoi aux octets 80 à 83.
            if (taille >= 84 && taille == tailleBinaire(n))
            {
                // Aucun sommet partagé : chaque triangle apporte les trois siens.
                std::cout << nom << " BINAIRE " << n << " TRIANGLES " << 3 * n << " SOMMETS\n";
                ++binaires;
                sommets += 3 * n;
            }
            else
            {
                std::cout << nom << " TEXTE\n";
                ++textes;
            }
        }
        else if (genre == "EXPORT")
        {
            std::string nom;
            std::uint64_t triangles = 0;
            lecture >> nom >> triangles;
            std::cout << nom << " TAILLE " << tailleBinaire(triangles) << '\n';
        }
        else if (genre == "SOURCE")
        {
            std::vector<std::string> garde, perdu;
            std::string propriete;
            while (lecture >> propriete)
            {
                if (propriete == "POSITION" || propriete == "NORMALE")
                    garde.push_back(propriete);
                else
                    perdu.push_back(propriete);
            }
            afficherListe("GARDE", garde);
            afficherListe("PERDU", perdu);
        }
    }

    std::cout << "BINAIRES " << binaires << '\n';
    std::cout << "TEXTES " << textes << '\n';
    std::cout << "SOMMETS " << sommets << '\n';
    return 0;
}
