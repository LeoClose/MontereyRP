#define UNOS_TD             8
#define UNOS_X              245.0
#define UNOS_SIRINA         150.0
#define UNOS_ZNAKOVA        32
#define UNOS_TREP_MS        500
#define UNOS_KORAKA         6
#define UNOS_UPIS           120
#define UNOS_POLJE_ZNAKOVA  30

const UNOS_PAKET = 251;
enum { UP_POZDRAV = 1, UP_ZNAK, UP_BRISI, UP_POTVRDI, UP_ODUSTANI, UP_PRIHVACENO = 10, UP_UNOS }

enum { UT_OBICNO, UT_PC, UT_MDT, UT_BANKA, UT_BROJ }
enum { UTD_OKVIR, UTD_GLAVA, UTD_POLJE, UTD_DNO, UTD_KURSOR, UTD_NASLOV, UTD_TEKST, UTD_SAVJET }

static const gUnosGlava[UT_BROJ] = { 0x1E5AA8FF, 0x0078D4FF, 0x16345CFF, 0x2E7D32FF };
static const gUnosDno[UT_BROJ] = { 0x8AB4F8FF, 0x4FC3F7FF, 0x5B8DBFFF, 0xFFD200FF };

static PlayerText:gUnosTd[MAX_PLAYERS][UNOS_TD], bool:gUnosIma[MAX_PLAYERS], gUnosDlg[MAX_PLAYERS], gUnosTimer[MAX_PLAYERS], bool:gUnosKursor[MAX_PLAYERS];
static gUnosTema[MAX_PLAYERS], gUnosKorak[MAX_PLAYERS], gUnosKoraka[MAX_PLAYERS], gUnosParam[MAX_PLAYERS][UNOS_KORAKA][64];
static bool:gUnosPlugin[MAX_PLAYERS], bool:gUnosPoslano[MAX_PLAYERS], gUnosUpis[MAX_PLAYERS][UNOS_UPIS + 1];
static bool:gUnosUgSljedeci[MAX_PLAYERS], bool:gUnosUg[MAX_PLAYERS], Float:gUnosUgX[MAX_PLAYERS], Float:gUnosUgY[MAX_PLAYERS], Float:gUnosUgW[MAX_PLAYERS], bool:gUnosUgDolje[MAX_PLAYERS], gUnosUgBoje[MAX_PLAYERS][4];
static bool:gUnosPoljeSljedeci[MAX_PLAYERS], bool:gUnosPolje[MAX_PLAYERS], Float:gUnosPoljeSlovo[MAX_PLAYERS][2], gUnosPoljeZnakova[MAX_PLAYERS];
static bool:gUnosLozinka[MAX_PLAYERS], gUnosNaslov[MAX_PLAYERS][64], gUnosTekst[MAX_PLAYERS][512], gUnosG1[MAX_PLAYERS][32], gUnosG2[MAX_PLAYERS][32], gUnosOdgovor[MAX_PLAYERS][256];

static UnosSlika(playerid, PlayerText:t, boja)
{
    PlayerTextDrawFont(playerid, t, TEXT_DRAW_FONT_SPRITE_DRAW);
    PlayerTextDrawSetString(playerid, t, "LD_SPAC:white");
    PlayerTextDrawColour(playerid, t, boja);
}

static UnosNatpis(playerid, PlayerText:t, TEXT_DRAW_FONT:font, Float:sx, Float:sy, boja)
{
    PlayerTextDrawFont(playerid, t, font);
    PlayerTextDrawLetterSize(playerid, t, sx, sy);
    PlayerTextDrawTextSize(playerid, t, UNOS_X + UNOS_SIRINA - 6.0, 0.0);
    PlayerTextDrawUseBox(playerid, t, true);
    PlayerTextDrawBoxColour(playerid, t, 0);
    PlayerTextDrawColour(playerid, t, boja);
    PlayerTextDrawSetShadow(playerid, t, 0);
    PlayerTextDrawSetOutline(playerid, t, 0);
    PlayerTextDrawSetProportional(playerid, t, true);
}

