#define MENI_MAX            128
#define MENI_VIDLJIVO       10
#define MENI_INFO           4096
#define MENI_BOJA           0x1E5AA8E6
#define MENI_SAVJET_MS      600000

static gMpBoja[MAX_PLAYERS];
static PlayerText:gMpTd[MAX_PLAYERS][3], bool:gMpIma[MAX_PLAYERS], bool:gMpVidi[MAX_PLAYERS];
static gMeniVratiDo[MAX_PLAYERS], gMeniVratiSjedalo[MAX_PLAYERS];
static bool:gMdVozilo[MAX_PLAYERS], bool:gMdPoruka[MAX_PLAYERS], bool:gMdSmrznut[MAX_PLAYERS];
static gMdDlg[MAX_PLAYERS], gMdOdabir[MAX_PLAYERS], gMdBroj[MAX_PLAYERS], gMdStrelica[MAX_PLAYERS], gMdNaslov[MAX_PLAYERS][64], gMdVrh[MAX_PLAYERS];
static bool:gMdKolone[MAX_PLAYERS], gMdZaglavlje[MAX_PLAYERS][2][32], gMdTekst[MAX_PLAYERS][MENI_INFO], gMdRed[MAX_PLAYERS][MENI_MAX], gMdKraj[MAX_PLAYERS][MENI_MAX];

MeniConnect(playerid)
{
    gMpIma[playerid] = false;
    gMpVidi[playerid] = false;
    gMdDlg[playerid] = 0;
    gMeniVratiDo[playerid] = 0;
}

MeniBlokirajIzlaz(playerid)
{
    gMeniVratiDo[playerid] = GetTickCount() + 1500;
    gMeniVratiSjedalo[playerid] = GetPlayerVehicleSeat(playerid);
}

public OnPlayerExitVehicle(playerid, vehicleid)
{
    new bool:prozor = gMeniVratiDo[playerid] && GetTickCount() - gMeniVratiDo[playerid] < 0;
    if (!prozor && !(gMdDlg[playerid] && gMdVozilo[playerid]) && !PdMeniAktivan(playerid) && !IgracZamrznut(playerid)) return 1;
    new sjedalo = prozor ? gMeniVratiSjedalo[playerid] : GetPlayerVehicleSeat(playerid);
    gMeniVratiDo[playerid] = 0;
    if (sjedalo < 0) sjedalo = 0;
    PutPlayerInVehicle(playerid, vehicleid, sjedalo);
    return 1;
}

MeniPanelOtvoren(playerid)
{
    return gMpVidi[playerid];
}

