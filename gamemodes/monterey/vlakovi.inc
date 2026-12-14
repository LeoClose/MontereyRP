#define VLAK_BROJ           10
#define VLAK_PUTNICKI       538
#define VLAK_TERETNI        537
#define VLAK_SKIN           7
#define VLAK_START_MS       5000
#define VLAK_PAUZA_MS       30000
#define VLAK_PETLJA_MS      1232600

static const Float:gVlakStart[VLAK_BROJ][4] = {
    { 2780.98, 1738.52, 12.17, 90.0 },
    { 2764.78, 1012.81, 12.27, 90.0 },
    { 2056.71, -372.35, 66.46, 90.0 },
    { 1889.53, -1953.84, 15.10, 90.0 },
    { 793.75, -1347.72, -0.24, 90.0 },
    { -630.23, -1137.14, 45.30, 90.0 },
    { -1970.46, -411.41, 27.06, 90.0 },
    { -916.82, 1009.15, 35.93, 90.0 },
    { 726.41, 2329.72, 20.44, 90.0 },
    { 1714.57, 2653.68, 12.17, 90.0 }
};
static const gVlakOd[VLAK_BROJ] = { 0, 123200, 246500, 369700, 493000, 616300, 739500, 862800, 986000, 1109300 };

#define VLAK_RAMPA          968
#define VLAK_RAMPI          28
#define VLAK_RAMPA_DOMET    170.0
#define VLAK_RAMPA_S        4.0
#define VLAK_TRUBA_DALEKO   220.0
#define VLAK_TRUBA_BLIZU    60.0
#define VLAK_ISPRED         200.0
#define VLAK_ISPRED_SIRINA  5.0
#define VLAK_TRUBA_PAUZA    4

static const Float:gVlakRampe[VLAK_RAMPI][4] = {
    { -1987.91, -587.01, 26.24, 0.0 }, { -1976.45, -573.19, 26.24, 180.0 },
    { -1960.98, -246.59, 27.20, -7.1 }, { -1946.03, -233.48, 27.00, 179.5 },
    { -1960.66, -71.35, 27.01, -1.1 }, { -1938.84, -57.75, 27.00, 179.5 },
    { 733.99, 1844.23, 5.68, 0.0 }, { 746.22, 1854.69, 5.88, 180.0 },
    { 733.74, 1908.18, 5.75, 0.0 }, { 745.85, 1922.14, 5.83, 180.0 },
    { 1241.65, 2639.34, 11.22, -90.0 }, { 1252.96, 2629.03, 11.22, 90.0 },
    { 1581.70, 2639.34, 11.22, -90.0 }, { 1593.02, 2629.03, 11.22, 90.0 },
    { 1901.98, 2697.16, 11.22, -90.0 }, { 1913.30, 2691.18, 11.22, 90.0 },
    { 2081.68, 2697.16, 11.22, -90.0 }, { 2092.99, 2691.18, 11.22, 90.0 },
    { 2194.76, -1901.10, 14.10, 0.0 }, { 2206.48, -1887.88, 14.10, 180.0 },
    { 2260.41, -2094.36, 14.10, 225.0 }, { 2261.48, -2112.00, 14.10, 45.0 },
    { 2266.84, -2242.92, 14.10, -45.0 }, { 2284.48, -2241.85, 14.10, 135.0 },
    { 2380.62, 2699.27, 11.25, -90.0 }, { 2394.17, 2685.03, 11.25, 90.0 },
    { 2757.98, 907.60, 11.16, 0.0 }, { 2773.31, 920.84, 10.87, 180.0 }
};

static bool:gVlakAktivan[VLAK_BROJ], gVlakNpc[VLAK_BROJ], gVlakVozilo[VLAK_BROJ], gVlakEpoha;
static Float:gVlakZadnje[VLAK_BROJ][3], Float:gVlakRampaUdalj[VLAK_BROJ][VLAK_RAMPI / 2], gVlakTrubaDo[VLAK_BROJ];
static gVlakRampa[VLAK_RAMPI] = { -1, ... }, bool:gVlakRampaDolje[VLAK_RAMPI / 2], bool:gVlakRampaParno;

