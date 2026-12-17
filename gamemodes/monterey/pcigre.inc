#define PA_X                124.0
#define PA_Y                84.0
#define PA_W                392.0
#define PA_H                226.0
#define PA_NASLOVNA         18.0
#define MN_X                244.0
#define MN_Y                144.0
#define MN_S                19.0
#define MN_MINA             10
#define MN_SIVO             0xC0C0C0FF
#define MN_TAMNO            0x808080FF
#define PS_W                36.0
#define PS_H                50.0
#define PS_X                138.0
#define PS_GORE             118.0
#define PS_DOLJE            176.0
#define PS_RAZMAK           52.0
#define PS_VISINA           114.0
#define PS_STUPAC           20
#define PS_KARATA           64
#define PS_FILC             0x008000FF
#define PS_PRAZNO           0x00000040
#define PS_ODABRANO         0xFFF59DFF
#define PS_TRAKA            0xECE9D8FF

enum { PA_OKVIR, PA_STALAK, PA_STALAK2, PA_POZADINA, PA_NASLOVNA_TD, PA_NASLOV, PA_ZATVORI, PA_TRAKA, PA_DIO }
enum { APP_NISTA, APP_MINE, APP_PASIJANS }
enum { MN_ZAGLAVLJE = PA_DIO, MN_BROJAC, MN_SAT, MN_LICE, MN_ZASTAVA, MN_PLOCA, MN_IZBOCENJE, MN_LICE_POLJA = MN_IZBOCENJE + 64, MN_ZNAK = MN_LICE_POLJA + 64, MN_KRAJ = MN_ZNAK + 64 }
enum { PS_IZBORNIK = PA_DIO, PS_IZBORNIK_TEKST, PS_STATUS, PS_STATUS_TEKST, PS_KARTA, PS_KRAJ = PS_KARTA + PS_KARATA }
enum { MS_NOVA, MS_IGRA, MS_IZGUBIO, MS_POBIJEDIO }
enum { PT_OTPAD = 7, PT_TEMELJ = 8, PT_SPIL = 12 }
#define PA_MAX              MN_KRAJ

static PlayerText:gPa[MAX_PLAYERS][PA_MAX], gPaApp[MAX_PLAYERS], gPaVrijednost[MAX_PLAYERS][PA_MAX], Float:gPaX[MAX_PLAYERS][PA_MAX], Float:gPaY[MAX_PLAYERS][PA_MAX];
static gMin[MAX_PLAYERS][64 char], gMinStanje[MAX_PLAYERS], bool:gMinZastava[MAX_PLAYERS], gMinPocetak[MAX_PLAYERS], gMinVrijeme[MAX_PLAYERS], gMinBomba[MAX_PLAYERS] = { -1, ... }, gMinPrikaz[MAX_PLAYERS][64];
static gPasStup[MAX_PLAYERS][7][PS_STUPAC], gPasN[MAX_PLAYERS][7], gPasSkriveno[MAX_PLAYERS][7], gPasSpil[MAX_PLAYERS][24], gPasSpilN[MAX_PLAYERS], gPasOtpad[MAX_PLAYERS][24], gPasOtpadN[MAX_PLAYERS], gPasTemelj[MAX_PLAYERS][4], gPasOdabir[MAX_PLAYERS], gPasBodovi[MAX_PLAYERS], gPasPocetak[MAX_PLAYERS], gPasVrijeme[MAX_PLAYERS], bool:gPasIma[MAX_PLAYERS], bool:gPasGotovo[MAX_PLAYERS], gPasCilj[MAX_PLAYERS][PS_KARATA];
static const gPasBoje[] = "cdhs";