MeniPanelPrikazi(playerid, const naslov[], boja, const tekst[], const desno[] = "")
{
    new n[64], t[1024];
    ObTd(naslov, n, sizeof n);
    if (!gMpIma[playerid])
    {
        gMpIma[playerid] = true;
        gMpTd[playerid][0] = CreatePlayerTextDraw(playerid, 24.0, 150.0, "_");
        PlayerTextDrawFont(playerid, gMpTd[playerid][0], TEXT_DRAW_FONT_2);
        PlayerTextDrawLetterSize(playerid, gMpTd[playerid][0], 0.24, 1.1);
        PlayerTextDrawTextSize(playerid, gMpTd[playerid][0], 176.0, 0.0);
        PlayerTextDrawUseBox(playerid, gMpTd[playerid][0], true);
        PlayerTextDrawColour(playerid, gMpTd[playerid][0], 0xFFFFFFFF);
        PlayerTextDrawSetShadow(playerid, gMpTd[playerid][0], 0);
        PlayerTextDrawSetOutline(playerid, gMpTd[playerid][0], 0);
        gMpTd[playerid][1] = CreatePlayerTextDraw(playerid, 24.0, 165.0, "_");
        PlayerTextDrawFont(playerid, gMpTd[playerid][1], TEXT_DRAW_FONT_1);
        PlayerTextDrawLetterSize(playerid, gMpTd[playerid][1], 0.22, 1.05);
        PlayerTextDrawTextSize(playerid, gMpTd[playerid][1], 176.0, 0.0);
        PlayerTextDrawUseBox(playerid, gMpTd[playerid][1], true);
        PlayerTextDrawBoxColour(playerid, gMpTd[playerid][1], 0x000000B4);
        PlayerTextDrawColour(playerid, gMpTd[playerid][1], 0xF0F0F0FF);
        PlayerTextDrawSetShadow(playerid, gMpTd[playerid][1], 0);
        PlayerTextDrawSetOutline(playerid, gMpTd[playerid][1], 1);
        gMpTd[playerid][2] = CreatePlayerTextDraw(playerid, 172.0, 165.0, "_");
        PlayerTextDrawFont(playerid, gMpTd[playerid][2], TEXT_DRAW_FONT_1);
        PlayerTextDrawLetterSize(playerid, gMpTd[playerid][2], 0.22, 1.05);
        PlayerTextDrawAlignment(playerid, gMpTd[playerid][2], TEXT_DRAW_ALIGN_RIGHT);
        PlayerTextDrawColour(playerid, gMpTd[playerid][2], 0xF0F0F0FF);
        PlayerTextDrawSetShadow(playerid, gMpTd[playerid][2], 0);
        PlayerTextDrawSetOutline(playerid, gMpTd[playerid][2], 1);
    }
    TdTekstAko(playerid, gMpTd[playerid][0], n);
    ObTd(tekst, t, sizeof t);
    TdTekstAko(playerid, gMpTd[playerid][1], t);
    if (desno[0])
    {
        ObTd(desno, t, sizeof t);
        TdTekstAko(playerid, gMpTd[playerid][2], t);
        PlayerTextDrawShow(playerid, gMpTd[playerid][2]);
    }
    else PlayerTextDrawHide(playerid, gMpTd[playerid][2]);
    if (gMpVidi[playerid] && gMpBoja[playerid] == boja) return;
    PlayerTextDrawBoxColour(playerid, gMpTd[playerid][0], boja);
    gMpBoja[playerid] = boja;
    PlayerTextDrawShow(playerid, gMpTd[playerid][0]);
    PlayerTextDrawShow(playerid, gMpTd[playerid][1]);
    if (gMpVidi[playerid]) return;
    gMpVidi[playerid] = true;
    ObPozicija(playerid);
}

MeniPanelSkrij(playerid)
{
    if (!gMpVidi[playerid]) return;
    gMpVidi[playerid] = false;
    PlayerTextDrawHide(playerid, gMpTd[playerid][0]);
    PlayerTextDrawHide(playerid, gMpTd[playerid][1]);
    PlayerTextDrawHide(playerid, gMpTd[playerid][2]);
    ObPozicija(playerid);
}

static MeniHex(c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}

static MeniBojaOznaka(const info[], i, oznaka[12])
{
    static const paleta[][3] = { { 180, 25, 29 }, { 54, 104, 44 }, { 50, 60, 127 }, { 226, 192, 99 }, { 168, 110, 252 } };
    static const slova[] = "rgbyp";
    new r = MeniHex(info[i]) * 16 + MeniHex(info[i + 1]), g = MeniHex(info[i + 2]) * 16 + MeniHex(info[i + 3]), b = MeniHex(info[i + 4]) * 16 + MeniHex(info[i + 5]);
    new najvise = r > g ? (r > b ? r : b) : (g > b ? g : b), najmanje = r < g ? (r < b ? r : b) : (g < b ? g : b);
    if (najvise - najmanje < 40)
    {
        strcopy(oznaka, "~w~");
        return;
    }
    new najbolje = -1, odabir = 0, svjetlije = 0;
    for (new p = 0; p < sizeof paleta; p++)
    {
        new pr = paleta[p][0], pg = paleta[p][1], pb = paleta[p][2];
        for (new h = 0; h < 3; h++)
        {
            new d = (pr - r) * (pr - r) + (pg - g) * (pg - g) + (pb - b) * (pb - b);
            if (najbolje == -1 || d < najbolje)
            {
                najbolje = d;
                odabir = p;
                svjetlije = h;
            }
            pr += (255 - pr) * 2 / 5;
            pg += (255 - pg) * 2 / 5;
            pb += (255 - pb) * 2 / 5;
        }
    }
    format(oznaka, 12, "~%c~", slova[odabir]);
    for (new h = 0; h < svjetlije; h++) strcat(oznaka, "~h~", 12);
}

