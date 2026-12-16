#define SAH_IGARA           64
#define SAH_POTEZA          1400
#define SAH_SAN             12
#define SAH_CHAT            5
#define SAH_URL             "127.0.0.1:7790/"
#define SAH_POCETAK         "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
#define SAH_REJTING         1200
#define SAH_K               32.0
#define ST_X                136.0
#define ST_Y                122.0
#define ST_S                20.0
#define ST_PX               306.0
#define ST_DIJELOVA         120
#define ST_OBRUB            1.4
#define ST_BOX_X            2.0
#define ST_BOX_Y            2.58
#define ST_BOX_H            5.16
#define ST_BOX_K            8.55
#define ST_SLOTOVA          32
#define ST_POZ              0x263D1CFF
#define ST_PANEL_BOJA       0x1B2C14FF
#define ST_SVIJETLO         0xEBECD0FF
#define ST_TAMNO            0x739552FF
#define ST_ZELENO           0x81B64CFF
#define ST_SIVO             0x3D5A31FF
#define ST_TEKST            0xBABABAFF
#define ST_GRESKA           0xC0392BE6

enum { SS_IGRA, SS_MAT, SS_PAT, SS_REMI, SS_PREDAJA, SS_NAPUSTIO, SS_DOGOVOR, SS_GRESKA }
enum { SC_PORUKA, SC_NOVA, SC_REMI_PONUDA, SC_NAPUSTIO, SC_BOT_BOK, SC_BOT_GG, SC_KRAJ }
enum E_SAH_CHAT { scTip, scStatus, scIme[32], scTekst[72] }
enum E_SAH { bool:shAktivna, shBijeli, shCrni, shRazina, shRbr, bool:shCeka, shStatus, bool:shSah, shRemi, shRevans, shPly, shPobjednik, shPromjena[2], bool:shOcjena, shCp, shMat, shKlasa, shOtvaranje[80], shZadnji[6], shFen[96], shPotezi[SAH_POTEZA] }
enum { ST_OKVIR, ST_STALAK, ST_STALAK2, ST_POZADINA, ST_NASLOVNA, ST_LOGO, ST_ZATVORI, ST_TRAKA, ST_DIO,
    SH_NASLOV = ST_DIO, SH_PROFIL, SH_PROFIL_TEKST, SH_BOT_NASLOV, SH_BOT, SH_ONLINE_NASLOV = SH_BOT + 4, SH_TRAZI, SH_TRAZI_TEKST, SH_IGRACI, SH_KRAJ = SH_IGRACI + 8,
    SG_POLJE = ST_DIO, SG_FIGURA = SG_POLJE + 64, SG_MODAL = SG_FIGURA + ST_DIJELOVA, SG_IME = SG_MODAL + 6, SG_OCJENA = SG_IME + 2, SG_PANEL = SG_OCJENA + 2, SG_PANEL_NASLOV, SG_POTEZI, SG_KLASA, SG_STATUS, SG_CHAT, SG_GUMB, SG_KRAJ = SG_GUMB + 2,
    ST_MAX = SG_KRAJ }

static gSah[SAH_IGARA][E_SAH], gSahSan[SAH_IGARA][SAH_SAN][8], gSahChat[SAH_IGARA][SAH_CHAT][E_SAH_CHAT], gSahChatBr[SAH_IGARA];
static gSahSlot[MAX_PLAYERS], gSahOdabir[MAX_PLAYERS], bool:gSahTrazi[MAX_PLAYERS], gSahIzazov[MAX_PLAYERS] = { INVALID_PLAYER_ID, ... };
static gSahRejting[MAX_PLAYERS], gSahPobjede[MAX_PLAYERS], gSahPorazi[MAX_PLAYERS], gSahRemiji[MAX_PLAYERS];
static gStVrijednost[MAX_PLAYERS][ST_MAX], gStZnak[MAX_PLAYERS][64], gStSlotNa[MAX_PLAYERS][64], gStSlotZ[MAX_PLAYERS][ST_SLOTOVA], gStSlotDio[MAX_PLAYERS][ST_SLOTOVA][6], gStSlotBroj[MAX_PLAYERS][ST_SLOTOVA], bool:gStDioZauzet[MAX_PLAYERS][ST_DIJELOVA], gStOcjenaH[MAX_PLAYERS], gStSavjet[MAX_PLAYERS];
static PlayerText:gSt[MAX_PLAYERS][ST_MAX], bool:gStOtvoren[MAX_PLAYERS], gStEkran[MAX_PLAYERS], bool:gStOkreni[MAX_PLAYERS], bool:gStModal[MAX_PLAYERS], gStRedovi[MAX_PLAYERS][8];
static const gSahBot[][] = { "Pero", "Ana", "Viktor", "Monterey Stroj" };
static const gSahBotRejting[] = { 600, 1200, 1800, 2800 };
static const gSahVrijednost[] = { 1, 3, 3, 5, 9, 0 };
static const gSahSlova[] = "PNBRQK";
static const Float:gStOblik[6][3][5] = {
    { { 13.0, 16.0, 10.0, 14.0, 0.0 }, { 11.0, 5.0, 14.0, 14.0, 1.0 }, { 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { { 14.0, 12.0, 12.0, 18.0, 0.0 }, { 5.5, 6.0, 20.0, 11.0, 1.0 }, { 18.0, 2.5, 7.0, 8.0, 1.0 } },
    { { 12.5, 18.0, 11.0, 12.0, 0.0 }, { 10.5, 3.5, 15.0, 18.0, 1.0 }, { 15.5, 0.0, 5.0, 5.0, 1.0 } },
    { { 10.0, 12.0, 16.0, 18.0, 0.0 }, { 7.5, 5.0, 21.0, 9.0, 0.0 }, { 0.0, 0.0, 0.0, 0.0, 0.0 } },
    { { 11.0, 15.0, 14.0, 15.0, 0.0 }, { 7.0, 5.0, 22.0, 12.0, 1.0 }, { 14.5, 0.0, 7.0, 7.0, 1.0 } },
    { { 11.0, 14.0, 14.0, 16.0, 0.0 }, { 15.5, 0.0, 5.0, 15.0, 0.0 }, { 11.0, 3.5, 14.0, 5.0, 0.0 } }
};
static const gStOblikBroj[6] = { 2, 3, 3, 2, 3, 3 };

InitSah()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS chess_rating (account INTEGER PRIMARY KEY, rating INTEGER NOT NULL DEFAULT 1200, wins INTEGER NOT NULL DEFAULT 0, losses INTEGER NOT NULL DEFAULT 0, draws INTEGER NOT NULL DEFAULT 0)"));
}

bool:SahUiOtvoren(playerid)
{
    return gStOtvoren[playerid];
}

static SahUcitaj(playerid)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT rating, wins, losses, draws FROM chess_rating WHERE account = %d", gAccountId[playerid]);
    gSahRejting[playerid] = SAH_REJTING;
    gSahPobjede[playerid] = gSahPorazi[playerid] = gSahRemiji[playerid] = 0;
    if (DB_GetRowCount(res))
    {
        gSahRejting[playerid] = DB_GetFieldInt(res, 0);
        gSahPobjede[playerid] = DB_GetFieldInt(res, 1);
        gSahPorazi[playerid] = DB_GetFieldInt(res, 2);
        gSahRemiji[playerid] = DB_GetFieldInt(res, 3);
    }
    DB_FreeResultSet(res);
}

static SahSpremi(playerid)
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT OR REPLACE INTO chess_rating (account, rating, wins, losses, draws) VALUES (%d, %d, %d, %d, %d)", gAccountId[playerid], gSahRejting[playerid], gSahPobjede[playerid], gSahPorazi[playerid], gSahRemiji[playerid]));
}

static PlayerText:StKutija(playerid, i, Float:x, Float:y, Float:w, Float:h, boja, bool:klik = false, const slika[] = "LD_SPAC:white")
{
    new PlayerText:td = gSt[playerid][i] = TdSlika(playerid, x, y, w, h, boja, slika);
    if (klik) PlayerTextDrawSetSelectable(playerid, td, true);
    return td;
}

static PlayerText:StBox(playerid, i, Float:x, Float:y, Float:w, Float:h, boja, bool:klik = false)
{
    new PlayerText:td = gSt[playerid][i] = CreatePlayerTextDraw(playerid, x + ST_BOX_X, y + ST_BOX_Y, "_");
    PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, td, 0.0, (h - ST_BOX_H) / ST_BOX_K);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, boja);
    PlayerTextDrawTextSize(playerid, td, x + w - ST_BOX_X, h);
    PlayerTextDrawSetShadow(playerid, td, 0);
    if (klik) PlayerTextDrawSetSelectable(playerid, td, true);
    return td;
}

