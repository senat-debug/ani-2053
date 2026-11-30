#include <iostream>
#include <string>

// Un instant absent ("-") vaut -1 : les instants lus sont toujours zéro ou plus.
long long LireInstant(const std::string& mot)
{
    return mot == "-" ? -1 : std::stoll(mot);
}

std::string Avance(long long secondes)
{
    const long long reste = secondes % 60;
    return std::to_string(secondes / 60) + (reste < 10 ? ":0" : ":") + std::to_string(reste);
}

int main()
{
    std::string nom, mot, docLu, secoursLu, verrou;
    long long proposes = 0, effaces = 0, lectureSeule = 0;

    while (std::cin >> nom >> mot >> docLu >> mot >> secoursLu >> mot >> verrou)
    {
        const long long doc = LireInstant(docLu);
        const long long secours = LireInstant(secoursLu);

        std::cout << nom << ' ';
        // Le verrou d'abord : le secours appartient à l'autre instance, on n'y touche pas.
        if (verrou == "PRIS")
        {
            std::cout << "LECTURE_SEULE\n";
            ++lectureSeule;
        }
        else if (secours < 0)
            std::cout << (doc < 0 ? "PLANCHE_VIDE\n" : "OUVRIR_DOCUMENT\n");
        else if (doc < 0)
        {
            // Planche jamais enregistrée : le secours en est le seul exemplaire.
            std::cout << "PROPOSER SANS_NOM\n";
            ++proposes;
        }
        else if (secours <= doc)
        {
            std::cout << "EFFACER_SECOURS\n";
            ++effaces;
        }
        else
        {
            std::cout << "PROPOSER " << Avance(secours - doc) << '\n';
            ++proposes;
        }
    }

    std::cout << "PROPOSES " << proposes << '\n';
    std::cout << "EFFACES " << effaces << '\n';
    std::cout << "LECTURE_SEULE " << lectureSeule << '\n';
    return 0;
}
