#ifndef OCENA_H
#define OCENA_H

enum StatusCyfry
{
    NIETRAFIONA,
    ZLE_MIEJSCE,
    DOBRE_MIEJSCE
};

int ocenRuch(int kod[], int proba[], enum StatusCyfry statusy[]);

#endif