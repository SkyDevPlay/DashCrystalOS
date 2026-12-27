#include <efi.h>

EFI_STATUS efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *st)
{
    st->ConOut->OutputString(st->ConOut, L"Loading...");

    while (1) { }
}
