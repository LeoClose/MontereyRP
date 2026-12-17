#define MDT_TD              128
#define MDT_TEKST           1024
#define MDT_X               120.0
#define MDT_Y               95.0

enum { MDT_POCETNA, MDT_OSOBA, MDT_VOZILO, MDT_POTJERNICE, MDT_APLIKACIJA }
enum { MTD_SAT, MTD_DATUM, MTD_JEZIK, MTD_START, MTD_UGASI, MTD_PROZOR, MTD_PROZOR_NASLOV, MTD_MIN, MTD_ZATVORI, MTD_NASLOV, MTD_TRAZI, MTD_FOTO_OKVIR, MTD_FOTO, MTD_NAZIVI, MTD_VRIJEDNOSTI, MTD_ZNACKA, MTD_KARTICA, MTD_LOCIRAJ, MTD_VEZA_NASLOV, MTD_VEZA, MTD_VEZA2, MTD_POTJERNICA, MTD_LISTA, MTD_KNASLOV, MTD_KZAG, MTD_KCRTA = MTD_KZAG + 4, MTD_KOL, MTD_AKCIJE = MTD_KOL + 4,
    MTD_APP, MTD_TRAKA = MTD_APP + MDT_APLIKACIJA, MTD_START_RED = MTD_TRAKA + MDT_APLIKACIJA, MTD_JEZIK_MENI = MTD_START_RED + MDT_APLIKACIJA, MTD_IMENOVANI = MTD_JEZIK_MENI + BROJ_JEZIKA }

static PlayerText:gMdtTd[MAX_PLAYERS][MDT_TD], gMdtBroj[MAX_PLAYERS], PlayerText:gMdt[MAX_PLAYERS][MTD_IMENOVANI], bool:gMdtOtvoren[MAX_PLAYERS], gMdtEkran[MAX_PLAYERS], gMdtMeta[MAX_PLAYERS], gMdtVeza[MAX_PLAYERS][2], gMdtPotjernica[MAX_PLAYERS];
static gMdtOtvorene[MAX_PLAYERS], gMdtOsobaZadnja[MAX_PLAYERS], gMdtVoziloZadnje[MAX_PLAYERS], bool:gMdtStart[MAX_PLAYERS], bool:gMdtJezikMeni[MAX_PLAYERS];
static gMdtPovrsinaOd[MAX_PLAYERS], gMdtPovrsinaDo[MAX_PLAYERS], gMdtProzorDo[MAX_PLAYERS], gMdtStartOd[MAX_PLAYERS];
static const gMdtAplikacije[MDT_APLIKACIJA][] = { "Policajac", "Osoba", "Vozilo", "Potjernice" };
static const gMdtBoja[MDT_APLIKACIJA] = { 0x1E5AA8FF, 0x00897BFF, 0xEF6C00FF, 0xC62828FF };
static const Float:gMdtKolX[4] = { 27.0, 78.0, 126.0, 292.0 };
enum E_MDT_IKONA { miApp, Float:miX, Float:miY, Float:miW, Float:miH, miBoja, bool:miKrug }
static const gMdtIkonaDio[][E_MDT_IKONA] = {
    { 0, 11.0, 5.0, 8.0, 8.0, 0xFFFFFFFF, true }, { 0, 8.0, 14.0, 14.0, 10.0, 0xFFFFFFFF, false }, { 0, 13.0, 17.0, 4.0, 3.0, 0xFFD54FFF, false },
    { 1, 5.0, 8.0, 20.0, 14.0, 0xFFFFFFFF, false }, { 1, 7.0, 10.0, 6.0, 8.0, 0x00897BFF, false }, { 1, 15.0, 11.0, 8.0, 1.5, 0x9E9E9EFF, false }, { 1, 15.0, 15.0, 8.0, 1.5, 0x9E9E9EFF, false }, { 1, 15.0, 19.0, 6.0, 1.5, 0x9E9E9EFF, false },
    { 2, 10.0, 9.0, 10.0, 6.0, 0xFFFFFFFF, false }, { 2, 5.0, 14.0, 20.0, 6.0, 0xFFFFFFFF, false }, { 2, 7.0, 18.0, 5.0, 5.0, 0x212121FF, true }, { 2, 18.0, 18.0, 5.0, 5.0, 0x212121FF, true },
    { 3, 7.0, 5.0, 16.0, 20.0, 0xFFFFFFFF, false }, { 3, 9.0, 7.0, 12.0, 3.0, 0xC62828FF, false }, { 3, 12.0, 12.0, 6.0, 6.0, 0x424242FF, true }, { 3, 10.0, 20.0, 10.0, 1.5, 0x9E9E9EFF, false }
};

InitMdt()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS police_records (id INTEGER PRIMARY KEY AUTOINCREMENT, account INTEGER NOT NULL, type INTEGER NOT NULL, reason TEXT NOT NULL, officer TEXT NOT NULL, created INTEGER NOT NULL)"));
}

MdtZapis(racun, tip, const razlog[], policajac, const izdao[] = "")
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO police_records (account, type, reason, officer, created) VALUES (%d, %d, '%q', '%q', %d)", racun, tip, razlog, izdao[0] ? izdao : GetRPIme(policajac), gettime()));
}

static PlayerText:MdtKutija(playerid, Float:x, Float:y, Float:w, Float:h, boja, const slika[] = "LD_SPAC:white")
{
    return gMdtTd[playerid][gMdtBroj[playerid]++] = strcmp(slika, "LD_SPAC:white") ? TdSlika(playerid, MDT_X + x, MDT_Y + y, w, h, boja, slika) : TdKutija(playerid, MDT_X + x, MDT_Y + y, w, h, boja);
}

static PlayerText:MdtTekst(playerid, Float:x, Float:y, const tekst[], boja, Float:sirina, Float:visina, TEXT_DRAW_FONT:font = TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN:poravnanje = TEXT_DRAW_ALIGN_LEFT)
{
    return gMdtTd[playerid][gMdtBroj[playerid]++] = TdTekst(playerid, MDT_X + x, MDT_Y + y, tekst, boja, sirina, visina, font, poravnanje);
}

static PlayerText:MdtGumb(playerid, Float:x, Float:y, Float:w, boja, const tekst[], bool:sitno = false)
{
    new PlayerText:td = sitno ? MdtTekst(playerid, x, y, tekst, 0xFFFFFFFF, 0.17, 0.85, TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER) : MdtTekst(playerid, x, y, tekst, 0xFFFFFFFF, 0.16, 0.8, TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, boja);
    PlayerTextDrawTextSize(playerid, td, 10.0, w);
    PlayerTextDrawSetSelectable(playerid, td, true);
    return td;
}

static PlayerText:MdtRed(playerid, Float:x, Float:y, Float:w, const tekst[])
{
    new PlayerText:td = MdtTekst(playerid, x, y, tekst, 0xFFFFFFFF, 0.15, 0.74, TEXT_DRAW_FONT_1);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, 0x24344AFF);
    PlayerTextDrawTextSize(playerid, td, MDT_X + x + w, 10.0);
    PlayerTextDrawSetSelectable(playerid, td, true);
    return td;
}

