#define RADIO_MAX           16
#define RADIO_TICK_MS       500
#define RADIO_UGADJANJE_MS  900
#define RADIO_NATPIS_MS     3000
#define RADIO_NASUMICNO     -2
#define RADIO_UGASEN        -1
#define RADIO_PAUZA         -3
#define RADIO_VANI_DOMET    25.0
#define RADIO_POMAK         8.0
#define RADIO_POMAK_MS      2000

static const gRadioSa[][] = { "Playback FM", "K-Rose", "K-DST", "Bounce FM", "SF-UR", "Radio Los Santos", "Radio X", "CSR 103.9", "K-Jah West", "Master Sounds 98.3", "WCTR" };

#define RADIO_SA_URL        "https://audio.gtaradio.net/sa/"
static const gRadioSaKljuc[][] = { "playback-fm", "k-rose", "k-dst", "bounce-fm", "sfur", "radio-los-santos", "radio-x", "csr", "k-jah", "master-sounds", "wctr" };
static gRadioIme[RADIO_MAX][32], gRadioUrl[RADIO_MAX][256], gRadioBroj;
static gVozRadio[MAX_VEHICLES] = { RADIO_NASUMICNO, ... };
static gRadioSvira[MAX_PLAYERS] = { RADIO_UGASEN, ... }, gRadioVozilo[MAX_PLAYERS], gRadioToken[MAX_PLAYERS], gRadioNatpisDo[MAX_PLAYERS], bool:gRadioUgadja[MAX_PLAYERS];
static PlayerText:gRadioTd[MAX_PLAYERS], bool:gRadioTdIma[MAX_PLAYERS], gRadioPauzaDo[MAX_PLAYERS];
static gRadioVani[MAX_PLAYERS], Float:gRadioPoz[MAX_PLAYERS][3], gRadioStart[MAX_PLAYERS];

InitRadio()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS radio_stations (id INTEGER PRIMARY KEY, name TEXT NOT NULL, url TEXT NOT NULL DEFAULT '')"));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT COUNT(*) FROM radio_stations");
    new n = DB_GetFieldInt(res, 0);
    DB_FreeResultSet(res);
    if (!n) for (new i = 0; i < sizeof gRadioSa; i++) DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO radio_stations (id, name) VALUES (%d, '%q')", i + 1, gRadioSa[i]));
    res = DB_ExecuteQuery(gDB, "SELECT id, name, url FROM radio_stations ORDER BY id LIMIT %d", RADIO_MAX);
    gRadioBroj = 0;
    for (new i = 0, m = DB_GetRowCount(res); i < m; i++, DB_SelectNextRow(res))
    {
        new id = DB_GetFieldInt(res, 0);
        DB_GetFieldString(res, 1, gRadioIme[gRadioBroj], sizeof gRadioIme[]);
        DB_GetFieldString(res, 2, gRadioUrl[gRadioBroj], sizeof gRadioUrl[]);
        if (!gRadioUrl[gRadioBroj][0])
        {
            if (id < 1 || id > sizeof gRadioSaKljuc) continue;
            format(gRadioUrl[gRadioBroj], sizeof gRadioUrl[], "%s%s", RADIO_SA_URL, gRadioSaKljuc[id - 1]);
        }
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

static bool:RadioCujeVani(v)
{
    if (!RadioImaVozilo(v) || gVozRadio[v] < 0 || gVozRadio[v] >= gRadioBroj) return false;
    new bool:e, bool:l, bool:a, bool:d, bool:bn, bool:bt, bool:o;
    GetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    if (!e) return false;
    if (BezKrova(GetVehicleModel(v))) return true;
    new p[4];
    GetVehicleParamsCarWindows(v, p[0], p[1], p[2], p[3]);
    return p[0] == 0 || p[1] == 0 || p[2] == 0 || p[3] == 0;
}

forward RadioTick();
public RadioTick()
{
    new izvori[MAX_PLAYERS], nIzvora = 0;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || GetPlayerState(i) != PLAYER_STATE_DRIVER) continue;
        new v = GetPlayerVehicleID(i);
        if (RadioCujeVani(v)) izvori[nIzvora++] = v;
    }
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
        if (gRadioPauzaDo[i] && GetTickCount() - gRadioPauzaDo[i] < 0) continue;
        gRadioPauzaDo[i] = 0;
        new s = RadioZeljena(i), vani = 0, Float:vx, Float:vy, Float:vz;
        if (s == RADIO_UGASEN && !v && nIzvora)
        {
            new Float:naj = RADIO_VANI_DOMET, Float:x, Float:y, Float:z, vw = GetPlayerVirtualWorld(i);
            for (new k = 0; k < nIzvora; k++)
            {
                if (GetVehicleVirtualWorld(izvori[k]) != vw) continue;
                GetVehiclePos(izvori[k], x, y, z);
                new Float:d = GetPlayerDistanceFromPoint(i, x, y, z);
                if (d >= naj) continue;
                naj = d;
                vani = izvori[k];
                vx = x; vy = y; vz = z;
            }
            if (vani) s = gVozRadio[vani];
        }
        if (vani)
        {
            new bool:pomak = VectorSize(vx - gRadioPoz[i][0], vy - gRadioPoz[i][1], vz - gRadioPoz[i][2]) > RADIO_POMAK && GetTickCount() - gRadioStart[i] >= RADIO_POMAK_MS;
            if (s == gRadioSvira[i] && gRadioVani[i] == vani && !pomak) continue;
            PlayAudioStreamForPlayer(i, gRadioUrl[s], vx, vy, vz, RADIO_VANI_DOMET, true);
            gRadioPoz[i][0] = vx;
            gRadioPoz[i][1] = vy;
            gRadioPoz[i][2] = vz;
            gRadioStart[i] = GetTickCount();
        }
        else
        {
            if (s == gRadioSvira[i] && !gRadioVani[i]) continue;
            if (s == RADIO_UGASEN) StopAudioStreamForPlayer(i);
            else PlayAudioStreamForPlayer(i, gRadioUrl[s]);
        }
        gRadioSvira[i] = s;
        gRadioVani[i] = vani;
    }
}

