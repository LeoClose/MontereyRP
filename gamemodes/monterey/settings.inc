#define SETTINGS_KUCE_PO_STRANICI 30

enum { SETTINGS_STARI, SETTINGS_POCETNI, SETTINGS_KUCA, SETTINGS_HQ }
static gSettingsSpawn[MAX_PLAYERS], bool:gSettingsPovratak[MAX_PLAYERS], bool:gSettingsLogo[MAX_PLAYERS];
static bool:gSettingsPocetniJednom[MAX_PLAYERS];
static gSettingsKuce[MAX_PLAYERS][SETTINGS_KUCE_PO_STRANICI], gSettingsBroj[MAX_PLAYERS], gSettingsStranica[MAX_PLAYERS], bool:gSettingsDalje[MAX_PLAYERS];
static gSettingsLozinka[MAX_PLAYERS], gSettingsGreske[MAX_PLAYERS], gSettingsStariHash[MAX_PLAYERS][65];

InitSettings()
{
    new DBResult:res = DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS player_settings (account INTEGER PRIMARY KEY, spawn INTEGER NOT NULL DEFAULT 0, lastpos INTEGER NOT NULL DEFAULT 1, logo INTEGER NOT NULL DEFAULT 1)");
    if (res == DBResult:0) return print("[Settings] Stvaranje tablice nije uspjelo."), 0;
    DB_FreeResultSet(res);
    return 1;
}

SettingsConnect(playerid)
{
    gSettingsSpawn[playerid] = SETTINGS_STARI;
    gSettingsPovratak[playerid] = true;
    gSettingsLogo[playerid] = true;
    gSettingsLozinka[playerid] = 0;
    gSettingsGreske[playerid] = 0;
    gSettingsPocetniJednom[playerid] = false;
    gSettingsStariHash[playerid][0] = EOS;
}

SettingsUcitaj(playerid)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT spawn, lastpos, logo FROM player_settings WHERE account = %d", gAccountId[playerid]);
    if (res == DBResult:0) return print("[Settings] Ucitavanje nije uspjelo."), 0;
    if (DB_GetRowCount(res))
    {
        gSettingsSpawn[playerid] = DB_GetFieldInt(res, 0);
        gSettingsPovratak[playerid] = DB_GetFieldInt(res, 1) != 0;
        gSettingsLogo[playerid] = DB_GetFieldInt(res, 2) != 0;
    }
    DB_FreeResultSet(res);
    return 1;
}

SettingsSpremi(playerid, spawn, povratak, logo)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "INSERT OR REPLACE INTO player_settings (account, spawn, lastpos, logo) VALUES (%d, %d, %d, %d)", gAccountId[playerid], spawn, povratak, logo);
    if (res == DBResult:0)
    {
        print("[Settings] Spremanje nije uspjelo.");
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
        return 0;
    }
    DB_FreeResultSet(res);
    gSettingsSpawn[playerid] = spawn;
    gSettingsPovratak[playerid] = bool:povratak;
    gSettingsLogo[playerid] = bool:logo;
    return 1;
}

SettingsPovratak(playerid) return gSettingsPovratak[playerid];
SettingsLogo(playerid) return gSettingsLogo[playerid];
SettingsPocetniJednom(playerid) { gSettingsPocetniJednom[playerid] = true; }

SettingsKucaIzMeni(playerid)
{
    return SettingsSpremi(playerid, SETTINGS_KUCA, gSettingsPovratak[playerid], gSettingsLogo[playerid]);
}

SettingsSpawn(playerid)
{
    if (gSettingsPocetniJednom[playerid])
    {
        gSettingsPocetniJednom[playerid] = false;
        return;
    }
    if (ZatvorProvjera(playerid)) return;
    switch (gSettingsSpawn[playerid])
    {
        case SETTINGS_STARI, SETTINGS_KUCA: KucaSpawn(playerid);
        case SETTINGS_HQ:
        {
            if (!HqSpawnIgraca(playerid)) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "HQ spawn nije dostupan."));
        }
    }
}

