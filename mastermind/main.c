#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "silnik.h"
#include "ocena.h"

int main()
{
    srand(time(NULL));

    int kod[4];
    int proba[4];
    int trafienia;

    generujKod(kod);

    do
    {
        printf("Podaj 4 cyfry: ");

        for(int i = 0; i < 4; i++)
        {
            scanf("%d", &proba[i]);
        }

        trafienia = ocenRuch(kod, proba);

        printf("Trafione pozycje: %d\n", trafienia);

    } while(trafienia != 4);

    printf("Wygrana!\n");

    return 0;
}