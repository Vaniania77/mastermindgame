int ocenRuch(int kod[], int proba[], enum StatusCyfry statusy[])        //przyjmuje 3 tablice i zwraca liczbe prawidlowych pozycji
{
    int trafienia = 0;                   //licznik prawidlowo odgadnietych pozycji
    int wykorzystane[4] = {0};            //tablice iformujaca, ktore cyfru zostaly dopasowane

    //sprawdzanie wlasciwych pozycji
    for(int i = 0; i < 4; i++)
    {
        if(kod[i] == proba[i])
        {
            trafienia++;
            statusy[i] = DOBRE_MIEJSCE;
            wykorzystane[i] = 1;
        }
        else
        {
            statusy[i] = NIETRAFIONA;
        }
    }

    //sprawdzanie zlych pozycji
    for(int i = 0; i < 4; i++)
    {
        if(statusy[i] == DOBRE_MIEJSCE)
        {
            continue;
        }

        for(int j = 0; j < 4; j++)
        {
            if(!wykorzystane[j] && proba[i] == kod[j])
            {
                statusy[i] = ZLE_MIEJSCE;
                wykorzystane[j] = 1;
                break;
            }
        }
    }

    return trafienia;
}
