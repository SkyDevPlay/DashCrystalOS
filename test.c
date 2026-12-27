#include <stdio.h>

char *ecran = (char *)0xB8000;

void effacer_ecran(char *ecran, char couleur)
{
    for (int i = 0; i < 2000; i++)
    {
        *ecran = ' ';
        ecran++;
        *ecran = couleur;
        ecran++;
    }
}

void ecrire(char *ecran, const char *texte)
{
    while (*texte != '\0')
    {
        *ecran = *texte;
        ecran++;
        texte++;
    }
    *ecran = '\0';
}

void ecrire_couleur(char *ecran, const char *texte, char couleur)
{
    while (*texte != '\0')
    {
        *ecran = *texte;
        ecran++;
        *ecran = couleur;
        ecran++;
        texte++;
    }
}

void ecrire_a(char *ecran, const char *texte, char couleur,
              int ligne, int colonne)
{
    int numero_case = ligne * 80 + colonne;
    ecrire_couleur(ecran + numero_case*2, texte, couleur);
}

int main(void)
{
    char ecran[80];
    ecrire(ecran, "Crystal");
    printf("%s\n", ecran);
    char ecran2[160];
    ecrire_couleur(ecran2, "OS", 0x0F);
    printf("%c %d %c %d\n", ecran2[0], ecran2[1], ecran2[2], ecran2[3]);
    char ecran3[2000 * 2];
    effacer_ecran(ecran3, 0x0F);
    printf("[%c] %d\n", ecran3[0], ecran3[1]);
    printf("[%c] %d\n", ecran3[3998], ecran3[3999]);
    ecrire_a(ecran3, "OS", 0x0F, 1, 0);
    printf("%c%c\n", ecran3[160], ecran3[162]);
    return 0;
}
