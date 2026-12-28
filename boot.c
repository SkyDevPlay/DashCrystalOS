#include <efi.h>

int mes_egales(const CHAR16 *a, const CHAR16 *b) {
    while (*a == *b)
        {
            if (*a == '\0')
                return 1;

            a++;
            b++;
        }

    return 0;
}

void afficher(EFI_SYSTEM_TABLE *st, CHAR16 *texte)
{
    st->ConOut->OutputString(st->ConOut, texte);
}

void afficher_prompt(EFI_SYSTEM_TABLE *st, int couleur)
{
    st->ConOut->SetAttribute(st->ConOut, EFI_CYAN);
    st->ConOut->OutputString(st->ConOut, L"crystal> ");
    st->ConOut->SetAttribute(st->ConOut, couleur);
}

EFI_STATUS efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *st)
{
    st->BootServices->SetWatchdogTimer(0, 0, 0, NULL);
    st->ConOut->ClearScreen(st->ConOut);
    st->ConOut->OutputString(st->ConOut, L"Loading DASH_CRYSTAL OS...\r\n");
    st->ConOut->OutputString(st->ConOut, L"Init typ1 of shell v2.1\r\n");
    st->ConOut->OutputString(st->ConOut, L"Launching rea_code\r\n");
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

    CHAR16 texte[2];
    texte[0] = key.UnicodeChar;
    texte[1] = L'\0';
    if (key.UnicodeChar == L'\r')
{
    ligne[longueur] = L'\0';
    st->ConOut->OutputString(st->ConOut, L"\r\n");
    if (attend_message == 1)
    {
        st->ConOut->OutputString(st->ConOut, ligne);
        st->ConOut->OutputString(st->ConOut, L"\r\n");
        attend_message = 0;
    }
    else if (mes_egales(ligne, L"help"))
{
    st->ConOut->OutputString(st->ConOut, L"Commandes disponibles :\r\n");
    st->ConOut->OutputString(st->ConOut, L"_______________________________________\r\n");
    st->ConOut->OutputString(st->ConOut, L"| help - Affiche toutes les commandes |\r\n");
    st->ConOut->OutputString(st->ConOut, L"| clear - Efface l'ecran              |\r\n");
    st->ConOut->OutputString(st->ConOut, L"| echo - Ecrit un message textuel     |\r\n");        
    st->ConOut->OutputString(st->ConOut, L"| exit - Quitte le shell              |\r\n");
    st->ConOut->OutputString(st->ConOut, L"| color - Change la couleur du texte  |\r\n");
    st->ConOut->OutputString(st->ConOut, L"_______________________________________\r\n");
}
else if (mes_egales(ligne, L"clear"))
{
    st->ConOut->ClearScreen(st->ConOut);
}
else if (mes_egales(ligne, L"exit"))
{
    st->ConOut->OutputString(st->ConOut, L"Exiting shell...\r\n");
    break;
}
else if (mes_egales(ligne, L""))
{
}
else if (mes_egales(ligne, L"echo"))
{
    st->ConOut->OutputString(st->ConOut, L"Message : ");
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
    st->ConOut->OutputString(st->ConOut, L"Commande inconnue\r\n");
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
        st->ConOut->OutputString(st->ConOut, L"\b \b");
    }
}
else if (longueur < 127){
    ligne[longueur] = key.UnicodeChar;
    longueur++;
    st->ConOut->OutputString(st->ConOut, texte);
}
}
return EFI_SUCCESS;
}