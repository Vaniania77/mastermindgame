// Moduł generowania kodu
#include <stdlib.h>
#include <time.h>

void generujKod(int kod[])
{
    for(int i = 0; i < 4; i++)
    {
        kod[i] = rand() % 10;
    }
}