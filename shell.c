#include <stdio.h>

int ma_longueur(const char *s)
{
    const char *debut = s;

    while (*s != '\0')
    {
        s++;
    }

    return s - debut;
}

int mes_egales(const char *a, const char *b) {
    while (*a == *b)
        {
            if (*a == '\0')
                return 1;

            a++;
            b++;
        }

    return 0;
}

int commence_par(const char *ligne, const char *prefixe){
    while (*prefixe != '\0'){
        if (*ligne != *prefixe)
            return 0;
        ligne++;
        prefixe++;
    }
    return 1;
}

int main(void)
{
    char ligne[128];

while (1)
{
    printf("> ");
    if (fgets(ligne, sizeof(ligne), stdin) == NULL)
        break;
    ligne[ma_longueur(ligne) - 1] = '\0';   // enlève le '\n'

    if (mes_egales(ligne, "exit"))
        break;
    else if (commence_par(ligne, "echo "))
        printf("%s\n", ligne + 5);
    else if (mes_egales(ligne, "help")){
        printf("_______________________________________\n");
        printf("| help - Affiche toutes les commandes |\n");
        printf("| echo - Ecrit un message textuel     |\n");
        printf("| exit - Quitte le shell              |\n");
        printf("_______________________________________\n");
    }
    else if (mes_egales(ligne, ""));
    else if (mes_egales(ligne, "echo"))
        printf("\n");
    else
        printf("Commande inconnue.\n");

    
}
    return 0;
}