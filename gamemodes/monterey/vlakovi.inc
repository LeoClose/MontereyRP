#define VLAK_BROJ           10
#define VLAK_PUTNICKI       538
#define VLAK_TERETNI        537
#define VLAK_SKIN           7
#define VLAK_START_MS       5000
#define VLAK_PAUZA_MS       30000
#define VLAK_PETLJA_MS      1232600

static const Float:gVlakStart[VLAK_BROJ][4] = {
    { 2780.98, 1738.52, 12.17, 180.0 },
    { 2764.78, 1012.81, 12.27, 180.0 },
    { 2056.71, -372.35, 66.46, 116.9 },
    { 1889.53, -1953.84, 15.10, 90.0 },
    { 793.75, -1347.72, -0.24, 47.8 },
    { -630.23, -1137.14, 45.30, 61.8 },
    { -1970.46, -411.41, 27.06, 354.1 },
    { -916.82, 1009.15, 35.93, 306.1 },
    { 726.41, 2329.72, 20.44, 2.9 },
    { 1714.57, 2653.68, 12.17, 288.4 }
};
static const gVlakOd[VLAK_BROJ] = { 0, 123200, 246500, 369700, 493000, 616300, 739500, 862800, 986000, 1109300 };

static bool:gVlakAktivan[VLAK_BROJ], gVlakNpc[VLAK_BROJ], gVlakVozilo[VLAK_BROJ], gVlakEpoha;

InitVlakovi()
{
    gVlakEpoha = GetTickCount();
    for (new i = 0; i < VLAK_BROJ; i++)
    {
        gVlakVozilo[i] = AddStaticVehicle(i % 2 ? VLAK_TERETNI : VLAK_PUTNICKI, gVlakStart[i][0], gVlakStart[i][1], gVlakStart[i][2], gVlakStart[i][3], -1, -1);
        SetTimerEx("VlakStvori", VLAK_START_MS + i * 300, false, "i", i);
    }
}

forward VlakStvori(i);
public VlakStvori(i)
{
    new lik = INVALID_LIK, Float:x, Float:y, Float:z;
    if (gVlakVozilo[i] != INVALID_VEHICLE_ID)
    {
        GetVehiclePos(gVlakVozilo[i], x, y, z);
        lik = Lik_Stvori(VLAK_SKIN, x, y, z);
    }
    if (lik == INVALID_LIK)
    {
        SetTimerEx("VlakStvori", VLAK_PAUZA_MS, false, "i", i);
        return;
    }
    gVlakNpc[i] = lik;
    gVlakAktivan[i] = true;
    Lik_Neranjiv(lik, true);
    Lik_UVozilo(lik, gVlakVozilo[i], 0);
    SetTimerEx("VlakVozi", 1000, false, "i", i);
}

forward VlakVozi(i);
public VlakVozi(i)
{
    if (gVlakAktivan[i]) Lik_Snimka(gVlakNpc[i], "vlak_petlja", (gVlakOd[i] + (GetTickCount() - gVlakEpoha) % VLAK_PETLJA_MS) % VLAK_PETLJA_MS);
}

VlakPlaybackEnd(lik)
{
    for (new i = 0; i < VLAK_BROJ; i++)
    {
        if (!gVlakAktivan[i] || gVlakNpc[i] != lik) continue;
        VlakVozi(i);
        return 1;
    }
    return 0;
}

static bool:JeVlak(vehicleid)
{
    switch (GetVehicleModel(vehicleid))
    {
        case VLAK_PUTNICKI, VLAK_TERETNI, 569, 570: return true;
    }
    return false;
}

VlakEnter(playerid, vehicleid)
{
    if (IsPlayerNPC(playerid) || !JeVlak(vehicleid)) return 0;
    ClearAnimations(playerid);
    return 1;
}

VlakStateChange(playerid, PLAYER_STATE:newstate)
{
    if (IsPlayerNPC(playerid) || (newstate != PLAYER_STATE_DRIVER && newstate != PLAYER_STATE_PASSENGER)) return;
    if (JeVlak(GetPlayerVehicleID(playerid))) RemovePlayerFromVehicle(playerid);
}