PcIgreOkvir(playerid, PlayerText:td[], const naslov[], const gumb[], pozadina, naslovna, naslovBoja, gumbBoja)
{
    td[0] = TdKutija(playerid, 120.0, 80.0, 400.0, 248.0, 0x111111FF);
    td[1] = TdKutija(playerid, 300.0, 328.0, 40.0, 8.0, 0x222222FF);
    td[2] = TdSlika(playerid, 260.0, 336.0, 120.0, 4.0, 0x222222FF);
    td[3] = TdKutija(playerid, PA_X, PA_Y, PA_W, PA_H, pozadina);
    td[4] = TdKutija(playerid, PA_X, PA_Y, PA_W, PA_NASLOVNA, naslovna);
    td[5] = TdTekst(playerid, PA_X + 6.0, PA_Y + 3.0, naslov, naslovBoja, 0.18, 0.85, TEXT_DRAW_FONT_1);
    PlayerTextDrawSetProportional(playerid, td[5], true);
    td[6] = TdTekst(playerid, PA_X + PA_W - 10.0, PA_Y + 3.0, "X", 0xFFFFFFFF, 0.18, 0.85, TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER);
    PlayerTextDrawUseBox(playerid, td[6], true);
    PlayerTextDrawBoxColour(playerid, td[6], gumbBoja);
    PlayerTextDrawTextSize(playerid, td[6], 10.0, 18.0);
    PlayerTextDrawSetSelectable(playerid, td[6], true);
    td[7] = INVALID_PLAYER_TEXT_DRAW;
    for (new i = 0; i < 7; i++) PlayerTextDrawShow(playerid, td[i]);
    TrakaPokazi(playerid, TRAKA_IGRA, PA_X, PA_Y + PA_H, 0x4FC3F7FF, 2, false);
    TrakaGumb(playerid, 0, T(playerid, "Igre"), false, 0);
    TrakaGumb(playerid, 1, gumb, true, 1);
    TrakaGumbi(playerid, 2, 1);
}

bool:PcIgreTrakaKlik(playerid, PlayerText:td, &bool:start)
{
    new traka = TrakaKlik(playerid, TRAKA_IGRA, td);
    start = traka == TRAKA_START;
    return traka == 0 || start;
}

bool:PcIgraOtvorena(playerid)
{
    return gPaApp[playerid] != APP_NISTA;
}

static PaOcisti(playerid)
{
    for (new i = 0; i < PA_MAX; i++)
    {
        if (gPa[playerid][i] != INVALID_PLAYER_TEXT_DRAW) PlayerTextDrawDestroy(playerid, gPa[playerid][i]);
        gPa[playerid][i] = INVALID_PLAYER_TEXT_DRAW;
        gPaVrijednost[playerid][i] = 0;
        gPaX[playerid][i] = -1.0;
        gPaY[playerid][i] = -1.0;
    }
}

static PaBoja(playerid, i, boja)
{
    if (gPaVrijednost[playerid][i] == boja) return;
    gPaVrijednost[playerid][i] = boja;
    PlayerTextDrawColour(playerid, gPa[playerid][i], boja);
    PlayerTextDrawShow(playerid, gPa[playerid][i]);
}

static PaPoz(playerid, i, Float:x, Float:y, Float:w = 0.0, Float:h = 0.0)
{
    if (gPaX[playerid][i] == x && gPaY[playerid][i] == y) return;
    gPaX[playerid][i] = x;
    gPaY[playerid][i] = y;
    PlayerTextDrawSetPos(playerid, gPa[playerid][i], x, y);
    if (w > 0.0) PlayerTextDrawTextSize(playerid, gPa[playerid][i], w, h);
    PlayerTextDrawShow(playerid, gPa[playerid][i]);
}

static PaTekst(playerid, i, const tekst[])
{
    TdTekstAko(playerid, gPa[playerid][i], tekst[0] ? tekst : "_");
    PlayerTextDrawShow(playerid, gPa[playerid][i]);
}

static PlayerText:PaKutija(playerid, i, Float:x, Float:y, Float:w, Float:h, boja, bool:klik = false)
{
    new PlayerText:td = gPa[playerid][i] = TdKutija(playerid, x, y, w, h, boja);
    if (klik) PlayerTextDrawSetSelectable(playerid, td, true);
    gPaVrijednost[playerid][i] = boja;
    gPaX[playerid][i] = x;
    gPaY[playerid][i] = y;
    return td;
}

static PaKutijaPoz(playerid, i, Float:x, Float:y, Float:w, Float:h, boja)
{
    new PlayerText:td = gPa[playerid][i];
    if (gPaX[playerid][i] != x || gPaY[playerid][i] != y)
    {
        gPaX[playerid][i] = x;
        gPaY[playerid][i] = y;
        PlayerTextDrawSetPos(playerid, td, x + TD_BOX_X, y + TD_BOX_Y);
        PlayerTextDrawLetterSize(playerid, td, 0.0, (h - TD_BOX_H) / TD_BOX_K);
        PlayerTextDrawTextSize(playerid, td, x + w - TD_BOX_X, h);
    }
    if (gPaVrijednost[playerid][i] != boja)
    {
        gPaVrijednost[playerid][i] = boja;
        TdBoja(playerid, td, boja);
    }
    PlayerTextDrawShow(playerid, td);
}

