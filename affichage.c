#include "affichage.h"

void afficher(EFI_SYSTEM_TABLE *st, CHAR16 *texte)
{
    st->ConOut->OutputString(st->ConOut, texte);
}

void afficher_prompt(EFI_SYSTEM_TABLE *st, int couleur)
{
    st->ConOut->SetAttribute(st->ConOut, EFI_CYAN);
    afficher(st, L"crystal> ");
    st->ConOut->SetAttribute(st->ConOut, couleur);
}

void afficher_aide(EFI_SYSTEM_TABLE *st, int couleur)
{
    st->ConOut->SetAttribute(st->ConOut, EFI_YELLOW);
    afficher(st, L"Commandes disponibles :\r\n");
    afficher(st, L"_______________________________________\r\n");
    afficher(st, L"| help - Affiche toutes les commandes |\r\n");
    afficher(st, L"| clear - Efface l'ecran              |\r\n");
    afficher(st, L"| echo - Ecrit un message textuel     |\r\n");
    afficher(st, L"| exit - Quitte le shell              |\r\n");
    afficher(st, L"| color - Change la couleur du texte  |\r\n");
    afficher(st, L"| restart - Redémarre le système      |\r\n");
    afficher(st, L"| shutdown - Éteint le système        |\r\n");
    afficher(st, L"| ls - Liste les fichiers du disque   |\r\n");
    afficher(st, L"_______________________________________\r\n");
    st->ConOut->SetAttribute(st->ConOut, couleur);
}
