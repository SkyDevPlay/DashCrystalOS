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

EFI_STATUS efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *st)
{
    st->ConOut->ClearScreen(st->ConOut);
    st->ConOut->OutputString(st->ConOut, L"Loading DASH_CRYSTAL OS...\r\n");
    st->ConOut->OutputString(st->ConOut, L"Init typ1 of shell v2.1\r\n");
    st->ConOut->OutputString(st->ConOut, L"Launching rea_code\r\n");
    
    CHAR16 ligne[128];
    int longueur = 0;
    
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
    st->ConOut->OutputString(st->ConOut, ligne);
    st->ConOut->OutputString(st->ConOut, L"\n");
    longueur = 0;
}
else if (longueur < 127){
    ligne[longueur] = key.UnicodeChar;
    longueur++;
    st->ConOut->OutputString(st->ConOut, texte);
}
}
}
