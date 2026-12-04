enum E_LSPD_VOZILO { lvModel, Float:lvX, Float:lvY, Float:lvZ, Float:lvA, lvBoja1, lvBoja2 }
static const gLspdVozila[][E_LSPD_VOZILO] = {
    { 596, 721.3726, -1374.8068, 13.2636, 159.9435, 0, 1 },
    { 596, 743.3835, -1374.4546, 13.2631, 337.8317, 0, 1 },
    { 427, 784.8887, -1380.6758, 13.6754, 0.9930, 0, 1 },
    { 427, 777.4376, -1380.8793, 13.6752, 0.3491, 0, 1 },
    { 523, 773.4397, -1356.6479, 13.1308, 266.9678, 60, 24 },
    { 523, 717.8781, -1374.4042, 13.1078, 158.7932, 60, 24 },
    { 597, 774.2922, -1333.4590, 13.3244, 230.7501, 0, 1 },
    { 597, 773.8641, -1342.1490, 13.3263, 218.3574, 0, 1 }
};

static bool:gLspdVozilo[MAX_VEHICLES];
static STREAMER_TAG_3D_TEXT_LABEL:gLspdVoziloOznaka[MAX_VEHICLES];

LspdVozilo(v)
{
    return v > 0 && v < MAX_VEHICLES && gLspdVozilo[v];
}

InitLspdVozila()
{
    for (new i = 0; i < sizeof gLspdVozila; i++)
    {
        new v = CreateVehicle(gLspdVozila[i][lvModel], gLspdVozila[i][lvX], gLspdVozila[i][lvY], gLspdVozila[i][lvZ], gLspdVozila[i][lvA], gLspdVozila[i][lvBoja1], gLspdVozila[i][lvBoja2], ORG_VEH_RESPAWN);
        if (v == INVALID_VEHICLE_ID) return printf("[LSPD] Stvaranje vozila %d nije uspjelo.", i + 1), 0;
        gLspdVozilo[v] = true;
        gLspdVoziloOznaka[v] = CreateDynamic3DTextLabel("[ LSPD ]", COLOR_ORG, 0.0, 0.0, 1.5, 20.0, INVALID_PLAYER_ID, v);
        if (!_:gLspdVoziloOznaka[v]) return printf("[LSPD] Stvaranje oznake vozila %d nije uspjelo.", i + 1), 0;
    }
    return 1;
}

LspdVoziloUkloni(v)
{
    if (!LspdVozilo(v)) return;
    if (_:gLspdVoziloOznaka[v]) DestroyDynamic3DTextLabel(gLspdVoziloOznaka[v]);
    gLspdVoziloOznaka[v] = STREAMER_TAG_3D_TEXT_LABEL:0;
    gLspdVozilo[v] = false;
}

bool:LspdVoziloPristup(playerid, v)
{
    return !LspdVozilo(v) || (gUlogiran[playerid] && gOrg[playerid] && GetOrgTip(gOrg[playerid]) == ORG_LSPD);
}

LspdVoziloOdbij(playerid)
{
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Samo clanovi LSPD-a mogu voziti ovo vozilo."));
}

LspdVozilaTick()
{
    for (new p = 0, zadnji = gIgracZadnji; p <= zadnji; p++)
    {
        if (!IsPlayerConnected(p) || GetPlayerState(p) != PLAYER_STATE_DRIVER) continue;
        new v = GetPlayerVehicleID(p);
        if (!v || LspdVoziloPristup(p, v)) continue;
        RemovePlayerFromVehicle(p);
        LspdVoziloOdbij(p);
    }
}
