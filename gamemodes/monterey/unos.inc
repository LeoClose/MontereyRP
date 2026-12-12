#define UNOS_TD             3

enum { UT_OBICNO, UT_BANKA, UT_NISTA }
enum { UTD_POZADINA, UTD_TRAKA, UTD_ZNAK }

static const gUnosPozadina[UT_NISTA] = { 0x0000007A, 0x0000007A };
static const gUnosTraka[UT_NISTA] = { 0x1E5AA8F0, 0x2E7D32F0 };
static const gUnosZnak[UT_NISTA][] = { "MONTEREY ROLEPLAY", "Gradska banka" };

static PlayerText:gUnosTd[MAX_PLAYERS][UNOS_TD], bool:gUnosVidi[MAX_PLAYERS];

static PlayerText:UnosStvori(playerid, Float:x, Float:y, TEXT_DRAW_FONT:font, Float:sx, Float:sy, Float:desno, bool:kutija, boja, const tekst[] = "_")
{
    new PlayerText:t = CreatePlayerTextDraw(playerid, x, y, tekst);
    PlayerTextDrawFont(playerid, t, font);
    PlayerTextDrawLetterSize(playerid, t, sx, sy);
    PlayerTextDrawTextSize(playerid, t, desno, 0.0);
    PlayerTextDrawUseBox(playerid, t, kutija);
    PlayerTextDrawBoxColour(playerid, t, boja);
    PlayerTextDrawColour(playerid, t, 0xFFFFFFFF);
    PlayerTextDrawSetShadow(playerid, t, 0);
    PlayerTextDrawSetOutline(playerid, t, 0);
    PlayerTextDrawSetProportional(playerid, t, true);
    PlayerTextDrawShow(playerid, t);
    return t;
}

UnosConnect(playerid)
{
    gUnosVidi[playerid] = false;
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
    UnosSakrij(playerid);
    if (tema == UT_NISTA || IsPlayerNPC(playerid)) return;
    gUnosTd[playerid][UTD_POZADINA] = UnosStvori(playerid, -10.0, -10.0, TEXT_DRAW_FONT_1, 0.0, 60.0, 660.0, true, gUnosPozadina[tema]);
    gUnosTd[playerid][UTD_TRAKA] = UnosStvori(playerid, -10.0, -10.0, TEXT_DRAW_FONT_1, 0.0, 4.6, 660.0, true, gUnosTraka[tema]);
    gUnosTd[playerid][UTD_ZNAK] = UnosStvori(playerid, 20.0, 8.0, TEXT_DRAW_FONT_2, 0.26, 1.2, 640.0, false, 0, T(playerid, gUnosZnak[tema]));
    gUnosVidi[playerid] = true;
}

UnosSakrij(playerid)
{
    if (!gUnosVidi[playerid]) return;
    gUnosVidi[playerid] = false;
    for (new i = 0; i < UNOS_TD; i++) PlayerTextDrawDestroy(playerid, gUnosTd[playerid][i]);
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
