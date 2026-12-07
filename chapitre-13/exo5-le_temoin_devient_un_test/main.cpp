#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::string mot;
    int w = 0, h = 0;
    std::cin >> mot >> w >> h;

    std::vector<long long> texture(static_cast<size_t>(w) * h);
    for (long long& texel : texture)
        std::cin >> texel;

    int k = 0;
    std::cin >> k;

    int aveugles = 0, echecs = 0;
    for (int t = 0; t < k; ++t)
    {
        std::string nom, flip;
        std::cin >> nom >> flip;
        const bool fx = flip.find('X') != std::string::npos;
        const bool fy = flip.find('Y') != std::string::npos;

        // L'image obtenue est lue même pour un test aveugle, pour ne pas décaler la suite.
        std::vector<long long> obtenue(texture.size());
        for (long long& pixel : obtenue)
            std::cin >> pixel;

        std::vector<long long> attendue(texture.size());
        int px = -1, py = -1;
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
            {
                const int sx = fx ? w - 1 - x : x;
                const int sy = fy ? h - 1 - y : y;
                const long long valeur = texture[sy * w + sx];
                attendue[y * w + x] = valeur;
                // Le pixel qui distingue se compare à la texture, jamais à l'image obtenue.
                if (px < 0 && valeur != texture[y * w + x])
                {
                    px = x;
                    py = y;
                }
            }

        if (px < 0)
        {
            std::cout << nom << " AVEUGLE\n";
            ++aveugles;
            continue;
        }

        int differents = 0;
        for (size_t i = 0; i < attendue.size(); ++i)
            if (obtenue[i] != attendue[i])
                ++differents;

        std::cout << nom << " PIXEL " << px << ' ' << py << " ATTENDU " << attendue[py * w + px];
        if (differents == 0)
            std::cout << " OK\n";
        else
        {
            std::cout << " ECHEC " << differents << '\n';
            ++echecs;
        }
    }

    std::cout << "AVEUGLES " << aveugles << '\n';
    std::cout << "ECHECS " << echecs << '\n';
    return 0;
}