static PlayerText:StTekst(playerid, i, Float:x, Float:y, const tekst[], boja, Float:lx, Float:ly, TEXT_DRAW_FONT:font = TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:poravnanje = TEXT_DRAW_ALIGN_LEFT)
{
    new PlayerText:td = gSt[playerid][i] = TdTekst(playerid, x, y, tekst, boja, lx, ly, font, poravnanje);
    PlayerTextDrawSetProportional(playerid, td, true);
    return td;
}

static PlayerText:StGumb(playerid, i, Float:x, Float:y, Float:w, boja, const tekst[], Float:ly = 0.8, Float:lx = 0.17)
{
    new PlayerText:td = StTekst(playerid, i, x, y, tekst, 0xFFFFFFFF, lx, ly, TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, boja);
    PlayerTextDrawTextSize(playerid, td, 10.0, w);
    PlayerTextDrawSetSelectable(playerid, td, true);
    return td;
}

static StAvatar(playerid, i, Float:x, Float:y, Float:w)
{
    new PlayerText:td = gSt[playerid][i] = CreatePlayerTextDraw(playerid, x, y, "_");
    PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_MODEL_PREVIEW);
    PlayerTextDrawTextSize(playerid, td, w, w);
    PlayerTextDrawBackgroundColour(playerid, td, 0x4A4744FF);
    PlayerTextDrawSetPreviewModel(playerid, td, 0);
    PlayerTextDrawSetPreviewRot(playerid, td, 0.0, 0.0, 0.0, 1.0);
}

static StBoja(playerid, i, boja)
{
    if (gStVrijednost[playerid][i] == boja) return;
    gStVrijednost[playerid][i] = boja;
    PlayerTextDrawColour(playerid, gSt[playerid][i], boja);
    PlayerTextDrawShow(playerid, gSt[playerid][i]);
}

static StPozadina(playerid, i, boja)
{
    if (gStVrijednost[playerid][i] == boja) return;
    gStVrijednost[playerid][i] = boja;
    PlayerTextDrawBoxColour(playerid, gSt[playerid][i], boja);
    PlayerTextDrawShow(playerid, gSt[playerid][i]);
}

static StModel(playerid, i, model)
{
    if (gStVrijednost[playerid][i] == model + 1) return;
    gStVrijednost[playerid][i] = model + 1;
    PlayerTextDrawSetPreviewModel(playerid, gSt[playerid][i], model);
    PlayerTextDrawShow(playerid, gSt[playerid][i]);
}

static StPostavi(playerid, i, const tekst[])
{
    TdTekstAko(playerid, gSt[playerid][i], tekst[0] ? tekst : "_");
    PlayerTextDrawShow(playerid, gSt[playerid][i]);
}

static StOcisti(playerid)
{
    for (new i = ST_DIO; i < ST_MAX; i++)
    {
        if (gSt[playerid][i] != INVALID_PLAYER_TEXT_DRAW) PlayerTextDrawDestroy(playerid, gSt[playerid][i]);
        gSt[playerid][i] = INVALID_PLAYER_TEXT_DRAW;
        gStVrijednost[playerid][i] = 0;
    }
    for (new i = 0; i < 64; i++) gStZnak[playerid][i] = 0;
    for (new i = 0; i < ST_SLOTOVA; i++) gStSlotZ[playerid][i] = gStSlotBroj[playerid][i] = 0;
    for (new i = 0; i < ST_DIJELOVA; i++) gStDioZauzet[playerid][i] = false;
    gStOcjenaH[playerid] = -1;
}

static SahPolje(sq, ime[])
{
    ime[0] = 'a' + sq % 8;
    ime[1] = '1' + sq / 8;
    ime[2] = EOS;
}

static bool:SahImaPotez(s, od, cilj)
{
    new trazi[8], a[3], b[3];
    SahPolje(od, a);
    SahPolje(cilj, b);
    format(trazi, sizeof trazi, " %s%s", a, b);
    return strfind(gSah[s][shPotezi], trazi) != -1;
}

static bool:SahImaOd(s, od)
{
    new trazi[4], a[3];
    SahPolje(od, a);
    format(trazi, sizeof trazi, " %s", a);
    return strfind(gSah[s][shPotezi], trazi) != -1;
}

static SahPloca(const fen[], ploca[64])
{
    new r = 7, c = 0;
    for (new i = 0; i < 64; i++) ploca[i] = 0;
    for (new i = 0; fen[i] && fen[i] != ' '; i++)
    {
        new z = fen[i];
        if (z == '/') { r--; c = 0; }
        else if (z >= '1' && z <= '8') c += z - '0';
        else if (r >= 0 && c < 8) ploca[r * 8 + c++] = z;
    }
}

static SahStrana(s)
{
    new i = strfind(gSah[s][shFen], " ");
    return i != -1 && gSah[s][shFen][i + 1] == 'b';
}

static SahMojaStrana(s, playerid)
{
    return gSah[s][shCrni] == playerid;
}

static SahIgrac(s, strana)
{
    return strana ? gSah[s][shCrni] : gSah[s][shBijeli];
}

static SahVrsta(z)
{
    for (new i = 0; i < 6; i++) if (gSahSlova[i] == toupper(z)) return i;
    return 0;
}

static Float:SahPostotak(s)
{
    if (gSah[s][shStatus] == SS_MAT) return gSah[s][shPobjednik] == 0 ? 100.0 : 0.0;
    if (gSah[s][shMat]) return gSah[s][shMat] > 0 ? 100.0 : 0.0;
    new cp = clamp(gSah[s][shCp], -2000, 2000);
    return 50.0 + 50.0 * (2.0 / (1.0 + floatpower(2.718281828, -0.00368208 * float(cp))) - 1.0);
}

static SahIme(s, strana, ime[], len)
{
    new p = SahIgrac(s, strana);
    ime[0] = EOS;
    if (p == INVALID_PLAYER_ID && gSah[s][shRazina] >= 0) strcat(ime, gSahBot[gSah[s][shRazina]], len);
    else if (p != INVALID_PLAYER_ID && IsPlayerConnected(p)) strcat(ime, GetRPIme(p), len);
    else strcat(ime, "?", len);
}

static SahRejtingStrane(s, strana)
{
    new p = SahIgrac(s, strana);
    if (p == INVALID_PLAYER_ID) return gSah[s][shRazina] >= 0 ? gSahBotRejting[gSah[s][shRazina]] : 0;
    return gSahRejting[p];
}

static SahChat(s, tip, status, const ime[], const tekst[] = "")
{
    new k = gSahChatBr[s] % SAH_CHAT;
    gSahChat[s][k][scTip] = tip;
    gSahChat[s][k][scStatus] = status;
    gSahChat[s][k][scIme][0] = EOS;
    strcat(gSahChat[s][k][scIme], ime, 32);
    gSahChat[s][k][scTekst][0] = EOS;
    strcat(gSahChat[s][k][scTekst], tekst, 72);
    gSahChatBr[s]++;
}

static SahRazlog(playerid, status, out[], len)
{
    out[0] = EOS;
    switch (status)
    {
        case SS_MAT: strcat(out, T(playerid, "sah-matom"), len);
        case SS_PAT: strcat(out, T(playerid, "patom"), len);
        case SS_REMI: strcat(out, T(playerid, "nedovoljno materijala ili 50 poteza"), len);
        case SS_DOGOVOR: strcat(out, T(playerid, "dogovorom"), len);
        case SS_PREDAJA: strcat(out, T(playerid, "predajom"), len);
        default: strcat(out, T(playerid, "napustanjem partije"), len);
    }
}

static SahZahtjev(s, const put[], const tijelo[])
{
    new url[48];
    gSah[s][shRbr] = (gSah[s][shRbr] + 1) & 0xFFFFFF;
    gSah[s][shCeka] = true;
    format(url, sizeof url, "%s%s", SAH_URL, put);
    if (HTTP(s | (gSah[s][shRbr] << 8), HTTP_POST, url, tijelo, "SahOdgovor")) return;
    gSah[s][shCeka] = false;
    gSah[s][shStatus] = SS_GRESKA;
}