static PlayerText:PaSlika(playerid, i, Float:x, Float:y, Float:w, Float:h, boja, const slika[] = "LD_SPAC:white", bool:klik = false)
{
    new PlayerText:td = gPa[playerid][i] = TdSlika(playerid, x, y, w, h, boja, slika);
    if (klik) PlayerTextDrawSetSelectable(playerid, td, true);
    gPaVrijednost[playerid][i] = boja;
    return td;
}

static PlayerText:PaNatpis(playerid, i, Float:x, Float:y, const tekst[], boja, Float:lx, Float:ly, TEXT_DRAW_FONT:font = TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:poravnanje = TEXT_DRAW_ALIGN_LEFT)
{
    new PlayerText:td = gPa[playerid][i] = TdTekst(playerid, x, y, tekst, boja, lx, ly, font, poravnanje);
    PlayerTextDrawSetProportional(playerid, td, true);
    gPaVrijednost[playerid][i] = boja;
    return td;
}

static MinSusjedi(i, susjedi[8])
{
    new n = 0, r = i / 8, c = i % 8;
    for (new dr = -1; dr <= 1; dr++)
        for (new dc = -1; dc <= 1; dc++)
        {
            if ((!dr && !dc) || r + dr < 0 || r + dr > 7 || c + dc < 0 || c + dc > 7) continue;
            susjedi[n++] = (r + dr) * 8 + c + dc;
        }
    return n;
}

static MinBroj(playerid, i)
{
    new susjedi[8], n = MinSusjedi(i, susjedi), b = 0;
    for (new k = 0; k < n; k++) if (gMin[playerid]{susjedi[k]} & 1) b++;
    return b;
}

static MinNova(playerid)
{
    for (new i = 0; i < 64; i++) gMin[playerid]{i} = 0;
    gMinStanje[playerid] = MS_NOVA;
    gMinVrijeme[playerid] = 0;
    gMinBomba[playerid] = -1;
}

static MinPostavi(playerid, prvi)
{
    new susjedi[8], n = MinSusjedi(prvi, susjedi), postavljeno = 0;
    while (postavljeno < MN_MINA)
    {
        new i = random(64), bool:blizu = i == prvi;
        for (new k = 0; k < n; k++) if (susjedi[k] == i) blizu = true;
        if (blizu || gMin[playerid]{i} & 1) continue;
        gMin[playerid]{i} |= 1;
        postavljeno++;
    }
}

static MinOtvori(playerid, i)
{
    new stog[64], n = 0;
    stog[n++] = i;
    while (n)
    {
        new p = stog[--n];
        if (gMin[playerid]{p} & 6) continue;
        gMin[playerid]{p} |= 2;
        if (MinBroj(playerid, p)) continue;
        new susjedi[8], s = MinSusjedi(p, susjedi);
        for (new k = 0; k < s; k++) if (!(gMin[playerid]{susjedi[k]} & 2) && n < sizeof stog) stog[n++] = susjedi[k];
    }
}

static MinSekundi(playerid)
{
    if (gMinStanje[playerid] != MS_IGRA) return gMinVrijeme[playerid];
    new s = (GetTickCount() - gMinPocetak[playerid]) / 1000;
    return s > 999 ? 999 : s;
}