SettingsMeni(playerid)
{
    new list[768], mjesto[TEKST_LEN];
    if (gSettingsSpawn[playerid] == SETTINGS_HQ) strcopy(mjesto, T(playerid, "HQ organizacije"), sizeof mjesto);
    else if (gSettingsSpawn[playerid] == SETTINGS_KUCA || (gSettingsSpawn[playerid] == SETTINGS_STARI && KucaImaSpawn(playerid))) strcopy(mjesto, T(playerid, "Kuca"), sizeof mjesto);
    else strcopy(mjesto, T(playerid, "Pocetni spawn"), sizeof mjesto);
    format(list, sizeof list, "%s: %s\n%s\n%s: %s\n%s: %s",
        T(playerid, "Mjesto spawna"), mjesto, T(playerid, "Promjena lozinke"),
        T(playerid, "Stara pozicija pri prijavi (privatni svjetovi: 10 min)"), T(playerid, gSettingsPovratak[playerid] ? ("Ukljuceno") : ("Iskljuceno")),
        T(playerid, "Logo servera"), T(playerid, gSettingsLogo[playerid] ? ("Ukljuceno") : ("Iskljuceno")));
    return PrikaziDialog(playerid, DLG_SETTINGS, DIALOG_STYLE_LIST, T(playerid, "Postavke"), list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
}

CMD:settings(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (gSettingsLozinka[playerid] == 2) gSettingsLozinka[playerid] = 0;
    return SettingsMeni(playerid);
}

DLG:settings(playerid, response, listitem)
{
    if (!response || !gUlogiran[playerid]) return 1;
    switch (listitem)
    {
        case 0: return PrikaziDialog(playerid, DLG_SETTINGS_SPAWN, DIALOG_STYLE_LIST, T(playerid, "Mjesto spawna"), T(playerid, "Pocetni spawn\nKuca\nHQ organizacije"), T(playerid, "Odaberi"), T(playerid, "Natrag"));
        case 1:
        {
            if (gSettingsLozinka[playerid]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Promjena lozinke je vec u tijeku."));
            if (gSettingsGreske[playerid] >= MAX_LOGIN_ATTEMPTS) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Previse pogresnih lozinki. Ponovno se spojite."));
            return PrikaziDialog(playerid, DLG_SETTINGS_STARA, DIALOG_STYLE_PASSWORD, T(playerid, "Promjena lozinke"), T(playerid, "Unesite trenutnu lozinku:"), T(playerid, "Potvrdi"), T(playerid, "Natrag"));
        }
        case 2: SettingsSpremi(playerid, gSettingsSpawn[playerid], !gSettingsPovratak[playerid], gSettingsLogo[playerid]);
        case 3:
        {
            if (SettingsSpremi(playerid, gSettingsSpawn[playerid], gSettingsPovratak[playerid], !gSettingsLogo[playerid]))
            {
                if (gSettingsLogo[playerid]) ShowHud(playerid);
                else { TextDrawHideForPlayer(playerid, Ime); TextDrawHideForPlayer(playerid, ImeRp); }
            }
        }
    }
    return SettingsMeni(playerid);
}

SettingsKuce(playerid, stranica)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT h.id FROM houses h WHERE h.owner = %d OR EXISTS (SELECT 1 FROM house_renters r WHERE r.house = h.id AND r.account = %d) ORDER BY h.id LIMIT %d OFFSET %d", gAccountId[playerid], gAccountId[playerid], SETTINGS_KUCE_PO_STRANICI + 1, stranica * SETTINGS_KUCE_PO_STRANICI);
    if (res == DBResult:0) return print("[Settings] Ucitavanje kuca nije uspjelo."), SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
    new broj = DB_GetRowCount(res), list[1024], red[64];
    gSettingsBroj[playerid] = 0;
    gSettingsStranica[playerid] = stranica;
    gSettingsDalje[playerid] = broj > SETTINGS_KUCE_PO_STRANICI;
    if (stranica) strcat(list, T(playerid, "Prethodna stranica\n"));
    for (new i = 0; i < broj && i < SETTINGS_KUCE_PO_STRANICI; i++)
    {
        new id = DB_GetFieldInt(res, 0);
        gSettingsKuce[playerid][gSettingsBroj[playerid]++] = id;
        format(red, sizeof red, "%s #%d\n", T(playerid, "Kuca"), id);
        strcat(list, red);
        DB_SelectNextRow(res);
    }
    DB_FreeResultSet(res);
    if (!broj && !stranica) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate kucu."));
    if (gSettingsDalje[playerid]) strcat(list, T(playerid, "Sljedeca stranica\n"));
    return PrikaziDialog(playerid, DLG_SETTINGS_KUCE, DIALOG_STYLE_LIST, T(playerid, "Odaberite kucu"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

DLG:settings_spawn(playerid, response, listitem)
{
    if (!response) return SettingsMeni(playerid);
    if (listitem == 1) return SettingsKuce(playerid, 0);
    if (listitem == 2 && !HqSpawnDostupan(playerid)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "HQ spawn nije dostupan."));
    if (listitem != 0 && listitem != 2) return 1;
    if (SettingsSpremi(playerid, listitem == 0 ? SETTINGS_POCETNI : SETTINGS_HQ, gSettingsPovratak[playerid], gSettingsLogo[playerid]))
        SendClientMessage(playerid, COLOR_INFO, T(playerid, "Mjesto spawna je promijenjeno."));
    return SettingsMeni(playerid);
}

DLG:settings_kuce(playerid, response, listitem)
{
    if (!response) return SettingsMeni(playerid);
    new stranica = gSettingsStranica[playerid];
    if (stranica && !listitem) return SettingsKuce(playerid, stranica - 1);
    new indeks = listitem - (stranica ? 1 : 0);
    if (indeks == gSettingsBroj[playerid] && gSettingsDalje[playerid]) return SettingsKuce(playerid, stranica + 1);
    if (indeks < 0 || indeks >= gSettingsBroj[playerid]) return 1;
    new odabir = KucaOdaberiSpawn(playerid, gSettingsKuce[playerid][indeks]);
    if (odabir <= 0) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, odabir < 0 ? ("Podaci nisu dostupni. Pokusajte ponovno.") : ("Nemate kucu.")));
    if (SettingsSpremi(playerid, SETTINGS_KUCA, gSettingsPovratak[playerid], gSettingsLogo[playerid]))
        SendClientMessage(playerid, COLOR_INFO, T(playerid, "Mjesto spawna je promijenjeno."));
    return SettingsMeni(playerid);
}

SettingsPogresnaLozinka(playerid)
{
    gSettingsLozinka[playerid] = 0;
    gSettingsStariHash[playerid][0] = EOS;
    gSettingsGreske[playerid]++;
    return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Pogresna lozinka."));
}

DLG:settings_stara(playerid, response, const inputtext[])
{
    if (!response) return SettingsMeni(playerid);
    if (!gUlogiran[playerid] || gSettingsLozinka[playerid]) return 1;
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT hash, salt FROM accounts WHERE id = %d", gAccountId[playerid]);
    if (res == DBResult:0) return print("[Settings] Ucitavanje lozinke nije uspjelo."), SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
    if (!DB_GetRowCount(res))
    {
        DB_FreeResultSet(res);
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
    }
    new salt[SALT_LEN + 1], hash[65];
    DB_GetFieldString(res, 0, gSettingsStariHash[playerid], sizeof gSettingsStariHash[]);
    DB_GetFieldString(res, 1, salt, sizeof salt);
    DB_FreeResultSet(res);
    if (!inputtext[0] || strlen(inputtext) > MAX_PASSWORD_LEN) return SettingsPogresnaLozinka(playerid);
    if (gSettingsStariHash[playerid][0] == '$')
    {
        gSettingsLozinka[playerid] = 1;
        bcrypt_verify(playerid, "SettingsProvjera", inputtext, gSettingsStariHash[playerid], "dd", gConnSerial[playerid], gAccountId[playerid]);
        return 1;
    }
    HashPassword(inputtext, salt, hash);
    if (strcmp(hash, gSettingsStariHash[playerid])) return SettingsPogresnaLozinka(playerid);
    gSettingsGreske[playerid] = 0;
    gSettingsLozinka[playerid] = 2;
    return PrikaziDialog(playerid, DLG_SETTINGS_NOVA, DIALOG_STYLE_PASSWORD, T(playerid, "Promjena lozinke"), T(playerid, "Unesite novu lozinku (6-64 znakova):"), T(playerid, "Potvrdi"), T(playerid, "Natrag"));
}

forward SettingsProvjera(playerid, bool:uspjeh, serijal, racun);
public SettingsProvjera(playerid, bool:uspjeh, serijal, racun)
{
    if (!IsPlayerConnected(playerid) || !gUlogiran[playerid] || gConnSerial[playerid] != serijal || gAccountId[playerid] != racun || gSettingsLozinka[playerid] != 1) return 1;
    if (!uspjeh)
    {
        return SettingsPogresnaLozinka(playerid);
    }
    gSettingsGreske[playerid] = 0;
    gSettingsLozinka[playerid] = 2;
    return PrikaziDialog(playerid, DLG_SETTINGS_NOVA, DIALOG_STYLE_PASSWORD, T(playerid, "Promjena lozinke"), T(playerid, "Unesite novu lozinku (6-64 znakova):"), T(playerid, "Potvrdi"), T(playerid, "Natrag"));
}

DLG:settings_nova(playerid, response, const inputtext[])
{
    if (!gUlogiran[playerid] || gSettingsLozinka[playerid] != 2) return 1;
    if (!response)
    {
        gSettingsLozinka[playerid] = 0;
        return SettingsMeni(playerid);
    }
    if (strlen(inputtext) < MIN_PASSWORD_LEN || strlen(inputtext) > MAX_PASSWORD_LEN)
        return PrikaziDialog(playerid, DLG_SETTINGS_NOVA, DIALOG_STYLE_PASSWORD, T(playerid, "Promjena lozinke"), T(playerid, "Unesite novu lozinku (6-64 znakova):"), T(playerid, "Potvrdi"), T(playerid, "Natrag"));
    gSettingsLozinka[playerid] = 3;
    bcrypt_hash(playerid, "SettingsLozinkaHash", inputtext, BCRYPT_COST, "dd", gConnSerial[playerid], gAccountId[playerid]);
    return 1;
}

forward SettingsLozinkaHash(playerid, hashid, serijal, racun);
public SettingsLozinkaHash(playerid, hashid, serijal, racun)
{
    new hash[BCRYPT_HASH_LENGTH];
    bcrypt_get_hash(hash);
    if (!IsPlayerConnected(playerid) || !gUlogiran[playerid] || gConnSerial[playerid] != serijal || gAccountId[playerid] != racun || gSettingsLozinka[playerid] != 3) return 1;
    gSettingsLozinka[playerid] = 0;
    if (!hash[0]) return print("[Settings] Hashiranje lozinke nije uspjelo."), SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
    new DBResult:res = DB_ExecuteQuery(gDB, "UPDATE accounts SET hash = '%q', salt = '' WHERE id = %d AND hash = '%q'", hash, racun, gSettingsStariHash[playerid]);
    gSettingsStariHash[playerid][0] = EOS;
    if (res == DBResult:0) return print("[Settings] Spremanje lozinke nije uspjelo."), SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
    DB_FreeResultSet(res);
    res = DB_ExecuteQuery(gDB, "SELECT 1 FROM accounts WHERE id = %d AND hash = '%q'", racun, hash);
    if (res == DBResult:0) return print("[Settings] Provjera spremljene lozinke nije uspjela."), SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
    new uspjeh = DB_GetRowCount(res);
    DB_FreeResultSet(res);
    if (!uspjeh) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Lozinka nije promijenjena. Pokusajte ponovno."));
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Lozinka je promijenjena."));
}
