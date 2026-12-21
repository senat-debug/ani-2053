#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Un coin s'écrit a, a/b, a//c ou a/b/c : il emploie une UV seulement si b n'est pas vide.
bool coinAvecUV(const std::string& coin)
{
    const std::string::size_type barre = coin.find('/');
    return barre != std::string::npos && barre + 1 < coin.size() && coin[barre + 1] != '/';
}

int main()
{
    std::uint64_t sommets = 0, uv = 0, normales = 0, faces = 0, triangles = 0;
    bool uvUtilisees = false;
    std::vector<std::string> objets;

    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        std::istringstream lecture(ligne);
        std::string mot;
        if (!(lecture >> mot))
            continue;

        if (mot == "v")
            ++sommets;
        else if (mot == "vt")
            ++uv;
        else if (mot == "vn")
            ++normales;
        else if (mot == "f")
        {
            std::uint64_t coins = 0;
            std::string coin;
            while (lecture >> coin)
            {
                ++coins;
                if (coinAvecUV(coin))
                    uvUtilisees = true;
            }
            ++faces;
            // Découpage en éventail : k coins donnent k - 2 triangles.
            if (coins >= 3)
                triangles += coins - 2;
        }
        else if (mot == "o")
        {
            std::string nom;
            lecture >> nom;
            objets.push_back(nom);
        }
    }

    std::cout << "SOMMETS " << sommets << '\n';
    std::cout << "UV " << uv << '\n';
    std::cout << "NORMALES " << normales << '\n';
    std::cout << "FACES " << faces << '\n';
    std::cout << "TRIANGLES " << triangles << '\n';
    std::cout << "UV_UTILISEES " << (uvUtilisees ? "OUI" : "NON") << '\n';
    std::cout << "OBJETS " << objets.size();
    for (const std::string& nom : objets)
        std::cout << ' ' << nom;
    std::cout << '\n';
    return 0;
}