static StOsvjezi(playerid)
{
    if (!gStOtvoren[playerid]) return;
    if (gStEkran[playerid]) StIgraCrtaj(playerid);
    else StPocetnaCrtaj(playerid);
}

static SahOsvjezi(s)
{
    for (new k = 0; k < 2; k++)
    {
        new p = SahIgrac(s, k);
        if (p != INVALID_PLAYER_ID && gSahSlot[p] == s + 1) StOsvjezi(p);
    }
}

static SahOsvjeziPocetne()
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gStOtvoren[i] && !gStEkran[i]) StPocetnaCrtaj(i);
}

static SahOslobodi(s)
{
    for (new k = 0; k < 2; k++)
    {
        new p = SahIgrac(s, k);
        if (p != INVALID_PLAYER_ID && gSahSlot[p] == s + 1) return;
    }
    gSah[s][shAktivna] = false;
}

static SahKraj(s, strana, status)
{
    gSah[s][shStatus] = status;
    gSah[s][shPobjednik] = strana;
    gSah[s][shRevans] = 0;
    gSah[s][shPromjena][0] = gSah[s][shPromjena][1] = 0;
    if (gSah[s][shRazina] < 0)
    {
        new b = gSah[s][shBijeli], c = gSah[s][shCrni];
        SahUcitaj(b);
        SahUcitaj(c);
        new Float:ocekivano = 1.0 / (1.0 + floatpower(10.0, float(gSahRejting[c] - gSahRejting[b]) / 400.0)), Float:rez = strana == -1 ? 0.5 : strana == 0 ? 1.0 : 0.0;
        new d = floatround(SAH_K * (rez - ocekivano));
        gSah[s][shPromjena][0] = d;
        gSah[s][shPromjena][1] = -d;
        gSahRejting[b] += d;
        gSahRejting[c] -= d;
        if (strana == -1) { gSahRemiji[b]++; gSahRemiji[c]++; }
        else if (strana == 0) { gSahPobjede[b]++; gSahPorazi[c]++; }
        else { gSahPobjede[c]++; gSahPorazi[b]++; }
        SahSpremi(b);
        SahSpremi(c);
    }
    new ime[32];
    if (strana != -1) SahIme(s, strana, ime, sizeof ime);
    SahChat(s, SC_KRAJ, status, ime);
    if (gSah[s][shRazina] >= 0)
    {
        SahIme(s, 1, ime, sizeof ime);
        SahChat(s, SC_BOT_GG, 0, ime);
    }
    for (new k = 0; k < 2; k++)
    {
        new p = SahIgrac(s, k);
        if (p == INVALID_PLAYER_ID || gSahSlot[p] != s + 1) continue;
        gStModal[p] = true;
        PlayerPlaySound(p, strana == k ? 1058 : 1053, 0.0, 0.0, 0.0);
    }
}

static SahZapisi(s, const stara[64])
{
    if (strlen(gSah[s][shZadnji]) < 4) return;
    new od = (gSah[s][shZadnji][1] - '1') * 8 + gSah[s][shZadnji][0] - 'a', cilj = (gSah[s][shZadnji][3] - '1') * 8 + gSah[s][shZadnji][2] - 'a';
    if (od < 0 || od > 63 || cilj < 0 || cilj > 63) return;
    new san[12], ime[3], v = SahVrsta(stara[od]), bool:uzima = stara[cilj] != 0 || (v == 0 && od % 8 != cilj % 8);
    SahPolje(cilj, ime);
    if (v == 5 && cilj % 8 - od % 8 == 2) strcopy(san, "O-O");
    else if (v == 5 && od % 8 - cilj % 8 == 2) strcopy(san, "O-O-O");
    else if (v == 0) format(san, sizeof san, "%s%s%s%s", uzima ? "?x" : "", ime, gSah[s][shZadnji][4] ? "=" : "", gSah[s][shZadnji][4] ? "Q" : "");
    else format(san, sizeof san, "%c%s%s", gSahSlova[v], uzima ? "x" : "", ime);
    if (v == 0 && uzima) san[0] = 'a' + od % 8;
    if (gSah[s][shStatus] == SS_MAT) strcat(san, "#");
    else if (gSah[s][shSah]) strcat(san, "+");
    strcopy(gSahSan[s][gSah[s][shPly] % SAH_SAN], san, 8);
    gSah[s][shPly]++;
}

static bool:SahProcitaj(s, const data[])
{
    new p[7], n = 0, i = -1;
    while (n < 7 && (i = strfind(data, "|", false, i + 1)) != -1) p[n++] = i;
    if (n < 7 || p[0] <= 0 || p[1] - p[0] - 1 >= 96) return false;
    new status[8];
    strmid(status, data, 0, p[0]);
    if (!strcmp(status, "igra")) gSah[s][shStatus] = SS_IGRA;
    else if (!strcmp(status, "mat")) gSah[s][shStatus] = SS_MAT;
    else if (!strcmp(status, "pat")) gSah[s][shStatus] = SS_PAT;
    else if (!strcmp(status, "remi")) gSah[s][shStatus] = SS_REMI;
    else return false;
    strmid(gSah[s][shFen], data, p[0] + 1, p[1], 96);
    gSah[s][shSah] = data[p[1] + 1] == '1';
    strmid(gSah[s][shZadnji], data, p[2] + 1, p[3], 6);
    if (gSah[s][shZadnji][0] == '-') gSah[s][shZadnji][0] = EOS;
    gSah[s][shMat] = data[p[3] + 1] == 'm' ? strval(data[p[3] + 2]) : 0;
    gSah[s][shCp] = data[p[3] + 1] == 'c' ? strval(data[p[3] + 2]) : 0;
    gSah[s][shOcjena] = true;
    gSah[s][shKlasa] = data[p[4] + 1] == '-' ? 0 : data[p[4] + 1];
    if (data[p[5] + 1] != '-') strmid(gSah[s][shOtvaranje], data, p[5] + 1, p[6], 80);
    format(gSah[s][shPotezi], SAH_POTEZA, " %s ", data[p[6] + 1]);
    return true;
}

forward SahOdgovor(index, response_code, const data[]);
public SahOdgovor(index, response_code, const data[])
{
    new s = index & 0xFF;
    if (s >= SAH_IGARA || !gSah[s][shAktivna] || (index >>> 8) != gSah[s][shRbr]) return 1;
    gSah[s][shCeka] = false;
    if (gSah[s][shStatus] != SS_IGRA) return 1;
    new stara[64];
    SahPloca(gSah[s][shFen], stara);
    if (response_code != 200 || !SahProcitaj(s, data))
    {
        gSah[s][shStatus] = SS_GRESKA;
        SahOsvjezi(s);
        return 1;
    }
    if (gSah[s][shZadnji][0])
    {
        SahZapisi(s, stara);
        gSah[s][shRemi] = 0;
    }
    switch (gSah[s][shStatus])
    {
        case SS_MAT: SahKraj(s, !SahStrana(s), SS_MAT);
        case SS_PAT: SahKraj(s, -1, SS_PAT);
        case SS_REMI: SahKraj(s, -1, SS_REMI);
        default:
        {
            new p = SahIgrac(s, SahStrana(s));
            if (gSah[s][shRazina] >= 0 && p == INVALID_PLAYER_ID)
            {
                new tijelo[112];
                format(tijelo, sizeof tijelo, "%s\n%d", gSah[s][shFen], gSah[s][shRazina]);
                SahZahtjev(s, "stroj", tijelo);
            }
        }
    }
    SahOsvjezi(s);
    return 1;
}

