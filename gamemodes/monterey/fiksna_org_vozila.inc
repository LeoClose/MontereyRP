enum { FIKSNO_ORG_NONE, FIKSNO_ORG_TALIJANI, FIKSNO_ORG_GSF, FIKSNO_ORG_BALLAS, FIKSNO_ORG_TRIAD }
enum E_FIKSNO_ORG_VOZILO { fvModel, Float:fvX, Float:fvY, Float:fvZ, Float:fvA, fvBoja, fvOrg }
static const gFiksnaOrgImena[][] = { "", "Talijanski", "Grove Street Family", "Ballas", "Wu Tong Triad" };
static const gFiksnaOrgVozila[][E_FIKSNO_ORG_VOZILO] = {
    { 579, 686.5267, -1448.0984, 14.7818, 89.9015, 0, FIKSNO_ORG_TALIJANI },
    { 579, 671.6577, -1448.0770, 14.7803, 89.9127, 0, FIKSNO_ORG_TALIJANI },
    { 560, 681.6711, -1455.7700, 14.5566, 89.2288, 0, FIKSNO_ORG_TALIJANI },
    { 461, 670.8063, -1550.0063, 14.4379, 27.5350, 0, FIKSNO_ORG_TALIJANI },
    { 461, 676.7180, -1550.0289, 14.4248, 37.7109, 0, FIKSNO_ORG_TALIJANI },
    { 482, 680.1431, -1548.4957, 14.9784, 44.0941, 0, FIKSNO_ORG_TALIJANI },
    { 580, 669.8502, -1542.6976, 14.6477, 90.6818, 0, FIKSNO_ORG_TALIJANI },
    { 492, 2481.7043, -1655.0405, 13.0959, 90.5711, 86, FIKSNO_ORG_GSF },
    { 492, 2496.7971, -1655.6176, 13.1667, 78.7747, 86, FIKSNO_ORG_GSF },
    { 405, 2504.9321, -1680.3977, 13.3365, 316.1120, 86, FIKSNO_ORG_GSF },
    { 405, 2471.3330, -1676.3726, 13.2891, 26.0306, 86, FIKSNO_ORG_GSF },
    { 468, 2504.2905, -1686.4357, 13.2174, 23.9149, 86, FIKSNO_ORG_GSF },
    { 468, 2493.7275, -1686.8026, 13.1931, 320.1115, 86, FIKSNO_ORG_GSF },
    { 475, 2482.7397, -1688.0161, 13.3137, 357.8604, 86, FIKSNO_ORG_GSF },
    { 579, 1989.0912, -1570.6581, 13.6943, 178.9728, 136, FIKSNO_ORG_BALLAS },
    { 550, 1988.0216, -1603.3625, 13.3526, 302.5706, 136, FIKSNO_ORG_BALLAS },
    { 550, 1987.9965, -1595.0677, 13.4495, 308.6338, 136, FIKSNO_ORG_BALLAS },
    { 471, 2001.6329, -1585.8762, 13.2195, 179.8565, 136, FIKSNO_ORG_BALLAS },
    { 468, 1984.9767, -1574.0125, 13.3129, 178.8918, 136, FIKSNO_ORG_BALLAS },
    { 585, 2016.0957, -1597.7992, 13.2283, 141.3132, 136, FIKSNO_ORG_BALLAS },
    { 585, 2009.4554, -1597.8141, 13.2258, 133.7663, 136, FIKSNO_ORG_BALLAS },
    { 560, 975.0445, -930.5729, 42.2256, 91.6107, 25, FIKSNO_ORG_TRIAD },
    { 560, 974.7151, -936.4947, 41.5515, 88.7208, 25, FIKSNO_ORG_TRIAD },
    { 579, 950.2913, -922.4433, 44.1051, 185.8122, 25, FIKSNO_ORG_TRIAD },
    { 579, 974.1387, -915.5505, 45.6988, 94.9916, 25, FIKSNO_ORG_TRIAD },
    { 461, 975.9518, -923.0134, 45.3500, 63.3957, 25, FIKSNO_ORG_TRIAD },
    { 461, 976.8530, -925.6539, 45.3558, 60.7183, 25, FIKSNO_ORG_TRIAD },
    { 561, 965.7253, -925.5142, 45.5795, 29.5897, 25, FIKSNO_ORG_TRIAD }
};

static gFiksnoOrgVozilo[MAX_VEHICLES], gFiksnaOrgId[sizeof gFiksnaOrgImena];

InitFiksnaOrgVozila()
{
    for (new o = 1; o < sizeof gFiksnaOrgImena; o++)
    {
        new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id FROM orgs WHERE name = '%q' COLLATE NOCASE LIMIT 1", gFiksnaOrgImena[o]);
        if (res == DBResult:0) return print("[Organizacije] Ucitavanje organizacija za vozila nije uspjelo."), 0;
        gFiksnaOrgId[o] = DB_GetRowCount(res) ? DB_GetFieldInt(res, 0) : 0;
        DB_FreeResultSet(res);
        if (!gFiksnaOrgId[o]) printf("[Organizacije] Organizacija '%s' ne postoji, njena vozila nisu stvorena.", gFiksnaOrgImena[o]);
    }
    for (new i = 0; i < sizeof gFiksnaOrgVozila; i++)
    {
        if (!gFiksnaOrgId[gFiksnaOrgVozila[i][fvOrg]]) continue;
        new v = CreateVehicle(gFiksnaOrgVozila[i][fvModel], gFiksnaOrgVozila[i][fvX], gFiksnaOrgVozila[i][fvY], gFiksnaOrgVozila[i][fvZ], gFiksnaOrgVozila[i][fvA], gFiksnaOrgVozila[i][fvBoja], gFiksnaOrgVozila[i][fvBoja], ORG_VEH_RESPAWN);
        if (v == INVALID_VEHICLE_ID) return printf("[Organizacije] Stvaranje vozila %d nije uspjelo.", i + 1), 0;
        gFiksnoOrgVozilo[v] = gFiksnaOrgVozila[i][fvOrg];
    }
    return 1;
}

FiksnoOrgVoziloUkloni(v)
{
    if (v > 0 && v < MAX_VEHICLES) gFiksnoOrgVozilo[v] = FIKSNO_ORG_NONE;
}

bool:FiksnoOrgVoziloProvjera(playerid, v)
{
    if (v <= 0 || v >= MAX_VEHICLES || gFiksnoOrgVozilo[v] == FIKSNO_ORG_NONE) return true;
    if (gUlogiran[playerid] && gOrg[playerid] && gOrg[playerid] == gFiksnaOrgId[gFiksnoOrgVozilo[v]]) return true;
    RemovePlayerFromVehicle(playerid);
    if (gFiksnoOrgVozilo[v] == FIKSNO_ORG_TALIJANI)
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Samo clanovi Talijana mogu voziti ovo vozilo."));
    else if (gFiksnoOrgVozilo[v] == FIKSNO_ORG_GSF)
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Samo clanovi Grove Street Family mogu voziti ovo vozilo."));
    else if (gFiksnoOrgVozilo[v] == FIKSNO_ORG_BALLAS)
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Samo clanovi Ballasa mogu voziti ovo vozilo."));
    else
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Samo clanovi Wu Tong Triad mogu voziti ovo vozilo."));
    return false;
}

FiksnaOrgVozilaTick()
{
    for (new p = 0, zadnji = gIgracZadnji; p <= zadnji; p++)
    {
        if (!IsPlayerConnected(p) || GetPlayerState(p) != PLAYER_STATE_DRIVER) continue;
        FiksnoOrgVoziloProvjera(p, GetPlayerVehicleID(p));
    }
}
