#include <cstdint>
#include <iostream>

const std::uint64_t OCTETS_PAR_MIO = 1048576;

// Le coût en centièmes de mébioctet, arrondi au plus proche, la moitié vers le haut.
// Calculé en entiers : un double afficherait 0.12 pour 131 072 octets.
std::uint64_t centiemesDeMio(std::uint64_t octets)
{
    return (octets * 100 + OCTETS_PAR_MIO / 2) / OCTETS_PAR_MIO;
}

int main()
{
    std::uint64_t taille = 0, profondeur = 0, budget = 0;
    std::cin >> taille >> profondeur >> budget;

    const std::uint64_t parElement = taille * profondeur;
    std::uint64_t planches = 0;

    std::uint64_t n = 0;
    while (std::cin >> n)
    {
        const std::uint64_t coutPlanche = parElement * n;
        const std::uint64_t centiemes = centiemesDeMio(coutPlanche);
        const std::uint64_t reste = centiemes % 100;

        std::cout << n << " COUT " << coutPlanche << " MIO " << centiemes / 100 << '.'
                  << (reste < 10 ? "0" : "") << reste
                  << " VERDICT " << (coutPlanche <= budget ? "INSTANTANE" : "INVERSE") << '\n';
        ++planches;
    }

    std::cout << "PLANCHES " << planches << '\n';
    std::cout << "PAR_ELEMENT " << parElement << '\n';
    std::cout << "SEUIL " << budget / parElement << '\n';
    return 0;
}
