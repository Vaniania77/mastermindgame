// Moduł generowania kodu
#include <stdlib.h>
#include <time.h>

void generujKod(int kod[])
{
    for(int i = 0; i < 4; i++)        //4 liczby do wygenerowania
    {
        kod[i] = rand() % 10;        //generuje liczbe pseudolosowa i podzielna przez 10 i zapisuje do tablicy kod
    }
}
