#define AC_KODOVA           32
#define AC_SPEED_VOZILO     6
#define AC_PANCIR           11
#define AC_S0BEIT           26
#define AC_MODOVI           30
#define AC_IP_VEZE          31
#define AC_PROVJERA_RAZMAK  300000
#define AC_MOBITEL_GPCI     "ED40ED0E8089CC44C08EE9580F4C8C44EE8EE990"
#define AC_RAZMAK_MS        15000
#define AC_LOG_DANA         30
#define AC_LOG_PRIKAZ       25

enum { ACM_ISKLJUCENO, ACM_UPOZORI, ACM_IZBACI }

static const gAcIme[AC_KODOVA][] = {
    "Teleport (pjeske)", "Teleport (vozilo)", "AirBreak (pjeske)", "AirBreak (vozilo)", "SpeedHack (pjeske)", "FlyHack (pjeske)", "SpeedHack (vozilo)", "Teleport u vozilo",
    "Weapon hack", "Ammo hack (dodana)", "Ammo hack (beskrajna)", "Armour hack", "Rapid fire", "Lazni metak", "Silent aim / Pro aim", "Pucanje kroz zid",
    "Lazno ubojstvo", "Lazni spawn", "Jetpack", "Nevidljivost", "Rvanka / sync spoof", "CarShot", "Trailer sync hack", "Car spam",
    "Flood", "Tuning hack", "s0beit", "SAMPFUNCS", "CLEO / MoonLoader", "Silent aim / WallHack / cheat menu", "Ostali modovi klijenta", "Previse veza s IP"
};

static const gAcZadano[AC_KODOVA] = {
    ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI,
    ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI,
    ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI,
    ACM_UPOZORI, ACM_IZBACI, ACM_IZBACI, ACM_IZBACI, ACM_UPOZORI, ACM_UPOZORI, ACM_UPOZORI, ACM_IZBACI
};

static const gAcAdminKodovi[] = { 0, 1, 2, 3, 4, 5, 7, 18, 19 };
static const gAcNacinIme[3][] = { "{777777}Iskljuceno", "{F1C40F}Upozorenje", "{E74C3C}Izbacivanje" };

static gAcNacin[AC_KODOVA], gAcZadnje[MAX_PLAYERS][AC_KODOVA], bool:gAcIzbacen[MAX_PLAYERS], bool:gAcKlijentPrijavljen[MAX_PLAYERS], gAcProvjeraZadnja[MAX_PLAYERS];
static gAcProvjeraAdminAcc[MAX_PLAYERS];
static gAcRed[MAX_PLAYERS][AC_KODOVA];

InitAntiCheat()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS ac_postavke (code INTEGER PRIMARY KEY, mode INTEGER NOT NULL)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS ac_zapis (id INTEGER PRIMARY KEY AUTOINCREMENT, ts INTEGER NOT NULL, account INTEGER NOT NULL, name TEXT NOT NULL, ip TEXT NOT NULL, code INTEGER NOT NULL, mode INTEGER NOT NULL)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS ac_zapis_account ON ac_zapis (account, id)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM ac_zapis WHERE ts < %d", gettime() - AC_LOG_DANA * 86400));
    for (new c = 0; c < AC_KODOVA; c++) gAcNacin[c] = gAcZadano[c];
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT code, mode FROM ac_postavke");
    for (new i = 0, n = DB_GetRowCount(res); i < n; i++, DB_SelectNextRow(res))
    {
        new c = DB_GetFieldInt(res, 0), m = DB_GetFieldInt(res, 1);
        if (c >= 0 && c < AC_KODOVA && m >= ACM_ISKLJUCENO && m <= ACM_IZBACI) gAcNacin[c] = m;
    }
    DB_FreeResultSet(res);
}

bool:AcUkljuceno(code)
{
    return code >= 0 && code < AC_KODOVA && gAcNacin[code] != ACM_ISKLJUCENO;
}

static bool:AcAdminIzuzet(playerid, code)
{
    if (gAdmin[playerid] < 1) return false;
    for (new k = 0; k < sizeof gAcAdminKodovi; k++) if (gAcAdminKodovi[k] == code) return true;
    return false;
}

AntiCheatConnect(playerid)
{
    gAcIzbacen[playerid] = false;
    gAcKlijentPrijavljen[playerid] = false;
    gAcProvjeraZadnja[playerid] = 0;
    for (new c = 0; c < AC_KODOVA; c++) gAcZadnje[playerid][c] = 0;
}

static bool:AcMobitel(playerid)
{
    new serijski[48];
    gpci(playerid, serijski, sizeof serijski);
    return !strcmp(serijski, AC_MOBITEL_GPCI);
}

AntiCheatSpawn(playerid)
{
    new sad = GetTickCount();
    if (!gUlogiran[playerid] || IsPlayerNPC(playerid) || (gAcProvjeraZadnja[playerid] && sad - gAcProvjeraZadnja[playerid] < AC_PROVJERA_RAZMAK) || AcMobitel(playerid)) return;
    gAcProvjeraZadnja[playerid] = sad;
    Ac_ProvjeriKlijent(playerid, INVALID_PLAYER_ID);
}