static SahPocni(bijeli, crni, razina)
{
    new s = -1;
    for (new i = 0; i < SAH_IGARA; i++) if (!gSah[i][shAktivna]) { s = i; break; }
    if (s == -1)
    {
        if (gStOtvoren[bijeli] && !gStEkran[bijeli]) StPostavi(bijeli, SH_TRAZI_TEKST, T(bijeli, "Trenutno nema slobodnih sahovskih ploca."));
        return 0;
    }
    gSah[s][shAktivna] = true;
    gSah[s][shBijeli] = bijeli;
    gSah[s][shCrni] = crni;
    gSah[s][shRazina] = razina;
    gSah[s][shStatus] = SS_IGRA;
    gSah[s][shSah] = false;
    gSah[s][shRemi] = 0;
    gSah[s][shRevans] = 0;
    gSah[s][shPly] = 0;
    gSah[s][shZadnji][0] = EOS;
    gSah[s][shPotezi][0] = EOS;
    gSah[s][shOtvaranje][0] = EOS;
    gSah[s][shOcjena] = false;
    gSah[s][shCp] = gSah[s][shMat] = gSah[s][shKlasa] = 0;
    gSahChatBr[s] = 0;
    strcopy(gSah[s][shFen], SAH_POCETAK, 96);
    new ime[2][32], tekst[2][48];
    for (new k = 0; k < 2; k++)
    {
        SahIme(s, k, ime[k], 32);
        format(tekst[k], 48, "%s (%d)", ime[k], SahRejtingStrane(s, k));
    }
    SahChat(s, SC_NOVA, 0, tekst[0], tekst[1]);
    if (razina >= 0) SahChat(s, SC_BOT_BOK, 0, ime[1]);
    for (new k = 0; k < 2; k++)
    {
        new p = SahIgrac(s, k);
        if (p == INVALID_PLAYER_ID) continue;
        gSahSlot[p] = s + 1;
        gSahOdabir[p] = -1;
        gSahTrazi[p] = false;
        gSahIzazov[p] = INVALID_PLAYER_ID;
        gStModal[p] = false;
        gStOkreni[p] = false;
        gStSavjet[p] = 0;
        if (gStOtvoren[p]) StIgra(p);
    }
    SahZahtjev(s, "stanje", SAH_POCETAK);
    SahOsvjezi(s);
    SahOsvjeziPocetne();
    return 1;
}

static SahNapusti(playerid)
{
    new s = gSahSlot[playerid] - 1;
    if (s < 0) return;
    if (gSah[s][shStatus] == SS_IGRA)
    {
        if (gSah[s][shRazina] < 0) SahKraj(s, !SahMojaStrana(s, playerid), SS_NAPUSTIO);
        else gSah[s][shStatus] = SS_NAPUSTIO;
    }
    else if (gSah[s][shRazina] < 0)
    {
        new ime[32];
        SahIme(s, SahMojaStrana(s, playerid), ime, sizeof ime);
        SahChat(s, SC_NAPUSTIO, 0, ime);
    }
    gSah[s][shRevans] = 0;
    gSahSlot[playerid] = 0;
    SahOsvjezi(s);
    SahOslobodi(s);
}

static StPocetna(playerid)
{
    StOcisti(playerid);
    gStEkran[playerid] = 0;
    StTekst(playerid, SH_NASLOV, 136.0, 106.0, "_", 0xFFFFFFFF, 0.3, 1.3, TEXT_DRAW_FONT_2);
    StAvatar(playerid, SH_PROFIL, 136.0, 124.0, 38.0);
    StTekst(playerid, SH_PROFIL_TEKST, 180.0, 126.0, "_", ST_TEKST, 0.16, 0.75);
    StTekst(playerid, SH_BOT_NASLOV, 136.0, 170.0, "_", 0xFFFFFFFF, 0.2, 0.95, TEXT_DRAW_FONT_2);
    for (new k = 0; k < 4; k++) StGumb(playerid, SH_BOT + k, 176.0 + float(k % 2) * 80.0, 186.0 + float(k / 2) * 30.0, 74.0, ST_SIVO, "_");
    StTekst(playerid, SH_ONLINE_NASLOV, 320.0, 106.0, "_", 0xFFFFFFFF, 0.2, 0.95, TEXT_DRAW_FONT_2);
    StGumb(playerid, SH_TRAZI, 412.0, 124.0, 184.0, ST_ZELENO, "_", 0.9, 0.19);
    StTekst(playerid, SH_TRAZI_TEKST, 320.0, 140.0, "_", ST_TEKST, 0.16, 0.75);
    for (new r = 0; r < 8; r++)
    {
        new PlayerText:td = StTekst(playerid, SH_IGRACI + r, 322.0, 156.0 + float(r) * 17.5, "_", 0xFFFFFFFF, 0.16, 0.8);
        PlayerTextDrawUseBox(playerid, td, true);
        PlayerTextDrawBoxColour(playerid, td, ST_PANEL_BOJA);
        PlayerTextDrawTextSize(playerid, td, 506.0, 10.0);
        PlayerTextDrawSetSelectable(playerid, td, true);
    }
    StPocetnaCrtaj(playerid);
}

static StPocetnaCrtaj(playerid)
{
    new tekst[256], n = 0;
    StPostavi(playerid, SH_NASLOV, T(playerid, "Igraj sah"));
    StModel(playerid, SH_PROFIL, GetPlayerSkin(playerid));
    format(tekst, sizeof tekst, T(playerid, "~w~%s~n~~n~~g~Rejting: %d~n~~s~Pobjede: %d  Porazi: %d  Remiji: %d"), GetRPIme(playerid), gSahRejting[playerid], gSahPobjede[playerid], gSahPorazi[playerid], gSahRemiji[playerid]);
    StPostavi(playerid, SH_PROFIL_TEKST, tekst);
    StPostavi(playerid, SH_BOT_NASLOV, T(playerid, "Igraj protiv racunala"));
    for (new k = 0; k < 4; k++)
    {
        format(tekst, sizeof tekst, "~w~%s~n~~s~%d", gSahBot[k], gSahBotRejting[k]);
        StPostavi(playerid, SH_BOT + k, tekst);
    }
    StPostavi(playerid, SH_ONLINE_NASLOV, T(playerid, "Igraj online"));
    StPozadina(playerid, SH_TRAZI, gSahTrazi[playerid] ? ST_SIVO : ST_ZELENO);
    StPostavi(playerid, SH_TRAZI, gSahTrazi[playerid] ? T(playerid, "Odustani") : T(playerid, "Trazi protivnika"));
    StPostavi(playerid, SH_TRAZI_TEKST, gSahTrazi[playerid] ? T(playerid, "~y~Trazim protivnika...") : T(playerid, "~s~ili izazovite igraca ispod"));
    for (new prolaz = 0; prolaz < 2; prolaz++)
    {
        for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji && n < 8; i++)
        {
            if (i == playerid || !gStOtvoren[i] || (gSahIzazov[i] == playerid) != (prolaz == 0)) continue;
            if (gSahSlot[i]) format(tekst, sizeof tekst, T(playerid, "~w~%s ~s~(%d)  -  u partiji"), GetRPIme(i), gSahRejting[i]);
            else if (gSahIzazov[i] == playerid) format(tekst, sizeof tekst, T(playerid, "~w~%s ~s~(%d)  -  ~g~izaziva vas, kliknite za igru"), GetRPIme(i), gSahRejting[i]);
            else if (gSahIzazov[playerid] == i) format(tekst, sizeof tekst, T(playerid, "~w~%s ~s~(%d)  -  izazov poslan..."), GetRPIme(i), gSahRejting[i]);
            else format(tekst, sizeof tekst, T(playerid, "~w~%s ~s~(%d)  -  kliknite za izazov"), GetRPIme(i), gSahRejting[i]);
            gStRedovi[playerid][n] = i + 1;
            StPostavi(playerid, SH_IGRACI + n, tekst);
            n++;
        }
    }
    if (!n)
    {
        gStRedovi[playerid][0] = 0;
        StPostavi(playerid, SH_IGRACI, T(playerid, "~s~Nema drugih igraca u sahu."));
        n = 1;
    }
    for (new r = n; r < 8; r++)
    {
        gStRedovi[playerid][r] = 0;
        PlayerTextDrawHide(playerid, gSt[playerid][SH_IGRACI + r]);
    }
}

static PlayerText:StPanelTekst(playerid, i, Float:y, boja, Float:lx, Float:ly, pozadina = 0)
{
    new PlayerText:td = StTekst(playerid, i, ST_PX + 8.0, y, "_", boja, lx, ly);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, pozadina);
    PlayerTextDrawTextSize(playerid, td, ST_PX + 196.0, 0.0);
    return td;
}

