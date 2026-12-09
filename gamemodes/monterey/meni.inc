#define MENI_MAX            16
#define MENI_BOJA           0x1E5AA8E6
#define MENI_SAVJET_MS      600000

static gMpBoja[MAX_PLAYERS];
static PlayerText:gMpTd[MAX_PLAYERS][2], bool:gMpIma[MAX_PLAYERS], bool:gMpVidi[MAX_PLAYERS];
static gMeniVratiDo[MAX_PLAYERS], gMeniVratiSjedalo[MAX_PLAYERS];
static bool:gMdVozilo[MAX_PLAYERS];
static gMdDlg[MAX_PLAYERS], gMdOdabir[MAX_PLAYERS], gMdBroj[MAX_PLAYERS], gMdStrelica[MAX_PLAYERS], gMdNaslov[MAX_PLAYERS][64], gMdStavke[MAX_PLAYERS][MENI_MAX][72];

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
    if (!prozor && !(gMdDlg[playerid] && gMdVozilo[playerid]) && !PdMeniAktivan(playerid)) return 1;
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

MeniPanelPrikazi(playerid, const naslov[], boja, const tekst[])
{
    new n[64], t[512];
    ObTd(naslov, n, sizeof n);
    ObTd(tekst, t, sizeof t);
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
    }
    TdTekstAko(playerid, gMpTd[playerid][0], n);
    TdTekstAko(playerid, gMpTd[playerid][1], t);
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
    ObPozicija(playerid);
}

bool:DlgUMeni(dialogid, DIALOG_STYLE:style, const info[])
{
    if (style != DIALOG_STYLE_LIST) return false;
    switch (dialogid)
    {
        case DLG_VOZILO_MENI, DLG_VOZILO_RADIO, DLG_FRISK_LISTA, DLG_BANKA, DLG_FIRMA, DLG_KAFIC, DLG_KAMP, DLG_KAZINO_BLAGAJNA, DLG_OPSTINA, DLG_PD_SALTER, DLG_MEHANICAR, DLG_BOLNICA, DLG_STAND, DLG_ZLATARA: {}
        default: return false;
    }
    new redova = 1, n = strlen(info);
    while (n > 0 && info[n - 1] == '\n') n--;
    for (new i = 0; i < n; i++) if (info[i] == '\n') redova++;
    return n > 0 && redova <= MENI_MAX;
}

MeniDlgAktivan(playerid)
{
    return gMdDlg[playerid];
}

MeniDlgOtvori(playerid, dialogid, const naslov[], const info[])
{
    gMdBroj[playerid] = 0;
    new k = 0;
    for (new i = 0; ; i++)
    {
        if (info[i] && info[i] != '\n')
        {
            if (info[i] == '{' && info[i + 7] == '}')
            {
                new bool:crveno = info[i + 1] == 'F' && info[i + 2] == 'F' && info[i + 3] != 'F';
                if (k < sizeof gMdStavke[][] - 4)
                {
                    gMdStavke[playerid][gMdBroj[playerid]][k++] = '~';
                    gMdStavke[playerid][gMdBroj[playerid]][k++] = crveno ? 'r' : 'w';
                    gMdStavke[playerid][gMdBroj[playerid]][k++] = '~';
                }
                i += 7;
                continue;
            }
            if (k < sizeof gMdStavke[][] - 1) gMdStavke[playerid][gMdBroj[playerid]][k++] = info[i] == '\t' ? ' ' : info[i];
            continue;
        }
        gMdStavke[playerid][gMdBroj[playerid]][k] = EOS;
        if (k || info[i]) gMdBroj[playerid]++;
        k = 0;
        if (!info[i] || gMdBroj[playerid] >= MENI_MAX) break;
    }
    gMdNaslov[playerid][0] = EOS;
    strcat(gMdNaslov[playerid], naslov);
    gMdDlg[playerid] = dialogid;
    gMdOdabir[playerid] = 0;
    new KEY:keys, ud, lr;
    GetPlayerKeys(playerid, keys, ud, lr);
    gMdStrelica[playerid] = ud;
    gMdVozilo[playerid] = GetPlayerState(playerid) != PLAYER_STATE_ONFOOT;
    if (!gMdVozilo[playerid]) TogglePlayerControllable(playerid, false);
    MeniDlgCrtaj(playerid);
    Savjet(playerid, T(playerid, "~y~~u~/~d~ ~w~odabir~n~~y~ENTER ~w~potvrdi~n~~y~ALT ~w~zatvori"), MENI_SAVJET_MS);
    return 1;
}

static MeniDlgCrtaj(playerid)
{
    new tekst[512];
    for (new i = 0; i < gMdBroj[playerid]; i++)
    {
        if (i) strcat(tekst, "~n~");
        strcat(tekst, i == gMdOdabir[playerid] ? ("~y~> ") : ("~w~"));
        strcat(tekst, gMdStavke[playerid][i]);
    }
    MeniPanelPrikazi(playerid, gMdNaslov[playerid], MENI_BOJA, tekst);
}

MeniDlgZatvori(playerid)
{
    if (!gMdDlg[playerid]) return;
    gMdDlg[playerid] = 0;
    MeniPanelSkrij(playerid);
    SavjetMakni(playerid);
    if (!gMdVozilo[playerid] && !Zaustavljen(playerid)) TogglePlayerControllable(playerid, true);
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
    gMdOdabir[playerid] = (gMdOdabir[playerid] + (ud < 0 ? gMdBroj[playerid] - 1 : 1)) % gMdBroj[playerid];
    MeniDlgCrtaj(playerid);
}

bool:MeniDlgKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gMdDlg[playerid]) return false;
    new id = gMdDlg[playerid];
    if ((newkeys & KEY_SECONDARY_ATTACK) && !(oldkeys & KEY_SECONDARY_ATTACK))
    {
        if (gMdVozilo[playerid]) MeniBlokirajIzlaz(playerid);
        new odabir = gMdOdabir[playerid], tekst[72];
        strcat(tekst, gMdStavke[playerid][odabir]);
        MeniDlgZatvori(playerid);
        OnDialogResponse(playerid, id, 1, odabir, tekst);
        return true;
    }
    new KEY:zatvori = gMdVozilo[playerid] ? (KEY_FIRE | KEY_NO) : KEY_WALK;
    if ((newkeys & zatvori) && !(oldkeys & zatvori))
    {
        new prazno[2];
        MeniDlgZatvori(playerid);
        OnDialogResponse(playerid, id, 0, -1, prazno);
        return true;
    }
    return false;
}