AntiCheatProvjeriZa(playerid, admin)
{
    if (AcMobitel(playerid))
    {
        SpecModoviRezultat(admin, playerid, T(admin, "~y~mobitel, provjera nije moguca"));
        return;
    }
    gAcProvjeraZadnja[playerid] = GetTickCount();
    gAcProvjeraAdminAcc[playerid] = gAccountId[admin];
    Ac_ProvjeriKlijent(playerid, admin);
}

AcSazetak(viewer, za, dest[], len)
{
    new broj = 0, c = -1, ts = 0, DBResult:res = DB_ExecuteQuery(gDB, "SELECT COUNT(*) FROM ac_zapis WHERE account = %d AND ts > %d", gAccountId[za], gettime() - 86400);
    if (DB_GetRowCount(res)) broj = DB_GetFieldInt(res, 0);
    DB_FreeResultSet(res);
    res = DB_ExecuteQuery(gDB, "SELECT code, ts FROM ac_zapis WHERE account = %d ORDER BY id DESC LIMIT 1", gAccountId[za]);
    if (DB_GetRowCount(res))
    {
        c = DB_GetFieldInt(res, 0);
        ts = DB_GetFieldInt(res, 1);
    }
    DB_FreeResultSet(res);
    if (c >= 0 && c < AC_KODOVA) format(dest, len, T(viewer, "%d u 24h, zadnje: %s prije %d min"), broj, gAcIme[c], (gettime() - ts) / 60);
    else format(dest, len, T(viewer, "%d u 24h"), broj);
}

public OnAcKlijent(playerid, admin, odgovoreno, ukupno, maska, rezultat)
{
    if (admin == INVALID_PLAYER_ID || !IsPlayerConnected(admin) || gAccountId[admin] != gAcProvjeraAdminAcc[playerid]) return 1;
    new tekst[96];
    if (rezultat == 0) strcat(tekst, T(admin, "~y~klijent bez provjere memorije"));
    else if (rezultat == 1) format(tekst, sizeof tekst, T(admin, "~y~klijent ne odgovara (%d/%d)"), odgovoreno, ukupno);
    else
    {
        for (new c = AC_S0BEIT; c <= AC_MODOVI; c++)
        {
            if (!(maska & (1 << (c - AC_S0BEIT)))) continue;
            strcat(tekst, tekst[0] ? (", ") : ("~r~"));
            strcat(tekst, gAcIme[c]);
        }
        if (!tekst[0]) strcat(tekst, T(admin, "~g~cisto"));
    }
    SpecModoviRezultat(admin, playerid, tekst);
    return 1;
}

static AcZapisi(playerid, code, nacin)
{
    new ime[MAX_PLAYER_NAME + 1], adresa[24];
    GetPlayerName(playerid, ime, sizeof ime);
    GetPlayerIp(playerid, adresa, sizeof adresa);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO ac_zapis (ts, account, name, ip, code, mode) VALUES (%d, %d, '%q', '%q', %d, %d)",
        gettime(), gAccountId[playerid], ime, adresa, code, nacin));
}

public OnAcDetekcija(playerid, kod, Float:podatak)
{
    if (kod == AC_MODOVI && podatak > 0.0)
    {
        if (gAcKlijentPrijavljen[playerid]) return 1;
        gAcKlijentPrijavljen[playerid] = true;
    }
    if (kod >= 0 && kod < AC_KODOVA) printf("[AC] %d: %s (#%02d) %.2f", playerid, gAcIme[kod], kod, podatak);
    if (kod == AC_SPEED_VOZILO) VoziloAcPrebrzo(playerid);
    AcPrijavi(playerid, kod);
    return 1;
}

public AcPrijavi(playerid, code)
{
    if (code < 0 || code >= AC_KODOVA || gAcNacin[code] == ACM_ISKLJUCENO || !IsPlayerConnected(playerid) || IsPlayerNPC(playerid) || gAcIzbacen[playerid] || AcAdminIzuzet(playerid, code)) return 1;
    new nacin = gAcNacin[code], sad = GetTickCount();
    if (nacin == ACM_UPOZORI && gAcZadnje[playerid][code] && sad - gAcZadnje[playerid][code] < AC_RAZMAK_MS) return 1;
    gAcZadnje[playerid][code] = sad;
    AcZapisi(playerid, code, nacin);
    printf("[AC] %s (%d): %s (#%02d) - %s", GetRPIme(playerid), playerid, gAcIme[code], code, nacin == ACM_IZBACI ? ("izbacen") : ("upozorenje"));
    if (nacin == ACM_IZBACI)
    {
        gAcIzbacen[playerid] = true;
        if (code == AC_IP_VEZE) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Previse je igraca spojeno s vase IP adrese."));
        else SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Izbaceni ste zbog sumnje na varanje (#%03d)."), code);
        KickTimer(playerid);
    }
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || gAdmin[i] < 1) continue;
        if (nacin == ACM_IZBACI) SendClientMessage(i, COLOR_ADMIN, T(i, "[AC] %s (%d) je izbacen: %s (#%03d)."), GetRPIme(playerid), playerid, gAcIme[code], code);
        else SendClientMessage(i, COLOR_ADMIN, T(i, "[AC] Sumnja: %s (%d) - %s (#%03d)."), GetRPIme(playerid), playerid, gAcIme[code], code);
    }
    return 1;
}

