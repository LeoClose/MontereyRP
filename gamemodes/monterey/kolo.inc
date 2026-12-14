#define KOLO_SJEDALA    10
#define KOLO_KOTAC      18877
#define KOLO_POSTOLJE   18878
#define KOLO_KABINA     18879
#define KOLO_KORAK      6.0
#define KOLO_KORAK_S    2.0
#define KOLO_DOMET      700.0
#define KOLO_ZAKRET     -90.0

static const Float:gKoloSrediste[3] = { 389.7734, -2028.4688, 20.8 };
static const Float:gKoloKabine[KOLO_SJEDALA][3] = {
    { 0.0699, 0.0600, -11.7500 },
    { -6.9100, -0.0899, -9.5000 },
    { 11.1600, 0.0000, -3.6300 },
    { -11.1600, -0.0399, 3.6499 },
    { -6.9100, -0.0899, 9.4799 },
    { 0.0699, 0.0600, 11.7500 },
    { 6.9599, 0.0100, -9.5000 },
    { -11.1600, -0.0399, -3.6300 },
    { 11.1600, 0.0000, 3.6499 },
    { 7.0399, -0.0200, 9.3600 }
};
static gKoloKotac = -1, gKoloKabina[KOLO_SJEDALA], Float:gKoloKut, bool:gKoloParno;

KoloUkloni(playerid)
{
    RemoveBuildingForPlayer(playerid, 6298, 389.7734, -2028.4688, 19.8047, 0.25);
    RemoveBuildingForPlayer(playerid, 6463, 389.7734, -2028.4688, 19.8047, 0.25);
    RemoveBuildingForPlayer(playerid, 6461, 389.7734, -2028.5000, 20.1094, 0.25);
    RemoveBuildingForPlayer(playerid, 3752, 389.8800, -2028.5000, 20.5000, 15.0);
    RemoveBuildingForPlayer(playerid, 3751, 389.8800, -2028.5000, 20.5000, 15.0);
}

static KoloKabinaPoz(k, Float:kut, &Float:x, &Float:y, &Float:z)
{
    new Float:py = -gKoloKabine[k][0], Float:pz = gKoloKabine[k][2], Float:c = floatcos(kut, degrees), Float:s = floatsin(kut, degrees);
    x = gKoloSrediste[0] + gKoloKabine[k][1];
    y = gKoloSrediste[1] + py * c - pz * s;
    z = gKoloSrediste[2] + py * s + pz * c;
}

static KoloKorak()
{
    new Float:stari = gKoloKut, Float:novi = gKoloKut + KOLO_KORAK, Float:ry = floatfract(stari / 36.0) * 36.0;
    if (ry > 35.99) ry = 0.0;
    gKoloParno = !gKoloParno;
    if (ry == 0.0) Objekt_PostaviRot(gKoloKotac, 0.0, 0.0, KOLO_ZAKRET);
    Objekt_Pomakni(gKoloKotac, gKoloSrediste[0], gKoloSrediste[1], gKoloSrediste[2] + (gKoloParno ? 0.05 : 0.0), 0.05 / KOLO_KORAK_S, 0.0, ry + KOLO_KORAK, KOLO_ZAKRET);
    for (new k = 0; k < KOLO_SJEDALA; k++)
    {
        new Float:x0, Float:y0, Float:z0, Float:x, Float:y, Float:z;
        KoloKabinaPoz(k, stari, x0, y0, z0);
        KoloKabinaPoz(k, novi, x, y, z);
        Objekt_Pomakni(gKoloKabina[k], x, y, z, VectorSize(x - x0, y - y0, z - z0) / KOLO_KORAK_S);
    }
    gKoloKut = novi >= 360.0 ? novi - 360.0 : novi;
}

KoloStvori()
{
    Objekt_Stvori(KOLO_POSTOLJE, gKoloSrediste[0], gKoloSrediste[1], gKoloSrediste[2], 0.0, 0.0, KOLO_ZAKRET, 0, 0, -1, KOLO_DOMET, 1);
    gKoloKotac = Objekt_Stvori(KOLO_KOTAC, gKoloSrediste[0], gKoloSrediste[1], gKoloSrediste[2], 0.0, 0.0, KOLO_ZAKRET, 0, 0, -1, KOLO_DOMET, 1);
    for (new k = 0; k < KOLO_SJEDALA; k++)
    {
        new Float:x, Float:y, Float:z;
        KoloKabinaPoz(k, 0.0, x, y, z);
        gKoloKabina[k] = Objekt_Stvori(KOLO_KABINA, x, y, z, 0.0, 0.0, KOLO_ZAKRET, 0, 0, -1, KOLO_DOMET, 1);
    }
    gKoloKut = 0.0;
    KoloKorak();
}

bool:KoloPomaknut(objectid)
{
    if (gKoloKotac == -1) return false;
    if (objectid == gKoloKotac)
    {
        KoloKorak();
        return true;
    }
    for (new k = 0; k < KOLO_SJEDALA; k++) if (gKoloKabina[k] == objectid) return true;
    return false;
}
