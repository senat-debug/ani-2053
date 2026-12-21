#include <cstdint>
#include <iostream>
#include <string>

struct Verdict
{
    std::string cause;
    std::string action;
    int questions;
};

// On pose les trois questions dans l'ordre et l'on s'arrête à la première
// réponse qui n'est pas OUI ; un ? ne se saute pas, il dit quoi vérifier.
Verdict diagnostiquer(const std::string reponses[3])
{
    static const char* const causes[3] = {"FORMAT", "EXPORTATEUR", "CHARGEUR"};
    static const char* const actions[3] = {"CHANGER_DE_FORMAT", "PARLER_A_L_ARTISTE", "CORRIGER_LE_CHARGEUR"};
    static const char* const verifications[3] = {"LIRE_LA_NORME", "OUVRIR_LES_OCTETS", "LIRE_LE_CHARGEUR"};

    for (int i = 0; i < 3; ++i)
    {
        if (reponses[i] == "OUI")
            continue;
        if (reponses[i] == "NON")
            return {causes[i], actions[i], i + 1};
        return {"A_VERIFIER", verifications[i], i + 1};
    }
    return {"INEXPLIQUE", "CHERCHER_AILLEURS", 3};
}

int main()
{
    std::uint64_t n = 0;
    std::cin >> n;

    std::uint64_t format = 0, exportateur = 0, chargeur = 0, inexplique = 0, aVerifier = 0;
    std::uint64_t questions = 0;

    for (std::uint64_t i = 0; i < n; ++i)
    {
        std::string propriete;
        std::string reponses[3];
        if (!(std::cin >> propriete >> reponses[0] >> reponses[1] >> reponses[2]))
            break;

        const Verdict verdict = diagnostiquer(reponses);
        std::cout << propriete << ' ' << verdict.cause << ' ' << verdict.action << ' ' << verdict.questions << '\n';

        questions += verdict.questions;
        if (verdict.cause == "FORMAT")
            ++format;
        else if (verdict.cause == "EXPORTATEUR")
            ++exportateur;
        else if (verdict.cause == "CHARGEUR")
            ++chargeur;
        else if (verdict.cause == "INEXPLIQUE")
            ++inexplique;
        else
            ++aVerifier;
    }

    std::cout << "FORMAT " << format << '\n';
    std::cout << "EXPORTATEUR " << exportateur << '\n';
    std::cout << "CHARGEUR " << chargeur << '\n';
    std::cout << "INEXPLIQUE " << inexplique << '\n';
    std::cout << "A_VERIFIER " << aVerifier << '\n';
    std::cout << "QUESTIONS " << questions << '\n';
    // Une perte venue du format ou de l'exportateur ne se corrige pas dans le chargeur.
    std::cout << "CHARGEUR_HORS_DE_CAUSE " << format + exportateur << '\n';
    return 0;
}
