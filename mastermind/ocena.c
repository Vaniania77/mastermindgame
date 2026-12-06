int ocenRuch(int kod[], int proba[])
{
    int trafienia = 0;

    for(int i = 0; i < 4; i++)
    {
        if(kod[i] == proba[i])
        {
            trafienia++;
        }
    }

    return trafienia;
}