static StIgra(playerid)
{
    StOcisti(playerid);
    gStEkran[playerid] = 1;
    for (new i = 0; i < 64; i++) StBox(playerid, SG_POLJE + i, ST_X + float(i % 8) * ST_S, ST_Y + float(i / 8) * ST_S, ST_S, ST_S, ST_SVIJETLO, true);
    for (new i = 0; i < ST_DIJELOVA; i++) StKutija(playerid, SG_FIGURA + i, ST_X, ST_Y, 1.0, 1.0, 0xFFFFFFFF);
    StBox(playerid, SG_MODAL, ST_X + 10.0, ST_Y + 40.0, 140.0, 84.0, 0x1B2C14F6);
    StBox(playerid, SG_MODAL + 1, ST_X + 10.0, ST_Y + 40.0, 140.0, 24.0, ST_ZELENO);
    StTekst(playerid, SG_MODAL + 2, ST_X + 80.0, ST_Y + 44.0, "_", 0xFFFFFFFF, 0.26, 1.15, TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER);
    StTekst(playerid, SG_MODAL + 3, ST_X + 80.0, ST_Y + 70.0, "_", ST_TEKST, 0.15, 0.7, TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER);
    StGumb(playerid, SG_MODAL + 4, ST_X + 46.0, ST_Y + 108.0, 62.0, ST_ZELENO, "_");
    StGumb(playerid, SG_MODAL + 5, ST_X + 114.0, ST_Y + 108.0, 62.0, ST_SIVO, "_");
    StTekst(playerid, SG_IME, ST_X, ST_Y - 19.0, "_", ST_TEKST, 0.15, 0.68);
    StTekst(playerid, SG_IME + 1, ST_X, ST_Y + 8.0 * ST_S + 2.0, "_", ST_TEKST, 0.15, 0.68);
    StKutija(playerid, SG_OCJENA, ST_X - 9.0, ST_Y, 6.0, 8.0 * ST_S, 0x403D39FF);
    StKutija(playerid, SG_OCJENA + 1, ST_X - 9.0, ST_Y, 6.0, 1.0, 0xFFFFFFFF);
    StBox(playerid, SG_PANEL, ST_PX, 104.0, 204.0, 196.0, ST_PANEL_BOJA);
    StPanelTekst(playerid, SG_PANEL_NASLOV, 108.0, ST_TEKST, 0.17, 0.78);
    StPanelTekst(playerid, SG_POTEZI, 128.0, ST_TEKST, 0.16, 0.72);
    StPanelTekst(playerid, SG_KLASA, 174.0, 0xFFFFFFFF, 0.16, 0.72);
    StPanelTekst(playerid, SG_STATUS, 193.0, ST_TEKST, 0.16, 0.75);
    PlayerTextDrawSetSelectable(playerid, StPanelTekst(playerid, SG_CHAT, 212.0, ST_TEKST, 0.15, 0.66, 0x14210FFF), true);
    for (new k = 0; k < 2; k++) StGumb(playerid, SG_GUMB + k, ST_PX + 52.0 + float(k) * 100.0, 280.0, 94.0, ST_SIVO, "_", 0.95, 0.19);
    StIgraCrtaj(playerid);
}

static SahMaterijal(const ploca[64], strana, out[], size, &bodovi)
{
    new broj[6], pocetak[6] = { 8, 2, 2, 2, 1, 1 };
    bodovi = 0;
    out[0] = EOS;
    for (new i = 0; i < 64; i++)
    {
        new z = ploca[i];
        if (!z) continue;
        new v = SahVrsta(z);
        if ((z >= 'a') == (strana == 1)) bodovi += gSahVrijednost[v];
        else broj[v]++;
    }
    for (new v = 4; v >= 0; v--)
    {
        for (new k = broj[v]; k < pocetak[v]; k++)
        {
            new z[3];
            format(z, sizeof z, "%c ", gSahSlova[v]);
            strcat(out, z, size);
        }
    }
}

static StPolja(playerid, s, const ploca[64], bool:okreni)
{
    new od = gSahOdabir[playerid], zadnjiOd = -1, zadnjiDo = -1, kralj = -1;
    if (strlen(gSah[s][shZadnji]) >= 4)
    {
        zadnjiOd = (gSah[s][shZadnji][1] - '1') * 8 + gSah[s][shZadnji][0] - 'a';
        zadnjiDo = (gSah[s][shZadnji][3] - '1') * 8 + gSah[s][shZadnji][2] - 'a';
    }
    if (gSah[s][shSah]) for (new i = 0; i < 64; i++) if (ploca[i] == (SahStrana(s) ? 'k' : 'K')) kralj = i;
    for (new i = 0; i < 64; i++)
    {
        new r = i / 8, c = i % 8, sq = okreni ? r * 8 + 7 - c : (7 - r) * 8 + c, bool:svijetlo = (sq / 8 + sq % 8) % 2 == 1, boja = svijetlo ? ST_SVIJETLO : ST_TAMNO;
        if (sq == zadnjiOd || sq == zadnjiDo || sq == od) boja = svijetlo ? 0xF5F682FF : 0xB9CA43FF;
        if (od != -1 && SahImaPotez(s, od, sq)) boja = ploca[sq] ? (svijetlo ? 0xF2E14CFF : 0xCDBB2EFF) : (svijetlo ? 0xF8F8A6FF : 0xCBD563FF);
        if (sq == kralj) boja = svijetlo ? 0xEB7B6AFF : 0xD9534AFF;
        StPozadina(playerid, SG_POLJE + i, boja);
    }
}

static StSlotPusti(playerid, slot)
{
    for (new d = 0; d < gStSlotBroj[playerid][slot]; d++)
    {
        new k = gStSlotDio[playerid][slot][d];
        PlayerTextDrawHide(playerid, gSt[playerid][SG_FIGURA + k]);
        gStDioZauzet[playerid][k] = false;
    }
    gStSlotBroj[playerid][slot] = 0;
}

static StDio(playerid, PlayerText:td, v, oblik, Float:o, Float:x, Float:y, boja, bool:postavi)
{
    new Float:m = ST_S / 36.0, Float:px = x + (gStOblik[v][oblik][0] - o) * m, Float:py = y + (gStOblik[v][oblik][1] - o) * m, Float:w = (gStOblik[v][oblik][2] + o * 2.0) * m, Float:h = (gStOblik[v][oblik][3] + o * 2.0) * m;
    if (gStOblik[v][oblik][4] == 1.0 || w < 4.5 || h < 6.5)
    {
        if (postavi)
        {
            PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_SPRITE_DRAW);
            PlayerTextDrawUseBox(playerid, td, false);
            TdTekstAko(playerid, td, gStOblik[v][oblik][4] == 1.0 ? ("LD_BEAT:chit") : ("LD_SPAC:white"));
            PlayerTextDrawTextSize(playerid, td, w, h);
            PlayerTextDrawColour(playerid, td, boja);
        }
        PlayerTextDrawSetPos(playerid, td, px, py);
        return;
    }
    if (postavi)
    {
        PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_1);
        TdTekstAko(playerid, td, "_");
        PlayerTextDrawLetterSize(playerid, td, 0.0, (h - ST_BOX_H) / ST_BOX_K);
        PlayerTextDrawUseBox(playerid, td, true);
        PlayerTextDrawBoxColour(playerid, td, boja);
        PlayerTextDrawSetShadow(playerid, td, 0);
    }
    PlayerTextDrawSetPos(playerid, td, px + ST_BOX_X, py + ST_BOX_Y);
    PlayerTextDrawTextSize(playerid, td, px + w - ST_BOX_X, h);
}

static StSlot(playerid, slot, z, polje)
{
    new v = SahVrsta(z), bool:crna = z >= 'a', Float:x = ST_X + float(polje % 8) * ST_S, Float:y = ST_Y + float(polje / 8) * ST_S, n = gStOblikBroj[v], ukupno = crna ? n : n * 2, bool:novo = gStSlotZ[playerid][slot] != z;
    if (novo)
    {
        StSlotPusti(playerid, slot);
        for (new k = 0; k < ST_DIJELOVA && gStSlotBroj[playerid][slot] < ukupno; k++)
        {
            if (gStDioZauzet[playerid][k]) continue;
            gStDioZauzet[playerid][k] = true;
            gStSlotDio[playerid][slot][gStSlotBroj[playerid][slot]++] = k;
        }
        gStSlotZ[playerid][slot] = z;
    }
    for (new d = 0; d < gStSlotBroj[playerid][slot]; d++)
    {
        new PlayerText:td = gSt[playerid][SG_FIGURA + gStSlotDio[playerid][slot][d]], bool:obrub = !crna && d < n;
        StDio(playerid, td, v, crna ? d : d % n, obrub ? ST_OBRUB : 0.0, x, y, crna ? 0x2F2C29FF : obrub ? 0x3D3A37FF : 0xFFFFFFFF, novo);
        PlayerTextDrawShow(playerid, td);
    }
}

