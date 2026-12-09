#define RADIO_MAX           16
#define RADIO_TICK_MS       500
#define RADIO_UGADJANJE_MS  900
#define RADIO_NATPIS_MS     3000
#define RADIO_NASUMICNO     -2
#define RADIO_UGASEN        -1
#define RADIO_VANI_DOMET    25.0
#define RADIO_VANI_JACINA   0.85
#define RADIO_IZVORA        4
#define RADIO_STEREO_DOMET  45.0
#define RADIO_STEREO_JACINA 1.0
static gRadioVani[MAX_VEHICLES], gRadioVaniBroj, bool:gRadioVaniIma[MAX_VEHICLES];
#define RADIO_IZVORA_MAX    (MAX_VEHICLES + MAX_PLAYERS * 2)
static gIzvBroj, Float:gIzvX[RADIO_IZVORA_MAX], Float:gIzvY[RADIO_IZVORA_MAX], Float:gIzvZ[RADIO_IZVORA_MAX], gIzvSvijet[RADIO_IZVORA_MAX], gIzvStanica[RADIO_IZVORA_MAX], Float:gIzvDomet[RADIO_IZVORA_MAX], Float:gIzvJacina[RADIO_IZVORA_MAX], gIzvVlasnik[RADIO_IZVORA_MAX];
#define PR_NISTA            0
#define PR_RAME             1
#define PR_TLO              2
#define PRADIO_SLOT         3
#define PRADIO_MODEL        2226
#define PRADIO_DOMET        20.0
#define PRADIO_JACINA       0.9
#define PRADIO_ALT_DOMET    2.0
#define PRADIO_IKONA        48
static gPrStanje[MAX_PLAYERS], gPrStanica[MAX_PLAYERS] = { RADIO_NASUMICNO, ... }, STREAMER_TAG_OBJECT:gPrObjekt[MAX_PLAYERS], STREAMER_TAG_MAP_ICON:gPrIkona[MAX_PLAYERS], Float:gPrPos[MAX_PLAYERS][3], gPrSvijet[MAX_PLAYERS];

#define RADIO_IZVOR         "https://audio.gtaradio.net/"
static const gRadioPopisIme[][] = { "Flash FM", "V-Rock", "VCPR", "Radio Los Santos", "K-DST", "K-Rose", "WCTR", "Vladivostok FM", "WKTT", "Non-Stop-Pop FM", "Los Santos Rock Radio" };
static const gRadioPopisPut[sizeof gRadioPopisIme][] = { "vc/flash", "vc/vrock", "vc/vcpr", "sa/radio-los-santos", "sa/k-dst", "sa/k-rose", "sa/wctr", "4/vladivostok", "4/wktt", "5/non-stop-pop-fm", "5/los-santos-rock-radio" };
static gRadioIme[RADIO_MAX][32], gRadioUrl[RADIO_MAX][256], gRadioBroj;
static gVozRadio[MAX_VEHICLES] = { RADIO_NASUMICNO, ... };
static gRadioVozilo[MAX_PLAYERS], gRadioToken[MAX_PLAYERS], gRadioNatpisDo[MAX_PLAYERS], bool:gRadioUgadja[MAX_PLAYERS];
static PlayerText:gRadioTd[MAX_PLAYERS], bool:gRadioTdIma[MAX_PLAYERS], bool:gRadioTdStvoren[MAX_PLAYERS], gRadioTdBoja[MAX_PLAYERS];

InitRadio()
{
    gRadioBroj = 0;
    for (new i = 0; i < sizeof gRadioPopisIme && gRadioBroj < RADIO_MAX; i++)
    {
        gRadioIme[gRadioBroj][0] = EOS;
        strcat(gRadioIme[gRadioBroj], gRadioPopisIme[i], sizeof gRadioIme[]);
        format(gRadioUrl[gRadioBroj], sizeof gRadioUrl[], "%s%s", RADIO_IZVOR, gRadioPopisPut[i]);
        ZvukStanicaUrl(gRadioBroj, gRadioUrl[gRadioBroj]);
        gRadioBroj++;
    }
    SetTimer("RadioTick", RADIO_TICK_MS, true);
}

RadioPosaljiStanice()
{
    for (new i = 0; i < gRadioBroj; i++) ZvukStanicaUrl(i, gRadioUrl[i]);
}