bool:DlgUMeni(dialogid, DIALOG_STYLE:style, const info[])
{
    if (DlgAdmin(dialogid) || (style != DIALOG_STYLE_LIST && style != DIALOG_STYLE_TABLIST && style != DIALOG_STYLE_TABLIST_HEADERS && style != DIALOG_STYLE_MSGBOX)) return false;
    new redova = 1, n = strlen(info), tabova = 0;
    while (n > 0 && info[n - 1] == '\n') n--;
    for (new i = 0; i < n; i++)
    {
        if (info[i] == '\n') redova++;
        else if (info[i] == '\t') tabova++;
    }
    if (n + 2 * tabova >= MENI_INFO - 8) return false;
    if (style == DIALOG_STYLE_TABLIST_HEADERS) redova--;
    return redova > 0 && redova <= MENI_MAX;
}

MeniDlgAktivan(playerid)
{
    return gMdDlg[playerid] != 0;
}

MeniDlgOtvori(playerid, dialogid, DIALOG_STYLE:style, const naslov[], const info[], const gumb[] = "", const gumb1[] = "")
{
    new i = 0, k = 0, r = 0, bool:tab = false;
    gMdPoruka[playerid] = style == DIALOG_STYLE_MSGBOX || dialogid == DLG_NONE;
    gMdKolone[playerid] = style == DIALOG_STYLE_TABLIST || style == DIALOG_STYLE_TABLIST_HEADERS;
    gMdZaglavlje[playerid][0][0] = EOS;
    gMdZaglavlje[playerid][1][0] = EOS;
    if (style == DIALOG_STYLE_TABLIST_HEADERS)
    {
        new stupac = 0, z = 0;
        for (; info[i] && info[i] != '\n'; i++)
        {
            if (info[i] == '\t')
            {
                if (stupac == 0) gMdZaglavlje[playerid][0][z] = EOS;
                stupac = 1;
                z = 0;
                continue;
            }
            if (z < 31) gMdZaglavlje[playerid][stupac][z++] = info[i];
            gMdZaglavlje[playerid][stupac][z] = EOS;
        }
        if (info[i]) i++;
    }
    gMdRed[playerid][0] = 0;
    for (; ; i++)
    {
        new c = info[i];
        if (c && c != '\n')
        {
            if (k >= MENI_INFO - 5) continue;
            if (c == '{' && info[i + 7] == '}')
            {
                new oznaka[12];
                MeniBojaOznaka(info, i + 1, oznaka);
                for (new o = 0; oznaka[o] && k < MENI_INFO - 5; o++) gMdTekst[playerid][k++] = oznaka[o];
                i += 7;
                continue;
            }
            if (c == '\t')
            {
                if (gMdKolone[playerid] && !tab)
                {
                    gMdTekst[playerid][k++] = 1;
                    tab = true;
                }
                else gMdTekst[playerid][k++] = ' ';
                continue;
            }
            gMdTekst[playerid][k++] = c == '~' ? '-' : c;
            continue;
        }
        if (k > gMdRed[playerid][r] || c)
        {
            gMdKraj[playerid][r] = k;
            gMdTekst[playerid][k++] = EOS;
            r++;
        }
        if (!c || r >= MENI_MAX) break;
        tab = false;
        gMdRed[playerid][r] = k;
    }
    gMdBroj[playerid] = r;
    gMdNaslov[playerid][0] = EOS;
    strcat(gMdNaslov[playerid], naslov);
    gMdDlg[playerid] = dialogid + 1;
    gMdOdabir[playerid] = 0;
    gMdVrh[playerid] = 0;
    new KEY:keys, ud, lr;
    GetPlayerKeys(playerid, keys, ud, lr);
    gMdStrelica[playerid] = ud;
    gMdVozilo[playerid] = GetPlayerState(playerid) != PLAYER_STATE_ONFOOT;
    gMdSmrznut[playerid] = !gMdVozilo[playerid] && !gMdPoruka[playerid];
    if (gMdSmrznut[playerid]) TogglePlayerControllable(playerid, false);
    MeniDlgCrtaj(playerid);
    new savjet[192];
    if (gMdPoruka[playerid])
    {
        if (gumb[0]) format(savjet, sizeof savjet, "~y~ENTER ~w~%s~n~~y~%s ~w~%s", gumb1[0] ? gumb1 : T(playerid, "Zatvori"), gMdVozilo[playerid] ? ("N") : ("ALT"), gumb);
        else format(savjet, sizeof savjet, "~y~ENTER~w~/~y~%s ~w~%s", gMdVozilo[playerid] ? ("N") : ("ALT"), gumb1[0] ? gumb1 : T(playerid, "Zatvori"));
        if (r > MENI_VIDLJIVO) format(savjet, sizeof savjet, "~y~~u~/~d~ ~w~%s~n~%s", T(playerid, "pomicanje"), savjet);
    }
    else format(savjet, sizeof savjet, "%s~n~~y~%s ~w~%s", T(playerid, "~y~~u~/~d~ ~w~odabir~n~~y~ENTER ~w~potvrdi"), gMdVozilo[playerid] ? ("N") : ("ALT"), gumb[0] ? gumb : T(playerid, "Zatvori"));
    Savjet(playerid, savjet, MENI_SAVJET_MS);
    return 1;
}

