#include <efi.h>
#include "affichage.h"
#include "fichiers.h"
#include "claviers.h"

int mes_egales(const CHAR16 *a, const CHAR16 *b)
{
    while (*a == *b)
    {
        if (*a == '\0')
            return 1;

        a++;
        b++;
    }
    return 0;
}
int commence_par(const CHAR16 *ligne, const CHAR16 *prefixe)
{
    while (*prefixe != '\0')
    {
        if (*ligne != *prefixe)
            return 0;
        ligne++;
        prefixe++;
    }
    return 1;
}
EFI_STATUS efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *st)
{
    st->BootServices->SetWatchdogTimer(0, 0, 0, NULL);
    st->ConOut->ClearScreen(st->ConOut);
    afficher(st, L"Loading DASH_CRYSTAL OS...\r\n");
    afficher(st, L"Init typ1 of shell v2.1\r\n");
    afficher(st, L"Launching rea_code\r\n");
    afficher_prompt(st, EFI_LIGHTGRAY);

    CHAR16 ligne[128];
    int longueur = 0;
    int attend_message = 0;
    int couleur = EFI_LIGHTGRAY;

    while (1)
    {
        EFI_INPUT_KEY key;

        while (st->ConIn->ReadKeyStroke(st->ConIn, &key) != EFI_SUCCESS)
        {
        }
        key.UnicodeChar = vers_azerty(key.UnicodeChar);
        CHAR16 texte[2];
        texte[0] = key.UnicodeChar;
        texte[1] = L'\0';
        if (key.UnicodeChar == L'\r')
        {
            ligne[longueur] = L'\0';
            afficher(st, L"\r\n");
            if (attend_message == 1)
            {
                afficher(st, ligne);
                afficher(st, L"\r\n");
                attend_message = 0;
            }
            else if (mes_egales(ligne, L"help"))
            {
                afficher_aide(st, couleur);
            }
            else if (mes_egales(ligne, L"clear"))
            {
                st->ConOut->ClearScreen(st->ConOut);
            }
            else if (commence_par(ligne, L"cat "))
            {
                afficher(st, ligne + 4);
                afficher(st, L"\r\n");
            }
            else if (mes_egales(ligne, L"ls"))
            {
                lister_fichiers(image, st);
            }
            else if (mes_egales(ligne, L"restart"))
            {
                st->RuntimeServices->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
            }
            else if (mes_egales(ligne, L"shutdown"))
            {
                st->RuntimeServices->ResetSystem(EfiResetShutdown, EFI_SUCCESS, 0, NULL);
            }
            else if (mes_egales(ligne, L"exit"))
            {
                afficher(st, L"Exiting shell...\r\n");
                break;
            }
            else if (mes_egales(ligne, L""))
            {
            }
            else if (mes_egales(ligne, L"echo"))
            {
                afficher(st, L"Message : ");
                attend_message = 1;
            }
            else if (mes_egales(ligne, L"color"))
            {
                if (couleur == EFI_LIGHTGRAY)
                    couleur = EFI_YELLOW;
                else if (couleur == EFI_YELLOW)
                    couleur = EFI_LIGHTBLUE;
                else
                    couleur = EFI_LIGHTGRAY;
                st->ConOut->SetAttribute(st->ConOut, couleur);
            }
            else
            {
                afficher(st, L"Commande inconnue\r\n");
            }
            if (attend_message == 0)
                afficher_prompt(st, couleur);
            longueur = 0;
        }
        else if (key.UnicodeChar == L'\b')
        {
            if (longueur > 0)
            {
                longueur--;
                afficher(st, L"\b \b");
            }
        }
        else if (longueur < 127)
        {
            ligne[longueur] = key.UnicodeChar;
            longueur++;
            afficher(st, texte);
        }
    }
    return EFI_SUCCESS;
}