static UnosPolozi(playerid, PlayerText:t, Float:x, Float:y, Float:w = 0.0, Float:h = 0.0)
{
    PlayerTextDrawSetPos(playerid, t, x, y);
    if (w > 0.0) PlayerTextDrawTextSize(playerid, t, w, h);
}

UnosConnect(playerid)
{
    gUnosIma[playerid] = false;
    gUnosDlg[playerid] = 0;
    gUnosTimer[playerid] = 0;
    if (IsPlayerNPC(playerid)) return;
    new PlayerText:punilo[_:MAX_PLAYER_TEXT_DRAWS], n = 0, k = 0, od = _:MAX_PLAYER_TEXT_DRAWS - FADE_SLOJEVA - UNOS_TD;
    while (k < UNOS_TD)
    {
        new PlayerText:t = CreatePlayerTextDraw(playerid, -20.0, -20.0, "_");
        if (t == INVALID_PLAYER_TEXT_DRAW) break;
        if (_:t < od)
        {
            punilo[n++] = t;
            continue;
        }
        gUnosTd[playerid][k++] = t;
    }
    while (n) PlayerTextDrawDestroy(playerid, punilo[--n]);
    if (k < UNOS_TD)
    {
        while (k) PlayerTextDrawDestroy(playerid, gUnosTd[playerid][--k]);
        return;
    }
    UnosSlika(playerid, gUnosTd[playerid][UTD_OKVIR], 0x0F1319F4);
    UnosSlika(playerid, gUnosTd[playerid][UTD_GLAVA], 0x1E5AA8FF);
    UnosSlika(playerid, gUnosTd[playerid][UTD_POLJE], 0x05070AFF);
    UnosSlika(playerid, gUnosTd[playerid][UTD_DNO], 0x8AB4F8FF);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_KURSOR], TEXT_DRAW_FONT_1, 0.18, 0.85, 0xFFFFFFFF);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_NASLOV], TEXT_DRAW_FONT_2, 0.2, 0.95, 0xFFFFFFFF);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_TEKST], TEXT_DRAW_FONT_1, 0.17, 0.8, 0xE6EAF0FF);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_SAVJET], TEXT_DRAW_FONT_1, 0.15, 0.7, 0x9AA6B4FF);
    gUnosIma[playerid] = true;
}

static UnosTema(dialogid)
{
    switch (dialogid)
    {
        case DLG_PC_UNOS: return UT_PC;
        case DLG_MDT_OSOBA, DLG_MDT_VOZILO, DLG_MDT_POTJERNICA: return UT_MDT;
        case DLG_BANKA_UNOS: return UT_BANKA;
    }
    return UT_OBICNO;
}

static UnosRedova(const tekst[], znakova = UNOS_ZNAKOVA)
{
    new redova = 0, duzina = 0;
    for (new i = 0; ; i++)
    {
        if (tekst[i] && !(tekst[i] == '~' && tekst[i + 1] == 'n' && tekst[i + 2] == '~'))
        {
            duzina++;
            continue;
        }
        redova += duzina ? (duzina + znakova - 1) / znakova : 1;
        duzina = 0;
        if (!tekst[i]) break;
        i += 2;
    }
    return redova;
}

static UnosRastavi(playerid, const info[])
{
    new n = 0, k = 0, red = -1;
    gUnosKoraka[playerid] = 0;
    gUnosTekst[playerid][0] = EOS;
    for (new i = 0; info[i]; i++)
    {
        if (info[i] != '[') continue;
        if (red == -1)
        {
            red = i;
            while (red > 0 && info[red - 1] != '\n') red--;
        }
        new j = i + 1, d = 0;
        while (info[j] && info[j] != ']') j++;
        if (!info[j] || n >= UNOS_KORAKA) break;
        for (new c = i + 1; c < j && d < 63; c++) gUnosParam[playerid][n][d++] = info[c];
        gUnosParam[playerid][n++][d] = EOS;
        i = j;
    }
    if (n < 2)
    {
        strcat(gUnosTekst[playerid], info, sizeof gUnosTekst[]);
        return;
    }
    gUnosKoraka[playerid] = n;
    new i = red;
    while (info[i] && info[i] != '\n') i++;
    if (info[i]) i++;
    for (; info[i] && k < sizeof gUnosTekst[] - 1; i++) gUnosTekst[playerid][k++] = info[i];
    gUnosTekst[playerid][k] = EOS;
}