static StSlotSakrij(playerid, slot)
{
    StSlotPusti(playerid, slot);
    gStSlotZ[playerid][slot] = 0;
}

static StFigure(playerid, const ploca[64], bool:okreni)
{
    new nova[64], slobodni[ST_SLOTOVA], znak[ST_SLOTOVA], n = 0;
    for (new i = 0; i < 64; i++) nova[i] = ploca[okreni ? (i / 8) * 8 + 7 - i % 8 : (7 - i / 8) * 8 + i % 8];
    for (new i = 0; i < 64; i++)
    {
        if (!gStZnak[playerid][i] || gStZnak[playerid][i] == nova[i]) continue;
        slobodni[n] = gStSlotNa[playerid][i];
        znak[n++] = gStZnak[playerid][i];
        gStZnak[playerid][i] = 0;
    }
    for (new i = 0; i < 64; i++)
    {
        if (!nova[i] || gStZnak[playerid][i] == nova[i]) continue;
        new slot = -1;
        for (new k = 0; k < n && slot == -1; k++) if (slobodni[k] != -1 && znak[k] == nova[i]) { slot = slobodni[k]; slobodni[k] = -1; }
        for (new k = 0; k < n && slot == -1; k++) if (slobodni[k] != -1) { slot = slobodni[k]; slobodni[k] = -1; }
        for (new k = 0; k < ST_SLOTOVA && slot == -1; k++)
        {
            if (gStSlotZ[playerid][k]) continue;
            new bool:cekaj = false;
            for (new j = 0; j < n; j++) if (slobodni[j] == k) cekaj = true;
            if (!cekaj) slot = k;
        }
        if (slot == -1) continue;
        StSlot(playerid, slot, nova[i], i);
        gStZnak[playerid][i] = nova[i];
        gStSlotNa[playerid][i] = slot;
    }
    for (new k = 0; k < n; k++) if (slobodni[k] != -1) StSlotSakrij(playerid, slobodni[k]);
}

static StKlasa(playerid, s, bool:okreni)
{
    if (!gSah[s][shOcjena] || (gSah[s][shRazina] < 0 && gSah[s][shStatus] == SS_IGRA))
    {
        for (new k = 0; k < 2; k++) PlayerTextDrawHide(playerid, gSt[playerid][SG_OCJENA + k]);
        PlayerTextDrawHide(playerid, gSt[playerid][SG_KLASA]);
        return;
    }
    new tekst[192], red[96], ocjena[12], boja = 0xFFFFFFFF, Float:p = SahPostotak(s), pb = floatround(p);
    tekst[0] = EOS;
    if (gSah[s][shKlasa] && gSah[s][shPly])
    {
        new san[8];
        strcopy(san, gSahSan[s][(gSah[s][shPly] - 1) % SAH_SAN]);
        switch (gSah[s][shKlasa])
        {
            case 'K': { boja = 0xA88865FF; format(tekst, sizeof tekst, T(playerid, "%s je potez iz teorije"), san); }
            case 'B': { boja = 0x81B64CFF; format(tekst, sizeof tekst, T(playerid, "%s je najbolji potez"), san); }
            case 'O': { boja = 0x96BC4BFF; format(tekst, sizeof tekst, T(playerid, "%s je odlican potez"), san); }
            case 'D': { boja = 0x96AF8BFF; format(tekst, sizeof tekst, T(playerid, "%s je dobar potez"), san); }
            case 'N': { boja = 0xF7C631FF; format(tekst, sizeof tekst, T(playerid, "%s je nepreciznost"), san); }
            case 'G': { boja = 0xFFA459FF; format(tekst, sizeof tekst, T(playerid, "%s je greska"), san); }
            case 'P': { boja = 0xFA412DFF; format(tekst, sizeof tekst, T(playerid, "%s je gruba greska"), san); }
        }
    }
    if (gSah[s][shStatus] == SS_MAT) strcopy(ocjena, gSah[s][shPobjednik] == 0 ? ("1-0") : ("0-1"));
    else if (gSah[s][shMat]) format(ocjena, sizeof ocjena, "%sM%d", gSah[s][shMat] > 0 ? ("+") : ("-"), gSah[s][shMat] > 0 ? gSah[s][shMat] : -gSah[s][shMat]);
    else
    {
        new c = clamp(gSah[s][shCp], -9999, 9999), a = c < 0 ? -c : c;
        format(ocjena, sizeof ocjena, "%s%d.%d", c < 0 ? ("-") : ("+"), a / 100, a % 100 / 10);
    }
    format(red, sizeof red, "%s~w~%s   %s %d%%  -  %s %d%%", tekst[0] ? ("~n~") : (""), ocjena, T(playerid, "Bijeli"), pb, T(playerid, "Crni"), 100 - pb);
    strcat(tekst, red);
    StBoja(playerid, SG_KLASA, boja);
    StPostavi(playerid, SG_KLASA, tekst);
    new Float:dolje = okreni ? 100.0 - p : p, h = floatround(8.0 * ST_S * dolje / 100.0);
    StBoja(playerid, SG_OCJENA, okreni ? 0xFFFFFFFF : 0x403D39FF);
    StBoja(playerid, SG_OCJENA + 1, okreni ? 0x403D39FF : 0xFFFFFFFF);
    PlayerTextDrawShow(playerid, gSt[playerid][SG_OCJENA]);
    if (h != gStOcjenaH[playerid])
    {
        gStOcjenaH[playerid] = h;
        PlayerTextDrawTextSize(playerid, gSt[playerid][SG_OCJENA + 1], 6.0, float(h));
        PlayerTextDrawSetPos(playerid, gSt[playerid][SG_OCJENA + 1], ST_X - 9.0, ST_Y + 8.0 * ST_S - float(h));
    }
    if (h > 0) PlayerTextDrawShow(playerid, gSt[playerid][SG_OCJENA + 1]);
    else PlayerTextDrawHide(playerid, gSt[playerid][SG_OCJENA + 1]);
}

static StChat(playerid, s)
{
    new tekst[768], red[192], razlog[64], od = gSahChatBr[s] - SAH_CHAT;
    if (od < 0) od = 0;
    tekst[0] = EOS;
    for (new i = od; i < gSahChatBr[s]; i++)
    {
        new k = i % SAH_CHAT;
        switch (gSahChat[s][k][scTip])
        {
            case SC_PORUKA: format(red, sizeof red, "~w~%s: ~s~%s", gSahChat[s][k][scIme], gSahChat[s][k][scTekst]);
            case SC_BOT_BOK: format(red, sizeof red, "~w~%s: ~s~%s", gSahChat[s][k][scIme], T(playerid, "Bok! Sretno."));
            case SC_BOT_GG: format(red, sizeof red, "~w~%s: ~s~%s", gSahChat[s][k][scIme], T(playerid, "Dobra partija!"));
            case SC_NOVA: format(red, sizeof red, T(playerid, "~y~NOVA IGRA: ~w~%s ~s~vs. ~w~%s"), gSahChat[s][k][scIme], gSahChat[s][k][scTekst]);
            case SC_REMI_PONUDA: format(red, sizeof red, T(playerid, "~y~%s nudi remi."), gSahChat[s][k][scIme]);
            case SC_NAPUSTIO: format(red, sizeof red, T(playerid, "~y~%s je napustio partiju."), gSahChat[s][k][scIme]);
            default:
            {
                SahRazlog(playerid, gSahChat[s][k][scStatus], razlog, sizeof razlog);
                if (gSahChat[s][k][scIme][0]) format(red, sizeof red, T(playerid, "~y~%s pobjeduje %s."), gSahChat[s][k][scIme], razlog);
                else format(red, sizeof red, T(playerid, "~y~Remi (%s)."), razlog);
            }
        }
        strcat(tekst, red);
        strcat(tekst, "~n~");
    }
    strcat(tekst, T(playerid, "~g~Kliknite ovdje za poruku..."));
    StPostavi(playerid, SG_CHAT, tekst);
}

