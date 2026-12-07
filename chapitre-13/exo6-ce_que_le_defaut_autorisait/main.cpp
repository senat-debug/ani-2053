#include <iostream>
#include <string>

int main()
{
    std::string mot;
    long long w = 0, h = 0, cx = 0, cy = 0, z = 0;
    std::cin >> mot >> w >> h;
    std::cin >> mot >> cx >> cy >> mot >> z;

    auto projeteX = [&](long long x) { return (x - cx) * z + w / 2; };
    auto projeteY = [&](long long y) { return (y - cy) * z + h / 2; };

    int n = 0;
    std::cin >> n;

    int repares = 0, casses = 0, intacts = 0;
    for (int i = 0; i < n; ++i)
    {
        std::string nom, genre;
        long long x, y;
        std::cin >> nom >> genre >> x >> y;

        // Ce que l'appelant donne au moteur, et le pixel qu'il voulait obtenir.
        long long donneX = x, donneY = y;
        long long vouluX = projeteX(x), vouluY = projeteY(y);
        if (genre == "MAIN")
        {
            donneX = vouluX;
            donneY = vouluY;
        }
        else if (genre == "ECRAN")
        {
            vouluX = x;
            vouluY = y;
        }

        // Avant, le moteur dessine ce qu'on lui donne ; après, il le projette.
        const long long avantX = donneX, avantY = donneY;
        const long long apresX = projeteX(donneX), apresY = projeteY(donneY);
        const bool justeAvant = avantX == vouluX && avantY == vouluY;
        const bool justeApres = apresX == vouluX && apresY == vouluY;

        std::cout << nom << " AVANT " << avantX << ' ' << avantY
                  << " APRES " << apresX << ' ' << apresY;
        // Faux avant et faux après n'arrive pas : MONDE est juste après, MAIN et ECRAN avant.
        if (justeAvant && justeApres)
        {
            std::cout << " INTACT\n";
            ++intacts;
        }
        else if (justeApres)
        {
            std::cout << " REPARE\n";
            ++repares;
        }
        else
        {
            std::cout << " CASSE\n";
            ++casses;
        }
    }

    std::cout << "REPARES " << repares << '\n';
    std::cout << "CASSES " << casses << '\n';
    std::cout << "INTACTS " << intacts << '\n';
    return 0;
}
