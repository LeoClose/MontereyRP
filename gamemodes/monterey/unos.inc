#define UNOS_TD             8
#define UNOS_X              200.0
#define UNOS_SIRINA         240.0
#define UNOS_ZNAKOVA        48
#define UNOS_TREP_MS        500

enum { UT_OBICNO, UT_PC, UT_MDT, UT_BANKA, UT_BROJ }
enum { UTD_OKVIR, UTD_GLAVA, UTD_POLJE, UTD_DNO, UTD_NASLOV, UTD_TEKST, UTD_KURSOR, UTD_SAVJET }

static const gUnosGlava[UT_BROJ] = { 0x1E5AA8FF, 0x0078D4FF, 0x16345CFF, 0x2E7D32FF };
static const gUnosDno[UT_BROJ] = { 0x8AB4F8FF, 0x4FC3F7FF, 0x5B8DBFFF, 0xFFD200FF };

static PlayerText:gUnosTd[MAX_PLAYERS][UNOS_TD], bool:gUnosIma[MAX_PLAYERS], gUnosDlg[MAX_PLAYERS], gUnosTimer[MAX_PLAYERS], bool:gUnosKursor[MAX_PLAYERS];

static UnosSlika(playerid, PlayerText:t, boja)
{
    PlayerTextDrawFont(playerid, t, TEXT_DRAW_FONT_SPRITE_DRAW);
    PlayerTextDrawSetString(playerid, t, "LD_SPAC:white");
    PlayerTextDrawColour(playerid, t, boja);
}

static UnosNatpis(playerid, PlayerText:t, TEXT_DRAW_FONT:font, Float:sx, Float:sy, boja, obrub = 0)
{
    PlayerTextDrawFont(playerid, t, font);
    PlayerTextDrawLetterSize(playerid, t, sx, sy);
    PlayerTextDrawTextSize(playerid, t, UNOS_X + UNOS_SIRINA - 8.0, 0.0);
    PlayerTextDrawUseBox(playerid, t, true);
    PlayerTextDrawBoxColour(playerid, t, 0);
    PlayerTextDrawColour(playerid, t, boja);
    PlayerTextDrawSetShadow(playerid, t, 0);
    PlayerTextDrawSetOutline(playerid, t, obrub);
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
    UnosSlika(playerid, gUnosTd[playerid][UTD_OKVIR], 0x101418F2);
    UnosSlika(playerid, gUnosTd[playerid][UTD_GLAVA], 0x1E5AA8FF);
    UnosSlika(playerid, gUnosTd[playerid][UTD_POLJE], 0x05070AFF);
    UnosSlika(playerid, gUnosTd[playerid][UTD_DNO], 0x8AB4F8FF);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_NASLOV], TEXT_DRAW_FONT_2, 0.26, 1.2, 0xFFFFFFFF);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_TEKST], TEXT_DRAW_FONT_1, 0.2, 0.95, 0xE6EAF0FF);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_KURSOR], TEXT_DRAW_FONT_1, 0.24, 1.1, 0xFFFFFFFF);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_SAVJET], TEXT_DRAW_FONT_1, 0.18, 0.85, 0xC8D0DAFF);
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

static UnosRedova(const tekst[])
{
    new redova = 0, duzina = 0;
    for (new i = 0; ; i++)
    {
        if (tekst[i] && !(tekst[i] == '~' && tekst[i + 1] == 'n' && tekst[i + 2] == '~'))
        {
            duzina++;
            continue;
        }
        redova += duzina ? (duzina + UNOS_ZNAKOVA - 1) / UNOS_ZNAKOVA : 1;
        duzina = 0;
        if (!tekst[i]) break;
        i += 2;
    }
    return redova;
}