static MdtPostavi(playerid, dio, const tekst[])
{
    TdTekstAko(playerid, gMdt[playerid][dio], tekst[0] ? tekst : "_");
    return 1;
}

static MdtRaspon(playerid, od, doo, bool:vidljivo)
{
    for (new i = od; i < doo; i++)
    {
        if (vidljivo) PlayerTextDrawShow(playerid, gMdtTd[playerid][i]);
        else PlayerTextDrawHide(playerid, gMdtTd[playerid][i]);
    }
}

static MdtImenovani(playerid, od, broj, bool:vidljivo)
{
    for (new i = od; i < od + broj; i++)
    {
        if (vidljivo) PlayerTextDrawShow(playerid, gMdt[playerid][i]);
        else PlayerTextDrawHide(playerid, gMdt[playerid][i]);
    }
}

static MdtZnacka(playerid, const tekst[], boja)
{
    if (!tekst[0])
    {
        PlayerTextDrawHide(playerid, gMdt[playerid][MTD_ZNACKA]);
        return;
    }
    TdTekstAko(playerid, gMdt[playerid][MTD_ZNACKA], tekst);
    PlayerTextDrawBoxColour(playerid, gMdt[playerid][MTD_ZNACKA], boja);
    PlayerTextDrawShow(playerid, gMdt[playerid][MTD_ZNACKA]);
}

static MdtFoto(playerid, model, bool:vozilo = false)
{
    if (model < 0)
    {
        PlayerTextDrawHide(playerid, gMdt[playerid][MTD_FOTO]);
        PlayerTextDrawHide(playerid, gMdt[playerid][MTD_FOTO_OKVIR]);
        return;
    }
    PlayerTextDrawSetPreviewModel(playerid, gMdt[playerid][MTD_FOTO], model);
    if (vozilo) PlayerTextDrawSetPreviewRot(playerid, gMdt[playerid][MTD_FOTO], -15.0, 0.0, -35.0, 1.0);
    else PlayerTextDrawSetPreviewRot(playerid, gMdt[playerid][MTD_FOTO], 0.0, 0.0, 0.0, 1.0);
    PlayerTextDrawShow(playerid, gMdt[playerid][MTD_FOTO_OKVIR]);
    PlayerTextDrawShow(playerid, gMdt[playerid][MTD_FOTO]);
}

static MdtLocirajGumb(playerid)
{
    new prati = PolicijaLocira(playerid), t = gMdtMeta[playerid], PlayerText:td = gMdt[playerid][MTD_LOCIRAJ];
    if (t == MAX_PLAYERS || (prati == INVALID_PLAYER_ID && (t == INVALID_PLAYER_ID || t == -1 || t == playerid)))
    {
        PlayerTextDrawHide(playerid, td);
        return;
    }
    if (prati != INVALID_PLAYER_ID && (t == INVALID_PLAYER_ID || t == -1 || t == prati || t == playerid))
    {
        PlayerTextDrawBoxColour(playerid, td, 0x2C5A8CFF);
        TdTekstAko(playerid, td, T(playerid, "PREKINI PRACENJE"));
    }
    else if (GetWanted(t))
    {
        PlayerTextDrawBoxColour(playerid, td, 0x2C5A8CFF);
        TdTekstAko(playerid, td, T(playerid, "LOCIRAJ"));
    }
    else
    {
        PlayerTextDrawHide(playerid, td);
        return;
    }
    PlayerTextDrawShow(playerid, td);
    PlayerTextDrawShow(playerid, gMdt[playerid][MTD_AKCIJE]);
}

static MdtTablica(playerid, bool:velika, const naslov[], const z0[], const z1[], const z2[], const z3[], const k0[], const k1[], const k2[], const k3[])
{
    new Float:y = MDT_Y + (velika ? 50.0 : 134.0);
    PlayerTextDrawShow(playerid, gMdt[playerid][velika ? MTD_LISTA : MTD_KARTICA]);
    PlayerTextDrawHide(playerid, gMdt[playerid][velika ? MTD_KARTICA : MTD_LISTA]);
    PlayerTextDrawSetPos(playerid, gMdt[playerid][MTD_KNASLOV], MDT_X + 28.0, y + 3.0);
    MdtPostavi(playerid, MTD_KNASLOV, naslov);
    PlayerTextDrawShow(playerid, gMdt[playerid][MTD_KNASLOV]);
    for (new c = 0; c < 4; c++)
    {
        PlayerTextDrawSetPos(playerid, gMdt[playerid][MTD_KZAG + c], MDT_X + gMdtKolX[c], y + 14.0);
        MdtPostavi(playerid, MTD_KZAG + c, c == 0 ? z0 : c == 1 ? z1 : c == 2 ? z2 : z3);
        MdtImenovani(playerid, MTD_KZAG + c, 1, (c == 0 ? z0[0] : c == 1 ? z1[0] : c == 2 ? z2[0] : z3[0]) != EOS);
        PlayerTextDrawSetPos(playerid, gMdt[playerid][MTD_KOL + c], MDT_X + gMdtKolX[c], y + (z0[0] ? 24.0 : 14.0));
        MdtPostavi(playerid, MTD_KOL + c, c == 0 ? k0 : c == 1 ? k1 : c == 2 ? k2 : k3);
        PlayerTextDrawShow(playerid, gMdt[playerid][MTD_KOL + c]);
    }
    PlayerTextDrawSetPos(playerid, gMdt[playerid][MTD_KCRTA], MDT_X + 26.0, y + 21.0);
    MdtImenovani(playerid, MTD_KCRTA, 1, z0[0] != EOS);
    return 1;
}

static MdtPoruka(playerid, const tekst[])
{
    return MdtTablica(playerid, false, "", "", "", "", "", tekst, "", "", "");
}

static MdtVeze(playerid, const naslov[], const prva[], const druga[])
{
    if (!naslov[0])
    {
        for (new i = MTD_VEZA_NASLOV; i <= MTD_VEZA2; i++) PlayerTextDrawHide(playerid, gMdt[playerid][i]);
        return;
    }
    MdtPostavi(playerid, MTD_VEZA_NASLOV, naslov);
    PlayerTextDrawShow(playerid, gMdt[playerid][MTD_VEZA_NASLOV]);
    MdtPostavi(playerid, MTD_VEZA, prva);
    MdtPostavi(playerid, MTD_VEZA2, druga);
    MdtImenovani(playerid, MTD_VEZA, 1, prva[0] != EOS);
    MdtImenovani(playerid, MTD_VEZA2, 1, druga[0] != EOS);
}

static MdtStart(playerid, bool:otvori)
{
    gMdtStart[playerid] = otvori;
    if (gMdtEkran[playerid] == -1) MdtRaspon(playerid, gMdtPovrsinaOd[playerid], gMdtPovrsinaDo[playerid], !otvori);
    MdtRaspon(playerid, gMdtStartOd[playerid], gMdtBroj[playerid], otvori);
}