ShowAntiCheat(playerid)
{
    new list[4096], red[96], len = 0, n = 0;
    DodajStupac(list, len, T(playerid, "+ Zadnje detekcije"));
    for (new c = 0; c < AC_KODOVA; c++)
    {
        format(red, sizeof red, "{FFFFFF}#%02d  %s  -  %s", c, gAcIme[c], T(playerid, gAcNacinIme[gAcNacin[c]]));
        if (DodajStupac(list, len, red)) gAcRed[playerid][n++] = c;
    }
    for (new k = n; k < AC_KODOVA; k++) gAcRed[playerid][k] = -1;
    return PrikaziDialog(playerid, DLG_APANEL_AC, DIALOG_STYLE_LIST, T(playerid, "Anticheat"), list, T(playerid, "Promijeni"), T(playerid, "Natrag"));
}

static ShowAcLog(playerid)
{
    new list[4096], red[160], len = 0, vrijeme[24], ime[MAX_PLAYER_NAME + 1], ip[24];
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT datetime(ts, 'unixepoch', 'localtime'), name, ip, code, mode FROM ac_zapis ORDER BY id DESC LIMIT %d", AC_LOG_PRIKAZ);
    for (new i = 0, n = DB_GetRowCount(res); i < n; i++, DB_SelectNextRow(res))
    {
        new c = DB_GetFieldInt(res, 3), m = DB_GetFieldInt(res, 4);
        if (c < 0 || c >= AC_KODOVA || m < ACM_ISKLJUCENO || m > ACM_IZBACI) continue;
        DB_GetFieldString(res, 0, vrijeme, sizeof vrijeme);
        DB_GetFieldString(res, 1, ime, sizeof ime);
        DB_GetFieldString(res, 2, ip, sizeof ip);
        format(red, sizeof red, "{AAAAAA}%s  {FFFFFF}%s (%s)  #%02d %s  %s", vrijeme, ime, ip, c, gAcIme[c], T(playerid, gAcNacinIme[m]));
        DodajStupac(list, len, red);
    }
    DB_FreeResultSet(res);
    if (!len)
    {
        ObavijestInfo(playerid, T(playerid, "Zadnje detekcije"), T(playerid, "Nema detekcija."));
        return ShowAntiCheat(playerid);
    }
    return PrikaziDialog(playerid, DLG_APANEL_AC_LOG, DIALOG_STYLE_LIST, T(playerid, "Zadnje detekcije"), list, T(playerid, "Natrag"));
}

DLG:apanel_ac(playerid, response, listitem)
{
    if (!response) return ShowAdminPanel(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_MANAGE)) return 1;
    if (listitem == 0) return ShowAcLog(playerid);
    new k = listitem - 1;
    if (k < 0 || k >= AC_KODOVA) return 1;
    new c = gAcRed[playerid][k];
    if (c < 0) return 1;
    gAcNacin[c] = (gAcNacin[c] + 1) % 3;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT OR REPLACE INTO ac_postavke (code, mode) VALUES (%d, %d)", c, gAcNacin[c]));
    return ShowAntiCheat(playerid);
}

DLG:apanel_ac_log(playerid, response, listitem)
{
    #pragma unused response, listitem
    return ShowAntiCheat(playerid);
}

CMD:acsnimaj(playerid, params[])
{
    new idx = 0, p1[32], p2[4];
    if (!ProvjeriOvlasti(playerid, ALVL_MANAGE)) return 1;
    if (!SljedeciParam(params, idx, p1))
    {
        ObavijestInfo(playerid, T(playerid, "Anticheat"), T(playerid, "Koristenje: /acsnimaj [id/ime] [1/0]"));
        return 1;
    }
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target])
    {
        ObavijestGreska(playerid, T(playerid, "Igrac nije pronaden."));
        return 1;
    }
    new bool:ukljuci = !SljedeciParam(params, idx, p2) || p2[0] != '0';
    if (!Ac_Snimaj(target, ukljuci))
    {
        ObavijestGreska(playerid, T(playerid, "Snimanje nije uspjelo."));
        return 1;
    }
    new tekst[96];
    if (ukljuci) format(tekst, sizeof tekst, T(playerid, "Snimanje igraca %s je ukljuceno."), GetRPIme(target));
    else format(tekst, sizeof tekst, T(playerid, "Snimanje igraca %s je iskljuceno."), GetRPIme(target));
    ObavijestInfo(playerid, T(playerid, "Anticheat"), tekst);
    return 1;
}