static MinZnak(playerid, i, stanje)
{
    static const boje[] = { 0, 0x0000FFFF, 0x008000FF, 0xFF0000FF, 0x000080FF, 0x800000FF, 0x008080FF, 0x000000FF, 0x808080FF };
    if (gMinPrikaz[playerid][i] == stanje) return;
    gMinPrikaz[playerid][i] = stanje;
    new Float:x = MN_X + float(i % 8) * MN_S, Float:y = MN_Y + float(i / 8) * MN_S, PlayerText:izb = gPa[playerid][MN_IZBOCENJE + i], PlayerText:znak = gPa[playerid][MN_ZNAK + i];
    new bool:otvoreno = stanje >= 100 || stanje == 3 || stanje == 4;
    if (otvoreno) PlayerTextDrawHide(playerid, izb);
    else PlayerTextDrawShow(playerid, izb);
    if (otvoreno) PaKutijaPoz(playerid, MN_LICE_POLJA + i, x + 1.0, y + 1.0, MN_S - 1.0, MN_S - 1.0, stanje == 4 ? 0xFF0000FF : MN_SIVO);
    else PaKutijaPoz(playerid, MN_LICE_POLJA + i, x + 2.0, y + 2.0, MN_S - 4.0, MN_S - 4.0, MN_SIVO);
    PlayerTextDrawHide(playerid, znak);
    if (stanje == 0 || stanje == 100) return;
    if (stanje == 1 || stanje == 3 || stanje == 4)
    {
        new bool:zastava = stanje == 1;
        PlayerTextDrawFont(playerid, znak, TEXT_DRAW_FONT_SPRITE_DRAW);
        PlayerTextDrawSetPos(playerid, znak, x + (zastava ? 3.0 : 4.0), y + (zastava ? 3.0 : 4.0));
        PlayerTextDrawTextSize(playerid, znak, zastava ? 13.0 : 11.0, zastava ? 13.0 : 11.0);
        PlayerTextDrawColour(playerid, znak, zastava ? 0xFFFFFFFF : 0x101010FF);
        PlayerTextDrawSetString(playerid, znak, zastava ? ("hud:radar_flag") : ("LD_POOL:ball"));
        PlayerTextDrawShow(playerid, znak);
        return;
    }
    new s[2];
    s[0] = '0' + stanje - 100;
    s[1] = EOS;
    PlayerTextDrawFont(playerid, znak, TEXT_DRAW_FONT_2);
    PlayerTextDrawLetterSize(playerid, znak, 0.32, 1.25);
    PlayerTextDrawAlignment(playerid, znak, TEXT_DRAW_ALIGN_CENTER);
    PlayerTextDrawSetPos(playerid, znak, x + MN_S / 2.0 + 0.5, y + 3.0);
    PlayerTextDrawColour(playerid, znak, boje[stanje - 100]);
    PlayerTextDrawSetString(playerid, znak, s);
    PlayerTextDrawShow(playerid, znak);
}

static MinCrtaj(playerid)
{
    new zastava = 0, stanje = gMinStanje[playerid], s[8];
    for (new i = 0; i < 64; i++)
    {
        new c = gMin[playerid]{i}, prikaz;
        if (c & 4) zastava++;
        if (c & 2) prikaz = c & 1 ? (i == gMinBomba[playerid] ? 4 : 3) : 100 + MinBroj(playerid, i);
        else if (stanje == MS_IZGUBIO && c & 1) prikaz = 3;
        else prikaz = c & 4 ? 1 : 0;
        MinZnak(playerid, i, prikaz);
    }
    format(s, sizeof s, "%03d", MN_MINA - zastava < 0 ? 0 : MN_MINA - zastava);
    PaTekst(playerid, MN_BROJAC, s);
    format(s, sizeof s, "%03d", MinSekundi(playerid));
    PaTekst(playerid, MN_SAT, s);
    TdTekstAko(playerid, gPa[playerid][MN_LICE], stanje == MS_IZGUBIO ? ("LD_CHAT:badchat") : stanje == MS_POBIJEDIO ? ("LD_CHAT:thumbup") : ("LD_CHAT:goodcha"));
    PlayerTextDrawShow(playerid, gPa[playerid][MN_LICE]);
    PaBoja(playerid, MN_ZASTAVA, gMinZastava[playerid] ? 0xFFFFFFFF : 0xFFFFFF60);
}

static MinOtvoriApp(playerid)
{
    PcIgreOkvir(playerid, gPa[playerid], "Minesweeper", T(playerid, "Minesweeper"), MN_SIVO, 0xF3F3F3FF, 0x202020FF, 0xC42B1CFF);
    PaKutija(playerid, MN_ZAGLAVLJE, MN_X - 4.0, PA_Y + 24.0, 8.0 * MN_S + 8.0, 32.0, MN_TAMNO);
    new PlayerText:td = PaNatpis(playerid, MN_BROJAC, MN_X + 2.0, PA_Y + 28.0, "010", 0xFF0000FF, 0.42, 1.95, TEXT_DRAW_FONT_2);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, 0x000000FF);
    PlayerTextDrawTextSize(playerid, td, MN_X + 34.0, 0.0);
    td = PaNatpis(playerid, MN_SAT, MN_X + 8.0 * MN_S - 34.0, PA_Y + 28.0, "000", 0xFF0000FF, 0.42, 1.95, TEXT_DRAW_FONT_2);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, 0x000000FF);
    PlayerTextDrawTextSize(playerid, td, MN_X + 8.0 * MN_S - 2.0, 0.0);
    PaSlika(playerid, MN_LICE, MN_X + 4.0 * MN_S - 12.0, PA_Y + 28.0, 24.0, 24.0, 0xFFFFFFFF, "LD_CHAT:goodcha", true);
    PaSlika(playerid, MN_ZASTAVA, MN_X + 4.0 * MN_S + 18.0, PA_Y + 32.0, 16.0, 16.0, 0xFFFFFF60, "hud:radar_flag", true);
    PaKutija(playerid, MN_PLOCA, MN_X - 2.0, MN_Y - 2.0, 8.0 * MN_S + 3.0, 8.0 * MN_S + 3.0, MN_TAMNO);
    for (new i = 0; i < 64; i++)
    {
        new Float:x = MN_X + float(i % 8) * MN_S, Float:y = MN_Y + float(i / 8) * MN_S;
        PaKutija(playerid, MN_IZBOCENJE + i, x, y, MN_S - 1.0, MN_S - 1.0, 0xFFFFFFFF);
        PaKutija(playerid, MN_LICE_POLJA + i, x + 2.0, y + 2.0, MN_S - 4.0, MN_S - 4.0, MN_SIVO, true);
        PaSlika(playerid, MN_ZNAK + i, x, y, 1.0, 1.0, 0xFFFFFFFF);
        gMinPrikaz[playerid][i] = -1;
    }
    for (new i = MN_ZAGLAVLJE; i < MN_ZNAK; i++) PlayerTextDrawShow(playerid, gPa[playerid][i]);
    MinCrtaj(playerid);
}

