#define UNOS_TD             5
#define UNOS_POLJE_BOJA     0x050505FF
#define UNOS_X              180.0
#define UNOS_SIRINA         280.0

enum { UT_OBICNO, UT_PC, UT_MDT, UT_BANKA, UT_BROJ }
enum { UTD_GLAVA, UTD_POLJE, UTD_DNO, UTD_NASLOV, UTD_TEKST }

static const gUnosGlava[UT_BROJ] = { 0x1E5AA8FF, 0x0078D4FF, 0x16345CFF, 0x2E7D32FF };
static const gUnosDno[UT_BROJ] = { 0x8AB4F8FF, 0x4FC3F7FF, 0x5B8DBFFF, 0xFFD200FF };
static const gUnosTekst[UT_BROJ] = { 0xE6EAF0FF, 0xFFFFFFFF, 0xDCE4ECFF, 0xE6EAF0FF };

static PlayerText:gUnosTd[MAX_PLAYERS][UNOS_TD], bool:gUnosIma[MAX_PLAYERS], bool:gUnosVidi[MAX_PLAYERS];

static UnosSlika(playerid, PlayerText:t, Float:y, Float:h)
{
    PlayerTextDrawSetPos(playerid, t, UNOS_X, y);
    PlayerTextDrawFont(playerid, t, TEXT_DRAW_FONT_SPRITE_DRAW);
    PlayerTextDrawSetString(playerid, t, "LD_SPAC:white");
    PlayerTextDrawTextSize(playerid, t, UNOS_SIRINA, h);
}

static UnosNatpis(playerid, PlayerText:t, Float:y, TEXT_DRAW_FONT:font, Float:sx, Float:sy)
{
    PlayerTextDrawSetPos(playerid, t, UNOS_X + 8.0, y);
    PlayerTextDrawFont(playerid, t, font);
    PlayerTextDrawLetterSize(playerid, t, sx, sy);
    PlayerTextDrawTextSize(playerid, t, UNOS_X + UNOS_SIRINA - 8.0, 0.0);
    PlayerTextDrawUseBox(playerid, t, true);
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
    UnosSlika(playerid, gUnosTd[playerid][UTD_GLAVA], 76.0, 88.0);
    UnosSlika(playerid, gUnosTd[playerid][UTD_POLJE], 164.0, 120.0);
    UnosSlika(playerid, gUnosTd[playerid][UTD_DNO], 284.0, 4.0);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_POLJE], UNOS_POLJE_BOJA);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_NASLOV], 80.0, TEXT_DRAW_FONT_2, 0.26, 1.2);
    UnosNatpis(playerid, gUnosTd[playerid][UTD_TEKST], 98.0, TEXT_DRAW_FONT_1, 0.2, 0.95);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_NASLOV], 0xFFFFFFFF);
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

bool:UnosPrikazi(playerid, dialogid, const naslov[], const info[])
{
    if (!gUnosIma[playerid]) return false;
    new tema = UnosTema(dialogid), tekst[1024];
    UnosTdTekst(naslov, tekst, sizeof tekst);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_NASLOV], tekst);
    UnosTdTekst(info, tekst, sizeof tekst);
    PlayerTextDrawSetString(playerid, gUnosTd[playerid][UTD_TEKST], tekst);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_GLAVA], gUnosGlava[tema]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_DNO], gUnosDno[tema]);
    PlayerTextDrawColour(playerid, gUnosTd[playerid][UTD_TEKST], gUnosTekst[tema]);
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