static bool:RadioImaVozilo(v)
{
    switch (GetVehicleModel(v))
    {
        case 0, 481, 509, 510: return false;
    }
    return true;
}

static RadioZeljena(playerid)
{
    new v = GetPlayerVehicleID(playerid);
    if (!v || !gRadioBroj || !RadioImaVozilo(v) || gRadioUgadja[playerid]) return RADIO_UGASEN;
    new bool:e, bool:l, bool:a, bool:d, bool:bn, bool:bt, bool:o;
    GetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    if (!e) return RADIO_UGASEN;
    if (gVozRadio[v] == RADIO_NASUMICNO || gVozRadio[v] >= gRadioBroj) gVozRadio[v] = random(gRadioBroj);
    return gVozRadio[v];
}

static RadioNatpis(playerid, const tekst[], boja)
{
    if (!gRadioTdStvoren[playerid])
    {
        gRadioTd[playerid] = TdTekst(playerid, 320.0, 22.0, tekst, boja, 0.6, 2.2, TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 1);
        gRadioTdStvoren[playerid] = true;
        gRadioTdBoja[playerid] = boja;
        PlayerTextDrawShow(playerid, gRadioTd[playerid]);
    }
    else
    {
        TdTekstAko(playerid, gRadioTd[playerid], tekst);
        if (gRadioTdBoja[playerid] != boja || !gRadioTdIma[playerid])
        {
            PlayerTextDrawColour(playerid, gRadioTd[playerid], boja);
            gRadioTdBoja[playerid] = boja;
            PlayerTextDrawShow(playerid, gRadioTd[playerid]);
        }
    }
    gRadioTdIma[playerid] = true;
    gRadioNatpisDo[playerid] = GetTickCount() + RADIO_NATPIS_MS;
}

static RadioNatpisMakni(playerid)
{
    if (!gRadioTdIma[playerid]) return;
    PlayerTextDrawHide(playerid, gRadioTd[playerid]);
    gRadioTdIma[playerid] = false;
}

static RadioPokaziStanicu(playerid, s, boja)
{
    if (s == RADIO_UGASEN) RadioNatpis(playerid, T(playerid, "Radio iskljucen"), boja);
    else RadioNatpis(playerid, gRadioIme[s], boja);
}

static RadioUgadjaj(playerid)
{
    gRadioUgadja[playerid] = true;
    SetTimerEx("RadioUgodjeno", RADIO_UGADJANJE_MS, false, "ii", playerid, ++gRadioToken[playerid]);
}

forward RadioUgodjeno(playerid, token);
public RadioUgodjeno(playerid, token)
{
    if (!IsPlayerConnected(playerid) || token != gRadioToken[playerid]) return;
    gRadioUgadja[playerid] = false;
    new v = GetPlayerVehicleID(playerid);
    if (v) RadioPokaziStanicu(playerid, gVozRadio[v] < 0 ? RADIO_UGASEN : gVozRadio[v], 0xDFB35BFF);
    RadioOdmah(playerid);
}

static bool:RadioCujeVani(v)
{
    if (!RadioImaVozilo(v) || gVozRadio[v] < 0 || gVozRadio[v] >= gRadioBroj) return false;
    new bool:e, bool:l, bool:a, bool:d, bool:bn, bool:bt, bool:o;
    GetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    if (!e) return false;
    if (OtvorenoVozilo(GetVehicleModel(v))) return true;
    new p[4];
    GetVehicleParamsCarWindows(v, p[0], p[1], p[2], p[3]);
    return p[0] == 0 || p[1] == 0 || p[2] == 0 || p[3] == 0;
}

