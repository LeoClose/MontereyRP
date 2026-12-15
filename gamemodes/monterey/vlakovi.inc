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
#define VLAK_STUP           3503
#define VLAK_DASKA          19476
#define VLAK_LAMPA          19143
#define VLAK_LECA_UPALJENA  0xFFFF2020
#define VLAK_LECA_UGASENA   0xFF2A0000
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
    { -1988.11, -587.02, 26.24, 90.0 },
    { -1976.25, -573.17, 26.24, 270.0 },
    { -1960.83, -245.95, 27.20, 82.9 },
    { -1946.05, -234.11, 27.00, 269.5 },
    { -1960.56, -70.73, 27.01, 88.9 },
    { -1938.86, -58.39, 27.00, 269.5 },
    { 733.80, 1844.22, 5.68, 90.0 },
    { 746.42, 1854.70, 5.88, 270.0 },
    { 733.55, 1908.16, 5.75, 90.0 },
    { 746.05, 1922.16, 5.83, 270.0 },
    { 1241.63, 2639.53, 11.22, 0.0 },
    { 1252.98, 2628.84, 11.22, 180.0 },
    { 1581.69, 2639.53, 11.22, 0.0 },
    { 1593.03, 2628.84, 11.22, 180.0 },
    { 1901.97, 2697.35, 11.22, 0.0 },
    { 1913.31, 2690.98, 11.22, 180.0 },
    { 2081.66, 2697.35, 11.22, 0.0 },
    { 2093.01, 2690.98, 11.22, 180.0 },
    { 2194.56, -1901.12, 14.10, 90.0 },
    { 2206.67, -1887.86, 14.10, 270.0 },
    { 2260.54, -2094.21, 14.10, 315.0 },
    { 2261.35, -2112.15, 14.10, 135.0 },
    { 2266.69, -2242.79, 14.10, 45.0 },
    { 2284.62, -2241.99, 14.10, 225.0 },
    { 2380.60, 2699.47, 11.25, 0.0 },
    { 2394.19, 2684.84, 11.25, 180.0 },
    { 2757.79, 907.59, 11.16, 90.0 },
    { 2773.51, 920.86, 10.87, 270.0 },
    { 2208.57, -1727.73, 13.72, -90.0 },
    { 2197.27, -1736.77, 13.72, 90.0 },
    { 2294.60, -1144.98, 27.10, -90.0 },
    { 2283.30, -1154.02, 27.10, 90.0 },
    { -816.70, 1075.06, 34.75, -143.7 },
    { -830.67, 1078.82, 34.75, 36.3 },
    { 2221.68, -1644.85, 15.60, -105.5 },
    { 2208.38, -1650.55, 15.60, 74.5 },
    { 2290.55, -1379.48, 24.35, -90.0 },
    { 2279.25, -1388.52, 24.35, 90.0 },
    { 2279.02, -1479.36, 22.85, -90.0 },
    { 2267.44, -1488.39, 22.85, 90.0 },
    { 1957.11, -1948.18, 14.10, -0.0 },
    { 1966.14, -1959.49, 14.10, 180.0 }
};
static const Float:gVlakSvjetla[][5] = {
    { 2209.12, -1727.73, 12.38, -180.0, 14.0 },
    { 2196.72, -1736.77, 12.38, 0.0, 14.0 },
    { 2295.15, -1144.98, 25.75, -180.0, 15.0 },
    { 2282.75, -1154.02, 25.75, 0.0, 15.0 },
    { -816.37, 1074.62, 33.40, -233.7, 16.0 },
    { -831.00, 1079.26, 33.40, -53.7, 16.0 },
    { 2222.21, -1645.00, 14.25, -195.5, 17.0 },
    { 2207.85, -1650.40, 14.25, -15.5, 17.0 },
    { 2291.10, -1379.48, 23.00, -180.0, 18.0 },
    { 2278.70, -1388.52, 23.00, 0.0, 18.0 },
    { 2279.57, -1479.36, 21.50, -180.0, 19.0 },
    { 2266.89, -1488.39, 21.50, 0.0, 19.0 },
    { 1957.11, -1947.63, 12.75, -90.0, 20.0 },
    { 1966.14, -1960.04, 12.75, 90.0, 20.0 }
};

