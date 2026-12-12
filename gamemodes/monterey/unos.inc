#define UNOS_TD             3

enum { UT_OBICNO, UT_BANKA, UT_NISTA }
enum { UTD_POZADINA, UTD_TRAKA, UTD_ZNAK }

static const gUnosPozadina[UT_NISTA] = { 0x0000007A, 0x0000007A };
static const gUnosTraka[UT_NISTA] = { 0x1E5AA8F0, 0x2E7D32F0 };
static const gUnosZnak[UT_NISTA][] = { "MONTEREY ROLEPLAY", "Gradska banka" };

static PlayerText:gUnosTd[MAX_PLAYERS][UNOS_TD], bool:gUnosIma[MAX_PLAYERS], bool:gUnosVidi[MAX_PLAYERS];

static UnosStvori(playerid, PlayerText:t, Float:x, Float:y, TEXT_DRAW_FONT:font, Float:sx, Float:sy, Float:desno, bool:kutija)
{
    PlayerTextDrawSetPos(playerid, t, x, y);
    PlayerTextDrawFont(playerid, t, font);
    PlayerTextDrawLetterSize(playerid, t, sx, sy);
    PlayerTextDrawTextSize(playerid, t, desno, 0.0);
    PlayerTextDrawUseBox(playerid, t, kutija);
    PlayerTextDrawBoxColour(playerid, t, 0);
    PlayerTextDrawSetShadow(playerid, t, 0);
    PlayerTextDrawSetOutline(playerid, t, 0);
    PlayerTextDrawSetProportional(playerid, t, true);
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
    UnosStvori(playerid, gUnosTd[playerid][UTD_POZADINA], -10.0, -10.0, TEXT_DRAW_FONT_1, 0.0, 60.0, 660.0, true);
    UnosStvori(playerid, gUnosTd[playerid][UTD_TRAKA], -10.0, -10.0, TEXT_DRAW_FONT_1, 0.0, 4.6, 660.0, true);
    UnosStvori(playerid, gUnosTd[playerid][UTD_ZNAK], 20.0, 8.0, TEXT_DRAW_FONT_2, 0.26, 1.2, 640.0, false);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_ZNAK], 0xFFFFFFFF);
    gUnosIma[playerid] = true;
}

static UnosTema(dialogid)
{
    switch (dialogid)
    {
        case DLG_BANKA_UNOS: return UT_BANKA;
        case DLG_REGISTRACIJA, DLG_PRIJAVA: return UT_NISTA;
    }
    return UT_OBICNO;
}

UnosPrikazi(playerid, dialogid)
{
    new tema = UnosTema(dialogid);
    if (!gUnosIma[playerid] || tema == UT_NISTA)
    {
        UnosSakrij(playerid);
        return;
    }
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_ZNAK], T(playerid, gUnosZnak[tema]));
    PlayerTextDrawBoxColour(playerid, gUnosTd[playerid][UTD_POZADINA], gUnosPozadina[tema]);
    PlayerTextDrawBoxColour(playerid, gUnosTd[playerid][UTD_TRAKA], gUnosTraka[tema]);
    for (new i = 0; i < UNOS_TD; i++) PlayerTextDrawShow(playerid, gUnosTd[playerid][i]);
    gUnosVidi[playerid] = true;
}

UnosSakrij(playerid)
{
    if (!gUnosVidi[playerid]) return;
    gUnosVidi[playerid] = false;
    for (new i = 0; i < UNOS_TD; i++) PlayerTextDrawHide(playerid, gUnosTd[playerid][i]);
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
    if (!n) izlaz[n++] = '_';
    izlaz[n] = EOS;
}
