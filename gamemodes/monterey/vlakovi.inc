#define VLAK_BROJ           10
#define VLAK_PUTNICKI       538
#define VLAK_TERETNI        537
#define VLAK_SKIN           7
#define VLAK_START_MS       5000
#define VLAK_PAUZA_MS       30000
#define VLAK_PETLJA_MS      1232600

static const Float:gVlakStart[VLAK_BROJ][4] = {
    { 2780.98, 1738.52, 12.17, 270.0 },
    { 2764.78, 1012.81, 12.27, 270.0 },
    { 2056.71, -372.35, 66.46, 270.0 },
    { 1889.53, -1953.84, 15.10, 270.0 },
    { 793.75, -1347.72, -0.24, 270.0 },
    { -630.23, -1137.14, 45.30, 270.0 },
    { -1970.46, -411.41, 27.06, 270.0 },
    { -916.82, 1009.15, 35.93, 270.0 },
    { 726.41, 2329.72, 20.44, 270.0 },
    { 1714.57, 2653.68, 12.17, 270.0 }
};
static const gVlakOd[VLAK_BROJ] = { 0, 123200, 246500, 369700, 493000, 616300, 739500, 862800, 986000, 1109300 };

#define VLAK_RAMPA          968
#define VLAK_RAMPA_POSTOLJE 966
#define VLAK_SVJETLO        1373
#define VLAK_RAMPA_S        2.5
#define VLAK_PRILAZ         200.0
#define VLAK_NA_PRIJELAZU   25.0
#define VLAK_PROSAO         100.0
#define VLAK_ZVONO_S        3
#define VLAK_TRUBA_DALEKO   220.0
#define VLAK_TRUBA_BLIZU    60.0
#define VLAK_ISPRED         200.0
#define VLAK_ISPRED_SIRINA  5.0
#define VLAK_TRUBA_PAUZA    4