static MdtJezikMeni(playerid, bool:otvori)
{
    gMdtJezikMeni[playerid] = otvori;
    MdtImenovani(playerid, MTD_JEZIK_MENI, BROJ_JEZIKA, otvori);
}

static MdtTraka(playerid)
{
    new k = 0;
    for (new i = 0; i < MDT_APLIKACIJA; i++)
    {
        new PlayerText:td = gMdt[playerid][MTD_TRAKA + i];
        if (!(gMdtOtvorene[playerid] & (1 << i)))
        {
            PlayerTextDrawHide(playerid, td);
            continue;
        }
        PlayerTextDrawSetPos(playerid, td, MDT_X + 52.0 + 47.0 * float(k++), MDT_Y + 243.0);
        PlayerTextDrawBoxColour(playerid, td, gMdtEkran[playerid] == i ? 0xFFFFFF44 : 0xFFFFFF16);
        PlayerTextDrawShow(playerid, td);
    }
}

static MdtSakrijDinamicne(playerid)
{
    for (new i = MTD_TRAZI; i < MTD_APP; i++)
        if (i != MTD_NAZIVI && i != MTD_VRIJEDNOSTI) PlayerTextDrawHide(playerid, gMdt[playerid][i]);
}

static MdtPovrsina(playerid)
{
    gMdtEkran[playerid] = -1;
    gMdtMeta[playerid] = MAX_PLAYERS;
    gMdtStart[playerid] = false;
    MdtRaspon(playerid, gMdtStartOd[playerid], gMdtBroj[playerid], false);
    MdtJezikMeni(playerid, false);
    MdtRaspon(playerid, gMdtPovrsinaDo[playerid], gMdtProzorDo[playerid], false);
    MdtSakrijDinamicne(playerid);
    MdtRaspon(playerid, gMdtPovrsinaOd[playerid], gMdtPovrsinaDo[playerid], true);
    MdtTraka(playerid);
}

static MdtEkran(playerid, ekran, const naslov[])
{
    gMdtEkran[playerid] = ekran;
    gMdtOtvorene[playerid] |= 1 << ekran;
    gMdtMeta[playerid] = MAX_PLAYERS;
    MdtStart(playerid, false);
    MdtJezikMeni(playerid, false);
    MdtRaspon(playerid, gMdtPovrsinaOd[playerid], gMdtPovrsinaDo[playerid], false);
    TdBoja(playerid, gMdt[playerid][MTD_PROZOR], gMdtBoja[ekran]);
    MdtPostavi(playerid, MTD_PROZOR_NASLOV, T(playerid, gMdtAplikacije[ekran]));
    MdtRaspon(playerid, gMdtPovrsinaDo[playerid], gMdtProzorDo[playerid], true);
    MdtSakrijDinamicne(playerid);
    if (ekran == MDT_OSOBA || ekran == MDT_VOZILO) PlayerTextDrawShow(playerid, gMdt[playerid][MTD_TRAZI]);
    MdtPostavi(playerid, MTD_NASLOV, naslov);
    MdtTraka(playerid);
}

static MdtDosje(playerid, racun, k0[], k1[], k2[], k3[], size)
{
    new red[128], DBResult:res = DB_ExecuteQuery(gDB, "SELECT strftime('%%d.%%m.%%Y', created, 'unixepoch'), type, substr(reason, 1, 38), officer, paid FROM (SELECT created, type, reason, officer, 1 AS paid FROM police_records WHERE account = %d UNION ALL SELECT created, 2, reason || ' ($' || amount || ')', officer, paid FROM fines WHERE account = %d) ORDER BY created DESC LIMIT 7", racun, racun);
    new n = DB_GetRowCount(res);
    for (new i = 0; i < n; i++, DB_SelectNextRow(res))
    {
        new kada[12], razlog[72], policajac[MAX_PLAYER_NAME + 1], tip = DB_GetFieldInt(res, 1);
        DB_GetFieldString(res, 0, kada, sizeof kada);
        DB_GetFieldString(res, 2, razlog, sizeof razlog);
        DB_GetFieldString(res, 3, policajac, sizeof policajac);
        TdCisti(razlog);
        TdCisti(policajac);
        if (strlen(k2) + strlen(razlog) + 48 >= size) break;
        format(red, sizeof red, "~s~%s~n~", kada);
        strcat(k0, red, size);
        format(red, sizeof red, "%s%s~n~", tip == ZAPIS_POTJERNICA ? ("~r~~h~") : tip == ZAPIS_UHICENJE ? ("~y~") : ("~b~~h~~h~"), T(playerid, tip == ZAPIS_POTJERNICA ? ("Potjernica") : tip == ZAPIS_UHICENJE ? ("Uhicenje") : ("Kazna")));
        strcat(k1, red, size);
        format(red, sizeof red, "~s~%s%s~n~", razlog, DB_GetFieldInt(res, 4) ? ("") : T(playerid, " ~r~neplaceno"));
        strcat(k2, red, size);
        format(red, sizeof red, "~s~%s~n~", policajac);
        strcat(k3, red, size);
    }
    DB_FreeResultSet(res);
    if (!n) strcat(k2, T(playerid, "Nema zapisa."), size);
}

static MdtPocetna(playerid)
{
    new tekst[256], d, m, g, sat, minuta, ime[MAX_ORG_NAME], rang[ORG_RANK_LEN] = "-";
    VrijemeLokalno(g, m, d, sat, minuta);
    GetOrgIme(gOrg[playerid], ime);
    if (gOrgRank[playerid][0]) strcopy(rang, gOrgRank[playerid]);
    TdCisti(rang);
    TdCisti(ime);
    MdtEkran(playerid, MDT_POCETNA, T(playerid, "POLICAJAC"));
    format(tekst, sizeof tekst, "%s~n~%s~n~%s~n~%s", T(playerid, "Policajac"), T(playerid, "Rang"), T(playerid, "Jedinica"), T(playerid, "Datum"));
    MdtPostavi(playerid, MTD_NAZIVI, tekst);
    format(tekst, sizeof tekst, "%s~n~%s~n~%s~n~%02d.%02d.%d %02d:%02d", GetRPIme(playerid), rang, ime, d, m, g, sat, minuta);
    MdtPostavi(playerid, MTD_VRIJEDNOSTI, tekst);
    MdtFoto(playerid, GetPlayerSkin(playerid));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT COUNT(*) FROM accounts WHERE wanted > 0");
    format(tekst, sizeof tekst, T(playerid, "~w~Aktivnih potjernica: ~r~%d"), DB_GetFieldInt(res, 0));
    DB_FreeResultSet(res);
    MdtTablica(playerid, false, T(playerid, "PREGLED"), "", "", "", "", tekst, "", "", "");
    MdtZnacka(playerid, T(playerid, "NA DUZNOSTI"), 0x2E7D32FF);
    gMdtMeta[playerid] = INVALID_PLAYER_ID;
    MdtLocirajGumb(playerid);
}

