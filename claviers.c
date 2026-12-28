#include "claviers.h"

CHAR16 vers_azerty(CHAR16 c)
{
    switch (c)
    {
        case L'q': return L'a';
        case L'a': return L'q';
        case L'w': return L'z';
        case L'z': return L'w';
        case L'Q': return L'A';
        case L'A': return L'Q';
        case L'W': return L'Z';
        case L'Z': return L'W';
        case L'm': return L',';
        case L'<': return L'.';
        case L',': return L'm';
        case L'>': return L';';
        default:   return c;
    }
}