#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#include "silnik.h"
#include "ocena.h"

static WORD kolorDlaStatusu(enum StatusCyfry status)
{
    switch(status)
    {
        case DOBRE_MIEJSCE:   #prawidlowa cyfra i wlasciwa pozycja
            return FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        case ZLE_MIEJSCE:   #prawidlowa cyfra i niewlasciwe miejsce
            return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        case NIETRAFIONA:   #nieprawidlowa cyfra
        default:
            return FOREGROUND_RED | FOREGROUND_INTENSITY;
    }
}

int main()
{
    srand(time(NULL));

    int kod[4];
    int proba[4];
    int trafienia;
    enum StatusCyfry statusy[4];
    HANDLE konsola = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO informacjeKonsoli;

    if(!GetConsoleScreenBufferInfo(konsola, &informacjeKonsoli))
    {
        fprintf(stderr, "Nie mozna odczytac ustawien konsoli.\n");
        return 1;
    }

    generujKod(kod);

    do
    {
        printf("Podaj 4 cyfry: ");

        for(int i = 0; i < 4; i++)
        {
            scanf("%d", &proba[i]);
        }

        trafienia = ocenRuch(kod, proba, statusy);

        printf("Twoja proba: ");
        for(int i = 0; i < 4; i++)
        {
            if(!SetConsoleTextAttribute(konsola, kolorDlaStatusu(statusy[i])))
            {
                SetConsoleTextAttribute(konsola, informacjeKonsoli.wAttributes);
                fprintf(stderr, "Nie mozna ustawic koloru tekstu.\n");
                return 1;
            }

            printf("%d", proba[i]);

            if(!SetConsoleTextAttribute(konsola, informacjeKonsoli.wAttributes))
            {
                fprintf(stderr, "Nie mozna przywrocic koloru tekstu.\n");
                return 1;
            }

            if(i < 3)
            {
                printf(" ");
            }
        }
        printf("\n");
        printf("Trafione pozycje: %d\n", trafienia);

    } while(trafienia != 4);

    printf("Wygrana!\n");

    return 0;
}
