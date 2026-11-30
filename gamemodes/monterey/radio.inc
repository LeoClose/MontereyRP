#define RADIO_MAX           16
#define RADIO_TICK_MS       500
#define RADIO_UGADJANJE_MS  900
#define RADIO_NATPIS_MS     3000
#define RADIO_NASUMICNO     -2
#define RADIO_UGASEN        -1

static const gRadioSa[][] = { "Playback FM", "K-Rose", "K-DST", "Bounce FM", "SF-UR", "Radio Los Santos", "Radio X", "CSR 103.9", "K-Jah West", "Master Sounds 98.3", "WCTR" };

static gRadioIme[RADIO_MAX][32], gRadioUrl[RADIO_MAX][256], gRadioBroj;
static gVozRadio[MAX_VEHICLES] = { RADIO_NASUMICNO, ... };
static gRadioSvira[MAX_PLAYERS] = { RADIO_UGASEN, ... }, gRadioVozilo[MAX_PLAYERS], gRadioToken[MAX_PLAYERS], gRadioNatpisDo[MAX_PLAYERS], bool:gRadioUgadja[MAX_PLAYERS];
static PlayerText:gRadioTd[MAX_PLAYERS], bool:gRadioTdIma[MAX_PLAYERS];

InitRadio()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS radio_stations (id INTEGER PRIMARY KEY, name TEXT NOT NULL, url TEXT NOT NULL DEFAULT '')"));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT COUNT(*) FROM radio_stations");
    new n = DB_GetFieldInt(res, 0);
    DB_FreeResultSet(res);
    if (!n) for (new i = 0; i < sizeof gRadioSa; i++) DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO radio_stations (id, name) VALUES (%d, '%q')", i + 1, gRadioSa[i]));
    res = DB_ExecuteQuery(gDB, "SELECT name, url FROM radio_stations WHERE url != '' ORDER BY id LIMIT %d", RADIO_MAX);
    gRadioBroj = 0;
    for (new i = 0, m = DB_GetRowCount(res); i < m; i++, DB_SelectNextRow(res))
    {
        DB_GetFieldString(res, 0, gRadioIme[gRadioBroj], sizeof gRadioIme[]);
        DB_GetFieldString(res, 1, gRadioUrl[gRadioBroj], sizeof gRadioUrl[]);
        gRadioBroj++;
    }
    DB_FreeResultSet(res);
    SetTimer("RadioTick", RADIO_TICK_MS, true);
}

static bool:RadioImaVozilo(v)
{
    switch (GetVehicleModel(v))
    {
        case 0, 481, 509, 510: return false;
    }
    return true;
}

static RadioZeljena(playerid)
{
    new v = GetPlayerVehicleID(playerid);
    if (!v || !gRadioBroj || !RadioImaVozilo(v) || gRadioUgadja[playerid]) return RADIO_UGASEN;
    new bool:e, bool:l, bool:a, bool:d, bool:bn, bool:bt, bool:o;
    GetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    if (!e) return RADIO_UGASEN;
    if (gVozRadio[v] == RADIO_NASUMICNO || gVozRadio[v] >= gRadioBroj) gVozRadio[v] = random(gRadioBroj);
    return gVozRadio[v];
}

static RadioNatpis(playerid, const tekst[], boja)
{
    if (gRadioTdIma[playerid]) PlayerTextDrawDestroy(playerid, gRadioTd[playerid]);
    gRadioTd[playerid] = TdTekst(playerid, 320.0, 22.0, tekst, boja, 0.6, 2.2, TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 1);
    PlayerTextDrawShow(playerid, gRadioTd[playerid]);
    gRadioTdIma[playerid] = true;
    gRadioNatpisDo[playerid] = GetTickCount() + RADIO_NATPIS_MS;
}

static RadioNatpisMakni(playerid)
{
    if (!gRadioTdIma[playerid]) return;
    PlayerTextDrawDestroy(playerid, gRadioTd[playerid]);
    gRadioTdIma[playerid] = false;
}

static RadioPokaziStanicu(playerid, s, boja)
{
    if (s == RADIO_UGASEN) RadioNatpis(playerid, T(playerid, "Radio iskljucen"), boja);
    else RadioNatpis(playerid, gRadioIme[s], boja);
}

static RadioUgadjaj(playerid)
{
    gRadioUgadja[playerid] = true;
    SetTimerEx("RadioUgodjeno", RADIO_UGADJANJE_MS, false, "ii", playerid, ++gRadioToken[playerid]);
}

forward RadioUgodjeno(playerid, token);
public RadioUgodjeno(playerid, token)
{
    if (!IsPlayerConnected(playerid) || token != gRadioToken[playerid]) return;
    gRadioUgadja[playerid] = false;
    new v = GetPlayerVehicleID(playerid);
    if (v) RadioPokaziStanicu(playerid, gVozRadio[v] < 0 ? RADIO_UGASEN : gVozRadio[v], 0xDFB35BFF);
}

forward RadioTick();
public RadioTick()
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || IsPlayerNPC(i)) continue;
        if (gRadioTdIma[i] && GetTickCount() > gRadioNatpisDo[i]) RadioNatpisMakni(i);
        new v = GetPlayerVehicleID(i);
        if (v != gRadioVozilo[i])
        {
            gRadioVozilo[i] = v;
            if (v && gRadioBroj && RadioImaVozilo(v))
            {
                if (gVozRadio[v] == RADIO_NASUMICNO) gVozRadio[v] = random(gRadioBroj);
                RadioPokaziStanicu(i, gVozRadio[v], 0x969696FF);
                RadioUgadjaj(i);
            }
            else RadioNatpisMakni(i);
        }
        new s = RadioZeljena(i);
        if (s == gRadioSvira[i]) continue;
        if (s == RADIO_UGASEN) StopAudioStreamForPlayer(i);
        else PlayAudioStreamForPlayer(i, gRadioUrl[s]);
        gRadioSvira[i] = s;
    }
}

bool:RadioKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gRadioBroj || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return false;
    new smjer = 0;
    if ((newkeys & KEY_LOOK_RIGHT) && !(oldkeys & KEY_LOOK_RIGHT)) smjer = 1;
    else if ((newkeys & KEY_LOOK_LEFT) && !(oldkeys & KEY_LOOK_LEFT)) smjer = -1;
    if (!smjer) return false;
    new v = GetPlayerVehicleID(playerid);
    if (!RadioImaVozilo(v)) return false;
    new s = gVozRadio[v] < 0 ? (smjer > 0 ? -1 : gRadioBroj) : gVozRadio[v];
    s += smjer;
    gVozRadio[v] = s < 0 || s >= gRadioBroj ? RADIO_UGASEN : s;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || IsPlayerNPC(i) || GetPlayerVehicleID(i) != v) continue;
        RadioPokaziStanicu(i, gVozRadio[v], 0x969696FF);
        RadioUgadjaj(i);
    }
    return true;
}

RadioDisconnect(playerid)
{
    gRadioSvira[playerid] = RADIO_UGASEN;
    gRadioVozilo[playerid] = 0;
    gRadioUgadja[playerid] = false;
    gRadioToken[playerid]++;
    gRadioTdIma[playerid] = false;
}

RadioVoziloNovo(v)
{
    if (v > 0 && v < MAX_VEHICLES) gVozRadio[v] = RADIO_NASUMICNO;
}