forward RadioTick();
public RadioTick()
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || GetPlayerState(i) != PLAYER_STATE_DRIVER) continue;
        new v = GetPlayerVehicleID(i);
        if (v > 0 && v < MAX_VEHICLES && !gRadioVaniIma[v] && RadioCujeVani(v))
        {
            gRadioVaniIma[v] = true;
            gRadioVani[gRadioVaniBroj++] = v;
        }
    }
    for (new k = gRadioVaniBroj - 1; k >= 0; k--)
    {
        new v = gRadioVani[k];
        if (GetVehicleModel(v) && RadioCujeVani(v)) continue;
        gRadioVaniIma[v] = false;
        gRadioVani[k] = gRadioVani[--gRadioVaniBroj];
    }
    new nIzvora = 0;
    for (new k = 0; k < gRadioVaniBroj; k++)
    {
        new v = gRadioVani[k], bool:stereo = GetVehicleComponentInSlot(v, CARMODTYPE_STEREO) != 0;
        GetVehiclePos(v, gIzvX[nIzvora], gIzvY[nIzvora], gIzvZ[nIzvora]);
        gIzvSvijet[nIzvora] = GetVehicleVirtualWorld(v);
        gIzvStanica[nIzvora] = gVozRadio[v];
        gIzvDomet[nIzvora] = stereo ? RADIO_STEREO_DOMET : RADIO_VANI_DOMET;
        gIzvJacina[nIzvora] = stereo ? RADIO_STEREO_JACINA : RADIO_VANI_JACINA;
        gIzvVlasnik[nIzvora++] = INVALID_PLAYER_ID;
    }
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || gPrStanje[i] == PR_NISTA) continue;
        PrRadioOdrzavaj(i);
        if (gPrStanje[i] == PR_NISTA || gPrStanica[i] < 0 || gPrStanica[i] >= gRadioBroj) continue;
        if (gPrStanje[i] == PR_RAME)
        {
            GetPlayerPos(i, gIzvX[nIzvora], gIzvY[nIzvora], gIzvZ[nIzvora]);
            gIzvSvijet[nIzvora] = GetPlayerVirtualWorld(i);
        }
        else
        {
            gIzvX[nIzvora] = gPrPos[i][0]; gIzvY[nIzvora] = gPrPos[i][1]; gIzvZ[nIzvora] = gPrPos[i][2];
            gIzvSvijet[nIzvora] = gPrSvijet[i];
        }
        gIzvStanica[nIzvora] = gPrStanica[i];
        gIzvDomet[nIzvora] = PRADIO_DOMET;
        gIzvJacina[nIzvora] = PRADIO_JACINA;
        gIzvVlasnik[nIzvora++] = gPrStanje[i] == PR_RAME ? i : INVALID_PLAYER_ID;
    }
    gIzvBroj = nIzvora;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) RadioIgrac(i);
}

RadioOdmah(playerid)
{
    RadioIgrac(playerid);
    ZvukPosalji();
}

static RadioIgrac(i)
{
    if (!IsPlayerConnected(i) || IsPlayerNPC(i)) return;
    new nIzvora = gIzvBroj;
    {
        if (gRadioTdIma[i] && GetTickCount() > gRadioNatpisDo[i]) RadioNatpisMakni(i);
        new v = GetPlayerVehicleID(i);
        if (v != gRadioVozilo[i])
        {
            gRadioVozilo[i] = v;
            if (v && gRadioBroj && RadioImaVozilo(v))
            {
                if (gVozRadio[v] == RADIO_NASUMICNO) gVozRadio[v] = random(gRadioBroj);
                RadioPokaziStanicu(i, gVozRadio[v], 0x969696FF);
                if (!gRadioVaniIma[v]) RadioUgadjaj(i);
            }
            else RadioNatpisMakni(i);
        }
        new stanice[RADIO_IZVORA], jacine[RADIO_IZVORA], n = 0, s = RadioZeljena(i);
        if (s != RADIO_UGASEN)
        {
            stanice[0] = s;
            jacine[0] = 20;
            n = 1;
        }
        else if (!v && gPrStanje[i] == PR_RAME && gPrStanica[i] >= 0 && gPrStanica[i] < gRadioBroj)
        {
            stanice[0] = gPrStanica[i];
            jacine[0] = 20;
            n = 1;
        }
        if (!v && s == RADIO_UGASEN && nIzvora)
        {
            new vw = GetPlayerVirtualWorld(i);
            for (new k = 0; k < nIzvora; k++)
            {
                if (gIzvSvijet[k] != vw || gIzvVlasnik[k] == i) continue;
                new Float:domet = gIzvDomet[k], Float:d = GetPlayerDistanceFromPoint(i, gIzvX[k], gIzvY[k], gIzvZ[k]);
                if (d >= domet) continue;
                new st = gIzvStanica[k], q = floatround(gIzvJacina[k] * (1.0 - d / domet) * 20.0), m = -1;
                if (q <= 0) continue;
                for (new j = 0; j < n; j++) if (stanice[j] == st) m = j;
                if (m == -1 && n < RADIO_IZVORA) { m = n++; stanice[m] = st; jacine[m] = 0; }
                else if (m == -1)
                {
                    m = 0;
                    for (new j = 1; j < n; j++) if (jacine[j] < jacine[m]) m = j;
                    if (jacine[m] >= q) continue;
                    stanice[m] = st;
                    jacine[m] = 0;
                }
                if (q > jacine[m]) jacine[m] = q;
            }
        }
        ZvukStanice(i, stanice, jacine, n);
    }
}