static MinKlik(playerid, PlayerText:td)
{
    if (td == gPa[playerid][MN_LICE])
    {
        MinNova(playerid);
        MinCrtaj(playerid);
        return 1;
    }
    if (td == gPa[playerid][MN_ZASTAVA])
    {
        gMinZastava[playerid] = !gMinZastava[playerid];
        MinCrtaj(playerid);
        return 1;
    }
    new i = -1;
    for (new k = 0; k < 64; k++) if (td == gPa[playerid][MN_LICE_POLJA + k]) { i = k; break; }
    if (i == -1 || gMinStanje[playerid] >= MS_IZGUBIO || gMin[playerid]{i} & 2) return 1;
    if (gMinZastava[playerid])
    {
        gMin[playerid]{i} ^= 4;
        MinCrtaj(playerid);
        return 1;
    }
    if (gMin[playerid]{i} & 4) return 1;
    if (gMinStanje[playerid] == MS_NOVA)
    {
        MinPostavi(playerid, i);
        gMinStanje[playerid] = MS_IGRA;
        gMinPocetak[playerid] = GetTickCount();
    }
    if (gMin[playerid]{i} & 1)
    {
        gMin[playerid]{i} |= 2;
        gMinBomba[playerid] = i;
        gMinVrijeme[playerid] = MinSekundi(playerid);
        gMinStanje[playerid] = MS_IZGUBIO;
        PlayerPlaySound(playerid, 1053, 0.0, 0.0, 0.0);
        MinCrtaj(playerid);
        return 1;
    }
    MinOtvori(playerid, i);
    new otvoreno = 0;
    for (new k = 0; k < 64; k++) if (gMin[playerid]{k} & 2) otvoreno++;
    if (otvoreno == 64 - MN_MINA)
    {
        gMinVrijeme[playerid] = MinSekundi(playerid);
        gMinStanje[playerid] = MS_POBIJEDIO;
        PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
    }
    MinCrtaj(playerid);
    return 1;
}

static PasNova(playerid)
{
    new spil[52];
    for (new i = 0; i < 52; i++) spil[i] = i;
    for (new i = 51; i > 0; i--)
    {
        new j = random(i + 1), t = spil[i];
        spil[i] = spil[j];
        spil[j] = t;
    }
    new k = 0;
    for (new c = 0; c < 7; c++)
    {
        for (new n = 0; n <= c; n++) gPasStup[playerid][c][n] = spil[k++];
        gPasN[playerid][c] = c + 1;
        gPasSkriveno[playerid][c] = c;
    }
    gPasSpilN[playerid] = 0;
    while (k < 52) gPasSpil[playerid][gPasSpilN[playerid]++] = spil[k++];
    gPasOtpadN[playerid] = 0;
    for (new f = 0; f < 4; f++) gPasTemelj[playerid][f] = 0;
    gPasOdabir[playerid] = -1;
    gPasBodovi[playerid] = 0;
    gPasPocetak[playerid] = GetTickCount();
    gPasVrijeme[playerid] = 0;
    gPasGotovo[playerid] = false;
    gPasIma[playerid] = true;
}

static bool:PasCrvena(karta)
{
    new b = karta / 13;
    return b == 1 || b == 2;
}