static StIgraCrtaj(playerid)
{
    new s = gSahSlot[playerid] - 1;
    if (s < 0) return;
    new ploca[64], strana = SahMojaStrana(s, playerid), bool:okreni = (strana == 1) != gStOkreni[playerid], naPotezu = SahStrana(s), tekst[512], red[96], ime[32];
    SahPloca(gSah[s][shFen], ploca);
    StPolja(playerid, s, ploca, okreni);
    StFigure(playerid, ploca, okreni);
    new bodovi[2], zarobljeno[2][48];
    SahMaterijal(ploca, 0, zarobljeno[0], 48, bodovi[0]);
    SahMaterijal(ploca, 1, zarobljeno[1], 48, bodovi[1]);
    for (new kut = 0; kut < 2; kut++)
    {
        new k = (kut == 0) != okreni ? 1 : 0;
        SahIme(s, k, ime, sizeof ime);
        format(tekst, sizeof tekst, "~w~%s ~s~(%d)~n~%s", ime, SahRejtingStrane(s, k), zarobljeno[k]);
        if (bodovi[k] > bodovi[!k])
        {
            format(red, sizeof red, "~w~+%d", bodovi[k] - bodovi[!k]);
            strcat(tekst, red);
        }
        StPostavi(playerid, SG_IME + kut, tekst);
    }
    PlayerTextDrawShow(playerid, gSt[playerid][SG_PANEL]);
    if (gSah[s][shRazina] >= 0) format(tekst, sizeof tekst, "~w~%s - %s", T(playerid, "Racunalo"), T(playerid, "Sah"));
    else format(tekst, sizeof tekst, "~w~%s - %s", T(playerid, "Online"), T(playerid, "Sah"));
    if (gSah[s][shOtvaranje][0])
    {
        strcat(tekst, "~n~~s~");
        strcat(tekst, gSah[s][shOtvaranje]);
    }
    StPostavi(playerid, SG_PANEL_NASLOV, tekst);
    new ply = gSah[s][shPly], prvi = ply - SAH_SAN;
    if (prvi < 0) prvi = 0;
    if (prvi % 2) prvi++;
    tekst[0] = EOS;
    for (new p = prvi; p < ply; p += 2)
    {
        format(red, sizeof red, "~s~%d.  ~w~%s", p / 2 + 1, gSahSan[s][p % SAH_SAN]);
        strcat(tekst, red);
        if (p + 1 < ply)
        {
            format(red, sizeof red, "     %s", gSahSan[s][(p + 1) % SAH_SAN]);
            strcat(tekst, red);
        }
        strcat(tekst, "~n~");
    }
    if (!ply) strcopy(tekst, T(playerid, "~s~Potezi ce se pojaviti ovdje."));
    StPostavi(playerid, SG_POTEZI, tekst);
    switch (gSah[s][shStatus])
    {
        case SS_IGRA:
        {
            if (gSah[s][shCeka]) strcopy(tekst, naPotezu != strana && gSah[s][shRazina] >= 0 ? T(playerid, "~s~Racunalo razmislja...") : T(playerid, "~s~Pricekajte..."));
            else if (naPotezu == strana) strcopy(tekst, gSah[s][shSah] ? T(playerid, "~r~Sah! ~g~Vas potez") : T(playerid, "~g~Vas potez"));
            else strcopy(tekst, T(playerid, "~s~Ceka se protivnik"));
            if (gSah[s][shRemi] && !(gSah[s][shRemi] & (1 << strana)))
            {
                strcat(tekst, "~n~");
                strcat(tekst, T(playerid, "~y~Protivnik nudi remi."));
            }
        }
        case SS_GRESKA: strcopy(tekst, T(playerid, "~r~Sahovski posluzitelj nije dostupan."));
        default: strcopy(tekst, T(playerid, "~s~Partija je zavrsena."));
    }
    if (gStSavjet[playerid])
    {
        strcat(tekst, "~n~~r~");
        strcat(tekst, gStSavjet[playerid] == 1 ? T(playerid, "Kralj je u sahu. Ta figura ga ne moze zastititi.") : gStSavjet[playerid] == 2 ? T(playerid, "Ta figura nema dozvoljenih poteza.") : T(playerid, "Protivnik je napustio partiju."));
    }
    StPostavi(playerid, SG_STATUS, tekst);
    new bool:gotovo = gSah[s][shStatus] != SS_IGRA;
    StPozadina(playerid, SG_GUMB, gotovo ? ST_ZELENO : ST_SIVO);
    StPostavi(playerid, SG_GUMB, gotovo ? T(playerid, "Nova igra") : T(playerid, "Predaj"));
    if (gSah[s][shRazina] < 0 && !gotovo) StPostavi(playerid, SG_GUMB + 1, gSah[s][shRemi] && !(gSah[s][shRemi] & (1 << strana)) ? T(playerid, "Prihvati remi") : T(playerid, "Ponudi remi"));
    else PlayerTextDrawHide(playerid, gSt[playerid][SG_GUMB + 1]);
    StKlasa(playerid, s, okreni);
    StChat(playerid, s);
    StModal(playerid, s, strana);
}

static StModal(playerid, s, strana)
{
    if (!gStModal[playerid] || gSah[s][shStatus] == SS_IGRA || gSah[s][shStatus] == SS_GRESKA)
    {
        for (new k = 0; k < 6; k++) PlayerTextDrawHide(playerid, gSt[playerid][SG_MODAL + k]);
        return;
    }
    new pobjeda = gSah[s][shPobjednik] == -1 ? -1 : gSah[s][shPobjednik] == strana ? 1 : 0, naslov[48], opis[160], razlog[64];
    SahRazlog(playerid, gSah[s][shStatus], razlog, sizeof razlog);
    strcopy(naslov, pobjeda == 1 ? T(playerid, "Pobijedili ste!") : pobjeda == 0 ? T(playerid, "Izgubili ste") : T(playerid, "Remi"));
    if (gSah[s][shRazina] < 0) format(opis, sizeof opis, T(playerid, "%s~n~~n~~w~Rejting: %d (%s%d)"), razlog, gSahRejting[playerid], gSah[s][shPromjena][strana] >= 0 ? ("+") : (""), gSah[s][shPromjena][strana]);
    else strcopy(opis, razlog);
    PlayerTextDrawShow(playerid, gSt[playerid][SG_MODAL]);
    StPozadina(playerid, SG_MODAL + 1, pobjeda == 1 ? ST_ZELENO : pobjeda == 0 ? 0xC33F3AFF : ST_SIVO);
    PlayerTextDrawShow(playerid, gSt[playerid][SG_MODAL + 1]);
    StPostavi(playerid, SG_MODAL + 2, naslov);
    StPostavi(playerid, SG_MODAL + 3, opis);
    new bool:ceka = gSah[s][shRazina] < 0 && gSah[s][shRevans] & (1 << strana);
    StPostavi(playerid, SG_MODAL + 4, ceka ? T(playerid, "Ceka se...") : gSah[s][shRazina] < 0 && gSah[s][shRevans] ? T(playerid, "Prihvati revans") : T(playerid, "Revans"));
    StPostavi(playerid, SG_MODAL + 5, T(playerid, "Nova igra"));
}

static SahKlikPolje(playerid, i)
{
    new s = gSahSlot[playerid] - 1, strana = SahMojaStrana(s, playerid);
    if (gStSavjet[playerid])
    {
        gStSavjet[playerid] = 0;
        StIgraCrtaj(playerid);
    }
    if (gSah[s][shStatus] != SS_IGRA || gSah[s][shCeka] || SahStrana(s) != strana) return 1;
    new bool:okreni = (strana == 1) != gStOkreni[playerid], r = i / 8, c = i % 8, sq = okreni ? r * 8 + 7 - c : (7 - r) * 8 + c, ploca[64], od = gSahOdabir[playerid];
    SahPloca(gSah[s][shFen], ploca);
    new bool:moja = ploca[sq] && (ploca[sq] >= 'a') == (strana == 1);
    if (od != -1 && sq != od && !moja && SahImaPotez(s, od, sq))
    {
        new tijelo[112], a[3], b[3];
        SahPolje(od, a);
        SahPolje(sq, b);
        format(tijelo, sizeof tijelo, "%s\n%s%s", gSah[s][shFen], a, b);
        gSahOdabir[playerid] = -1;
        SahZahtjev(s, "potez", tijelo);
        PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
        SahOsvjezi(s);
        return 1;
    }
    gStSavjet[playerid] = moja && sq != od && !SahImaOd(s, sq) ? (gSah[s][shSah] ? 1 : 2) : 0;
    gSahOdabir[playerid] = moja && sq != od && SahImaOd(s, sq) ? sq : -1;
    StIgraCrtaj(playerid);
    return 1;
}

