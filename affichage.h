#pragma once
#include <efi.h>

void afficher(EFI_SYSTEM_TABLE *st, CHAR16 *texte);
void afficher_prompt(EFI_SYSTEM_TABLE *st, int couleur);
void afficher_aide(EFI_SYSTEM_TABLE *st, int couleur);