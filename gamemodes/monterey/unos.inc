#define UNOS_TD             5
#define UNOS_TEKST          900

enum { UT_OBICNO, UT_PC, UT_MDT, UT_BANKA, UT_PRIJAVA, UT_BROJ }
enum { UTD_POZADINA, UTD_NASLOV, UTD_ZNAK, UTD_TEKST, UTD_SAVJET }
enum { UB_POZADINA, UB_NASLOV, UB_TEKST, UB_ZNAK, UB_BROJ }

static const gUnosBoja[UT_BROJ][UB_BROJ] = {
    { 0x101418F0, 0x1E5AA8FF, 0xF0F0F0FF, 0xFFFFFF55 },
    { 0xF2F2F2FF, 0x0078D4FF, 0x202020FF, 0xFFFFFFAA },
    { 0x0B1E33F4, 0x16345CFF, 0xFFFFFFFF, 0x5B8DBFFF },
    { 0x0E2A47F4, 0x2E7D32FF, 0xE6EAF0FF, 0xFFD200FF },
    { 0x0B0F14F4, 0x1E5AA8FF, 0xF0F0F0FF, 0xFFFFFF55 }
};
static const gUnosZnak[UT_BROJ][] = { "MONTEREY ROLEPLAY", "Racunalo", "LSPD MDT", "Gradska banka", "MONTEREY ROLEPLAY" };
static const bool:gUnosSvijetlo[UT_BROJ] = { false, true, false, false, false };

static PlayerText:gUnosTd[MAX_PLAYERS][UNOS_TD], bool:gUnosIma[MAX_PLAYERS], bool:gUnosVidi[MAX_PLAYERS];

static PlayerText:UnosStvori(playerid, PlayerText:t, Float:x, Float:y, TEXT_DRAW_FONT:font, Float:sx, Float:sy, Float:desno, TEXT_DRAW_ALIGN:poravnanje = TEXT_DRAW_ALIGN_LEFT)
{
    PlayerTextDrawSetPos(playerid, t, x, y);
    PlayerTextDrawFont(playerid, t, font);
    PlayerTextDrawLetterSize(playerid, t, sx, sy);
    PlayerTextDrawTextSize(playerid, t, desno, 0.0);
    PlayerTextDrawAlignment(playerid, t, poravnanje);
    PlayerTextDrawUseBox(playerid, t, poravnanje == TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawBoxColour(playerid, t, 0);
    PlayerTextDrawSetShadow(playerid, t, 0);
    PlayerTextDrawSetOutline(playerid, t, 0);
    PlayerTextDrawSetProportional(playerid, t, true);
    return t;
}

UnosConnect(playerid)
{
    gUnosIma[playerid] = false;
    gUnosVidi[playerid] = false;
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
    UnosStvori(playerid, gUnosTd[playerid][UTD_POZADINA], 170.0, 98.0, TEXT_DRAW_FONT_1, 0.0, 26.6, 470.0);
    UnosStvori(playerid, gUnosTd[playerid][UTD_NASLOV], 174.0, 101.0, TEXT_DRAW_FONT_2, 0.24, 1.2, 466.0);
    UnosStvori(playerid, gUnosTd[playerid][UTD_ZNAK], 463.0, 103.0, TEXT_DRAW_FONT_2, 0.15, 0.75, 466.0, TEXT_DRAW_ALIGN_RIGHT);
    UnosStvori(playerid, gUnosTd[playerid][UTD_TEKST], 178.0, 124.0, TEXT_DRAW_FONT_1, 0.22, 1.05, 462.0);
    UnosStvori(playerid, gUnosTd[playerid][UTD_SAVJET], 178.0, 314.0, TEXT_DRAW_FONT_1, 0.2, 0.95, 462.0);
    gUnosIma[playerid] = true;
}

static UnosTema(dialogid)
{
    switch (dialogid)
    {
        case DLG_PC_UNOS: return UT_PC;
        case DLG_MDT_OSOBA, DLG_MDT_VOZILO, DLG_MDT_POTJERNICA: return UT_MDT;
        case DLG_BANKA_UNOS: return UT_BANKA;
        case DLG_REGISTRACIJA, DLG_PRIJAVA: return UT_PRIJAVA;
    }
    return UT_OBICNO;
}

static UnosTekst(const ulaz[], izlaz[], size)
{
    new cisto[UNOS_TEKST], n = 0;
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

bool:UnosPrikazi(playerid, dialogid, const naslov[], const info[], const gumb1[], const gumb2[])
{
    if (!gUnosIma[playerid]) return false;
    new tema = UnosTema(dialogid), tekst[UNOS_TEKST], savjet[160], g1[32], g2[32];
    UnosTekst(naslov, tekst, sizeof tekst);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_NASLOV], tekst);
    UnosTekst(info, tekst, sizeof tekst);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_TEKST], tekst);
    UnosTekst(gumb1, g1, sizeof g1);
    UnosTekst(gumb2, g2, sizeof g2);
    if (gUnosSvijetlo[tema])
    {
        if (gumb2[0]) format(savjet, sizeof savjet, "ENTER - %s     ESC - %s", g1, g2);
        else format(savjet, sizeof savjet, "ENTER - %s", g1);
    }
    else if (gumb2[0]) format(savjet, sizeof savjet, "~y~ENTER~w~ - %s     ~y~ESC~w~ - %s", g1, g2);
    else format(savjet, sizeof savjet, "~y~ENTER~w~ - %s", g1);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_SAVJET], savjet);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_ZNAK], T(playerid, gUnosZnak[tema]));
    PlayerTextDrawBoxColour(playerid, gUnosTd[playerid][UTD_POZADINA], gUnosBoja[tema][UB_POZADINA]);
    PlayerTextDrawBoxColour(playerid, gUnosTd[playerid][UTD_NASLOV], gUnosBoja[tema][UB_NASLOV]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_NASLOV], 0xFFFFFFFF);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_ZNAK], gUnosBoja[tema][UB_ZNAK]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_TEKST], gUnosBoja[tema][UB_TEKST]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_SAVJET], gUnosBoja[tema][UB_TEKST]);
    for (new i = 0; i < UNOS_TD; i++) PlayerTextDrawShow(playerid, gUnosTd[playerid][i]);
    gUnosVidi[playerid] = true;
    return true;
}

UnosSakrij(playerid)
{
    if (!gUnosVidi[playerid]) return;
    gUnosVidi[playerid] = false;
    for (new i = 0; i < UNOS_TD; i++) PlayerTextDrawHide(playerid, gUnosTd[playerid][i]);
}