static const Float:gVlakPrijelaz[][3] = {
    { -1982.18, -580.10, 26.24 },
    { -1953.51, -240.03, 27.10 },
    { -1949.75, -64.55, 27.01 },
    { 740.11, 1849.46, 5.78 },
    { 739.80, 1915.16, 5.79 },
    { 1247.31, 2634.19, 11.22 },
    { 1587.36, 2634.19, 11.22 },
    { 1907.64, 2694.17, 11.22 },
    { 2087.34, 2694.17, 11.22 },
    { 2200.62, -1894.49, 14.10 },
    { 2260.94, -2103.18, 14.10 },
    { 2275.66, -2242.39, 14.10 },
    { 2387.39, 2692.15, 11.25 },
    { 2765.64, 914.22, 11.02 },
    { 2202.92, -1732.25, 12.38 },
    { 2288.95, -1149.50, 25.75 },
    { -823.68, 1076.94, 33.40 },
    { 2215.03, -1647.70, 14.25 },
    { 2284.90, -1384.00, 23.00 },
    { 2273.23, -1483.88, 21.50 },
    { 1961.62, -1953.84, 12.75 }
};
static const Float:gVlakRampe[][4] = {
    { -1987.91, -587.01, 26.24, 90.0 },
    { -1976.45, -573.19, 26.24, 270.0 },
    { -1960.98, -246.59, 27.20, 82.9 },
    { -1946.03, -233.48, 27.00, 269.5 },
    { -1960.66, -71.35, 27.01, 88.9 },
    { -1938.84, -57.75, 27.00, 269.5 },
    { 733.99, 1844.23, 5.68, 90.0 },
    { 746.22, 1854.69, 5.88, 270.0 },
    { 733.74, 1908.18, 5.75, 90.0 },
    { 745.85, 1922.14, 5.83, 270.0 },
    { 1241.65, 2639.34, 11.22, 0.0 },
    { 1252.96, 2629.03, 11.22, 180.0 },
    { 1581.70, 2639.34, 11.22, 0.0 },
    { 1593.02, 2629.03, 11.22, 180.0 },
    { 1901.98, 2697.16, 11.22, 0.0 },
    { 1913.30, 2691.18, 11.22, 180.0 },
    { 2081.68, 2697.16, 11.22, 0.0 },
    { 2092.99, 2691.18, 11.22, 180.0 },
    { 2194.76, -1901.10, 14.10, 90.0 },
    { 2206.48, -1887.88, 14.10, 270.0 },
    { 2260.41, -2094.36, 14.10, 315.0 },
    { 2261.48, -2112.00, 14.10, 135.0 },
    { 2266.84, -2242.92, 14.10, 45.0 },
    { 2284.48, -2241.85, 14.10, 225.0 },
    { 2380.62, 2699.27, 11.25, 0.0 },
    { 2394.17, 2685.03, 11.25, 180.0 },
    { 2757.98, 907.60, 11.16, 90.0 },
    { 2773.31, 920.84, 10.87, 270.0 },
    { 2208.92, -1727.25, 13.32, -90.0 },
    { 2196.92, -1737.25, 13.32, 90.0 },
    { 2294.95, -1144.50, 26.70, -90.0 },
    { 2282.95, -1154.50, 26.70, 90.0 },
    { -816.10, 1075.06, 34.35, -143.7 },
    { -831.26, 1078.81, 34.35, 36.3 },
    { 2222.14, -1644.48, 15.20, -105.5 },
    { 2207.91, -1650.92, 15.20, 74.5 },
    { 2290.90, -1379.00, 23.95, -90.0 },
    { 2278.90, -1389.00, 23.95, 90.0 },
    { 2279.37, -1478.88, 22.45, -90.0 },
    { 2267.09, -1488.88, 22.45, 90.0 },
    { 1956.62, -1947.83, 13.70, -0.0 },
    { 1966.62, -1959.84, 13.70, 180.0 }
};
static const Float:gVlakSvjetla[][4] = {
    { 2209.58, -1728.84, 14.54, -180.0 },
    { 2196.26, -1735.66, 14.54, 0.0 },
    { 2295.61, -1146.09, 27.91, -180.0 },
    { 2282.29, -1152.91, 27.91, 0.0 },
    { -816.99, 1073.59, 35.56, -233.7 },
    { -830.37, 1080.29, 35.56, -53.7 },
    { 2222.36, -1646.19, 16.41, -195.5 },
    { 2207.70, -1649.21, 16.41, -15.5 },
    { 2291.56, -1380.59, 25.16, -180.0 },
    { 2278.24, -1387.41, 25.16, 0.0 },
    { 2280.03, -1480.46, 23.66, -180.0 },
    { 2266.43, -1487.29, 23.66, 0.0 },
    { 1958.21, -1947.17, 14.91, -90.0 },
    { 1965.04, -1960.50, 14.91, 90.0 }
};

static bool:gVlakAktivan[VLAK_BROJ], gVlakNpc[VLAK_BROJ], gVlakVozilo[VLAK_BROJ], gVlakEpoha;
static Float:gVlakZadnje[VLAK_BROJ][3], Float:gVlakUdalj[VLAK_BROJ][sizeof gVlakPrijelaz], gVlakTrubaDo[VLAK_BROJ];
static gVlakRampa[sizeof gVlakRampe] = { -1, ... }, bool:gVlakSpusteno[sizeof gVlakPrijelaz], gVlakZvono[sizeof gVlakPrijelaz];

VlakUkloni(playerid)
{
    RemoveBuildingForPlayer(playerid, 1374, 0.0, 0.0, 0.0, 6000.0);
}