static UnosPaket(playerid, tip, vrijednost = 0)
{
    new BitStream:bs = BS_New();
    BS_WriteValue(bs, PR_UINT8, UNOS_PAKET, PR_UINT8, tip, PR_UINT8, vrijednost);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED, 0);
    BS_Delete(bs);
}

bool:UnosPluginIma(playerid)
{
    return gUnosPlugin[playerid];
}

UnosPluginOsvjezi(playerid)
{
    if (!gUnosPlugin[playerid]) return;
    new bool:treba = gUnosDlg[playerid] != 0 || MobitelPluginUnos(playerid);
    if (treba == gUnosPoslano[playerid]) return;
    gUnosPoslano[playerid] = treba;
    UnosPaket(playerid, UP_UNOS, treba);
}

static UnosPolje(playerid)
{
    new prikaz[UNOS_UPIS + 8], od = 0;
    if (gUnosPolje[playerid] && strlen(gUnosUpis[playerid]) >= gUnosPoljeZnakova[playerid]) od = strlen(gUnosUpis[playerid]) - gUnosPoljeZnakova[playerid] + 1;
    if (gUnosLozinka[playerid]) for (new i = 0, n = strlen(gUnosUpis[playerid]); i < n; i++) prikaz[i] = '*';
    else strcat(prikaz, gUnosUpis[playerid][od]);
    if (gUnosKursor[playerid]) strcat(prikaz, "I");
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_KURSOR], prikaz[0] ? prikaz : ("_"));
}

UnosUgradiPolje(playerid, Float:x, Float:y, Float:sirina, boja, Float:lx, Float:ly)
{
    UnosUgradi(playerid, x, y, sirina, false, 0, 0, boja, 0);
    gUnosPoljeSljedeci[playerid] = true;
    gUnosPoljeSlovo[playerid][0] = lx;
    gUnosPoljeSlovo[playerid][1] = ly;
}

static UnosCrtajPolje(playerid)
{
    new PlayerText:k = gUnosTd[playerid][UTD_KURSOR];
    gUnosPoljeZnakova[playerid] = floatround((gUnosUgW[playerid] - 4.0) / (24.4 * gUnosPoljeSlovo[playerid][0]), floatround_floor);
    if (gUnosPoljeZnakova[playerid] < 4) gUnosPoljeZnakova[playerid] = 4;
    PlayerTextDrawLetterSize(playerid, k, gUnosPoljeSlovo[playerid][0], gUnosPoljeSlovo[playerid][1]);
    UnosPolozi(playerid, k, gUnosUgX[playerid], gUnosUgY[playerid], gUnosUgX[playerid] + gUnosUgW[playerid] + 60.0, 0.0);
    PlayerTextDrawColour(playerid, k, gUnosUgBoje[playerid][2]);
    gUnosKursor[playerid] = true;
    UnosPolje(playerid);
    for (new i = 0; i < UNOS_TD; i++)
    {
        if (i == UTD_KURSOR) PlayerTextDrawShow(playerid, gUnosTd[playerid][i]);
        else PlayerTextDrawHide(playerid, gUnosTd[playerid][i]);
    }
}