static PasVrh(playerid, izvor)
{
    if (izvor < PT_OTPAD) return gPasN[playerid][izvor] > gPasSkriveno[playerid][izvor] ? gPasStup[playerid][izvor][gPasN[playerid][izvor] - 1] : -1;
    if (izvor == PT_OTPAD) return gPasOtpadN[playerid] ? gPasOtpad[playerid][gPasOtpadN[playerid] - 1] : -1;
    if (izvor >= PT_SPIL) return -1;
    new f = izvor - PT_TEMELJ;
    return gPasTemelj[playerid][f] ? f * 13 + gPasTemelj[playerid][f] - 1 : -1;
}

static PasBodovi(playerid, d)
{
    gPasBodovi[playerid] += d;
    if (gPasBodovi[playerid] < 0) gPasBodovi[playerid] = 0;
}

static PasSkini(playerid, izvor, broj = 1)
{
    if (izvor < PT_OTPAD)
    {
        gPasN[playerid][izvor] -= broj;
        if (gPasN[playerid][izvor] && gPasN[playerid][izvor] == gPasSkriveno[playerid][izvor])
        {
            gPasSkriveno[playerid][izvor]--;
            PasBodovi(playerid, 5);
        }
    }
    else if (izvor == PT_OTPAD) gPasOtpadN[playerid]--;
    else gPasTemelj[playerid][izvor - PT_TEMELJ]--;
}

static bool:PasNaStupac(playerid, karta, c)
{
    new n = gPasN[playerid][c];
    if (!n) return karta % 13 == 12;
    new vrh = gPasStup[playerid][c][n - 1];
    return karta % 13 == vrh % 13 - 1 && PasCrvena(karta) != PasCrvena(vrh);
}

static bool:PasPomakni(playerid, izvor, cilj)
{
    if (cilj >= PT_TEMELJ)
    {
        new karta = PasVrh(playerid, izvor);
        if (karta == -1 || izvor >= PT_TEMELJ || gPasTemelj[playerid][karta / 13] != karta % 13) return false;
        PasSkini(playerid, izvor);
        gPasTemelj[playerid][karta / 13]++;
        PasBodovi(playerid, 10);
        return true;
    }
    if (cilj >= PT_OTPAD || gPasN[playerid][cilj] >= PS_STUPAC) return false;
    if (izvor < PT_OTPAD)
    {
        for (new k = gPasSkriveno[playerid][izvor]; k < gPasN[playerid][izvor]; k++)
        {
            new broj = gPasN[playerid][izvor] - k;
            if (!PasNaStupac(playerid, gPasStup[playerid][izvor][k], cilj) || gPasN[playerid][cilj] + broj > PS_STUPAC) continue;
            for (new m = 0; m < broj; m++) gPasStup[playerid][cilj][gPasN[playerid][cilj]++] = gPasStup[playerid][izvor][k + m];
            PasSkini(playerid, izvor, broj);
            return true;
        }
        return false;
    }
    new karta = PasVrh(playerid, izvor);
    if (karta == -1 || !PasNaStupac(playerid, karta, cilj)) return false;
    PasSkini(playerid, izvor);
    gPasStup[playerid][cilj][gPasN[playerid][cilj]++] = karta;
    PasBodovi(playerid, izvor == PT_OTPAD ? 5 : -15);
    return true;
}

static PasKarta(playerid, &k, Float:x, Float:y, const slika[], boja, cilj)
{
    if (k >= PS_KARATA) return;
    new i = PS_KARTA + k, PlayerText:td = gPa[playerid][i];
    PaPoz(playerid, i, x, y);
    TdTekstAko(playerid, td, slika);
    PaBoja(playerid, i, boja);
    if ((gPasCilj[playerid][k] != -1) != (cilj != -1)) PlayerTextDrawSetSelectable(playerid, td, cilj != -1);
    gPasCilj[playerid][k] = cilj;
    PlayerTextDrawShow(playerid, td);
    k++;
}

static PasSlika(karta, slika[], size)
{
    if (karta < 0) format(slika, size, "LD_SPAC:white");
    else format(slika, size, "LD_CARD:cd%d%c", karta % 13 + 1, gPasBoje[karta / 13]);
}

static PasSekundi(playerid)
{
    return gPasGotovo[playerid] ? gPasVrijeme[playerid] : (GetTickCount() - gPasPocetak[playerid]) / 1000;
}

static PasStatus(playerid)
{
    new tekst[96];
    format(tekst, sizeof tekst, T(playerid, "Bodovi: %d   Vrijeme: %d"), gPasBodovi[playerid], PasSekundi(playerid));
    if (gPasGotovo[playerid]) format(tekst, sizeof tekst, "%s   ~g~%s", tekst, T(playerid, "Pobijedili ste!"));
    PaTekst(playerid, PS_STATUS_TEKST, tekst);
}