static RadioPromijeni(v, s)
{
    gVozRadio[v] = s;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || IsPlayerNPC(i) || GetPlayerVehicleID(i) != v) continue;
        RadioPokaziStanicu(i, s, 0x969696FF);
        RadioUgadjaj(i);
        RadioIgrac(i);
    }
    ZvukPosalji();
}

bool:RadioDostupan(v)
{
    return gRadioBroj > 0 && RadioImaVozilo(v);
}

RadioRed(playerid, v, red[], size)
{
    new s = gVozRadio[v];
    format(red, size, "%s: %s", T(playerid, "Radio"), s >= 0 && s < gRadioBroj ? gRadioIme[s] : T(playerid, "Radio iskljucen"));
}

RadioMeni(playerid)
{
    new v = GetPlayerVehicleID(playerid);
    if (!v || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !RadioDostupan(v)) return 1;
    new list[512], len = 0;
    DodajStupac(list, len, T(playerid, "Radio iskljucen"));
    for (new s = 0; s < gRadioBroj; s++) DodajStupac(list, len, gRadioIme[s]);
    return PrikaziDialog(playerid, DLG_VOZILO_RADIO, DIALOG_STYLE_LIST, T(playerid, "Radio"), list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
}

DLG:vozilo_radio(playerid, response, listitem)
{
    new v = GetPlayerVehicleID(playerid);
    if (!response || !v || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !RadioDostupan(v) || listitem < 0 || listitem > gRadioBroj) return 1;
    RadioPromijeni(v, listitem == 0 ? RADIO_UGASEN : listitem - 1);
    return 1;
}

bool:RadioKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gRadioBroj || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return false;
    new smjer = 0;
    if ((newkeys & KEY_LOOK_RIGHT) && !(oldkeys & KEY_LOOK_RIGHT)) smjer = 1;
    else if ((newkeys & KEY_LOOK_LEFT) && !(oldkeys & KEY_LOOK_LEFT)) smjer = -1;
    if (!smjer) return false;
    new v = GetPlayerVehicleID(playerid);
    if (!RadioImaVozilo(v)) return false;
    new s = gVozRadio[v] < 0 ? (smjer > 0 ? -1 : gRadioBroj) : gVozRadio[v];
    s += smjer;
    RadioPromijeni(v, s < 0 || s >= gRadioBroj ? RADIO_UGASEN : s);
    return true;
}

RadioDisconnect(playerid)
{
    PrRadioMakni(playerid);
    gPrStanica[playerid] = RADIO_NASUMICNO;
    gRadioVozilo[playerid] = 0;
    gRadioUgadja[playerid] = false;
    gRadioToken[playerid]++;
    gRadioTdIma[playerid] = false;
    gRadioTdStvoren[playerid] = false;
}

RadioVoziloNovo(v)
{
    if (v > 0 && v < MAX_VEHICLES) gVozRadio[v] = RADIO_NASUMICNO;
}

bool:PrRadioNaRamenu(playerid)
{
    return gPrStanje[playerid] == PR_RAME;
}

static bool:PrRadioBlizu(playerid)
{
    return gPrStanje[playerid] == PR_TLO && GetPlayerVirtualWorld(playerid) == gPrSvijet[playerid] && IsPlayerInRangeOfPoint(playerid, PRADIO_ALT_DOMET, gPrPos[playerid][0], gPrPos[playerid][1], gPrPos[playerid][2]);
}

static PrRadioStanica(playerid)
{
    if (gRadioBroj && (gPrStanica[playerid] == RADIO_NASUMICNO || gPrStanica[playerid] >= gRadioBroj)) gPrStanica[playerid] = random(gRadioBroj);
}

