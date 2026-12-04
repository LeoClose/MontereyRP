enum E_TALIJANI_VOZILO { tvModel, Float:tvX, Float:tvY, Float:tvZ, Float:tvA }
static const gTalijaniVozila[][E_TALIJANI_VOZILO] = {
    { 579, 686.5267, -1448.0984, 14.7818, 89.9015 },
    { 579, 671.6577, -1448.0770, 14.7803, 89.9127 },
    { 560, 681.6711, -1455.7700, 14.5566, 89.2288 },
    { 461, 670.8063, -1550.0063, 14.4379, 27.5350 },
    { 461, 676.7180, -1550.0289, 14.4248, 37.7109 },
    { 482, 680.1431, -1548.4957, 14.9784, 44.0941 },
    { 580, 669.8502, -1542.6976, 14.6477, 90.6818 }
};

static bool:gTalijaniVozilo[MAX_VEHICLES];

InitTalijaniVozila()
{
    for (new i = 0; i < sizeof gTalijaniVozila; i++)
    {
        new v = CreateVehicle(gTalijaniVozila[i][tvModel], gTalijaniVozila[i][tvX], gTalijaniVozila[i][tvY], gTalijaniVozila[i][tvZ], gTalijaniVozila[i][tvA], 0, 0, ORG_VEH_RESPAWN);
        if (v == INVALID_VEHICLE_ID) return printf("[Talijani] Stvaranje vozila %d nije uspjelo.", i + 1), 0;
        gTalijaniVozilo[v] = true;
    }
    return 1;
}

TalijaniVoziloUkloni(v)
{
    if (v > 0 && v < MAX_VEHICLES) gTalijaniVozilo[v] = false;
}

bool:TalijaniVoziloProvjera(playerid, v)
{
    if (v <= 0 || v >= MAX_VEHICLES || !gTalijaniVozilo[v]) return true;
    if (gUlogiran[playerid] && gOrg[playerid])
    {
        new DBResult:res = DB_ExecuteQuery(gDB, "SELECT 1 FROM orgs WHERE id = %d AND name = 'Talijanski' COLLATE NOCASE", gOrg[playerid]);
        if (res == DBResult:0)
        {
            printf("[Talijani] Provjera organizacije %d nije uspjela.", gOrg[playerid]);
            RemovePlayerFromVehicle(playerid);
            SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
            return false;
        }
        new bool:clan = DB_GetRowCount(res) > 0;
        DB_FreeResultSet(res);
        if (clan) return true;
    }
    RemovePlayerFromVehicle(playerid);
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Samo clanovi Talijana mogu voziti ovo vozilo."));
    return false;
}

TalijaniVozilaTick()
{
    for (new p = 0, zadnji = gIgracZadnji; p <= zadnji; p++)
    {
        if (!IsPlayerConnected(p) || GetPlayerState(p) != PLAYER_STATE_DRIVER) continue;
        TalijaniVoziloProvjera(p, GetPlayerVehicleID(p));
    }
}