ZvukStream(playerid, const url[], Float:x, Float:y, Float:z, Float:domet, trajanje, bool:prekini)
{
    new bool:svira = gRadioSvira[playerid] >= 0 || (gRadioPauzaDo[playerid] && GetTickCount() - gRadioPauzaDo[playerid] < 0);
    if (svira && !prekini) return;
    PlayAudioStreamForPlayer(playerid, url, x, y, z, domet, true);
    if (gRadioSvira[playerid] >= 0) gRadioSvira[playerid] = RADIO_PAUZA;
    new kraj = GetTickCount() + trajanje;
    if (!gRadioPauzaDo[playerid] || kraj - gRadioPauzaDo[playerid] > 0) gRadioPauzaDo[playerid] = kraj;
}

static RadioPromijeni(v, s)
{
    gVozRadio[v] = s;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || IsPlayerNPC(i) || GetPlayerVehicleID(i) != v) continue;
        RadioPokaziStanicu(i, s, 0x969696FF);
        RadioUgadjaj(i);
        IgraObavijest(i, T(i, "Radio"), 0xDFB35BE6, s == RADIO_UGASEN ? T(i, "Radio iskljucen") : gRadioIme[s], 2500);
    }
}

bool:RadioDostupan(v)
{
    return gRadioBroj > 0 && RadioImaVozilo(v);
}

RadioRed(playerid, v, red[], size)
{
    new s = gVozRadio[v];
    format(red, size, "%s: %s", T(playerid, "Radio"), s >= 0 && s < gRadioBroj ? gRadioIme[s] : T(playerid, "Radio iskljucen"));
}

RadioMeni(playerid)
{
    new v = GetPlayerVehicleID(playerid);
    if (!v || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !RadioDostupan(v)) return 1;
    new list[512], len = 0;
    DodajStupac(list, len, T(playerid, "Radio iskljucen"));
    for (new s = 0; s < gRadioBroj; s++) DodajStupac(list, len, gRadioIme[s]);
    return PrikaziDialog(playerid, DLG_VOZILO_RADIO, DIALOG_STYLE_LIST, T(playerid, "Radio"), list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
}

DLG:vozilo_radio(playerid, response, listitem)
{
    new v = GetPlayerVehicleID(playerid);
    if (!response || !v || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !RadioDostupan(v) || listitem < 0 || listitem > gRadioBroj) return 1;
    RadioPromijeni(v, listitem == 0 ? RADIO_UGASEN : listitem - 1);
    return 1;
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
    RadioPromijeni(v, s < 0 || s >= gRadioBroj ? RADIO_UGASEN : s);
    return true;
}

RadioDisconnect(playerid)
{
    gRadioSvira[playerid] = RADIO_UGASEN;
    gRadioVani[playerid] = 0;
    gRadioVozilo[playerid] = 0;
    gRadioUgadja[playerid] = false;
    gRadioToken[playerid]++;
    gRadioTdIma[playerid] = false;
}

RadioVoziloNovo(v)
{
    if (v > 0 && v < MAX_VEHICLES) gVozRadio[v] = RADIO_NASUMICNO;
}
