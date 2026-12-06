int ocenRuch(int kod[], int proba[], enum StatusCyfry statusy[])
{
    int trafienia = 0;
    int wykorzystane[4] = {0};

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