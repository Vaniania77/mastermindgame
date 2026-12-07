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
        case DOBRE_MIEJSCE:   //prawidlowa cyfra i wlasciwa pozycja
            return FOREGROUND_GREEN | FOREGROUND_INTENSITY;   //zielony
        case ZLE_MIEJSCE:   //prawidlowa cyfra i niewlasciwe miejsce
            return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;   //zolty
        case NIETRAFIONA:   //nieprawidlowa cyfra
        default:
            return FOREGROUND_RED | FOREGROUND_INTENSITY;   //czerwony
    }
}

int main()
{
    srand(time(NULL));   //inicjalizacja generatora liczb pseudolosowych

    int kod[4];          //czterocyfrowy kod wygenerowany przez komputer
    int proba[4];          //cztrey cyfry wpisane przez uzytkownika
    int trafienia;           //liczba cyfr na prawidlowych pozycjach
    enum StatusCyfry statusy[4];             //informacja o statusie kazdej liczby
    HANDLE konsola = GetStdHandle(STD_OUTPUT_HANDLE);             //obsluga konsoli Windows
    CONSOLE_SCREEN_BUFFER_INFO informacjeKonsoli;

    if(!GetConsoleScreenBufferInfo(konsola, &informacjeKonsoli))
    {
        fprintf(stderr, "Nie mozna odczytac ustawien konsoli.\n");        //wyswietla komunikat przy niepowodzeniu
        return 1;
    }

    generujKod(kod);       //generuje czteroelementowa tabilce z losowymi cyframi

    do
    {
        printf("Podaj 4 cyfry: ");

        for(int i = 0; i < 4; i++)           //pobiera 4 razy po 1 cyfrze
        {
            scanf("%d", &proba[i]);         //zapsianie liczby do odpowiedniej komorki
        }

        trafienia = ocenRuch(kod, proba, statusy);         //zwraca liczbę cyfr na trafionych pozycjach

        printf("Twoja proba: ");

        //wyswietlanie kolorowych cyfr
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
                printf(" ");         //spacja pomiedzy cyframi
            }
        }
        printf("\n");
        printf("Trafione pozycje: %d\n", trafienia);

    } while(trafienia != 4);        //gra trwa az zgdnie sie wszystkie pozycje

    printf("Wygrana!\n");

    return 0;
}
