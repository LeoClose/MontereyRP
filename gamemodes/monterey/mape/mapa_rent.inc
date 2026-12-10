MapaRent()
{
    if (CreateDynamicObjectEx(4642, 517.12244, -1451.57507, 15.58277, 0.00000, 0.00000, 217.49991) == INVALID_OBJECT_ID
        || CreateDynamicObjectEx(4642, 1860.44067, -1367.06799, 14.20088, 0.00000, 0.00000, -90.11994) == INVALID_OBJECT_ID
        || CreateDynamicObjectEx(4642, 1495.52625, -1152.41956, 24.70350, 0.00000, 0.00000, 0.00000) == INVALID_OBJECT_ID)
        return print("[Rent] Stvaranje objekata nije uspjelo."), 0;
    if (!Kolizija_Dodaj(4642, 517.12244, -1451.57507, 15.58277, 0.00000, 0.00000, 217.49991)
        || !Kolizija_Dodaj(4642, 1860.44067, -1367.06799, 14.20088, 0.00000, 0.00000, -90.11994)
        || !Kolizija_Dodaj(4642, 1495.52625, -1152.41956, 24.70350, 0.00000, 0.00000, 0.00000))
        return print("[Rent] Stvaranje kolizije nije uspjelo."), 0;
    return 1;
}