UnosUgradi(playerid, Float:x, Float:y, Float:sirina, bool:odozdo, pozadina, polje, boja, naglasak)
{
    gUnosUgSljedeci[playerid] = true;
    gUnosPoljeSljedeci[playerid] = false;
    gUnosUgX[playerid] = x;
    gUnosUgY[playerid] = y;
    gUnosUgW[playerid] = sirina;
    gUnosUgDolje[playerid] = odozdo;
    gUnosUgBoje[playerid][0] = pozadina;
    gUnosUgBoje[playerid][1] = polje;
    gUnosUgBoje[playerid][2] = boja;
    gUnosUgBoje[playerid][3] = naglasak;
}

bool:UnosUgradjen(playerid)
{
    return gUnosDlg[playerid] != 0 && gUnosUg[playerid];
}

UnosDodaj(playerid, const dodatak[])
{
    if (!gUnosDlg[playerid] || strlen(gUnosUpis[playerid]) + strlen(dodatak) > UNOS_UPIS) return;
    strcat(gUnosUpis[playerid], dodatak, sizeof gUnosUpis[]);
    UnosCrtaj(playerid);
}

static UnosBezBoja(tekst[])
{
    new n = 0;
    for (new i = 0; tekst[i]; i++)
    {
        if (tekst[i] == '~' && tekst[i + 1] && tekst[i + 1] != 'n' && tekst[i + 2] == '~')
        {
            i += 2;
            continue;
        }
        tekst[n++] = tekst[i];
    }
    tekst[n] = EOS;
}

static UnosNatpisSirina(playerid, Float:desno)
{
    for (new i = UTD_KURSOR; i <= UTD_SAVJET; i++) PlayerTextDrawTextSize(playerid, gUnosTd[playerid][i], desno, 0.0);
}

static UnosCrtajUgradjeno(playerid, const tekst[], const savjet[])
{
    new Float:x = gUnosUgX[playerid], Float:w = gUnosUgW[playerid], boja = gUnosUgBoje[playerid][2];
    new poljeZnakova = floatround((w - 14.0) / 4.4, floatround_floor), tekstZnakova = floatround((w - 8.0) / 4.3, floatround_floor);
    if (poljeZnakova < 4) poljeZnakova = 4;
    if (tekstZnakova < 4) tekstZnakova = 4;
    new redova = (strlen(gUnosUpis[playerid]) + poljeZnakova) / poljeZnakova, Float:visinaPolja = 12.0 + 7.5 * float(redova - 1), Float:visinaTeksta = 7.5 * float(UnosRedova(tekst, tekstZnakova));
    new Float:ukupno = 4.0 + visinaTeksta + 3.0 + visinaPolja + 3.0 + 10.0, Float:vrh = gUnosUgDolje[playerid] ? gUnosUgY[playerid] - ukupno : gUnosUgY[playerid], Float:polje = vrh + 4.0 + visinaTeksta + 3.0;
    UnosNatpisSirina(playerid, x + w - 6.0);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_TEKST], tekst);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_SAVJET], savjet);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_OKVIR], gUnosUgBoje[playerid][0]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_GLAVA], gUnosUgBoje[playerid][3]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_POLJE], gUnosUgBoje[playerid][1]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_TEKST], gUnosUgBoje[playerid][3]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_KURSOR], boja);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_SAVJET], (boja & ~0xFF) | 0x99);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_OKVIR], x, vrh, w, ukupno);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_GLAVA], x, vrh, w, 1.5);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_TEKST], x + 4.0, vrh + 4.0);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_POLJE], x + 4.0, polje, w - 8.0, visinaPolja);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_KURSOR], x + 7.0, polje + 1.5);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_SAVJET], x + 4.0, polje + visinaPolja + 3.0);
    gUnosKursor[playerid] = true;
    UnosPolje(playerid);
    PlayerTextDrawHide(playerid, gUnosTd[playerid][UTD_NASLOV]);
    PlayerTextDrawHide(playerid, gUnosTd[playerid][UTD_DNO]);
    for (new i = 0; i < UNOS_TD; i++) if (i != UTD_NASLOV && i != UTD_DNO) PlayerTextDrawShow(playerid, gUnosTd[playerid][i]);
}