static MeniDlgStavka(playerid, r, izlaz[], size, bool:desno = false)
{
    new n = 0, i = gMdRed[playerid][r], kraj = gMdKraj[playerid][r];
    if (desno)
    {
        while (i < kraj && gMdTekst[playerid][i] != 1) i++;
        i++;
    }
    for (; i < kraj && n < size - 1 && gMdTekst[playerid][i] != 1; i++) izlaz[n++] = gMdTekst[playerid][i];
    izlaz[n] = EOS;
    MeniTilde(izlaz);
}

static MeniTilde(tekst[])
{
    new n = 0, zadnja = -1;
    for (new i = 0; tekst[i]; i++)
    {
        if (tekst[i] != '~') continue;
        n++;
        zadnja = i;
    }
    if (n % 2) tekst[zadnja] = EOS;
}

static MeniDlgCrtaj(playerid)
{
    new tekst[1024], desno[512], red[192], odabir = gMdPoruka[playerid] ? -1 : gMdOdabir[playerid];
    if (odabir == -1) {}
    else if (odabir < gMdVrh[playerid]) gMdVrh[playerid] = odabir;
    else if (odabir >= gMdVrh[playerid] + MENI_VIDLJIVO) gMdVrh[playerid] = odabir - MENI_VIDLJIVO + 1;
    new vrh = gMdVrh[playerid], kraj = vrh + MENI_VIDLJIVO;
    if (kraj > gMdBroj[playerid]) kraj = gMdBroj[playerid];
    if (gMdKolone[playerid] && gMdZaglavlje[playerid][0][0])
    {
        format(tekst, sizeof tekst, "~b~%s~n~", T(playerid, gMdZaglavlje[playerid][0]));
        format(desno, sizeof desno, "~b~%s~n~", gMdZaglavlje[playerid][1][0] ? T(playerid, gMdZaglavlje[playerid][1]) : (" "));
    }
    if (vrh > 0)
    {
        strcat(tekst, "~b~~u~~n~");
        strcat(desno, " ~n~");
    }
    for (new i = vrh; i < kraj; i++)
    {
        if (i > vrh)
        {
            strcat(tekst, "~n~");
            strcat(desno, "~n~");
        }
        strcat(tekst, i == odabir ? ("~y~> ") : ("~w~"));
        MeniDlgStavka(playerid, i, red, sizeof red);
        strcat(tekst, red);
        if (!gMdKolone[playerid]) continue;
        strcat(desno, i == odabir ? ("~y~") : ("~w~"));
        MeniDlgStavka(playerid, i, red, sizeof red, true);
        strcat(desno, red[0] ? red : (" "));
    }
    if (kraj < gMdBroj[playerid]) strcat(tekst, "~n~~b~~d~");
    MeniTilde(tekst);
    MeniTilde(desno);
    MeniPanelPrikazi(playerid, gMdNaslov[playerid], MENI_BOJA, tekst, gMdKolone[playerid] ? desno : (""));
}