static MdtPotjernice(playerid)
{
    new k[4][MDT_TEKST / 2], red[96], DBResult:res = DB_ExecuteQuery(gDB, "SELECT replace(a.name, '_', ' '), a.wanted, IFNULL((SELECT substr(reason, 1, 40) FROM police_records WHERE account = a.id AND type = %d ORDER BY id DESC LIMIT 1), '-'), IFNULL((SELECT officer FROM police_records WHERE account = a.id AND type = %d ORDER BY id DESC LIMIT 1), '-') FROM accounts a WHERE a.wanted > 0 ORDER BY a.wanted DESC, a.name LIMIT 16", ZAPIS_POTJERNICA, ZAPIS_POTJERNICA);
    new n = DB_GetRowCount(res);
    MdtEkran(playerid, MDT_POTJERNICE, T(playerid, "POTJERNICE"));
    MdtPostavi(playerid, MTD_NAZIVI, "_");
    MdtPostavi(playerid, MTD_VRIJEDNOSTI, "_");
    for (new i = 0; i < n; i++, DB_SelectNextRow(res))
    {
        new ime[MAX_PLAYER_NAME + 1], razlog[64], izdao[MAX_PLAYER_NAME + 1], razina = DB_GetFieldInt(res, 1);
        DB_GetFieldString(res, 0, ime, sizeof ime);
        DB_GetFieldString(res, 2, razlog, sizeof razlog);
        DB_GetFieldString(res, 3, izdao, sizeof izdao);
        TdCisti(ime);
        TdCisti(razlog);
        TdCisti(izdao);
        format(red, sizeof red, "%s%d~n~", razina >= 4 ? ("~r~~h~") : razina >= 2 ? ("~y~") : ("~w~"), razina);
        strcat(k[0], red);
        format(red, sizeof red, "~w~%s~n~", ime);
        strcat(k[1], red);
        format(red, sizeof red, "~s~%s~n~", razlog);
        strcat(k[2], red);
        format(red, sizeof red, "~s~%s~n~", izdao);
        strcat(k[3], red);
    }
    DB_FreeResultSet(res);
    if (!n) strcat(k[1], T(playerid, "Nitko nije trazen."));
    MdtTablica(playerid, true, T(playerid, "TRAZENE OSOBE"), T(playerid, "RAZINA"), T(playerid, "IME"), T(playerid, "RAZLOG"), T(playerid, "IZDAO"), k[0], k[1], k[2], k[3]);
    if (n)
    {
        format(red, sizeof red, T(playerid, "%d TRAZENIH"), n);
        MdtZnacka(playerid, red, 0xB71C1CFF);
    }
}

static MdtOsoba(playerid, const unos[])
{
    new racun = 0, trazi[MAX_PLAYER_NAME + 1];
    strcopy(trazi, unos);
    for (new i = 0; trazi[i]; i++) if (trazi[i] == ' ') trazi[i] = '_';
    new DBResult:r = DB_ExecuteQuery(gDB, "SELECT id FROM accounts WHERE name = '%q' COLLATE NOCASE", trazi);
    if (DB_GetRowCount(r)) racun = DB_GetFieldInt(r, 0);
    DB_FreeResultSet(r);
    return MdtOsobaRacun(playerid, racun);
}

static MdtOsobaRacun(playerid, racun)
{
    new target = racun ? IgracRacuna(racun) : INVALID_PLAYER_ID;
    MdtEkran(playerid, MDT_OSOBA, T(playerid, "OSOBA"));
    if (!racun)
    {
        MdtPostavi(playerid, MTD_NAZIVI, "_");
        MdtPostavi(playerid, MTD_VRIJEDNOSTI, "_");
        return MdtPoruka(playerid, T(playerid, "Osoba nije pronadena u bazi."));
    }
    gMdtOsobaZadnja[playerid] = racun;
    new tekst[MDT_TEKST], red[96], ime[MAX_PLAYER_NAME + 1], broj[16], DBResult:res = DB_ExecuteQuery(gDB, "SELECT replace(a.name, '_', ' '), a.wanted, IFNULL((SELECT number FROM phone_numbers WHERE account = a.id), '-'), a.zatvor, IFNULL((SELECT skin FROM player_style WHERE account = a.id), -1), a.vozacka, a.oruzje_dozvola FROM accounts a WHERE a.id = %d", racun);
    DB_GetFieldString(res, 0, ime, sizeof ime);
    DB_GetFieldString(res, 2, broj, sizeof broj);
    new wanted = DB_GetFieldInt(res, 1), zatvor = DB_GetFieldInt(res, 3), skin = DB_GetFieldInt(res, 4), vozacka = DB_GetFieldInt(res, 5), oruzje = DB_GetFieldInt(res, 6);
    DB_FreeResultSet(res);
    TdCisti(ime);
    TdCisti(broj);
    MdtFoto(playerid, target != INVALID_PLAYER_ID ? GetPlayerSkin(target) : skin < 0 ? 0 : skin);
    format(tekst, sizeof tekst, "%s~n~%s~n~%s~n~%s~n~%s~n~%s", T(playerid, "Ime"), T(playerid, "Telefon"), T(playerid, "Vozacka dozvola"), T(playerid, "Dozvola za oruzje"), T(playerid, "Zadnja lokacija"), T(playerid, "Kuca"));
    MdtPostavi(playerid, MTD_NAZIVI, tekst);
    format(tekst, sizeof tekst, "%s~n~%s~n~%s~w~~n~%s~w~~n~", ime, broj, vozacka ? T(playerid, "~g~Ima") : T(playerid, "~r~Nema"), oruzje ? T(playerid, "~g~Ima") : T(playerid, "~r~Nema"));
    new Float:lx, Float:ly, kada = target != INVALID_PLAYER_ID ? PolicijaTrag(target, lx, ly) : 0;
    if (kada)
    {
        format(red, sizeof red, T(playerid, "%s (prije %d min)~n~"), CestaZona(lx, ly), (gettime() - kada) / 60);
        strcat(tekst, red);
    }
    else
    {
        strcat(tekst, T(playerid, "Nepoznata"));
        strcat(tekst, "~n~");
    }
    new veza[2][32];
    gMdtVeza[playerid][0] = 0;
    gMdtVeza[playerid][1] = 0;
    res = DB_ExecuteQuery(gDB, "SELECT id, model FROM player_vehicles WHERE owner = %d LIMIT 2", racun);
    new n = DB_GetRowCount(res);
    for (new i = 0; i < n; i++, DB_SelectNextRow(res))
    {
        new v = VlasnikPoDb(DB_GetFieldInt(res, 0)), tablica[12] = "-";
        if (v) VoziloTablica(v, tablica);
        gMdtVeza[playerid][i] = v;
        format(veza[i], sizeof veza[], "%s %s", gImenaVozila[DB_GetFieldInt(res, 1) - 400], tablica);
    }
    DB_FreeResultSet(res);
    res = DB_ExecuteQuery(gDB, "SELECT x, y FROM houses WHERE owner = %d LIMIT 1", racun);
    if (DB_GetRowCount(res)) strcat(tekst, CestaZona(DB_GetFieldFloat(res, 0), DB_GetFieldFloat(res, 1)));
    else strcat(tekst, "-");
    DB_FreeResultSet(res);
    MdtPostavi(playerid, MTD_VRIJEDNOSTI, tekst);
    format(red, sizeof red, "%s:", T(playerid, "Vozila"));
    if (n) MdtVeze(playerid, red, veza[0], n > 1 ? veza[1] : (""));
    else
    {
        strcat(red, " -");
        MdtVeze(playerid, red, "", "");
    }
    new k[4][MDT_TEKST / 2];
    MdtDosje(playerid, racun, k[0], k[1], k[2], k[3], MDT_TEKST / 2);
    MdtTablica(playerid, false, T(playerid, "DOSJE"), T(playerid, "DATUM"), T(playerid, "VRSTA"), T(playerid, "OPIS"), T(playerid, "SLUZBENIK"), k[0], k[1], k[2], k[3]);
    if (zatvor) MdtZnacka(playerid, T(playerid, "U ZATVORU"), 0xE65100FF);
    else if (wanted)
    {
        format(red, sizeof red, T(playerid, "TRAZEN (%d)"), wanted);
        MdtZnacka(playerid, red, 0xB71C1CFF);
    }
    else MdtZnacka(playerid, T(playerid, "CIST"), 0x2E7D32FF);
    gMdtMeta[playerid] = target == INVALID_PLAYER_ID ? -1 : target;
    gMdtPotjernica[playerid] = racun;
    if (racun != gAccountId[playerid])
    {
        PlayerTextDrawShow(playerid, gMdt[playerid][MTD_POTJERNICA]);
        PlayerTextDrawShow(playerid, gMdt[playerid][MTD_AKCIJE]);
    }
    MdtLocirajGumb(playerid);
    return 1;
}