static SahNova(playerid)
{
    new s = gSahSlot[playerid] - 1, razina = s >= 0 ? gSah[s][shRazina] : -1;
    SahNapusti(playerid);
    gStModal[playerid] = false;
    if (razina >= 0) return SahPocni(playerid, INVALID_PLAYER_ID, razina);
    StPocetna(playerid);
    return 1;
}

static SahRevans(playerid)
{
    new s = gSahSlot[playerid] - 1;
    if (gSah[s][shRazina] >= 0) return SahNova(playerid);
    new strana = SahMojaStrana(s, playerid), t = SahIgrac(s, !strana);
    if (t == INVALID_PLAYER_ID || gSahSlot[t] != s + 1)
    {
        gStSavjet[playerid] = 3;
        StIgraCrtaj(playerid);
        return 1;
    }
    gSah[s][shRevans] |= 1 << strana;
    if (gSah[s][shRevans] != 3)
    {
        SahOsvjezi(s);
        return 1;
    }
    gSahSlot[playerid] = 0;
    gSahSlot[t] = 0;
    gSah[s][shAktivna] = false;
    return SahPocni(strana ? playerid : t, strana ? t : playerid, -1);
}

static SahGumb(playerid, k)
{
    new s = gSahSlot[playerid] - 1, strana = SahMojaStrana(s, playerid);
    if (gSah[s][shStatus] != SS_IGRA)
    {
        if (k == 0) return SahNova(playerid);
        return 1;
    }
    if (k == 0)
    {
        SahKraj(s, !strana, SS_PREDAJA);
        SahOsvjezi(s);
        return 1;
    }
    if (gSah[s][shRazina] >= 0 || gSah[s][shRemi] & (1 << strana)) return 1;
    gSah[s][shRemi] |= 1 << strana;
    if (gSah[s][shRemi] == 3) SahKraj(s, -1, SS_DOGOVOR);
    else
    {
        new ime[32];
        SahIme(s, strana, ime, sizeof ime);
        SahChat(s, SC_REMI_PONUDA, 0, ime);
    }
    SahOsvjezi(s);
    return 1;
}

static SahTraziKlik(playerid)
{
    if (gSahTrazi[playerid])
    {
        gSahTrazi[playerid] = false;
        StPocetnaCrtaj(playerid);
        return 1;
    }
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (i == playerid || !gSahTrazi[i] || !gStOtvoren[i] || gSahSlot[i]) continue;
        if (random(2)) return SahPocni(i, playerid, -1);
        return SahPocni(playerid, i, -1);
    }
    gSahTrazi[playerid] = true;
    StPocetnaCrtaj(playerid);
    return 1;
}

static SahIzazovi(playerid, o)
{
    if (!IsPlayerConnected(o) || !gStOtvoren[o])
    {
        StPocetnaCrtaj(playerid);
        return 1;
    }
    if (gSahSlot[o]) return 1;
    if (gSahIzazov[o] == playerid) return random(2) ? SahPocni(o, playerid, -1) : SahPocni(playerid, o, -1);
    gSahIzazov[playerid] = o;
    SahOsvjeziPocetne();
    return 1;
}

SahUiOtvori(playerid)
{
    if (gStOtvoren[playerid]) return;
    gStOtvoren[playerid] = true;
    SahUcitaj(playerid);
    for (new i = 0; i < ST_MAX; i++) gSt[playerid][i] = INVALID_PLAYER_TEXT_DRAW;
    PcIgreOkvir(playerid, gSt[playerid], "Chess  -  Monterey", ST_POZ, 0x16240FFF, 0xFFFFFFFF, 0xC42B1CFF);
    if (gSahSlot[playerid]) StIgra(playerid);
    else StPocetna(playerid);
    SelectTextDraw(playerid, ST_ZELENO);
    SahOsvjeziPocetne();
}

SahUiZatvori(playerid, bool:naPc)
{
    if (!gStOtvoren[playerid]) return;
    if (UnosUgradjen(playerid)) UnosSakrij(playerid);
    SahNapusti(playerid);
    gSahTrazi[playerid] = false;
    gSahIzazov[playerid] = INVALID_PLAYER_ID;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gSahIzazov[i] == playerid) gSahIzazov[i] = INVALID_PLAYER_ID;
    StOcisti(playerid);
    for (new i = 0; i < ST_DIO; i++) if (gSt[playerid][i] != INVALID_PLAYER_TEXT_DRAW) PlayerTextDrawDestroy(playerid, gSt[playerid][i]);
    gStOtvoren[playerid] = false;
    SahOsvjeziPocetne();
    if (naPc && RacunaloIgreOtvori(playerid)) return;
    CancelSelectTextDraw(playerid);
}

SahUiEsc(playerid)
{
    if (!gStOtvoren[playerid]) return;
    if (UnosUgradjen(playerid))
    {
        UnosSakrij(playerid);
        SelectTextDraw(playerid, ST_ZELENO);
        return;
    }
    if (gStEkran[playerid] && gSahSlot[playerid] && gSah[gSahSlot[playerid] - 1][shStatus] == SS_IGRA)
    {
        SelectTextDraw(playerid, ST_ZELENO);
        return;
    }
    SahUiZatvori(playerid, true);
}

bool:SahUiKlik(playerid, PlayerText:td)
{
    if (!gStOtvoren[playerid]) return false;
    if (UnosUgradjen(playerid)) UnosSakrij(playerid);
    if (td == gSt[playerid][ST_ZATVORI])
    {
        SahUiZatvori(playerid, true);
        return true;
    }
    if (!RacunaloKodPc(playerid))
    {
        SahUiZatvori(playerid, false);
        return true;
    }
    if (!gStEkran[playerid])
    {
        for (new k = 0; k < 4; k++) if (td == gSt[playerid][SH_BOT + k]) return SahPocni(playerid, INVALID_PLAYER_ID, k), true;
        if (td == gSt[playerid][SH_TRAZI]) return SahTraziKlik(playerid), true;
        for (new r = 0; r < 8; r++) if (td == gSt[playerid][SH_IGRACI + r] && gStRedovi[playerid][r]) return SahIzazovi(playerid, gStRedovi[playerid][r] - 1), true;
        return true;
    }
    if (!gSahSlot[playerid])
    {
        StPocetna(playerid);
        return true;
    }
    if (gStModal[playerid] && gSah[gSahSlot[playerid] - 1][shStatus] != SS_IGRA)
    {
        if (td == gSt[playerid][SG_MODAL + 4]) return SahRevans(playerid), true;
        if (td == gSt[playerid][SG_MODAL + 5]) return SahNova(playerid), true;
    }
    for (new i = 0; i < 64; i++) if (td == gSt[playerid][SG_POLJE + i]) return SahKlikPolje(playerid, i), true;
    for (new k = 0; k < 2; k++) if (td == gSt[playerid][SG_GUMB + k]) return SahGumb(playerid, k), true;
    if (td == gSt[playerid][SG_CHAT])
    {
        UnosUgradi(playerid, ST_PX + 6.0, 276.0, 192.0, true, ST_PANEL_BOJA, 0x14210FFF, 0xFFFFFFFF, ST_ZELENO);
        PrikaziDialog(playerid, DLG_SAH_CHAT, DIALOG_STYLE_INPUT, T(playerid, "Chat"), T(playerid, "Napisite poruku:"), T(playerid, "Posalji"), T(playerid, "Natrag"));
    }
    return true;
}

DLG:sah_chat(playerid, response, const inputtext[])
{
    if (!gStOtvoren[playerid]) return 1;
    SelectTextDraw(playerid, ST_ZELENO);
    new s = gSahSlot[playerid] - 1;
    if (!response || !inputtext[0] || s < 0 || !gStEkran[playerid]) return 1;
    new tekst[64];
    strcat(tekst, inputtext, sizeof tekst);
    for (new i = 0; tekst[i]; i++) if (tekst[i] == '~' || tekst[i] < ' ') tekst[i] = '-';
    SahChat(s, SC_PORUKA, 0, GetRPIme(playerid), tekst);
    SahOsvjezi(s);
    return 1;
}

SahDisconnect(playerid)
{
    if (gStOtvoren[playerid])
    {
        SahNapusti(playerid);
        gStOtvoren[playerid] = false;
    }
    else SahNapusti(playerid);
    gSahTrazi[playerid] = false;
    gSahIzazov[playerid] = INVALID_PLAYER_ID;
    gStModal[playerid] = false;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gSahIzazov[i] == playerid) gSahIzazov[i] = INVALID_PLAYER_ID;
    SahOsvjeziPocetne();
}