static PasCrtaj(playerid)
{
    new k = 0, slika[24], odabir = gPasOdabir[playerid];
    if (gPasSpilN[playerid]) PasKarta(playerid, k, PS_X, PS_GORE, "LD_CARD:cdback", 0xFFFFFFFF, PT_SPIL);
    else PasKarta(playerid, k, PS_X, PS_GORE, "LD_SPAC:white", PS_PRAZNO, PT_SPIL);
    PasSlika(PasVrh(playerid, PT_OTPAD), slika, sizeof slika);
    PasKarta(playerid, k, PS_X + PS_RAZMAK, PS_GORE, slika, !gPasOtpadN[playerid] ? PS_PRAZNO : odabir == PT_OTPAD ? PS_ODABRANO : 0xFFFFFFFF, PT_OTPAD);
    for (new f = 0; f < 4; f++)
    {
        new karta = PasVrh(playerid, PT_TEMELJ + f);
        PasSlika(karta, slika, sizeof slika);
        PasKarta(playerid, k, PS_X + float(3 + f) * PS_RAZMAK, PS_GORE, slika, karta == -1 ? PS_PRAZNO : odabir == PT_TEMELJ + f ? PS_ODABRANO : 0xFFFFFFFF, PT_TEMELJ + f);
    }
    for (new c = 0; c < 7; c++)
    {
        new n = gPasN[playerid][c], skriveno = gPasSkriveno[playerid][c], Float:x = PS_X + float(c) * PS_RAZMAK, Float:y = PS_DOLJE;
        if (!n)
        {
            PasKarta(playerid, k, x, y, "LD_SPAC:white", PS_PRAZNO, c);
            continue;
        }
        new Float:gore = n - skriveno > 1 ? (PS_VISINA - PS_H - float(skriveno) * 4.0) / float(n - skriveno - 1) : 14.0;
        if (gore > 14.0) gore = 14.0;
        if (gore < 4.0) gore = 4.0;
        for (new i = 0; i < n; i++)
        {
            new bool:zadnja = i == n - 1;
            if (i < skriveno) PasKarta(playerid, k, x, y, "LD_CARD:cdback", 0xFFFFFFFF, zadnja ? c : -1);
            else
            {
                PasSlika(gPasStup[playerid][c][i], slika, sizeof slika);
                PasKarta(playerid, k, x, y, slika, odabir == c ? PS_ODABRANO : 0xFFFFFFFF, zadnja ? c : -1);
            }
            y += i < skriveno ? 4.0 : gore;
        }
    }
    for (new i = k; i < PS_KARATA; i++) PlayerTextDrawHide(playerid, gPa[playerid][PS_KARTA + i]);
    PasStatus(playerid);
}

static PasOtvoriApp(playerid)
{
    PcIgreOkvir(playerid, gPa[playerid], "Solitaire", T(playerid, "Pasijans"), PS_FILC, 0xF3F3F3FF, 0x202020FF, 0xC42B1CFF);
    PaKutija(playerid, PS_IZBORNIK, PA_X, PA_Y + PA_NASLOVNA, PA_W, 12.0, PS_TRAKA);
    new PlayerText:td = PaNatpis(playerid, PS_IZBORNIK_TEKST, PA_X + 6.0, PA_Y + PA_NASLOVNA + 1.5, T(playerid, "Nova igra"), 0x202020FF, 0.16, 0.75);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, PS_TRAKA);
    PlayerTextDrawTextSize(playerid, td, PA_X + 50.0, 10.0);
    PlayerTextDrawSetSelectable(playerid, td, true);
    PaKutija(playerid, PS_STATUS, PA_X, PA_Y + PA_H - 12.0, PA_W, 12.0, PS_TRAKA);
    PaNatpis(playerid, PS_STATUS_TEKST, PA_X + PA_W - 6.0, PA_Y + PA_H - 10.5, "_", 0x202020FF, 0.16, 0.75, TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_RIGHT);
    for (new i = 0; i < PS_KARATA; i++)
    {
        gPa[playerid][PS_KARTA + i] = TdSlika(playerid, PS_X, PS_GORE, PS_W, PS_H, 0xFFFFFFFF, "LD_CARD:cdback");
        gPaVrijednost[playerid][PS_KARTA + i] = 0xFFFFFFFF;
        gPasCilj[playerid][i] = -1;
    }
    for (new i = PS_IZBORNIK; i < PS_KARTA; i++) PlayerTextDrawShow(playerid, gPa[playerid][i]);
    PasCrtaj(playerid);
}