VlakUkloni(playerid)
{
    RemoveBuildingForPlayer(playerid, 1374, 0.0, 0.0, 0.0, 6000.0);
}

static VlakRampaPomakni(k, bool:dolje)
{
    gVlakRampaDolje[k] = dolje;
    gVlakRampaParno = !gVlakRampaParno;
    for (new j = k * 2; j < k * 2 + 2; j++)
        Objekt_Pomakni(gVlakRampa[j], gVlakRampe[j][0], gVlakRampe[j][1], gVlakRampe[j][2] + (gVlakRampaParno ? 0.01 : 0.0), 0.01 / VLAK_RAMPA_S, dolje ? -90.0 : 0.0, 0.0, gVlakRampe[j][3]);
}

static VlakTrubi(i, ms)
{
    new sad = gettime();
    if (sad < gVlakTrubaDo[i]) return;
    gVlakTrubaDo[i] = sad + VLAK_TRUBA_PAUZA;
    Lik_Trubi(gVlakNpc[i], ms);
}

VlakTick()
{
    new bool:dolje[VLAK_RAMPI / 2];
    for (new i = 0; i < VLAK_BROJ; i++)
    {
        if (!gVlakAktivan[i]) continue;
        new Float:x, Float:y, Float:z;
        if (!Lik_Pozicija(gVlakNpc[i], x, y, z)) continue;
        new Float:dx = x - gVlakZadnje[i][0], Float:dy = y - gVlakZadnje[i][1], Float:put = VectorSize(dx, dy, 0.0);
        gVlakZadnje[i][0] = x;
        gVlakZadnje[i][1] = y;
        gVlakZadnje[i][2] = z;
        for (new k = 0; k < VLAK_RAMPI / 2; k++)
        {
            new Float:d = VectorSize(x - (gVlakRampe[k * 2][0] + gVlakRampe[k * 2 + 1][0]) / 2.0, y - (gVlakRampe[k * 2][1] + gVlakRampe[k * 2 + 1][1]) / 2.0, 0.0);
            if (d < VLAK_RAMPA_DOMET) dolje[k] = true;
            new Float:prije = gVlakRampaUdalj[i][k];
            gVlakRampaUdalj[i][k] = d;
            if (d >= prije || put < 1.0) continue;
            if (d < VLAK_TRUBA_DALEKO && prije >= VLAK_TRUBA_DALEKO) VlakTrubi(i, 2500);
            else if (d < VLAK_TRUBA_BLIZU && prije >= VLAK_TRUBA_BLIZU) VlakTrubi(i, 1500);
        }
        if (put < 1.0) continue;
        dx /= put;
        dy /= put;
        for (new p = 0, pz = gIgracZadnji; p <= pz; p++)
        {
            if (!IsPlayerConnected(p) || IsPlayerNPC(p)) continue;
            new Float:px, Float:py, Float:pz2;
            GetPlayerPos(p, px, py, pz2);
            new Float:ex = px - x, Float:ey = py - y, Float:napr = ex * dx + ey * dy;
            if (napr <= 0.0 || napr > VLAK_ISPRED || floatabs(pz2 - z) > 6.0 || floatabs(ex * dy - ey * dx) > VLAK_ISPRED_SIRINA) continue;
            VlakTrubi(i, 1500);
            break;
        }
    }
    for (new k = 0; k < VLAK_RAMPI / 2; k++) if (dolje[k] != gVlakRampaDolje[k]) VlakRampaPomakni(k, dolje[k]);
}

InitVlakovi()
{
    gVlakEpoha = GetTickCount();
    for (new j = 0; j < VLAK_RAMPI; j++) gVlakRampa[j] = Objekt_Stvori(VLAK_RAMPA, gVlakRampe[j][0], gVlakRampe[j][1], gVlakRampe[j][2], 0.0, 0.0, gVlakRampe[j][3], 0, 0, -1, 300.0, 1);
    for (new i = 0; i < VLAK_BROJ; i++) for (new k = 0; k < VLAK_RAMPI / 2; k++) gVlakRampaUdalj[i][k] = 99999.0;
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
