#include <iostream>
#include <string>
#include <utility>

int main()
{
    std::string mot, moteur;
    int n = 0;
    std::cin >> mot >> moteur >> n;
    const bool corrige = moteur == "AVEC_CORRECTION";

    int echecs = 0, aveugles = 0;
    for (int i = 0; i < n; ++i)
    {
        std::string nom;
        long long x, y, w, h;
        int fx, fy;
        std::cin >> nom >> x >> y >> w >> h >> fx >> fy;

        // On retourne dans le rectangle du sprite, jamais dans toute la texture.
        long long u0 = x, v0 = y, u1 = x + w, v1 = y + h;
        long long attendu[4] = {u0, v0, u1, v1};
        if (fx)
            std::swap(attendu[0], attendu[2]);
        if (fy)
            std::swap(attendu[1], attendu[3]);

        // Sans correction, le moteur ignore fx et fy.
        if (corrige)
        {
            u0 = attendu[0];
            v0 = attendu[1];
            u1 = attendu[2];
            v1 = attendu[3];
        }

        std::string verdict;
        if (!fx && !fy)
        {
            // Rien à retourner : le témoin passe même contre un moteur fautif.
            verdict = "AVEUGLE";
            ++aveugles;
        }
        else if (u0 == attendu[0] && v0 == attendu[1] && u1 == attendu[2] && v1 == attendu[3])
            verdict = "OK";
        else
        {
            verdict = "ECHEC";
            ++echecs;
        }

        std::cout << nom << ' ' << u0 << ' ' << v0 << ' ' << u1 << ' ' << v1 << ' ' << verdict << '\n';
    }

    std::cout << "ECHECS " << echecs << '\n';
    std::cout << "AVEUGLES " << aveugles << '\n';
    std::cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << '\n';
    return 0;
}
