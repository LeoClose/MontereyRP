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
#define VLAK_RAMPA_S        2.5
#define VLAK_STUP           19089
#define VLAK_ZNAK           19477
#define VLAK_LAMPA          19478
#define VLAK_ZARULJA        19282
#define VLAK_TREPTAJ_MS     500
#define VLAK_SKRIVENO       60.0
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
    { -1988.15, -585.41, 26.24, 90.0 },
    { -1976.21, -574.78, 26.24, 270.0 },
    { -1960.67, -244.35, 27.20, 82.9 },
    { -1946.02, -235.72, 27.00, 269.5 },
    { -1960.57, -69.12, 27.01, 88.9 },
    { -1938.83, -60.00, 27.00, 269.5 },
    { 733.76, 1845.83, 5.68, 90.0 },
    { 746.46, 1853.09, 5.88, 270.0 },
    { 733.51, 1909.77, 5.75, 90.0 },
    { 746.09, 1920.55, 5.83, 270.0 },
    { 1243.24, 2639.57, 11.22, 0.0 },
    { 1251.37, 2628.80, 11.22, 180.0 },
    { 1583.30, 2639.57, 11.22, 0.0 },
    { 1591.42, 2628.80, 11.22, 180.0 },
    { 1903.58, 2697.39, 11.22, 0.0 },
    { 1911.70, 2690.94, 11.22, 180.0 },
    { 2083.27, 2697.39, 11.22, 0.0 },
    { 2091.40, 2690.94, 11.22, 180.0 },
    { 2194.52, -1899.51, 14.10, 90.0 },
    { 2206.71, -1889.47, 14.10, 270.0 },
    { 2261.70, -2095.32, 14.10, 315.0 },
    { 2260.19, -2111.04, 14.10, 135.0 },
    { 2267.80, -2241.63, 14.10, 45.0 },
    { 2283.51, -2243.15, 14.10, 225.0 },
    { 2382.21, 2699.51, 11.25, 0.0 },
    { 2392.58, 2684.80, 11.25, 180.0 },
    { 2757.75, 909.20, 11.16, 90.0 },
    { 2773.55, 919.25, 10.87, 270.0 },
    { 2209.16, -1729.34, 13.32, -90.0 },
    { 2196.68, -1735.16, 13.32, 90.0 },
    { 2295.19, -1146.59, 26.70, -90.0 },
    { 2282.71, -1152.41, 26.70, 90.0 },
    { -817.64, 1073.63, 34.35, -143.7 },
    { -829.72, 1080.25, 34.35, 36.3 },
    { 2221.82, -1646.56, 15.20, -105.5 },
    { 2208.24, -1648.84, 15.20, 74.5 },
    { 2291.14, -1381.09, 23.95, -90.0 },
    { 2278.66, -1386.91, 23.95, 90.0 },
    { 2279.61, -1480.96, 22.45, -90.0 },
    { 2266.85, -1486.79, 22.45, 90.0 },
    { 1958.71, -1947.59, 13.70, -0.0 },
    { 1964.54, -1960.08, 13.70, 180.0 }
};
static const Float:gVlakSvjetla[][5] = {
    { 2209.58, -1729.34, 14.54, -180.0, 14.0 },
    { 2196.26, -1735.16, 14.54, 0.0, 14.0 },
    { 2295.61, -1146.59, 27.91, -180.0, 15.0 },
    { 2282.29, -1152.41, 27.91, 0.0, 15.0 },
    { -817.40, 1073.29, 35.56, -233.7, 16.0 },
    { -829.97, 1080.58, 35.56, -53.7, 16.0 },
    { 2222.22, -1646.67, 16.41, -195.5, 17.0 },
    { 2207.83, -1648.73, 16.41, -15.5, 17.0 },
    { 2291.56, -1381.09, 25.16, -180.0, 18.0 },
    { 2278.24, -1386.91, 25.16, 0.0, 18.0 },
    { 2280.03, -1480.96, 23.66, -180.0, 19.0 },
    { 2266.43, -1486.79, 23.66, 0.0, 19.0 },
    { 1958.71, -1947.17, 14.91, -90.0, 20.0 },
    { 1964.54, -1960.50, 14.91, 90.0, 20.0 }
};