static UnosCrtaj(playerid)
{
    new tekst[1024], savjet[192], korak[160], g1[32], g2[32], tema = gUnosTema[playerid], bool:ug = gUnosUg[playerid];
    UnosTdTekst(gUnosNaslov[playerid], tekst, sizeof tekst);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_NASLOV], tekst);
    if (gUnosKoraka[playerid])
    {
        format(korak, sizeof korak, ug ? ("%s (%d/%d)") : ("~y~%s~w~ (%d/%d)"), gUnosParam[playerid][gUnosKorak[playerid]], gUnosKorak[playerid] + 1, gUnosKoraka[playerid]);
        if (gUnosTekst[playerid][0])
        {
            new napomena[512];
            UnosTdTekst(gUnosTekst[playerid], napomena, sizeof napomena);
            format(tekst, sizeof tekst, "%s~n~%s", korak, napomena);
        }
        else UnosTdTekst(korak, tekst, sizeof tekst);
    }
    else UnosTdTekst(gUnosTekst[playerid], tekst, sizeof tekst);
    if (!ug) PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_TEKST], tekst);
    new bool:zadnji = gUnosKorak[playerid] + 1 >= gUnosKoraka[playerid];
    UnosTdTekst(zadnji ? gUnosG1[playerid] : T(playerid, "Dalje"), g1, sizeof g1);
    UnosTdTekst(gUnosG2[playerid], g2, sizeof g2);
    if (gUnosPlugin[playerid])
    {
        if (gUnosG2[playerid][0]) format(savjet, sizeof savjet, "~y~ENTER~w~ %s   ~y~ESC/ALT~w~ %s", g1, g2);
        else format(savjet, sizeof savjet, "~y~ENTER~w~ %s", g1);
    }
    else if (gUnosG2[playerid][0]) format(savjet, sizeof savjet, T(playerid, "~y~T~w~ chat   ~y~ENTER~w~ %s   ~y~N~w~ %s"), g1, g2);
    else format(savjet, sizeof savjet, T(playerid, "~y~T~w~ chat   ~y~ENTER~w~ %s"), g1);
    if (ug && gUnosPolje[playerid])
    {
        UnosCrtajPolje(playerid);
        return;
    }
    if (ug)
    {
        UnosBezBoja(savjet);
        UnosCrtajUgradjeno(playerid, tekst, savjet);
        return;
    }
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_SAVJET], savjet);
    UnosNatpisSirina(playerid, UNOS_X + UNOS_SIRINA - 6.0);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_OKVIR], 0x0F1319F4);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_POLJE], 0x05070AFF);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_TEKST], 0xE6EAF0FF);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_KURSOR], 0xFFFFFFFF);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_SAVJET], 0x9AA6B4FF);
    new redova = (strlen(gUnosUpis[playerid]) + UNOS_POLJE_ZNAKOVA) / UNOS_POLJE_ZNAKOVA, Float:visinaPolja = 12.0 + 7.5 * float(redova - 1);
    new Float:glava = 17.0 + 7.5 * float(UnosRedova(tekst)), Float:ukupno = glava + 20.0 + visinaPolja, Float:vrh = 224.0 - ukupno / 2.0, Float:polje = vrh + glava + 5.0;
    UnosPolozi(playerid, gUnosTd[playerid][UTD_OKVIR], UNOS_X, vrh, UNOS_SIRINA, ukupno);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_GLAVA], UNOS_X, vrh, UNOS_SIRINA, glava);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_POLJE], UNOS_X + 6.0, polje, UNOS_SIRINA - 12.0, visinaPolja);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_KURSOR], UNOS_X + 9.0, polje + 1.5);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_DNO], UNOS_X, vrh + ukupno, UNOS_SIRINA, 2.0);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_NASLOV], UNOS_X + 6.0, vrh + 4.0);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_TEKST], UNOS_X + 6.0, vrh + 15.0);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_SAVJET], UNOS_X + 6.0, polje + visinaPolja + 3.0);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_GLAVA], gUnosGlava[tema]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_DNO], gUnosDno[tema]);
    gUnosKursor[playerid] = true;
    UnosPolje(playerid);
    for (new i = 0; i < UNOS_TD; i++) PlayerTextDrawShow(playerid, gUnosTd[playerid][i]);
}