bool:VoziloRegistrirano(v)
{
    return VoziloVlasnikRacun(v) > 0 || gOrgVehOrg[v] > 0;
}

VoziloVlasnikRacun(v)
{
    new racun = VlasnikVozila(v);
    return racun == VLASNIK_PIJACA ? 0 : racun;
}

static MdtVozilo(playerid, const unos[])
{
    new v = 0;
    for (new i = 0; unos[i] && v < MAX_VEHICLES; i++) if ('0' <= unos[i] <= '9') v = v * 10 + unos[i] - '0';
    MdtEkran(playerid, MDT_VOZILO, T(playerid, "VOZILO"));
    if (v <= 0 || v >= MAX_VEHICLES || !GetVehicleModel(v))
    {
        MdtPostavi(playerid, MTD_NAZIVI, "_");
        MdtPostavi(playerid, MTD_VRIJEDNOSTI, "_");
        return MdtPoruka(playerid, T(playerid, "Vozilo s tim tablicama nije pronadeno."));
    }
    gMdtVoziloZadnje[playerid] = v;
    new tekst[MDT_TEKST], vlasnik[MAX_ORG_NAME], tablica[12], racun = VlasnikVozila(v), model = GetVehicleModel(v), wanted = 0;
    if (!VlasnikIme(v, vlasnik) && !GetOrgIme(gOrgVehOrg[v], vlasnik)) strcat(vlasnik, T(playerid, "Grad Los Santos"));
    VoziloTablica(v, tablica);
    TdCisti(vlasnik);
    MdtFoto(playerid, model, true);
    format(tekst, sizeof tekst, "%s~n~%s~n~%s~n~%s", T(playerid, "Tablice"), T(playerid, "Model"), T(playerid, "Vlasnik"), T(playerid, "Registrirano"));
    MdtPostavi(playerid, MTD_NAZIVI, tekst);
    format(tekst, sizeof tekst, "%s~n~%s~n~%s~n~%s", tablica, gImenaVozila[model - 400], vlasnik, VoziloRegistrirano(v) ? T(playerid, "~g~Da") : T(playerid, "~r~Ne"));
    MdtPostavi(playerid, MTD_VRIJEDNOSTI, tekst);
    new k[4][MDT_TEKST / 2];
    if (racun > 0 && racun != VLASNIK_PIJACA)
    {
        new DBResult:res = DB_ExecuteQuery(gDB, "SELECT wanted FROM accounts WHERE id = %d", racun);
        if (DB_GetRowCount(res)) wanted = DB_GetFieldInt(res, 0);
        DB_FreeResultSet(res);
        MdtDosje(playerid, racun, k[0], k[1], k[2], k[3], MDT_TEKST / 2);
    }
    else strcat(k[2], T(playerid, "Nema zapisa."));
    MdtTablica(playerid, false, T(playerid, "DOSJE VLASNIKA"), T(playerid, "DATUM"), T(playerid, "VRSTA"), T(playerid, "OPIS"), T(playerid, "SLUZBENIK"), k[0], k[1], k[2], k[3]);
    if (racun > 0 && racun != VLASNIK_PIJACA)
    {
        new red[32];
        gMdtVeza[playerid][0] = racun;
        format(red, sizeof red, "%s:", T(playerid, "Vlasnik"));
        MdtVeze(playerid, red, vlasnik, "");
    }
    if (wanted) MdtZnacka(playerid, T(playerid, "VLASNIK TRAZEN"), 0xB71C1CFF);
    else MdtZnacka(playerid, T(playerid, "UREDNO"), 0x2E7D32FF);
    return 1;
}

static MdtUgradi(playerid, Float:y)
{
    UnosUgradi(playerid, MDT_X + 22.0, MDT_Y + y, 356.0, false, 0x132233FF, 0x0A1420FF, 0xFFFFFFFF, 0x5B8DBFFF);
}

static MdtTraziDialog(playerid, app)
{
    MdtStart(playerid, false);
    if (gMdtEkran[playerid] != app)
    {
        MdtEkran(playerid, app, T(playerid, app == MDT_OSOBA ? ("OSOBA") : ("VOZILO")));
        MdtPostavi(playerid, MTD_NAZIVI, "_");
        MdtPostavi(playerid, MTD_VRIJEDNOSTI, "_");
    }
    MdtUgradi(playerid, 50.0);
    if (app == MDT_OSOBA) PrikaziDialog(playerid, DLG_MDT_OSOBA, DIALOG_STYLE_INPUT, T(playerid, "MDT - Osoba"), T(playerid, "Unesite ime i prezime:"), T(playerid, "Trazi"), T(playerid, "Natrag"));
    else PrikaziDialog(playerid, DLG_MDT_VOZILO, DIALOG_STYLE_INPUT, T(playerid, "MDT - Vozilo"), T(playerid, "Unesite tablice (npr. LS-0042):"), T(playerid, "Trazi"), T(playerid, "Natrag"));
}