bool:UnosOtvori(playerid, dialogid, const naslov[], const info[], const gumb1[], const gumb2[])
{
    if (!gUnosIma[playerid]) return false;
    new tema = UnosTema(dialogid), tekst[1024], savjet[192], g1[32], g2[32];
    UnosTdTekst(naslov, tekst, sizeof tekst);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_NASLOV], tekst);
    UnosTdTekst(info, tekst, sizeof tekst);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_TEKST], tekst);
    UnosTdTekst(gumb1, g1, sizeof g1);
    UnosTdTekst(gumb2, g2, sizeof g2);
    if (gumb2[0]) format(savjet, sizeof savjet, T(playerid, "~y~T~w~ - pisite u chat, ~y~ENTER~w~ - %s     ~y~N~w~ - %s"), g1, g2);
    else format(savjet, sizeof savjet, T(playerid, "~y~T~w~ - pisite u chat, ~y~ENTER~w~ - %s"), g1);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_SAVJET], savjet);
    new Float:glava = 26.0 + 9.0 * float(UnosRedova(tekst)), Float:ukupno = glava + 46.0, Float:vrh = 224.0 - ukupno / 2.0, Float:polje = vrh + glava + 8.0;
    UnosPolozi(playerid, gUnosTd[playerid][UTD_OKVIR], UNOS_X, vrh, UNOS_SIRINA, ukupno);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_GLAVA], UNOS_X, vrh, UNOS_SIRINA, glava);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_POLJE], UNOS_X + 8.0, polje, UNOS_SIRINA - 16.0, 16.0);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_DNO], UNOS_X, vrh + ukupno, UNOS_SIRINA, 3.0);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_NASLOV], UNOS_X + 8.0, vrh + 5.0);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_TEKST], UNOS_X + 8.0, vrh + 20.0);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_KURSOR], UNOS_X + 13.0, polje + 2.0);
    UnosPolozi(playerid, gUnosTd[playerid][UTD_SAVJET], UNOS_X + 8.0, polje + 22.0);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_GLAVA], gUnosGlava[tema]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_DNO], gUnosDno[tema]);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_KURSOR], "|");
    for (new i = 0; i < UNOS_TD; i++) PlayerTextDrawShow(playerid, gUnosTd[playerid][i]);
    gUnosKursor[playerid] = true;
    gUnosDlg[playerid] = dialogid;
    if (gUnosTimer[playerid]) KillTimer(gUnosTimer[playerid]);
    gUnosTimer[playerid] = SetTimerEx("UnosTrep", UNOS_TREP_MS, true, "ii", playerid, dialogid);
    return true;
}

forward UnosTrep(playerid, dialogid);
public UnosTrep(playerid, dialogid)
{
    if (!IsPlayerConnected(playerid) || gUnosDlg[playerid] != dialogid) return;
    gUnosKursor[playerid] = !gUnosKursor[playerid];
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_KURSOR], gUnosKursor[playerid] ? ("|") : ("_"));
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_KURSOR], gUnosKursor[playerid] ? 0xFFFFFFFF : 0x00000000);
    PlayerTextDrawShow(playerid, gUnosTd[playerid][UTD_KURSOR]);
}

UnosSakrij(playerid)
{
    if (!gUnosDlg[playerid]) return;
    gUnosDlg[playerid] = 0;
    if (gUnosTimer[playerid]) KillTimer(gUnosTimer[playerid]);
    gUnosTimer[playerid] = 0;
    for (new i = 0; i < UNOS_TD; i++) PlayerTextDrawHide(playerid, gUnosTd[playerid][i]);
}

UnosDisconnect(playerid)
{
    if (gUnosTimer[playerid]) KillTimer(gUnosTimer[playerid]);
    gUnosTimer[playerid] = 0;
    gUnosDlg[playerid] = 0;
}

bool:UnosChat(playerid, text[])
{
    new dlg = gUnosDlg[playerid];
    if (!dlg) return false;
    UnosSakrij(playerid);
    OnDialogResponse(playerid, dlg, 1, -1, text);
    return true;
}

bool:UnosKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    new dlg = gUnosDlg[playerid];
    if (!dlg || !(newkeys & KEY_NO) || (oldkeys & KEY_NO)) return false;
    new prazno[2];
    UnosSakrij(playerid);
    OnDialogResponse(playerid, dlg, 0, -1, prazno);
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