bool:UnosOtvori(playerid, dialogid, const naslov[], const info[], const gumb1[], const gumb2[], bool:lozinka = false)
{
    gUnosLozinka[playerid] = lozinka;
    gUnosUg[playerid] = gUnosUgSljedeci[playerid];
    gUnosUgSljedeci[playerid] = false;
    gUnosPolje[playerid] = gUnosUg[playerid] && gUnosPoljeSljedeci[playerid];
    gUnosPoljeSljedeci[playerid] = false;
    if (!gUnosIma[playerid]) return false;
    gUnosTema[playerid] = UnosTema(dialogid);
    gUnosKorak[playerid] = 0;
    gUnosOdgovor[playerid][0] = EOS;
    gUnosUpis[playerid][0] = EOS;
    gUnosNaslov[playerid][0] = EOS;
    gUnosG1[playerid][0] = EOS;
    gUnosG2[playerid][0] = EOS;
    strcat(gUnosNaslov[playerid], naslov, sizeof gUnosNaslov[]);
    strcat(gUnosG1[playerid], gumb1, sizeof gUnosG1[]);
    strcat(gUnosG2[playerid], gumb2, sizeof gUnosG2[]);
    UnosRastavi(playerid, info);
    UnosCrtaj(playerid);
    gUnosDlg[playerid] = dialogid;
    UnosPluginOsvjezi(playerid);
    if (gUnosTimer[playerid]) KillTimer(gUnosTimer[playerid]);
    gUnosTimer[playerid] = SetTimerEx("UnosTrep", UNOS_TREP_MS, true, "ii", playerid, dialogid);
    return true;
}

forward UnosTrep(playerid, dialogid);
public UnosTrep(playerid, dialogid)
{
    if (!IsPlayerConnected(playerid) || gUnosDlg[playerid] != dialogid) return;
    gUnosKursor[playerid] = !gUnosKursor[playerid];
    UnosPolje(playerid);
    PlayerTextDrawShow(playerid, gUnosTd[playerid][UTD_KURSOR]);
}

UnosSakrij(playerid)
{
    if (!gUnosDlg[playerid]) return;
    gUnosDlg[playerid] = 0;
    if (gUnosTimer[playerid]) KillTimer(gUnosTimer[playerid]);
    gUnosTimer[playerid] = 0;
    for (new i = 0; i < UNOS_TD; i++) PlayerTextDrawHide(playerid, gUnosTd[playerid][i]);
    if (gUnosPolje[playerid]) PlayerTextDrawLetterSize(playerid, gUnosTd[playerid][UTD_KURSOR], 0.18, 0.85);
    gUnosPolje[playerid] = false;
    UnosPluginOsvjezi(playerid);
}

UnosDisconnect(playerid)
{
    if (gUnosTimer[playerid]) KillTimer(gUnosTimer[playerid]);
    gUnosTimer[playerid] = 0;
    gUnosDlg[playerid] = 0;
    gUnosPlugin[playerid] = false;
    gUnosPoslano[playerid] = false;
    gUnosUgSljedeci[playerid] = false;
    gUnosUg[playerid] = false;
    gUnosPoljeSljedeci[playerid] = false;
    gUnosPolje[playerid] = false;
}

bool:UnosChat(playerid, const text[])
{
    if (!gUnosDlg[playerid]) return false;
    new upis[UNOS_UPIS + 160];
    strcat(upis, gUnosUpis[playerid]);
    strcat(upis, text);
    UnosPrimi(playerid, upis);
    return true;
}