static MdtApp(playerid, app, bool:novo)
{
    switch (app)
    {
        case MDT_POCETNA: MdtPocetna(playerid);
        case MDT_POTJERNICE: MdtPotjernice(playerid);
        case MDT_OSOBA:
        {
            if (novo || !gMdtOsobaZadnja[playerid]) MdtTraziDialog(playerid, app);
            else MdtOsobaRacun(playerid, gMdtOsobaZadnja[playerid]);
        }
        case MDT_VOZILO:
        {
            new unos[8];
            if (novo || !gMdtVoziloZadnje[playerid] || !GetVehicleModel(gMdtVoziloZadnje[playerid])) MdtTraziDialog(playerid, app);
            else
            {
                valstr(unos, gMdtVoziloZadnje[playerid]);
                MdtVozilo(playerid, unos);
            }
        }
    }
    return 1;
}

MdtSat(const vrijeme[], const datum[])
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gMdtOtvoren[i]) continue;
        TdTekstAko(i, gMdt[i][MTD_SAT], vrijeme);
        TdTekstAko(i, gMdt[i][MTD_DATUM], datum);
    }
}

static MdtOtvori(playerid)
{
    new sat, minuta, vrijeme[8], datum[12], g, m, d;
    VrijemeLokalno(g, m, d, sat, minuta);
    format(vrijeme, sizeof vrijeme, "%02d:%02d", sat, minuta);
    format(datum, sizeof datum, "%02d.%02d.%d", d, m, g);
    gMdtOtvoren[playerid] = true;
    gMdtBroj[playerid] = 0;
    gMdtOtvorene[playerid] = 0;
    gMdtOsobaZadnja[playerid] = 0;
    gMdtVoziloZadnje[playerid] = 0;
    gMdtStart[playerid] = false;
    gMdtJezikMeni[playerid] = false;
    MdtKutija(playerid, 0.0, 0.0, 400.0, 262.0, 0x0A0A0AFF);
    MdtKutija(playerid, -14.0, 262.0, 428.0, 12.0, 0x1A1A1AFF);
    MdtKutija(playerid, 170.0, 270.0, 60.0, 3.0, 0x0A0A0AFF);
    MdtKutija(playerid, 198.0, 1.0, 4.0, 2.0, 0x3A3A3AFF);
    MdtKutija(playerid, 4.0, 4.0, 392.0, 234.0, 0x0B1E33FF);
    MdtKutija(playerid, 4.0, 4.0, 392.0, 117.0, 0x10294AFF);
    MdtKutija(playerid, 4.0, 4.0, 392.0, 50.0, 0x16345CFF);
    MdtTekst(playerid, 290.0, 95.0, "LSPD", 0xFFFFFF22, 0.9, 3.0, TEXT_DRAW_FONT_0, TEXT_DRAW_ALIGN_CENTER);
    MdtTekst(playerid, 290.0, 128.0, T(playerid, "MOBILNI PODATKOVNI TERMINAL"), 0xFFFFFF33, 0.15, 0.7, TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER);
    MdtKutija(playerid, 4.0, 238.0, 392.0, 20.0, 0x0D141CF2);
    gMdt[playerid][MTD_START] = MdtKutija(playerid, 8.0, 240.0, 16.0, 16.0, 0x00000001);
    PlayerTextDrawSetSelectable(playerid, gMdt[playerid][MTD_START], true);
    MdtKutija(playerid, 9.0, 241.0, 14.0, 14.0, 0xD4AF37FF, "LD_POOL:ball");
    MdtKutija(playerid, 12.5, 244.5, 7.0, 7.0, 0x0D141CFF, "LD_POOL:ball");
    gMdt[playerid][MTD_JEZIK] = MdtGumb(playerid, 336.0, 243.5, 16.0, 0xFFFFFF01, T(playerid, "HR"), true);
    gMdt[playerid][MTD_SAT] = MdtTekst(playerid, 390.0, 240.0, vrijeme, 0xFFFFFFFF, 0.16, 0.75, TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_RIGHT);
    gMdt[playerid][MTD_DATUM] = MdtTekst(playerid, 390.0, 248.0, datum, 0xFFFFFFFF, 0.16, 0.75, TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_RIGHT);
    gMdtPovrsinaOd[playerid] = gMdtBroj[playerid];
    for (new i = 0; i < MDT_APLIKACIJA; i++)
    {
        new Float:x = 16.0, Float:y = 12.0 + float(i) * 42.0;
        gMdt[playerid][MTD_APP + i] = MdtKutija(playerid, x, y, 30.0, 30.0, gMdtBoja[i]);
        PlayerTextDrawSetSelectable(playerid, gMdt[playerid][MTD_APP + i], true);
        for (new di = 0; di < sizeof gMdtIkonaDio; di++)
            if (gMdtIkonaDio[di][miApp] == i) MdtKutija(playerid, x + gMdtIkonaDio[di][miX], y + gMdtIkonaDio[di][miY], gMdtIkonaDio[di][miW], gMdtIkonaDio[di][miH], gMdtIkonaDio[di][miBoja], gMdtIkonaDio[di][miKrug] ? ("LD_POOL:ball") : ("LD_SPAC:white"));
        PlayerTextDrawSetShadow(playerid, MdtTekst(playerid, x + 15.0, y + 32.0, T(playerid, gMdtAplikacije[i]), 0xFFFFFFFF, 0.15, 0.75, TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER), 1);
    }
    gMdtPovrsinaDo[playerid] = gMdtBroj[playerid];
    MdtKutija(playerid, 14.0, 10.0, 372.0, 222.0, 0x0F1A27FF);
    gMdt[playerid][MTD_PROZOR] = MdtKutija(playerid, 14.0, 10.0, 372.0, 16.0, gMdtBoja[0]);
    gMdt[playerid][MTD_PROZOR_NASLOV] = MdtTekst(playerid, 22.0, 13.0, "_", 0xFFFFFFFF, 0.18, 0.85, TEXT_DRAW_FONT_1);
    gMdt[playerid][MTD_MIN] = MdtGumb(playerid, 352.0, 13.0, 12.0, 0xFFFFFF01, "-", true);
    gMdt[playerid][MTD_ZATVORI] = MdtGumb(playerid, 371.0, 13.0, 16.0, 0xE81123FF, "X", true);
    gMdt[playerid][MTD_NASLOV] = MdtTekst(playerid, 22.0, 30.0, "_", 0xFFFFFFFF, 0.26, 1.2);
    MdtKutija(playerid, 22.0, 45.0, 356.0, 1.0, 0x2E4A68FF);
    gMdt[playerid][MTD_NAZIVI] = MdtTekst(playerid, 96.0, 52.0, "_", 0x8AA0B6FF, 0.17, 0.9, TEXT_DRAW_FONT_1);
    gMdt[playerid][MTD_VRIJEDNOSTI] = MdtTekst(playerid, 176.0, 52.0, "_", 0xFFFFFFFF, 0.17, 0.9, TEXT_DRAW_FONT_1);
    gMdtProzorDo[playerid] = gMdtBroj[playerid];
    gMdt[playerid][MTD_KARTICA] = MdtKutija(playerid, 22.0, 134.0, 356.0, 94.0, 0x132233FF);
    gMdt[playerid][MTD_LISTA] = MdtKutija(playerid, 22.0, 50.0, 356.0, 178.0, 0x132233FF);
    gMdt[playerid][MTD_KNASLOV] = MdtTekst(playerid, 28.0, 137.0, "_", 0x5B8DBFFF, 0.17, 0.8);
    for (new c = 0; c < 4; c++) gMdt[playerid][MTD_KZAG + c] = MdtTekst(playerid, gMdtKolX[c], 148.0, "_", 0x6F86A0FF, 0.13, 0.6);
    gMdt[playerid][MTD_KCRTA] = MdtKutija(playerid, 26.0, 155.0, 348.0, 1.0, 0x24405FFF);
    for (new c = 0; c < 4; c++) gMdt[playerid][MTD_KOL + c] = MdtTekst(playerid, gMdtKolX[c], 158.0, "_", c == 3 ? 0x8AA0B6FF : 0xDCE4ECFF, 0.15, 0.78, TEXT_DRAW_FONT_1);
    gMdt[playerid][MTD_TRAZI] = MdtGumb(playerid, 270.0, 31.0, 52.0, 0x1F3A5FFF, T(playerid, "Trazi"));
    gMdt[playerid][MTD_ZNACKA] = MdtTekst(playerid, 342.0, 31.0, "_", 0xFFFFFFFF, 0.16, 0.8, TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER);
    PlayerTextDrawUseBox(playerid, gMdt[playerid][MTD_ZNACKA], true);
    PlayerTextDrawTextSize(playerid, gMdt[playerid][MTD_ZNACKA], 10.0, 68.0);
    gMdt[playerid][MTD_AKCIJE] = MdtTekst(playerid, 312.0, 52.0, T(playerid, "AKCIJE"), 0x6F86A0FF, 0.13, 0.6);
    gMdt[playerid][MTD_LOCIRAJ] = MdtGumb(playerid, 344.0, 62.0, 64.0, 0x2C5A8CFF, "_");
    gMdt[playerid][MTD_POTJERNICA] = MdtGumb(playerid, 344.0, 78.0, 64.0, 0xB71C1CFF, T(playerid, "POTJERNICA"));
    gMdt[playerid][MTD_FOTO_OKVIR] = MdtKutija(playerid, 22.0, 50.0, 66.0, 80.0, 0x1A2B3DFF);
    new PlayerText:foto = CreatePlayerTextDraw(playerid, MDT_X + 24.0, MDT_Y + 52.0, "_");
    PlayerTextDrawFont(playerid, foto, TEXT_DRAW_FONT_MODEL_PREVIEW);
    PlayerTextDrawTextSize(playerid, foto, 62.0, 76.0);
    PlayerTextDrawBackgroundColour(playerid, foto, 0x00000000);
    PlayerTextDrawSetPreviewModel(playerid, foto, 0);
    gMdtTd[playerid][gMdtBroj[playerid]++] = foto;
    gMdt[playerid][MTD_FOTO] = foto;
    gMdt[playerid][MTD_VEZA_NASLOV] = MdtTekst(playerid, 96.0, 116.0, "_", 0x8AA0B6FF, 0.17, 0.9, TEXT_DRAW_FONT_1);
    for (new i = 0; i < 2; i++) gMdt[playerid][MTD_VEZA + i] = MdtGumb(playerid, 210.0 + float(i) * 70.0, 116.0, 64.0, 0x1F3A5FFF, "_", true);
    for (new i = 0; i < MDT_APLIKACIJA; i++) gMdt[playerid][MTD_TRAKA + i] = MdtGumb(playerid, 52.0, 243.0, 44.0, 0xFFFFFF16, T(playerid, gMdtAplikacije[i]), true);
    for (new j = 0; j < BROJ_JEZIKA; j++) gMdt[playerid][MTD_JEZIK_MENI + j] = MdtGumb(playerid, 336.0, 152.0 + 14.0 * float(JezikMjesto(j)), 54.0, j == gJezik[playerid] ? 0x2C5A8CF2 : 0x1B2430F2, gJezikName[j], true);
    new ime[MAX_PLAYER_NAME + 1], slovo[2], rang[ORG_RANK_LEN] = "LSPD";
    format(ime, sizeof ime, "%s", GetRPIme(playerid));
    format(slovo, sizeof slovo, "%c", ime[0]);
    if (gOrgRank[playerid][0]) strcopy(rang, gOrgRank[playerid]);
    TdCisti(rang);
    gMdtStartOd[playerid] = gMdtBroj[playerid];
    MdtKutija(playerid, 4.0, 99.0, 150.0, 139.0, 0x1B2430F2);
    MdtKutija(playerid, 4.0, 99.0, 150.0, 26.0, 0x24344AFF);
    MdtKutija(playerid, 9.0, 103.0, 18.0, 18.0, 0x5B8DBFFF, "LD_POOL:ball");
    MdtTekst(playerid, 18.0, 106.5, slovo, 0x0D141CFF, 0.25, 1.1, TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER);
    MdtTekst(playerid, 32.0, 103.0, ime, 0xFFFFFFFF, 0.18, 0.85, TEXT_DRAW_FONT_1);
    MdtTekst(playerid, 32.0, 113.0, rang, 0x8AA0B6FF, 0.13, 0.6, TEXT_DRAW_FONT_1);
    for (new k = 0; k < MDT_APLIKACIJA; k++)
    {
        MdtKutija(playerid, 10.0, 131.0 + 15.0 * float(k), 8.0, 8.0, gMdtBoja[k]);
        gMdt[playerid][MTD_START_RED + k] = MdtRed(playerid, 24.0, 130.5 + 15.0 * float(k), 124.0, T(playerid, gMdtAplikacije[k]));
    }
    MdtKutija(playerid, 8.0, 200.0, 142.0, 0.6, 0x3A4656FF);
    gMdt[playerid][MTD_UGASI] = MdtGumb(playerid, 79.0, 206.0, 66.0, 0xC62828FF, T(playerid, "Ugasi"), true);
    for (new i = 0; i < gMdtPovrsinaDo[playerid]; i++) PlayerTextDrawShow(playerid, gMdtTd[playerid][i]);
    MdtPovrsina(playerid);
    SelectTextDraw(playerid, 0x5B8DBFFF);
}