static PasKlik(playerid, PlayerText:td)
{
    if (td == gPa[playerid][PS_IZBORNIK_TEKST])
    {
        PasNova(playerid);
        PasCrtaj(playerid);
        return 1;
    }
    new cilj = -1;
    for (new k = 0; k < PS_KARATA; k++) if (td == gPa[playerid][PS_KARTA + k]) { cilj = gPasCilj[playerid][k]; break; }
    if (cilj == -1 || gPasGotovo[playerid]) return 1;
    new odabir = gPasOdabir[playerid];
    if (cilj == PT_SPIL)
    {
        gPasOdabir[playerid] = -1;
        if (gPasSpilN[playerid]) gPasOtpad[playerid][gPasOtpadN[playerid]++] = gPasSpil[playerid][--gPasSpilN[playerid]];
        else if (gPasOtpadN[playerid])
        {
            while (gPasOtpadN[playerid]) gPasSpil[playerid][gPasSpilN[playerid]++] = gPasOtpad[playerid][--gPasOtpadN[playerid]];
            PasBodovi(playerid, -100);
        }
    }
    else if (odabir == -1 || odabir == cilj) gPasOdabir[playerid] = odabir == -1 && PasVrh(playerid, cilj) != -1 ? cilj : -1;
    else if (PasPomakni(playerid, odabir, cilj))
    {
        gPasOdabir[playerid] = -1;
        new temelja = 0;
        for (new f = 0; f < 4; f++) temelja += gPasTemelj[playerid][f];
        if (temelja == 52)
        {
            gPasVrijeme[playerid] = PasSekundi(playerid);
            gPasGotovo[playerid] = true;
            PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
        }
    }
    else gPasOdabir[playerid] = PasVrh(playerid, cilj) != -1 ? cilj : -1;
    PasCrtaj(playerid);
    return 1;
}

PcIgraOtvori(playerid, app)
{
    if (gPaApp[playerid] != APP_NISTA) return;
    for (new i = 0; i < PA_MAX; i++) gPa[playerid][i] = INVALID_PLAYER_TEXT_DRAW;
    gPaApp[playerid] = app;
    if (app == APP_MINE) MinOtvoriApp(playerid);
    else
    {
        if (!gPasIma[playerid]) PasNova(playerid);
        PasOtvoriApp(playerid);
    }
    SelectTextDraw(playerid, 0x0078D4FF);
}

PcIgraZatvori(playerid, bool:naPc)
{
    if (gPaApp[playerid] == APP_NISTA) return;
    gPaApp[playerid] = APP_NISTA;
    PaOcisti(playerid);
    TrakaSakrij(playerid, TRAKA_IGRA);
    if (naPc && RacunaloIgreOtvori(playerid)) return;
    CancelSelectTextDraw(playerid);
}

bool:PcIgraKlik(playerid, PlayerText:td)
{
    if (gPaApp[playerid] == APP_NISTA) return false;
    new bool:start;
    if (td == gPa[playerid][PA_ZATVORI] || PcIgreTrakaKlik(playerid, td, start))
    {
        PcIgraZatvori(playerid, true);
        if (start) RacunaloStartMeni(playerid);
        return true;
    }
    if (!RacunaloKodPc(playerid))
    {
        PcIgraZatvori(playerid, false);
        return true;
    }
    if (gPaApp[playerid] == APP_MINE) MinKlik(playerid, td);
    else PasKlik(playerid, td);
    return true;
}

PcIgraEsc(playerid)
{
    if (gPaApp[playerid] != APP_NISTA) PcIgraZatvori(playerid, true);
}

PcIgraDisconnect(playerid)
{
    gPaApp[playerid] = APP_NISTA;
    gPasIma[playerid] = false;
    gMinZastava[playerid] = false;
    MinNova(playerid);
}

forward PcIgreSat();
public PcIgreSat()
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (gPaApp[i] == APP_MINE && gMinStanje[i] == MS_IGRA)
        {
            new s[8];
            format(s, sizeof s, "%03d", MinSekundi(i));
            PaTekst(i, MN_SAT, s);
        }
        else if (gPaApp[i] == APP_PASIJANS && !gPasGotovo[i]) PasStatus(i);
    }
}

InitPcIgre()
{
    SetTimer("PcIgreSat", 1000, true);
}