PrRadioMakni(playerid)
{
    if (gPrStanje[playerid] == PR_RAME)
    {
        RemovePlayerAttachedObject(playerid, PRADIO_SLOT);
        if (GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_USECELLPHONE && !MobitelOtvoren(playerid)) SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);
    }
    else if (gPrStanje[playerid] == PR_TLO)
    {
        if (IsValidDynamicObject(gPrObjekt[playerid])) DestroyDynamicObject(gPrObjekt[playerid]);
        if (IsValidDynamicMapIcon(gPrIkona[playerid])) DestroyDynamicMapIcon(gPrIkona[playerid]);
        gPrObjekt[playerid] = STREAMER_TAG_OBJECT:0;
        gPrIkona[playerid] = STREAMER_TAG_MAP_ICON:0;
    }
    gPrStanje[playerid] = PR_NISTA;
}

static bool:PrRadioMoze(playerid)
{
    if (!gUlogiran[playerid] || !gInv[playerid][ITEM_RADIO]) return false;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
    {
        ObavijestGreska(playerid, T(playerid, "Morate biti pjeske."));
        return false;
    }
    if (IsRanjen(playerid) || ImaLisice(playerid) || MobitelOtvoren(playerid))
    {
        ObavijestGreska(playerid, T(playerid, "Ne mozete sada koristiti radio."));
        return false;
    }
    return true;
}

PrRadioRame(playerid)
{
    if (gPrStanje[playerid] == PR_RAME || !PrRadioMoze(playerid)) return 1;
    if (gPrStanje[playerid] == PR_TLO) return ObavijestGreska(playerid, T(playerid, "Radio vec stoji na tlu."));
    if (IsPlayerAttachedObjectSlotUsed(playerid, PRADIO_SLOT)) return ObavijestGreska(playerid, T(playerid, "Ne mozete sada koristiti radio."));
    CigaretaUgasi(playerid);
    TaserSpremi(playerid);
    OruzjeSpremiSve(playerid);
    SetPlayerArmedWeapon(playerid, WEAPON_FIST);
    SetPlayerAttachedObject(playerid, PRADIO_SLOT, PRADIO_MODEL, 6, 0.06, 0.02, 0.12, 0.0, 180.0, 90.0);
    SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
    gPrStanje[playerid] = PR_RAME;
    PrRadioStanica(playerid);
    RadioPokaziStanicu(playerid, gPrStanica[playerid], 0x969696FF);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s stavlja radio na rame.", GetRPIme(playerid), "", 1);
    return 1;
}

static PrRadioTlo(playerid)
{
    if (gPrStanje[playerid] == PR_TLO) return ObavijestGreska(playerid, T(playerid, "Radio vec stoji na tlu."));
    if (!PrRadioMoze(playerid)) return 1;
    PrRadioMakni(playerid);
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    x += 0.7 * floatsin(-a, degrees);
    y += 0.7 * floatcos(-a, degrees);
    z -= 0.95;
    gPrPos[playerid][0] = x; gPrPos[playerid][1] = y; gPrPos[playerid][2] = z;
    gPrSvijet[playerid] = GetPlayerVirtualWorld(playerid);
    new interijer = GetPlayerInterior(playerid);
    gPrObjekt[playerid] = CreateDynamicObject(PRADIO_MODEL, x, y, z, 0.0, 0.0, a, gPrSvijet[playerid], interijer);
    gPrIkona[playerid] = CreateDynamicMapIcon(x, y, z, PRADIO_IKONA, 0, gPrSvijet[playerid], interijer, playerid, 6000.0, MAPICON_GLOBAL);
    gPrStanje[playerid] = PR_TLO;
    PrRadioStanica(playerid);
    ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, false, false, false, false, 0, SYNC_ALL);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s spusta radio na tlo.", GetRPIme(playerid), "", 1);
    return 1;
}

static PrRadioUzmi(playerid)
{
    if (gPrStanje[playerid] != PR_TLO) return 1;
    if (!PrRadioBlizu(playerid)) return ObavijestGreska(playerid, T(playerid, "Predaleko ste od radija."));
    PrRadioMakni(playerid);
    ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, false, false, false, false, 0, SYNC_ALL);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s uzima radio.", GetRPIme(playerid), "", 1);
    return 1;
}

static PrRadioOdrzavaj(playerid)
{
    if (gInv[playerid][ITEM_RADIO] <= 0)
    {
        PrRadioMakni(playerid);
        return;
    }
    if (gPrStanje[playerid] != PR_RAME) return;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || IsRanjen(playerid) || ImaLisice(playerid))
    {
        PrRadioMakni(playerid);
        return;
    }
    if (GetPlayerSpecialAction(playerid) != SPECIAL_ACTION_USECELLPHONE && !MobitelOtvoren(playerid)) SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
    if (GetPlayerWeapon(playerid) != WEAPON_FIST) SetPlayerArmedWeapon(playerid, WEAPON_FIST);
}