static bool:gVlakAktivan[VLAK_BROJ], gVlakNpc[VLAK_BROJ], gVlakVozilo[VLAK_BROJ], gVlakEpoha;
static Float:gVlakZadnje[VLAK_BROJ][3], Float:gVlakUdalj[VLAK_BROJ][sizeof gVlakPrijelaz], gVlakTrubaDo[VLAK_BROJ];
static gVlakRampa[sizeof gVlakRampe] = { -1, ... }, bool:gVlakSpusteno[sizeof gVlakPrijelaz], gVlakZvono[sizeof gVlakPrijelaz];
static gVlakZarulja[sizeof gVlakSvjetla][2], bool:gVlakUpaljena[sizeof gVlakSvjetla][2], bool:gVlakTreptaj;

static VlakLokalno(j, Float:lx, Float:ly, &Float:x, &Float:y)
{
    new Float:c = floatcos(gVlakSvjetla[j][3], degrees), Float:s = floatsin(gVlakSvjetla[j][3], degrees);
    x = gVlakSvjetla[j][0] + lx * c - ly * s;
    y = gVlakSvjetla[j][1] + lx * s + ly * c;
}

static VlakSvjetloStvori(j)
{
    new Float:z = gVlakSvjetla[j][2] - 2.16, Float:rz = gVlakSvjetla[j][3], Float:x, Float:y, o;
    o = Objekt_Stvori(VLAK_STUP, gVlakSvjetla[j][0], gVlakSvjetla[j][1], z + 4.3, 0.0, 0.0, rz, 0, 0, -1, 300.0);
    Objekt_Materijal(o, 0, 1373, "traincross", "alumox64");
    VlakLokalno(j, 0.05, 0.0, x, y);
    o = Objekt_Stvori(VLAK_ZNAK, x, y, z + 3.6, 0.0, 0.0, rz, 0, 0, -1, 300.0);
    Objekt_Materijal(o, 0, 1373, "traincross", "railxing");
    for (new k = 0; k < 2; k++)
    {
        VlakLokalno(j, 0.08, k ? 0.45 : -0.45, x, y);
        o = Objekt_Stvori(VLAK_LAMPA, x, y, z + 2.6, 0.0, 0.0, rz, 0, 0, -1, 300.0);
        Objekt_Materijal(o, 0, 1373, "traincross", "trainwarninglight");
        VlakLokalno(j, 0.25, k ? 0.45 : -0.45, x, y);
        gVlakZarulja[j][k] = Objekt_Stvori(VLAK_ZARULJA, x, y, z + 2.6 - VLAK_SKRIVENO, 0.0, 0.0, rz, 0, 0, -1, 300.0);
    }
}

forward VlakTrepni();
public VlakTrepni()
{
    gVlakTreptaj = !gVlakTreptaj;
    for (new j = 0; j < sizeof gVlakSvjetla; j++)
    {
        new bool:dolje = gVlakSpusteno[floatround(gVlakSvjetla[j][4])];
        for (new k = 0; k < 2; k++)
        {
            new bool:upali = dolje && (k == 0) == gVlakTreptaj;
            if (upali == gVlakUpaljena[j][k]) continue;
            gVlakUpaljena[j][k] = upali;
            new Float:x, Float:y, Float:z;
            Objekt_Poz(gVlakZarulja[j][k], x, y, z);
            Objekt_PostaviPoz(gVlakZarulja[j][k], x, y, z + (upali ? VLAK_SKRIVENO : -VLAK_SKRIVENO));
        }
    }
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
    for (new j = 0; j < sizeof gVlakSvjetla; j++) VlakSvjetloStvori(j);
    SetTimer("VlakTrepni", VLAK_TREPTAJ_MS, true);
    for (new j = 0; j < sizeof gVlakRampe; j++) gVlakRampa[j] = Objekt_Stvori(VLAK_RAMPA, gVlakRampe[j][0], gVlakRampe[j][1], gVlakRampe[j][2], 0.0, 5.0, gVlakRampe[j][3], 0, 0, -1, 300.0, 1);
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