static VlakRampaPomakni(k, bool:dolje)
{
    gVlakSpusteno[k] = dolje;
    for (new j = k * 2; j < k * 2 + 2; j++)
        ObjektPomakni(gVlakRampa[j], gVlakRampe[j][0], gVlakRampe[j][1], gVlakRampe[j][2], 0.0, dolje ? 90.0 : 5.0, gVlakRampe[j][3], VLAK_RAMPA_S);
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
    new bool:dolje[sizeof gVlakPrijelaz];
    for (new i = 0; i < VLAK_BROJ; i++)
    {
        if (!gVlakAktivan[i]) continue;
        new Float:x, Float:y, Float:z;
        if (!Lik_Pozicija(gVlakNpc[i], x, y, z)) continue;
        new Float:dx = x - gVlakZadnje[i][0], Float:dy = y - gVlakZadnje[i][1], Float:put = VectorSize(dx, dy, 0.0);
        gVlakZadnje[i][0] = x;
        gVlakZadnje[i][1] = y;
        gVlakZadnje[i][2] = z;
        for (new k = 0; k < sizeof gVlakPrijelaz; k++)
        {
            new Float:d = VectorSize(x - gVlakPrijelaz[k][0], y - gVlakPrijelaz[k][1], 0.0), Float:prije = gVlakUdalj[i][k];
            gVlakUdalj[i][k] = d;
            new bool:prilazi = d < prije - 0.5;
            if (d < VLAK_NA_PRIJELAZU || (prilazi && d < VLAK_PRILAZ) || (!prilazi && put >= 1.0 && d < VLAK_PROSAO && gVlakSpusteno[k])) dolje[k] = true;
            if (!prilazi || put < 1.0) continue;
            if (d < VLAK_TRUBA_DALEKO && prije >= VLAK_TRUBA_DALEKO) VlakTrubi(i, 2500);
            else if (d < VLAK_TRUBA_BLIZU && prije >= VLAK_TRUBA_BLIZU) VlakTrubi(i, 1500);
        }
        if (put < 1.0) continue;
        dx /= put;
        dy /= put;
        for (new p = 0, zadnji = gIgracZadnji; p <= zadnji; p++)
        {
            if (!IsPlayerConnected(p) || IsPlayerNPC(p)) continue;
            new Float:px, Float:py, Float:pz;
            GetPlayerPos(p, px, py, pz);
            new Float:ex = px - x, Float:ey = py - y, Float:napr = ex * dx + ey * dy;
            if (napr <= 0.0 || napr > VLAK_ISPRED || floatabs(pz - z) > 6.0 || floatabs(ex * dy - ey * dx) > VLAK_ISPRED_SIRINA) continue;
            VlakTrubi(i, 1500);
            break;
        }
    }
    for (new k = 0; k < sizeof gVlakPrijelaz; k++)
    {
        if (dolje[k] != gVlakSpusteno[k]) VlakRampaPomakni(k, dolje[k]);
        if (!dolje[k])
        {
            gVlakZvono[k] = 0;
            continue;
        }
        if (gVlakZvono[k]++ % VLAK_ZVONO_S == 0) ZvukTocka(gVlakPrijelaz[k][0], gVlakPrijelaz[k][1], gVlakPrijelaz[k][2], 0, 0, "rampa_zvono", 70.0);
    }
}

InitVlakovi()
{
    gVlakEpoha = GetTickCount();
    for (new j = 0; j < sizeof gVlakRampe; j++)
    {
        gVlakRampa[j] = Objekt_Stvori(VLAK_RAMPA, gVlakRampe[j][0], gVlakRampe[j][1], gVlakRampe[j][2], 0.0, 5.0, gVlakRampe[j][3], 0, 0, -1, 300.0, 1);
        Objekt_Stvori(VLAK_RAMPA_POSTOLJE, gVlakRampe[j][0], gVlakRampe[j][1], gVlakRampe[j][2] - 0.86, 0.0, 0.0, gVlakRampe[j][3] - 180.0, 0, 0, -1, 300.0);
    }
    for (new j = 0; j < sizeof gVlakSvjetla; j++) Objekt_Stvori(VLAK_SVJETLO, gVlakSvjetla[j][0], gVlakSvjetla[j][1], gVlakSvjetla[j][2], 0.0, 0.0, gVlakSvjetla[j][3], 0, 0, -1, 300.0);
    for (new i = 0; i < VLAK_BROJ; i++) for (new k = 0; k < sizeof gVlakPrijelaz; k++) gVlakUdalj[i][k] = 99999.0;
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