static PrRadioMeni(playerid)
{
    new list[640], len = 0;
    DodajStupac(list, len, T(playerid, "Radio iskljucen"));
    for (new s = 0; s < gRadioBroj; s++) DodajStupac(list, len, gRadioIme[s]);
    if (gPrStanje[playerid] == PR_RAME)
    {
        DodajStupac(list, len, T(playerid, "Spremi radio"));
        DodajStupac(list, len, T(playerid, "Spusti na tlo"));
    }
    else DodajStupac(list, len, T(playerid, "Uzmi radio"));
    return PrikaziDialog(playerid, DLG_PRIJENOSNI_RADIO, DIALOG_STYLE_LIST, T(playerid, "Prijenosni radio"), list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
}

PrRadioAlt(playerid)
{
    if (!gUlogiran[playerid] || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return 0;
    if (gPrStanje[playerid] == PR_RAME || PrRadioBlizu(playerid))
    {
        PrRadioMeni(playerid);
        return 1;
    }
    return 0;
}

DLG:prijenosni_radio(playerid, response, listitem)
{
    if (!response || listitem < 0) return 1;
    if (gPrStanje[playerid] == PR_NISTA || (gPrStanje[playerid] == PR_TLO && !PrRadioBlizu(playerid))) return 1;
    if (listitem <= gRadioBroj)
    {
        gPrStanica[playerid] = listitem == 0 ? RADIO_UGASEN : listitem - 1;
        RadioPokaziStanicu(playerid, gPrStanica[playerid], 0xDFB35BFF);
        return 1;
    }
    listitem -= gRadioBroj + 1;
    if (gPrStanje[playerid] == PR_TLO) return PrRadioUzmi(playerid);
    if (listitem == 0)
    {
        PrRadioMakni(playerid);
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s sprema radio.", GetRPIme(playerid), "", 1);
        return 1;
    }
    return PrRadioTlo(playerid);
}

PrRadioOpcije(playerid, const naslov[])
{
    new list[160], len = 0;
    if (gPrStanje[playerid] == PR_RAME)
    {
        DodajStupac(list, len, T(playerid, "Spremi radio"));
        DodajStupac(list, len, T(playerid, "Spusti na tlo"));
    }
    else if (gPrStanje[playerid] == PR_TLO) DodajStupac(list, len, T(playerid, "Uzmi radio"));
    else
    {
        DodajStupac(list, len, T(playerid, "Koristi"));
        DodajStupac(list, len, T(playerid, "Spusti na tlo"));
        DodajStupac(list, len, T(playerid, "Daj igracu"));
        DodajStupac(list, len, T(playerid, "Baci"));
    }
    return PrikaziDialog(playerid, DLG_INVENTAR_PREDMET, DIALOG_STYLE_LIST, naslov, list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

PrRadioPredmet(playerid, listitem)
{
    if (gPrStanje[playerid] == PR_RAME)
    {
        if (listitem == 0)
        {
            PrRadioMakni(playerid);
            PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s sprema radio.", GetRPIme(playerid), "", 1);
            return 1;
        }
        if (listitem == 1) return PrRadioTlo(playerid);
        return 1;
    }
    if (gPrStanje[playerid] == PR_TLO) return listitem == 0 ? PrRadioUzmi(playerid) : 1;
    switch (listitem)
    {
        case 0: return PrRadioRame(playerid);
        case 1: return PrRadioTlo(playerid);
        case 2: return PrikaziDialog(playerid, DLG_INVENTAR_DAJ, DIALOG_STYLE_INPUT, T(playerid, "Daj igracu"), T(playerid, "Unesite: [id/ime] [kolicina]\nIgrac mora biti blizu vas."), T(playerid, "Daj"), T(playerid, "Natrag"));
        case 3: return PrikaziDialog(playerid, DLG_INVENTAR_BACI, DIALOG_STYLE_INPUT, T(playerid, "Baci"), T(playerid, "Unesite kolicinu koju bacate:"), T(playerid, "Baci"), T(playerid, "Natrag"));
    }
    return 1;
}