static UnosPrimi(playerid, const text[])
{
    new dlg = gUnosDlg[playerid];
    if (gUnosKorak[playerid] + 1 < gUnosKoraka[playerid])
    {
        new dio[64], n = 0;
        for (new i = 0; text[i] && n < sizeof dio - 1; i++) if (text[i] != ' ' || n) dio[n++] = text[i] == ' ' ? '_' : text[i];
        while (n && dio[n - 1] == '_') n--;
        dio[n] = EOS;
        if (!n) return;
        strcat(gUnosOdgovor[playerid], dio, sizeof gUnosOdgovor[]);
        strcat(gUnosOdgovor[playerid], " ", sizeof gUnosOdgovor[]);
        gUnosKorak[playerid]++;
        gUnosUpis[playerid][0] = EOS;
        UnosCrtaj(playerid);
        return;
    }
    new odgovor[256];
    strcat(odgovor, gUnosOdgovor[playerid]);
    strcat(odgovor, text);
    UnosSakrij(playerid);
    OnDialogResponse(playerid, dlg, 1, -1, odgovor);
}

static UnosOdustani(playerid)
{
    new dlg = gUnosDlg[playerid], prazno[2];
    UnosSakrij(playerid);
    OnDialogResponse(playerid, dlg, 0, -1, prazno);
}

IPacket:UNOS_PAKET(playerid, BitStream:bs)
{
    new id, tip, znak;
    BS_ReadValue(bs, PR_UINT8, id, PR_UINT8, tip);
    if (tip == UP_POZDRAV)
    {
        gUnosPlugin[playerid] = true;
        gUnosPoslano[playerid] = false;
        UnosPaket(playerid, UP_PRIHVACENO);
        UnosPluginOsvjezi(playerid);
        if (gUnosDlg[playerid]) UnosCrtaj(playerid);
        return 0;
    }
    if (!gUnosPlugin[playerid]) return 0;
    if (!gUnosDlg[playerid])
    {
        if (tip == UP_ZNAK) BS_ReadValue(bs, PR_UINT8, znak);
        MobitelPluginTipka(playerid, tip, znak);
        return 0;
    }
    new n = strlen(gUnosUpis[playerid]);
    switch (tip)
    {
        case UP_ZNAK:
        {
            BS_ReadValue(bs, PR_UINT8, znak);
            if (znak < 32 || znak == '~' || znak == '%' || znak == 127 || n >= UNOS_UPIS) return 0;
            gUnosUpis[playerid][n] = znak;
            gUnosUpis[playerid][n + 1] = EOS;
        }
        case UP_BRISI:
        {
            if (!n) return 0;
            gUnosUpis[playerid][n - 1] = EOS;
        }
        case UP_POTVRDI:
        {
            new upis[UNOS_UPIS + 1];
            strcat(upis, gUnosUpis[playerid]);
            UnosPrimi(playerid, upis);
            return 0;
        }
        case UP_ODUSTANI:
        {
            UnosOdustani(playerid);
            return 0;
        }
        default: return 0;
    }
    UnosCrtaj(playerid);
    return 0;
}

bool:UnosKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (gUnosPlugin[playerid] && (gUnosDlg[playerid] || MobitelPluginUnos(playerid))) return true;
    if (!gUnosDlg[playerid]) return false;
    if (!(newkeys & KEY_NO) || (oldkeys & KEY_NO)) return false;
    UnosOdustani(playerid);
    return true;
}

UnosTdTekst(const ulaz[], izlaz[], size)
{
    new cisto[1024], n = 0;
    ObTd(ulaz, cisto, sizeof cisto);
    for (new i = 0; cisto[i] && n < size - 4; i++)
    {
        new c = cisto[i];
        if (c == '\r') continue;
        if (c == '\n')
        {
            izlaz[n++] = '~';
            izlaz[n++] = 'n';
            izlaz[n++] = '~';
            continue;
        }
        izlaz[n++] = c == '\t' ? ' ' : c;
    }
    while (n >= 3 && izlaz[n - 1] == '~' && izlaz[n - 2] == 'n' && izlaz[n - 3] == '~') n -= 3;
    if (!n) izlaz[n++] = '_';
    izlaz[n] = EOS;
}