MdtZatvori(playerid)
{
    if (!gMdtOtvoren[playerid]) return;
    gMdtOtvoren[playerid] = false;
    for (new i = 0; i < gMdtBroj[playerid]; i++) PlayerTextDrawDestroy(playerid, gMdtTd[playerid][i]);
    gMdtBroj[playerid] = 0;
    CancelSelectTextDraw(playerid);
}

MdtKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gMdtOtvoren[playerid] || !(newkeys & KEY_NO) || (oldkeys & KEY_NO)) return 0;
    MdtZatvori(playerid);
    return 1;
}

MdtStateChange(playerid, PLAYER_STATE:oldstate)
{
    if (oldstate == PLAYER_STATE_DRIVER || oldstate == PLAYER_STATE_PASSENGER) MdtZatvori(playerid);
}

MdtOtvoren(playerid)
{
    return gMdtOtvoren[playerid];
}

MdtDisconnect(playerid)
{
    gMdtOtvoren[playerid] = false;
    gMdtBroj[playerid] = 0;
}

MdtKlik(playerid, PlayerText:td)
{
    if (!gMdtOtvoren[playerid]) return 0;
    if (UnosUgradjen(playerid)) UnosSakrij(playerid);
    if (td == gMdt[playerid][MTD_UGASI])
    {
        MdtZatvori(playerid);
        return 1;
    }
    if (td == gMdt[playerid][MTD_START])
    {
        MdtJezikMeni(playerid, false);
        MdtStart(playerid, !gMdtStart[playerid]);
        return 1;
    }
    if (td == gMdt[playerid][MTD_JEZIK])
    {
        MdtStart(playerid, false);
        MdtJezikMeni(playerid, !gMdtJezikMeni[playerid]);
        return 1;
    }
    for (new j = 0; j < BROJ_JEZIKA; j++)
    {
        if (td != gMdt[playerid][MTD_JEZIK_MENI + j]) continue;
        JezikPromijeni(playerid, j);
        MdtZatvori(playerid);
        MdtOtvori(playerid);
        return 1;
    }
    for (new i = 0; i < MDT_APLIKACIJA; i++)
    {
        if (td == gMdt[playerid][MTD_APP + i] || td == gMdt[playerid][MTD_START_RED + i]) return MdtApp(playerid, i, true);
        if (td == gMdt[playerid][MTD_TRAKA + i]) return MdtApp(playerid, i, false);
    }
    if (td == gMdt[playerid][MTD_MIN])
    {
        MdtPovrsina(playerid);
        return 1;
    }
    if (td == gMdt[playerid][MTD_ZATVORI])
    {
        if (gMdtEkran[playerid] >= 0) gMdtOtvorene[playerid] &= ~(1 << gMdtEkran[playerid]);
        MdtPovrsina(playerid);
        return 1;
    }
    if (td == gMdt[playerid][MTD_TRAZI]) MdtTraziDialog(playerid, gMdtEkran[playerid]);
    else if (td == gMdt[playerid][MTD_LOCIRAJ])
    {
        new t = gMdtMeta[playerid], prati = PolicijaLocira(playerid);
        if (t == MAX_PLAYERS) return 1;
        if (prati != INVALID_PLAYER_ID && (t == INVALID_PLAYER_ID || t == -1 || t == prati || t == playerid)) PolicijaLocirajPrekini(playerid);
        else if (t == -1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Osoba nije na mrezi."));
        else if (t == playerid) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete to sami sebi."));
        else if (t != INVALID_PLAYER_ID && IsPlayerConnected(t) && gUlogiran[t] && GetWanted(t)) PolicijaLociraj(playerid, t);
        MdtLocirajGumb(playerid);
    }
    else if (td == gMdt[playerid][MTD_POTJERNICA])
    {
        MdtUgradi(playerid, 134.0);
        PrikaziDialog(playerid, DLG_MDT_POTJERNICA, DIALOG_STYLE_INPUT, T(playerid, "MDT - Potjernica"), T(playerid, "Unesite: [razina potjernice 1-6] [razlog]"), T(playerid, "Izdaj"), T(playerid, "Natrag"));
    }
    else if (td == gMdt[playerid][MTD_VEZA] || td == gMdt[playerid][MTD_VEZA2])
    {
        new veza = gMdtVeza[playerid][td == gMdt[playerid][MTD_VEZA2] ? 1 : 0], unos[8];
        if (gMdtEkran[playerid] == MDT_VOZILO) return MdtOsobaRacun(playerid, veza);
        if (!veza) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo trenutno nije u gradu."));
        valstr(unos, veza);
        MdtVozilo(playerid, unos);
    }
    return 1;
}

DLG:mdt_osoba(playerid, response, const inputtext[])
{
    if (!gMdtOtvoren[playerid]) return 1;
    SelectTextDraw(playerid, 0x5B8DBFFF);
    if (response && inputtext[0] && strlen(inputtext) <= MAX_PLAYER_NAME) MdtOsoba(playerid, inputtext);
    return 1;
}

static MdtPotjernicaOffline(playerid, racun, const unos[])
{
    new idx = 0, p1[8], razlog[64], zapis[80];
    if (!SljedeciParam(unos, idx, p1) || !ProvjeriBroj(p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite razinu potjernice (1-6) i razlog, npr. 2 pljacka trgovine:"));
    RestParam(unos, idx, razlog);
    RemoveBoje(razlog);
    new razina = strval(p1), DBResult:res = DB_ExecuteQuery(gDB, "SELECT wanted, replace(name, '_', ' ') FROM accounts WHERE id = %d", racun), sada = DB_GetFieldInt(res, 0), ime[MAX_PLAYER_NAME + 1];
    DB_GetFieldString(res, 1, ime, sizeof ime);
    DB_FreeResultSet(res);
    if (!razlog[0] || razina < 1 || razina > WANTED_MAX) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite razinu potjernice (1-6) i razlog, npr. 2 pljacka trgovine:"));
    if (razina <= sada) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Razina mora biti veca od trenutne (%d)."), sada);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET wanted = %d WHERE id = %d", razina, racun));
    format(zapis, sizeof zapis, "%d - %s", razina, razlog);
    MdtZapis(racun, ZAPIS_POTJERNICA, zapis, playerid);
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "%s je sada trazen, razina %d."), ime, razina);
}

