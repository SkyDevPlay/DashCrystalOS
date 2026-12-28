#include "fichiers.h"
#include "affichage.h"

void lister_fichiers(EFI_HANDLE image, EFI_SYSTEM_TABLE *st)
{
    EFI_GUID guid_image = LOADED_IMAGE_PROTOCOL;
    EFI_GUID guid_fs = SIMPLE_FILE_SYSTEM_PROTOCOL;
    EFI_LOADED_IMAGE *moi;
    EFI_FILE_IO_INTERFACE *fs;
    EFI_FILE_HANDLE racine;

    if (st->BootServices->HandleProtocol(image, &guid_image, (void **)&moi) != EFI_SUCCESS)
        return;

    if (st->BootServices->HandleProtocol(moi->DeviceHandle, &guid_fs, (void **)&fs) != EFI_SUCCESS)
        return;

    if (fs->OpenVolume(fs, &racine) != EFI_SUCCESS)
        return;

    UINT64 tampon[64];
    while (1)
    {
        UINTN taille = sizeof(tampon);
        if (racine->Read(racine, &taille, tampon) != EFI_SUCCESS)
            break;
        if (taille == 0)
            break;

        EFI_FILE_INFO *info = (EFI_FILE_INFO *)tampon;
        afficher(st, info->FileName);
        afficher(st, L"\r\n");
    }
    racine->Close(racine);
}