static bool:gVlakAktivan[VLAK_BROJ], gVlakNpc[VLAK_BROJ], gVlakVozilo[VLAK_BROJ], gVlakEpoha;
static Float:gVlakZadnje[VLAK_BROJ][3], Float:gVlakUdalj[VLAK_BROJ][sizeof gVlakPrijelaz], gVlakTrubaDo[VLAK_BROJ];
static gVlakRampa[sizeof gVlakRampe] = { -1, ... }, bool:gVlakSpusteno[sizeof gVlakPrijelaz], gVlakZvono[sizeof gVlakPrijelaz];
static gVlakZarulja[sizeof gVlakSvjetla][2], gVlakLampa[sizeof gVlakSvjetla][2], bool:gVlakUpaljena[sizeof gVlakSvjetla][2], bool:gVlakTreptaj;

static VlakLokalno(j, Float:lx, Float:ly, &Float:x, &Float:y)
{
    new Float:c = floatcos(gVlakSvjetla[j][3], degrees), Float:s = floatsin(gVlakSvjetla[j][3], degrees);
    x = gVlakSvjetla[j][0] + lx * c - ly * s;
    y = gVlakSvjetla[j][1] + lx * s + ly * c;
}

static VlakSvjetloStvori(j)
{
    new Float:z = gVlakSvjetla[j][2], Float:rz = gVlakSvjetla[j][3], Float:x, Float:y, o;
    for (new k = 0; k < 2; k++)
    {
        o = Objekt_Stvori(VLAK_STUP, gVlakSvjetla[j][0], gVlakSvjetla[j][1], z + 1.33 + 2.67 * k, 0.0, 0.0, rz, 0, 0, -1, 300.0);
        for (new m = 0; m < 3; m++) Objekt_Materijal(o, m, 1373, "traincross", "alumox64");
    }
    VlakLokalno(j, -0.3, 0.0, x, y);
    for (new k = 0; k < 2; k++)
    {
        o = Objekt_Stvori(VLAK_DASKA, x, y, z + 3.4, k ? 45.0 : -45.0, 0.0, rz, 0, 0, -1, 300.0);
        Objekt_Materijal(o, 0, 968, "CJ_BARR_SET_1", "redband_64ha");
    }
    VlakLokalno(j, -0.27, 0.0, x, y);
    o = Objekt_Stvori(VLAK_DASKA, x, y, z + 2.3, 0.0, 0.0, rz, 0, 0, -1, 300.0);
    Objekt_Materijal(o, 0, -1, "none", "none", 0xFF101010);
    for (new k = 0; k < 2; k++)
    {
        new Float:ly = k ? 0.35 : -0.35;
        VlakLokalno(j, -0.29, ly, x, y);
        gVlakLampa[j][k] = Objekt_Stvori(VLAK_LAMPA, x, y, z + 2.3, 0.0, 90.0, rz, 0, 0, -1, 300.0);
        Objekt_Materijal(gVlakLampa[j][k], 1, -1, "none", "none", VLAK_LECA_UGASENA);
        VlakLokalno(j, -0.75, ly, x, y);
        gVlakZarulja[j][k] = Objekt_Stvori(VLAK_ZARULJA, x, y, z + 2.3 - VLAK_SKRIVENO, 0.0, 0.0, rz, 0, 0, -1, 300.0);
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
            Objekt_Materijal(gVlakLampa[j][k], 1, -1, "none", "none", upali ? VLAK_LECA_UPALJENA : VLAK_LECA_UGASENA);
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