DLG:mdt_potjernica(playerid, response, const inputtext[])
{
    if (!gMdtOtvoren[playerid]) return 1;
    SelectTextDraw(playerid, 0x5B8DBFFF);
    new racun = gMdtPotjernica[playerid];
    if (!racun || racun == gAccountId[playerid]) return 1;
    new t = IgracRacuna(racun);
    if (response && inputtext[0])
    {
        new p[160];
        if (t != INVALID_PLAYER_ID)
        {
            format(p, sizeof p, "%d %s", t, inputtext);
            cmd_wanted(playerid, p);
        }
        else MdtPotjernicaOffline(playerid, racun, inputtext);
    }
    return MdtOsobaRacun(playerid, racun);
}

DLG:mdt_vozilo(playerid, response, const inputtext[])
{
    if (!gMdtOtvoren[playerid]) return 1;
    SelectTextDraw(playerid, 0x5B8DBFFF);
    if (response && inputtext[0]) MdtVozilo(playerid, inputtext);
    return 1;
}

CMD:mdt(playerid, params[])
{
    if (!PDNaDuznosti(playerid)) return 1;
    if (gMdtOtvoren[playerid])
    {
        MdtZatvori(playerid);
        return 1;
    }
    new v = GetPlayerVehicleID(playerid);
    if (!(v && GetOrgTip(gOrgVehOrg[v]) == ORG_LSPD) && GetPlayerVirtualWorld(playerid) != HQ_SVIJET + gOrg[playerid])
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "MDT je dostupan samo u policijskom vozilu ili HQ-u."));
    MdtOtvori(playerid);
    return 1;
}