MeniDlgZatvori(playerid)
{
    if (!gMdDlg[playerid]) return;
    gMdDlg[playerid] = 0;
    MeniPanelSkrij(playerid);
    SavjetMakni(playerid);
    if (gMdSmrznut[playerid] && !Zaustavljen(playerid)) TogglePlayerControllable(playerid, true);
    gMdSmrznut[playerid] = false;
}

MeniDlgUpdate(playerid)
{
    if (!gMdDlg[playerid]) return;
    new PLAYER_STATE:st = GetPlayerState(playerid);
    if ((st == PLAYER_STATE_ONFOOT) == gMdVozilo[playerid] || (st != PLAYER_STATE_ONFOOT && st != PLAYER_STATE_DRIVER && st != PLAYER_STATE_PASSENGER))
    {
        MeniDlgZatvori(playerid);
        return;
    }
    new KEY:keys, ud, lr;
    GetPlayerKeys(playerid, keys, ud, lr);
    if (ud == gMdStrelica[playerid]) return;
    gMdStrelica[playerid] = ud;
    if (!ud || gMdBroj[playerid] < 2) return;
    if (gMdPoruka[playerid])
    {
        new vrh = gMdVrh[playerid] + (ud < 0 ? -1 : 1), dno = gMdBroj[playerid] - MENI_VIDLJIVO;
        if (vrh > dno) vrh = dno;
        if (vrh < 0) vrh = 0;
        if (vrh == gMdVrh[playerid]) return;
        gMdVrh[playerid] = vrh;
        MeniDlgCrtaj(playerid);
        return;
    }
    gMdOdabir[playerid] = (gMdOdabir[playerid] + (ud < 0 ? gMdBroj[playerid] - 1 : 1)) % gMdBroj[playerid];
    MeniDlgCrtaj(playerid);
}

bool:MeniDlgKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gMdDlg[playerid]) return false;
    new id = gMdDlg[playerid] - 1;
    if ((newkeys & KEY_SECONDARY_ATTACK) && !(oldkeys & KEY_SECONDARY_ATTACK))
    {
        if (gMdVozilo[playerid]) MeniBlokirajIzlaz(playerid);
        new odabir = gMdPoruka[playerid] ? -1 : gMdOdabir[playerid], tekst[96];
        if (odabir >= 0) MeniDlgStavka(playerid, odabir, tekst, sizeof tekst);
        MeniDlgZatvori(playerid);
        OnDialogResponse(playerid, id, 1, odabir, tekst);
        return true;
    }
    new KEY:zatvori = gMdVozilo[playerid] ? (KEY_FIRE | KEY_NO) : KEY_WALK;
    if ((newkeys & zatvori) && !(oldkeys & zatvori) && !(gIgraTdIma[playerid] && zatvori == KEY_WALK))
    {
        new prazno[2];
        MeniDlgZatvori(playerid);
        OnDialogResponse(playerid, id, 0, -1, prazno);
        return true;
    }
    return false;
}
