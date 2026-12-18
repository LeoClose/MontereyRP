#define DLG:%0(%1)          Dlg_%0(%1)
#define TD_MAX              256
#define TD_BOX_X            2.0
#define TD_BOX_Y            2.58
#define TD_BOX_H            5.16
#define TD_BOX_K            8.55
#define TD_BOX_MIN_W        4.5
#define TD_BOX_MIN_H        6.0

native bool:TdNativUnisti(playerid, PlayerText:textid) = PlayerTextDrawDestroy;
native bool:TdNativPokazi(playerid, PlayerText:textid) = PlayerTextDrawShow;
native bool:TdNativSakrij(playerid, PlayerText:textid) = PlayerTextDrawHide;
native bool:TdNativTekst(playerid, PlayerText:textid, const format[], OPEN_MP_TAGS:...) = PlayerTextDrawSetString;
native bool:TdNativLetterSize(playerid, PlayerText:textid, Float:width, Float:height) = PlayerTextDrawLetterSize;
native bool:TdNativTextSize(playerid, PlayerText:textid, Float:width, Float:height) = PlayerTextDrawTextSize;
native bool:TdNativAlignment(playerid, PlayerText:textid, TEXT_DRAW_ALIGN:alignment) = PlayerTextDrawAlignment;
native bool:TdNativColour(playerid, PlayerText:textid, textColour) = PlayerTextDrawColor;
native bool:TdNativUseBox(playerid, PlayerText:textid, bool:boxEnabled) = PlayerTextDrawUseBox;
native bool:TdNativBoxColour(playerid, PlayerText:textid, boxColour) = PlayerTextDrawBoxColor;
native bool:TdNativSetShadow(playerid, PlayerText:textid, shadowSize) = PlayerTextDrawSetShadow;
native bool:TdNativSetOutline(playerid, PlayerText:textid, outlineSize) = PlayerTextDrawSetOutline;
native bool:TdNativBackgroundColour(playerid, PlayerText:textid, backgroundColour) = PlayerTextDrawBackgroundColor;
native bool:TdNativFont(playerid, PlayerText:textid, TEXT_DRAW_FONT:font) = PlayerTextDrawFont;
native bool:TdNativSetProportional(playerid, PlayerText:textid, bool:proportional) = PlayerTextDrawSetProportional;
native bool:TdNativSetSelectable(playerid, PlayerText:textid, bool:selectable) = PlayerTextDrawSetSelectable;
native bool:TdNativSetPreviewModel(playerid, PlayerText:textid, model) = PlayerTextDrawSetPreviewModel;
native bool:TdNativSetPreviewRot(playerid, PlayerText:textid, Float:rotX, Float:rotY, Float:rotZ, Float:zoom = 1.0) = PlayerTextDrawSetPreviewRot;
native bool:TdNativSetPreviewVehCol(playerid, PlayerText:textid, colour1, colour2) = PlayerTextDrawSetPreviewVehCol;
native bool:TdNativSetPos(playerid, PlayerText:textid, Float:x, Float:y) = PlayerTextDrawSetPos;

static gTdHash[MAX_PLAYERS][TD_MAX], gTdVidi[MAX_PLAYERS][TD_MAX / 32], gTdPrljav[MAX_PLAYERS][TD_MAX / 32];

stock TdConnect(playerid)
{
    for (new i = 0; i < TD_MAX; i++) gTdHash[playerid][i] = 0;
    for (new i = 0; i < TD_MAX / 32; i++) gTdVidi[playerid][i] = gTdPrljav[playerid][i] = 0;
}

static TdOznaci(playerid, PlayerText:td)
{
    new i = _:td;
    if (playerid >= 0 && playerid < MAX_PLAYERS && i >= 0 && i < TD_MAX) gTdPrljav[playerid][i >>> 5] |= 1 << (i & 31);
}

stock bool:TdUnisti(playerid, PlayerText:td)
{
    new i = _:td;
    if (playerid >= 0 && playerid < MAX_PLAYERS && i >= 0 && i < TD_MAX)
    {
        gTdHash[playerid][i] = 0;
        gTdVidi[playerid][i >>> 5] &= ~(1 << (i & 31));
        gTdPrljav[playerid][i >>> 5] &= ~(1 << (i & 31));
    }
    return TdNativUnisti(playerid, td);
}

stock bool:TdPokazi(playerid, PlayerText:td)
{
    new i = _:td;
    if (playerid >= 0 && playerid < MAX_PLAYERS && i >= 0 && i < TD_MAX)
    {
        new bit = 1 << (i & 31);
        if ((gTdVidi[playerid][i >>> 5] & bit) && !(gTdPrljav[playerid][i >>> 5] & bit)) return true;
        gTdVidi[playerid][i >>> 5] |= bit;
        gTdPrljav[playerid][i >>> 5] &= ~bit;
    }
    return TdNativPokazi(playerid, td);
}

stock bool:TdSakrij(playerid, PlayerText:td)
{
    new i = _:td;
    if (playerid >= 0 && playerid < MAX_PLAYERS && i >= 0 && i < TD_MAX)
    {
        new bit = 1 << (i & 31);
        if (!(gTdVidi[playerid][i >>> 5] & bit)) return true;
        gTdVidi[playerid][i >>> 5] &= ~bit;
    }
    return TdNativSakrij(playerid, td);
}

stock bool:TdVidljiv(playerid, PlayerText:td)
{
    new i = _:td;
    if (playerid < 0 || playerid >= MAX_PLAYERS || i < 0 || i >= TD_MAX) return false;
    return (gTdVidi[playerid][i >>> 5] & (1 << (i & 31))) != 0;
}

stock bool:TdTekstAko(playerid, PlayerText:td, const tekst[])
{
    new i = _:td, h = 0x811C9DC5;
    for (new k = 0; tekst[k]; k++) h = (h ^ tekst[k]) * 0x01000193;
    if (!h) h = 1;
    if (playerid >= 0 && playerid < MAX_PLAYERS && i >= 0 && i < TD_MAX)
    {
        if (gTdHash[playerid][i] == h) return false;
        gTdHash[playerid][i] = h;
    }
    TdNativTekst(playerid, td, tekst);
    return true;
}

stock TdPokaziAko(playerid, PlayerText:td)
{
    if (!TdVidljiv(playerid, td)) TdPokazi(playerid, td);
}

stock bool:TdPostaviLetterSize(playerid, PlayerText:td, Float:width, Float:height)
{
    TdOznaci(playerid, td);
    return TdNativLetterSize(playerid, td, width, height);
}

stock bool:TdPostaviTextSize(playerid, PlayerText:td, Float:width, Float:height)
{
    TdOznaci(playerid, td);
    return TdNativTextSize(playerid, td, width, height);
}

stock bool:TdPostaviAlignment(playerid, PlayerText:td, TEXT_DRAW_ALIGN:alignment)
{
    TdOznaci(playerid, td);
    return TdNativAlignment(playerid, td, alignment);
}

stock bool:TdPostaviColour(playerid, PlayerText:td, textColour)
{
    TdOznaci(playerid, td);
    return TdNativColour(playerid, td, textColour);
}

stock bool:TdPostaviUseBox(playerid, PlayerText:td, bool:boxEnabled)
{
    TdOznaci(playerid, td);
    return TdNativUseBox(playerid, td, boxEnabled);
}

stock bool:TdPostaviBoxColour(playerid, PlayerText:td, boxColour)
{
    TdOznaci(playerid, td);
    return TdNativBoxColour(playerid, td, boxColour);
}

stock bool:TdPostaviSetShadow(playerid, PlayerText:td, shadowSize)
{
    TdOznaci(playerid, td);
    return TdNativSetShadow(playerid, td, shadowSize);
}

stock bool:TdPostaviSetOutline(playerid, PlayerText:td, outlineSize)
{
    TdOznaci(playerid, td);
    return TdNativSetOutline(playerid, td, outlineSize);
}

stock bool:TdPostaviBackgroundColour(playerid, PlayerText:td, backgroundColour)
{
    TdOznaci(playerid, td);
    return TdNativBackgroundColour(playerid, td, backgroundColour);
}

stock bool:TdPostaviFont(playerid, PlayerText:td, TEXT_DRAW_FONT:font)
{
    TdOznaci(playerid, td);
    return TdNativFont(playerid, td, font);
}

stock bool:TdPostaviSetProportional(playerid, PlayerText:td, bool:proportional)
{
    TdOznaci(playerid, td);
    return TdNativSetProportional(playerid, td, proportional);
}

stock bool:TdPostaviSetSelectable(playerid, PlayerText:td, bool:selectable)
{
    TdOznaci(playerid, td);
    return TdNativSetSelectable(playerid, td, selectable);
}

stock bool:TdPostaviSetPreviewModel(playerid, PlayerText:td, model)
{
    TdOznaci(playerid, td);
    return TdNativSetPreviewModel(playerid, td, model);
}

stock bool:TdPostaviSetPreviewRot(playerid, PlayerText:td, Float:rotX, Float:rotY, Float:rotZ, Float:zoom = 1.0)
{
    TdOznaci(playerid, td);
    return TdNativSetPreviewRot(playerid, td, rotX, rotY, rotZ, zoom);
}

stock bool:TdPostaviSetPreviewVehCol(playerid, PlayerText:td, colour1, colour2)
{
    TdOznaci(playerid, td);
    return TdNativSetPreviewVehCol(playerid, td, colour1, colour2);
}

stock bool:TdPostaviSetPos(playerid, PlayerText:td, Float:x, Float:y)
{
    TdOznaci(playerid, td);
    return TdNativSetPos(playerid, td, x, y);
}

#define PRIKACEN_DOMET      100.0

native PrikaciNativ(objectid, vehicleid, Float:offsetx, Float:offsety, Float:offsetz, Float:rx, Float:ry, Float:rz) = Objekt_NaVozilo;

stock PrikaciNaVozilo(objectid, vehicleid, Float:offsetx, Float:offsety, Float:offsetz, Float:rx, Float:ry, Float:rz)
{
    if (Objekt_Domet(objectid) > PRIKACEN_DOMET) Objekt_PostaviDomet(objectid, PRIKACEN_DOMET);
    return PrikaciNativ(objectid, vehicleid, offsetx, offsety, offsetz, rx, ry, rz);
}

#define Objekt_NaVozilo PrikaciNaVozilo
#define PlayerTextDrawDestroy TdUnisti
#define PlayerTextDrawShow TdPokazi
#define PlayerTextDrawHide TdSakrij
#define PlayerTextDrawLetterSize TdPostaviLetterSize
#define PlayerTextDrawTextSize TdPostaviTextSize
#define PlayerTextDrawAlignment TdPostaviAlignment
#define PlayerTextDrawColour TdPostaviColour
#define PlayerTextDrawUseBox TdPostaviUseBox
#define PlayerTextDrawBoxColour TdPostaviBoxColour
#define PlayerTextDrawSetShadow TdPostaviSetShadow
#define PlayerTextDrawSetOutline TdPostaviSetOutline
#define PlayerTextDrawBackgroundColour TdPostaviBackgroundColour
#define PlayerTextDrawFont TdPostaviFont
#define PlayerTextDrawSetProportional TdPostaviSetProportional
#define PlayerTextDrawSetSelectable TdPostaviSetSelectable
#define PlayerTextDrawSetPreviewModel TdPostaviSetPreviewModel
#define PlayerTextDrawSetPreviewRot TdPostaviSetPreviewRot
#define PlayerTextDrawSetPreviewVehCol TdPostaviSetPreviewVehCol
#define PlayerTextDrawSetPos TdPostaviSetPos

enum
{
    DLG_NONE, DLG_SETTINGS, DLG_SETTINGS_SPAWN, DLG_SETTINGS_KUCE, DLG_SETTINGS_STARA, DLG_SETTINGS_NOVA, DLG_RENT_VOZILO, DLG_RENT_VRIJEME, DLG_APANEL_ZGRADA_TIP, DLG_APANEL_ZGRADA_HODNIK, DLG_APANEL_STAN_CIJENA, DLG_APANEL_STAN_INT,
    DLG_REGISTRACIJA, DLG_PRIJAVA,
    DLG_JEZIK,
    DLG_ORG_POZIV, DLG_ORG_ZADUZENJA, DLG_ORG_PANEL, DLG_ORG_CLAN, DLG_ORG_POZIV_UNOS,
    DLG_ORG_RANK_UNOS, DLG_ORG_IZBACI, DLG_ORG_NAPUSTI,
    DLG_INVENTAR, DLG_INVENTAR_PREDMET, DLG_INVENTAR_DAJ, DLG_INVENTAR_BACI,
    DLG_TERITORIJ, DLG_TER_DROGA, DLG_TER_CIJENA, DLG_TER_ORUZJE, DLG_TER_MUNICIJA, DLG_TER_ORG,
    DLG_APANEL_KAT, DLG_APANEL, DLG_APANEL_ORGOVI, DLG_APANEL_TIP_ORG, DLG_APANEL_ORG, DLG_APANEL_BRISANJE_ORG, DLG_APANEL_UNOS,
    DLG_APANEL_TER, DLG_APANEL_TER_MENI, DLG_APANEL_BRISANJE_TER, DLG_SLUCAJ, DLG_ANIM, DLG_APANEL_TAKSI, DLG_APANEL_TAKSI_BRISI, DLG_APANEL_KAMION, DLG_APANEL_KAMION_BRISI, DLG_APANEL_KURVA, DLG_APANEL_KURVA_BRISI, DLG_ORMAR, DLG_GEPEK, DLG_GEPEK_STAVI, DLG_GEPEK_KOLICINA, DLG_APANEL_HQ, DLG_APANEL_HQ_UNOS, DLG_APANEL_PUMPA, DLG_APANEL_PUMPA_BRISI,
    DLG_GORIVO, DLG_APANEL_TRGOVINA, DLG_APANEL_TRGOVINA_MENI,
    DLG_SALON_KUPI, DLG_APANEL_SALON, DLG_APANEL_SALON_MENI, DLG_APANEL_SALON_DODAJ, DLG_APANEL_SALON_UKLONI,
    DLG_OPSTINA, DLG_OPSTINA_KAZNE, DLG_OPSTINA_IME, DLG_OPSTINA_VOZILA, DLG_OPSTINA_PRODAJA, DLG_OPSTINA_PONUDA, DLG_APANEL_OPSTINA, DLG_APANEL_OPSTINA_INT, DLG_APANEL_OPSTINA_UNOS,
    DLG_APANEL_PIJACA, DLG_MEHANICAR, DLG_TAKSI_POZIV, DLG_APANEL_ORUZARNICA, DLG_APANEL_ORUZARNICA_INT, DLG_APANEL_ORUZARNICA_MENI, DLG_APANEL_ODJECA, DLG_APANEL_ODJECA_MENI, DLG_APANEL_ODJECA_KATALOG, DLG_APANEL_ODJECA_UNOS, DLG_APANEL_ORUZARNICA_KATALOG, DLG_APANEL_ORUZARNICA_UNOS, DLG_KUCA, DLG_APANEL_KUCA, DLG_APANEL_KUCA_VLASNIK, DLG_APANEL_KUCA_CIJENA, DLG_APANEL_KUCA_BRISI, DLG_KUCA_IZLAZ, DLG_KUCA_PREUREDI, DLG_KUCA_NAJAM, DLG_KUCA_NAJMI, DLG_OPSTINA_KUCA, DLG_OPSTINA_KUCA_POTVRDA, DLG_MDT_OSOBA, DLG_MDT_VOZILO, DLG_MDT_POTJERNICA, DLG_BANKA, DLG_BANKA_UNOS, DLG_BANKA_INFO, DLG_PC_UNOS, DLG_KAMP, DLG_TIKETI, DLG_TIKET, DLG_KAMP_KUPI, DLG_KAMP_PRODAJ, DLG_APANEL_KAMP, DLG_ZLATARA, DLG_ZLATARA_KUPI, DLG_ZLATARA_PRODAJ, DLG_ZLATARA_ZLATO, DLG_APANEL_ZLATARA, DLG_APANEL_ZLATARA_MENI, DLG_APANEL_BANKA, DLG_APANEL_BANKA_INT, DLG_APANEL_BANKA_MENI, DLG_APANEL_TUNING, DLG_APANEL_TUNING_BRISI, DLG_GARAZA_KUPI, DLG_GARAZA_MENI, DLG_GARAZA_PRODAJ, DLG_APANEL_GARAZA, DLG_APANEL_GARAZA_MENI, DLG_APANEL_GARAZA_CIJENA, DLG_APANEL_GARAZA_BRISI, DLG_VOZILO_MENI, DLG_BOLNICA, DLG_TUNING_NATPIS, DLG_NAMJESTAJ, DLG_NAMJESTAJ_OPCIJE, DLG_NAMJESTAJ_PRODAJ, DLG_APANEL_NAMJESTAJ, DLG_APANEL_NAMJESTAJ_INT, DLG_APANEL_NAMJESTAJ_MENI, DLG_APANEL_NAMJESTAJ_KATALOG, DLG_APANEL_NAMJESTAJ_UNOS,
    DLG_APANEL_KAZINO, DLG_APANEL_KAZINO_BRISI, DLG_APANEL_KAZINO_TIP, DLG_KAZINO_BLAGAJNA, DLG_KAZINO_BLAGAJNA_UNOS, DLG_STATS, DLG_LOKACIJE, DLG_LOKACIJE_LISTA, DLG_OPSTINA_POSAO, DLG_KAFIC, DLG_APANEL_KAFIC, DLG_APANEL_BILIJAR, DLG_APANEL_KOS, DLG_APANEL_ARKADA,
    DLG_APANEL_PIKADO, DLG_APANEL_KUGLANJE, DLG_APANEL_AC, DLG_APANEL_AC_LOG,
    DLG_BILJKA, DLG_DOBAVLJAC, DLG_LAB, DLG_NARUDZBA, DLG_NARUDZBA_KOL, DLG_APANEL_DROGA, DLG_SEF, DLG_SEF_STAVI, DLG_SEF_KOL, DLG_ORG_DNEVNIK, DLG_OKLADA,
    DLG_STAND, DLG_STAND_KUPI, DLG_STAND_IME, DLG_STAND_ROBA, DLG_STAND_HRANA, DLG_APANEL_STAND, DLG_APANEL_STAND_MODEL, DLG_APANEL_STAND_MENI,
    DLG_FIRMA, DLG_FIRMA_KUPI, DLG_APANEL_BANKA_SALTER, DLG_PLJACKA_POSTAVKE, DLG_PLJACKA_POSTAVKA, DLG_PLJACKA_POMOC, DLG_NPC_GUSTOCA, DLG_NPC_GUSTOCA_UNOS, DLG_APANEL_RIBAR, DLG_APANEL_RESTORAN, DLG_APANEL_RESTORAN_VRSTA, DLG_APANEL_SKLADISTE, DLG_APANEL_REPO, DLG_APANEL_PROVALA, DLG_APANEL_PRIJEVOZ, DLG_APANEL_VRTLAR, DLG_APANEL_SMETLAR, DLG_APANEL_JAMCEVINA, DLG_APANEL_ZATVOR, DLG_PD_SALTER, DLG_PD_ZAPLJENA, DLG_VOZILO_RADIO, DLG_PRIJENOSNI_RADIO, DLG_SAH_CHAT, DLG_AHELP
}

static gDlg[MAX_PLAYERS];

forward bool:DlgUMeni(dialogid, DIALOG_STYLE:style, const info[]);
forward bool:UnosOtvori(playerid, dialogid, const naslov[], const info[], const gumb1[], const gumb2[], bool:lozinka = false);
forward bool:DlgAdmin(dialogid);
forward bool:UnosChat(playerid, const text[]);
forward bool:UnosKey(playerid, KEY:newkeys, KEY:oldkeys);
forward bool:UnosPluginIma(playerid);
forward bool:UnosUgradjen(playerid);
forward bool:MobitelPluginUnos(playerid);
forward bool:MobitelPluginTipka(playerid, tip, znak);
forward bool:PrRadioNaRamenu(playerid);
forward bool:CigaretaKey(playerid, KEY:newkeys, KEY:oldkeys);
forward bool:Prekrsaj(playerid);
forward bool:BolnicaUlaz(playerid);
forward bool:ZatvorUlaz(playerid);
forward bool:PapucaTocka(v, &Float:x, &Float:y, &Float:z);
forward bool:MehanicarPapuca(v);

PrikaziDialog(playerid, dialogid, DIALOG_STYLE:style, const caption[], const info[], const button1[], const button2[] = "")
{
    gDlg[playerid] = dialogid;
    if (MeniDlgAktivan(playerid)) MeniDlgZatvori(playerid);
    new PLAYER_STATE:st = GetPlayerState(playerid);
    if ((st == PLAYER_STATE_ONFOOT || st == PLAYER_STATE_DRIVER || st == PLAYER_STATE_PASSENGER) && DlgUMeni(dialogid, style, info))
    {
        UnosSakrij(playerid);
        return MeniDlgOtvori(playerid, dialogid, style, caption, info, button2, button1);
    }
    UnosSakrij(playerid);
    if (style == DIALOG_STYLE_INPUT && !DlgAdmin(dialogid) && UnosOtvori(playerid, dialogid, caption, info, button1, button2)) return 1;
    if (style == DIALOG_STYLE_PASSWORD && UnosPluginIma(playerid) && UnosOtvori(playerid, dialogid, caption, info, button1, button2, true)) return 1;
    return ShowPlayerDialog(playerid, dialogid, style, caption, info, button1, button2);
}

bool:DlgAdmin(dialogid)
{
    switch (dialogid)
    {
        case DLG_APANEL_ZGRADA_TIP, DLG_APANEL_ZGRADA_HODNIK, DLG_APANEL_STAN_CIJENA, DLG_APANEL_STAN_INT, DLG_APANEL_KAT, DLG_APANEL, DLG_APANEL_ORGOVI, DLG_APANEL_TIP_ORG, DLG_APANEL_ORG, DLG_APANEL_BRISANJE_ORG, DLG_APANEL_UNOS, DLG_APANEL_TER, DLG_APANEL_TER_MENI, DLG_APANEL_BRISANJE_TER, DLG_APANEL_TAKSI, DLG_APANEL_TAKSI_BRISI, DLG_APANEL_KAMION, DLG_APANEL_KAMION_BRISI, DLG_APANEL_KURVA, DLG_APANEL_KURVA_BRISI, DLG_APANEL_HQ, DLG_APANEL_HQ_UNOS, DLG_APANEL_PUMPA, DLG_APANEL_PUMPA_BRISI, DLG_APANEL_TRGOVINA, DLG_APANEL_TRGOVINA_MENI, DLG_APANEL_SALON, DLG_APANEL_SALON_MENI, DLG_APANEL_SALON_DODAJ, DLG_APANEL_SALON_UKLONI, DLG_APANEL_OPSTINA, DLG_APANEL_OPSTINA_INT, DLG_APANEL_OPSTINA_UNOS, DLG_APANEL_PIJACA, DLG_APANEL_ORUZARNICA, DLG_APANEL_ORUZARNICA_INT, DLG_APANEL_ORUZARNICA_MENI, DLG_APANEL_ODJECA, DLG_APANEL_ODJECA_MENI, DLG_APANEL_ODJECA_KATALOG, DLG_APANEL_ODJECA_UNOS, DLG_APANEL_ORUZARNICA_KATALOG, DLG_APANEL_ORUZARNICA_UNOS, DLG_APANEL_KUCA, DLG_APANEL_KUCA_VLASNIK, DLG_APANEL_KUCA_CIJENA, DLG_APANEL_KUCA_BRISI, DLG_APANEL_KAMP, DLG_APANEL_ZLATARA, DLG_APANEL_ZLATARA_MENI, DLG_APANEL_BANKA, DLG_APANEL_BANKA_INT, DLG_APANEL_BANKA_MENI, DLG_APANEL_TUNING, DLG_APANEL_TUNING_BRISI, DLG_APANEL_GARAZA, DLG_APANEL_GARAZA_MENI, DLG_APANEL_GARAZA_CIJENA, DLG_APANEL_GARAZA_BRISI, DLG_APANEL_NAMJESTAJ, DLG_APANEL_NAMJESTAJ_INT, DLG_APANEL_NAMJESTAJ_MENI, DLG_APANEL_NAMJESTAJ_KATALOG, DLG_APANEL_NAMJESTAJ_UNOS, DLG_APANEL_KAZINO, DLG_APANEL_KAZINO_BRISI, DLG_APANEL_KAZINO_TIP, DLG_APANEL_KAFIC, DLG_APANEL_BILIJAR, DLG_APANEL_KOS, DLG_APANEL_ARKADA, DLG_APANEL_PIKADO, DLG_APANEL_KUGLANJE, DLG_APANEL_AC, DLG_APANEL_AC_LOG, DLG_APANEL_DROGA, DLG_APANEL_STAND, DLG_APANEL_STAND_MODEL, DLG_APANEL_STAND_MENI, DLG_APANEL_BANKA_SALTER, DLG_NPC_GUSTOCA, DLG_NPC_GUSTOCA_UNOS, DLG_APANEL_RIBAR, DLG_APANEL_RESTORAN, DLG_APANEL_RESTORAN_VRSTA, DLG_APANEL_SKLADISTE, DLG_APANEL_REPO, DLG_APANEL_PROVALA, DLG_APANEL_PRIJEVOZ, DLG_APANEL_VRTLAR, DLG_APANEL_SMETLAR, DLG_APANEL_JAMCEVINA, DLG_APANEL_ZATVOR, DLG_PLJACKA_POMOC, DLG_AHELP: return true;
    }
    return false;
}

AktivniDialog(playerid)
{
    return gDlg[playerid];
}

bool:DodajStupac(list[], &len, const row[], size = sizeof (list))
{
    new rowlen = strlen(row);
    if (len + rowlen + 2 > size) return false;
    strcat(list[len], row, size - len);
    len += rowlen;
    list[len++] = '\n';
    list[len] = EOS;
    return true;
}

DialogConnect(playerid)
{
    gDlg[playerid] = DLG_NONE;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    AfkAktivan(playerid);
    UnosSakrij(playerid);
    if (dialogid != gDlg[playerid]) return 1;
    gDlg[playerid] = DLG_NONE;
    switch (dialogid)
    {
        case DLG_SETTINGS:              return Dlg_settings(playerid, response, listitem);
        case DLG_SETTINGS_SPAWN:        return Dlg_settings_spawn(playerid, response, listitem);
        case DLG_SETTINGS_KUCE:         return Dlg_settings_kuce(playerid, response, listitem);
        case DLG_SETTINGS_STARA:        return Dlg_settings_stara(playerid, response, inputtext);
        case DLG_SETTINGS_NOVA:         return Dlg_settings_nova(playerid, response, inputtext);
        case DLG_RENT_VOZILO:           return Dlg_rent_vozilo(playerid, response, listitem);
        case DLG_RENT_VRIJEME:          return Dlg_rent_vrijeme(playerid, response, listitem);
        case DLG_APANEL_ZGRADA_TIP:     return Dlg_apanel_zgrada_tip(playerid, response, listitem);
        case DLG_APANEL_ZGRADA_HODNIK:  return Dlg_apanel_zgrada_hodnik(playerid, response, listitem);
        case DLG_APANEL_STAN_CIJENA:    return Dlg_apanel_stan_cijena(playerid, response, inputtext);
        case DLG_APANEL_STAN_INT:       return Dlg_apanel_stan_int(playerid, response, listitem);
        case DLG_STATS:                 return Dlg_stats(playerid, response);
        case DLG_OPSTINA_POSAO:         return Dlg_opstina_posao(playerid, response, listitem);
        case DLG_KAFIC:                 return Dlg_kafic(playerid, response, listitem);
        case DLG_APANEL_KAFIC:          return Dlg_apanel_kafic(playerid, response, listitem);
        case DLG_APANEL_BILIJAR:        return Dlg_apanel_bilijar(playerid, response, listitem);
        case DLG_APANEL_KOS:            return Dlg_apanel_kos(playerid, response, listitem);
        case DLG_APANEL_ARKADA:         return Dlg_apanel_arkada(playerid, response, listitem);
        case DLG_APANEL_PIKADO:         return Dlg_apanel_pikado(playerid, response, listitem);
        case DLG_APANEL_KUGLANJE:       return Dlg_apanel_kuglanje(playerid, response, listitem);
        case DLG_APANEL_AC:             return Dlg_apanel_ac(playerid, response, listitem);
        case DLG_APANEL_AC_LOG:         return Dlg_apanel_ac_log(playerid, response, listitem);
        case DLG_BILJKA:                return Dlg_biljka(playerid, response, listitem);
        case DLG_DOBAVLJAC:             return Dlg_dobavljac(playerid, response, listitem);
        case DLG_LAB:                   return Dlg_lab(playerid, response, listitem);
        case DLG_NARUDZBA:              return Dlg_narudzba(playerid, response, listitem);
        case DLG_NARUDZBA_KOL:          return Dlg_narudzba_kol(playerid, response, inputtext);
        case DLG_APANEL_DROGA:          return Dlg_apanel_droga(playerid, response, listitem);
        case DLG_SEF:                   return Dlg_sef(playerid, response, listitem);
        case DLG_SEF_STAVI:             return Dlg_sef_stavi(playerid, response, listitem);
        case DLG_SEF_KOL:               return Dlg_sef_kol(playerid, response, inputtext);
        case DLG_ORG_DNEVNIK:           return Dlg_org_dnevnik(playerid, response);
        case DLG_OKLADA:                return Dlg_oklada(playerid, response);
        case DLG_LOKACIJE:              return Dlg_lokacije(playerid, response, listitem);
        case DLG_LOKACIJE_LISTA:        return Dlg_lokacije_lista(playerid, response, listitem);
        case DLG_REGISTRACIJA:          return Dlg_registracija(playerid, response, inputtext);
        case DLG_PRIJAVA:             return Dlg_prijava(playerid, response, inputtext);
        case DLG_JEZIK:          return Dlg_jezik(playerid, response, listitem);
        case DLG_ORG_POZIV:        return Dlg_org_poziv(playerid, response);
        case DLG_ORG_ZADUZENJA:         return Dlg_org_zaduzenja(playerid, response, listitem);
        case DLG_ORG_PANEL:         return Dlg_org_panel(playerid, response, listitem);
        case DLG_ORG_CLAN:        return Dlg_org_clan(playerid, response, listitem);
        case DLG_ORG_POZIV_UNOS:  return Dlg_org_poziv_unos(playerid, response, inputtext);
        case DLG_ORG_RANK_UNOS:    return Dlg_org_rank_unos(playerid, response, inputtext);
        case DLG_ORG_IZBACI:          return Dlg_org_izbaci(playerid, response);
        case DLG_ORG_NAPUSTI:         return Dlg_org_napusti(playerid, response);
        case DLG_INVENTAR:               return Dlg_inventar(playerid, response, listitem);
        case DLG_INVENTAR_PREDMET:          return Dlg_inventar_predmet(playerid, response, listitem);
        case DLG_INVENTAR_DAJ:          return Dlg_inventar_daj(playerid, response, inputtext);
        case DLG_INVENTAR_BACI:          return Dlg_inventar_baci(playerid, response, inputtext);
        case DLG_TERITORIJ:         return Dlg_teritorij(playerid, response, listitem);
        case DLG_TER_ORG:           return Dlg_ter_org(playerid, response, listitem);
        case DLG_TER_DROGA:         return Dlg_ter_droga(playerid, response, inputtext);
        case DLG_TER_CIJENA:        return Dlg_ter_cijena(playerid, response, inputtext);
        case DLG_TER_ORUZJE:        return Dlg_ter_oruzje(playerid, response, listitem);
        case DLG_TER_MUNICIJA:      return Dlg_ter_municija(playerid, response, inputtext);
        case DLG_APANEL_KAT:        return Dlg_apanel_kat(playerid, response, listitem);
        case DLG_APANEL:            return Dlg_apanel(playerid, response, listitem);
        case DLG_APANEL_ORGOVI:       return Dlg_apanel_orgovi(playerid, response, listitem);
        case DLG_APANEL_TIP_ORG:    return Dlg_apanel_tip_org(playerid, response, listitem);
        case DLG_APANEL_ORG:        return Dlg_apanel_org(playerid, response, listitem);
        case DLG_APANEL_BRISANJE_ORG:  return Dlg_apanel_brisanje_org(playerid, response);
        case DLG_APANEL_UNOS:      return Dlg_apanel_unos(playerid, response, inputtext);
        case DLG_APANEL_TER:        return Dlg_apanel_ter(playerid, response, listitem);
        case DLG_APANEL_TER_MENI:   return Dlg_apanel_ter_meni(playerid, response, listitem);
        case DLG_APANEL_BRISANJE_TER: return Dlg_apanel_brisanje_ter(playerid, response);
        case DLG_SLUCAJ:             return Dlg_slucaj(playerid, response);
        case DLG_ANIM:              return Dlg_anim(playerid, response, listitem);
        case DLG_APANEL_TAKSI:      return Dlg_apanel_taksi(playerid, response, listitem);
        case DLG_APANEL_TAKSI_BRISI: return Dlg_apanel_taksi_brisi(playerid, response);
        case DLG_APANEL_KAMION:     return Dlg_apanel_kamion(playerid, response, listitem);
        case DLG_APANEL_KAMION_BRISI: return Dlg_apanel_kamion_brisi(playerid, response);
        case DLG_NPC_GUSTOCA:       return Dlg_npc_gustoca(playerid, response, listitem);
        case DLG_NPC_GUSTOCA_UNOS:  return Dlg_npc_gustoca_unos(playerid, response, inputtext);
        case DLG_APANEL_RIBAR:      return Dlg_apanel_ribar(playerid, response, listitem);
        case DLG_APANEL_SKLADISTE:  return Dlg_apanel_skladiste(playerid, response, listitem);
        case DLG_APANEL_REPO:       return Dlg_apanel_repo(playerid, response, listitem);
        case DLG_APANEL_VRTLAR:     return Dlg_apanel_vrtlar(playerid, response, listitem);
        case DLG_APANEL_SMETLAR:    return Dlg_apanel_smetlar(playerid, response, listitem);
        case DLG_APANEL_JAMCEVINA:  return Dlg_apanel_jamcevina(playerid, response, listitem);
        case DLG_APANEL_ZATVOR:     return Dlg_apanel_zatvor(playerid, response, listitem);
        case DLG_PD_SALTER:         return Dlg_pd_salter(playerid, response, listitem);
        case DLG_PD_ZAPLJENA:       return Dlg_pd_zapljena(playerid, response, listitem);
        case DLG_VOZILO_RADIO:      return Dlg_vozilo_radio(playerid, response, listitem);
        case DLG_PRIJENOSNI_RADIO:  return Dlg_prijenosni_radio(playerid, response, listitem);
        case DLG_APANEL_PROVALA:    return Dlg_apanel_provala(playerid, response, listitem);
        case DLG_APANEL_PRIJEVOZ:   return Dlg_apanel_prijevoz(playerid, response, listitem);
        case DLG_APANEL_RESTORAN:   return Dlg_apanel_restoran(playerid, response, listitem);
        case DLG_APANEL_RESTORAN_VRSTA: return Dlg_apanel_restoran_vrsta(playerid, response, listitem);
        case DLG_ORMAR:             return Dlg_ormar(playerid, response, listitem);
        case DLG_GEPEK:             return Dlg_gepek(playerid, response, listitem);
        case DLG_GEPEK_STAVI:       return Dlg_gepek_stavi(playerid, response, listitem);
        case DLG_GEPEK_KOLICINA:    return Dlg_gepek_kolicina(playerid, response, inputtext);
        case DLG_APANEL_HQ:         return Dlg_apanel_hq(playerid, response, listitem);
        case DLG_APANEL_HQ_UNOS:    return Dlg_apanel_hq_unos(playerid, response, inputtext);
        case DLG_APANEL_PUMPA:      return Dlg_apanel_pumpa(playerid, response, listitem);
        case DLG_APANEL_PUMPA_BRISI: return Dlg_apanel_pumpa_brisi(playerid, response);
        case DLG_GORIVO:            return Dlg_gorivo(playerid, response, inputtext);
        case DLG_APANEL_TRGOVINA:   return Dlg_apanel_trgovina(playerid, response, listitem);
        case DLG_APANEL_TRGOVINA_MENI: return Dlg_apanel_trgovina_meni(playerid, response, listitem);
        case DLG_APANEL_KURVA:      return Dlg_apanel_kurve(playerid, response, listitem);
        case DLG_APANEL_KURVA_BRISI: return Dlg_apanel_kurve_brisi(playerid, response);
        case DLG_SALON_KUPI:        return Dlg_salon_kupi(playerid, response);
        case DLG_APANEL_SALON:      return Dlg_apanel_salon(playerid, response, listitem);
        case DLG_APANEL_SALON_MENI: return Dlg_apanel_salon_meni(playerid, response, listitem);
        case DLG_APANEL_SALON_DODAJ: return Dlg_apanel_salon_dodaj(playerid, response, inputtext);
        case DLG_APANEL_SALON_UKLONI: return Dlg_apanel_salon_ukloni(playerid, response, listitem);
        case DLG_OPSTINA:           return Dlg_opstina(playerid, response, listitem);
        case DLG_OPSTINA_KAZNE:     return Dlg_opstina_kazne(playerid, response, listitem);
        case DLG_OPSTINA_IME:       return Dlg_opstina_ime(playerid, response, inputtext);
        case DLG_OPSTINA_VOZILA:    return Dlg_opstina_vozila(playerid, response, listitem);
        case DLG_OPSTINA_PRODAJA:   return Dlg_opstina_prodaja(playerid, response, inputtext);
        case DLG_OPSTINA_PONUDA:    return Dlg_opstina_ponuda(playerid, response);
        case DLG_APANEL_OPSTINA:    return Dlg_apanel_opstina(playerid, response, listitem);
        case DLG_APANEL_OPSTINA_INT: return Dlg_apanel_opstina_int(playerid, response, listitem);
        case DLG_APANEL_OPSTINA_UNOS: return Dlg_apanel_opstina_unos(playerid, response, inputtext);
        case DLG_APANEL_PIJACA:     return Dlg_apanel_pijaca(playerid, response, listitem);
        case DLG_MEHANICAR:         return Dlg_mehanicar(playerid, response, listitem);
        case DLG_TAKSI_POZIV:       return Dlg_taksi_poziv(playerid, response);
        case DLG_APANEL_ORUZARNICA: return Dlg_apanel_oruzarnica(playerid, response, listitem);
        case DLG_APANEL_ORUZARNICA_INT: return Dlg_apanel_oruzarnica_int(playerid, response, listitem);
        case DLG_APANEL_ORUZARNICA_MENI: return Dlg_apanel_oruzarnica_meni(playerid, response, listitem);
        case DLG_APANEL_ODJECA:     return Dlg_apanel_odjeca(playerid, response, listitem);
        case DLG_APANEL_ODJECA_MENI: return Dlg_apanel_odjeca_meni(playerid, response, listitem);
        case DLG_APANEL_ODJECA_KATALOG: return Dlg_apanel_odjeca_katalog(playerid, response, listitem);
        case DLG_APANEL_ODJECA_UNOS: return Dlg_apanel_odjeca_unos(playerid, response, inputtext);
        case DLG_APANEL_ORUZARNICA_KATALOG: return Dlg_apanel_oruzarnica_katalog(playerid, response, listitem);
        case DLG_APANEL_ORUZARNICA_UNOS: return Dlg_apanel_oruzarnica_unos(playerid, response, inputtext);
        case DLG_KUCA:              return Dlg_kuca(playerid, response);
        case DLG_APANEL_KUCA:       return Dlg_apanel_kuca(playerid, response, listitem);
        case DLG_APANEL_KUCA_VLASNIK: return Dlg_apanel_kuca_vlasnik(playerid, response, inputtext);
        case DLG_APANEL_KUCA_CIJENA: return Dlg_apanel_kuca_cijena(playerid, response, inputtext);
        case DLG_APANEL_KUCA_BRISI: return Dlg_apanel_kuca_brisi(playerid, response);
        case DLG_KUCA_IZLAZ:        return Dlg_kuca_izlaz(playerid, response, listitem);
        case DLG_KUCA_PREUREDI:     return Dlg_kuca_preuredi(playerid, response, listitem);
        case DLG_KUCA_NAJAM:        return Dlg_kuca_najam(playerid, response, inputtext);
        case DLG_KUCA_NAJMI:        return Dlg_kuca_najmi(playerid, response);
        case DLG_OPSTINA_KUCA:      return Dlg_opstina_kuca(playerid, response, listitem);
        case DLG_OPSTINA_KUCA_POTVRDA: return Dlg_opstina_kuca_potvrda(playerid, response);
        case DLG_MDT_OSOBA:         return Dlg_mdt_osoba(playerid, response, inputtext);
        case DLG_MDT_VOZILO:        return Dlg_mdt_vozilo(playerid, response, inputtext);
        case DLG_MDT_POTJERNICA:    return Dlg_mdt_potjernica(playerid, response, inputtext);
        case DLG_BANKA:             return Dlg_banka(playerid, response, listitem);
        case DLG_BANKA_UNOS:        return Dlg_banka_unos(playerid, response, inputtext);
        case DLG_BANKA_INFO:        return Dlg_banka_info(playerid);
        case DLG_PC_UNOS:           return Dlg_pc_unos(playerid, response, inputtext);
        case DLG_SAH_CHAT:          return Dlg_sah_chat(playerid, response, inputtext);
        case DLG_KAMP:              return Dlg_kamp(playerid, response, listitem);
        case DLG_TIKETI:            return Dlg_tiketi(playerid, response, listitem);
        case DLG_TIKET:             return Dlg_tiket(playerid, response, inputtext);
        case DLG_KAMP_KUPI:         return Dlg_kamp_kupi(playerid, response, listitem);
        case DLG_KAMP_PRODAJ:       return Dlg_kamp_prodaj(playerid, response);
        case DLG_APANEL_KAMP:       return Dlg_apanel_kamp(playerid, response, listitem);
        case DLG_ZLATARA:           return Dlg_zlatara(playerid, response, listitem);
        case DLG_ZLATARA_KUPI:      return Dlg_zlatara_kupi(playerid, response, listitem);
        case DLG_ZLATARA_PRODAJ:    return Dlg_zlatara_prodaj(playerid, response, listitem);
        case DLG_ZLATARA_ZLATO:     return Dlg_zlatara_zlato(playerid, response, inputtext);
        case DLG_APANEL_ZLATARA:    return Dlg_apanel_zlatara(playerid, response, listitem);
        case DLG_APANEL_ZLATARA_MENI: return Dlg_apanel_zlatara_meni(playerid, response, listitem);
        case DLG_APANEL_BANKA:      return Dlg_apanel_banka(playerid, response, listitem);
        case DLG_APANEL_BANKA_INT:  return Dlg_apanel_banka_int(playerid, response, listitem);
        case DLG_APANEL_BANKA_MENI: return Dlg_apanel_banka_meni(playerid, response, listitem);
        case DLG_APANEL_BANKA_SALTER: return Dlg_apanel_banka_salter(playerid, response, listitem);
        case DLG_PLJACKA_POSTAVKE: return Dlg_pljacka_postavke(playerid, response, listitem);
        case DLG_PLJACKA_POSTAVKA: return Dlg_pljacka_postavka(playerid, response, inputtext);
        case DLG_APANEL_TUNING:     return Dlg_apanel_tuning(playerid, response, listitem);
        case DLG_APANEL_TUNING_BRISI: return Dlg_apanel_tuning_brisi(playerid, response);
        case DLG_GARAZA_KUPI:       return Dlg_garaza_kupi(playerid, response);
        case DLG_GARAZA_MENI:       return Dlg_garaza_meni(playerid, response, listitem);
        case DLG_GARAZA_PRODAJ:     return Dlg_garaza_prodaj(playerid, response);
        case DLG_APANEL_GARAZA:     return Dlg_apanel_garaza(playerid, response, listitem);
        case DLG_APANEL_GARAZA_MENI: return Dlg_apanel_garaza_meni(playerid, response, listitem);
        case DLG_APANEL_GARAZA_CIJENA: return Dlg_apanel_garaza_cijena(playerid, response, inputtext);
        case DLG_APANEL_GARAZA_BRISI: return Dlg_apanel_garaza_brisi(playerid, response);
        case DLG_VOZILO_MENI:       return Dlg_vozilo_meni(playerid, response, listitem);
        case DLG_BOLNICA:           return Dlg_bolnica(playerid, response, listitem);
        case DLG_TUNING_NATPIS:     return Dlg_tuning_natpis(playerid, response, inputtext);
        case DLG_FIRMA:             return Dlg_firma(playerid, response, listitem);
        case DLG_FIRMA_KUPI:        return Dlg_firma_kupi(playerid, response);
        case DLG_STAND:             return Dlg_stand(playerid, response, listitem);
        case DLG_STAND_KUPI:        return Dlg_stand_kupi(playerid, response);
        case DLG_STAND_IME:         return Dlg_stand_ime(playerid, response, inputtext);
        case DLG_STAND_ROBA:        return Dlg_stand_roba(playerid, response, inputtext);
        case DLG_APANEL_STAND:      return Dlg_apanel_stand(playerid, response, listitem);
        case DLG_APANEL_STAND_MODEL: return Dlg_apanel_stand_model(playerid, response, listitem);
        case DLG_APANEL_STAND_MENI: return Dlg_apanel_stand_meni(playerid, response, listitem);
        case DLG_NAMJESTAJ:         return Dlg_namjestaj(playerid, response, listitem);
        case DLG_NAMJESTAJ_OPCIJE:  return Dlg_namjestaj_opcije(playerid, response, listitem);
        case DLG_NAMJESTAJ_PRODAJ:  return Dlg_namjestaj_prodaj(playerid, response);
        case DLG_APANEL_NAMJESTAJ:  return Dlg_apanel_namjestaj(playerid, response, listitem);
        case DLG_APANEL_NAMJESTAJ_INT: return Dlg_apanel_namjestaj_int(playerid, response, listitem);
        case DLG_APANEL_NAMJESTAJ_MENI: return Dlg_apanel_namjestaj_meni(playerid, response, listitem);
        case DLG_APANEL_NAMJESTAJ_KATALOG: return Dlg_apanel_namjestaj_katalog(playerid, response, listitem);
        case DLG_APANEL_NAMJESTAJ_UNOS: return Dlg_apanel_namjestaj_unos(playerid, response, inputtext);
        case DLG_APANEL_KAZINO:     return Dlg_apanel_kazino(playerid, response, listitem);
        case DLG_APANEL_KAZINO_BRISI: return Dlg_apanel_kazino_brisi(playerid, response);
        case DLG_APANEL_KAZINO_TIP: return Dlg_apanel_kazino_tip(playerid, response, listitem);
        case DLG_KAZINO_BLAGAJNA:   return Dlg_kazino_blagajna(playerid, response, listitem);
        case DLG_KAZINO_BLAGAJNA_UNOS: return Dlg_kazino_blagajna_unos(playerid, response, inputtext);
    }
    return 1;
}

InitDialog()
{
    new l[8], n = 0;
    assert(DodajStupac(l, n, "ab") && n == 3 && !strcmp(l, "ab\n"));
    assert(DodajStupac(l, n, "cd") && n == 6 && !strcmp(l, "ab\ncd\n"));
    assert(!DodajStupac(l, n, "x") && n == 6 && !strcmp(l, "ab\ncd\n"));
}

bool:SljedeciParam(const src[], &idx, dest[], size = sizeof (dest))
{
    while (src[idx] == ' ') idx++;
    new start = idx;
    while (src[idx] > ' ' && src[idx] < 127) idx++;
    strmid(dest, src, start, idx, size);
    return idx > start;
}

bool:ProvjeriBroj(const s[])
{
    if (!s[0]) return false;
    for (new i = 0; s[i]; i++) if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

PlayerText:TdSlika(playerid, Float:x, Float:y, Float:w, Float:h, boja, const slika[] = "LD_SPAC:white")
{
    new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, slika);
    PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_SPRITE_DRAW);
    PlayerTextDrawTextSize(playerid, td, w, h);
    PlayerTextDrawColour(playerid, td, boja);
    return td;
}

PlayerText:TdKutija(playerid, Float:x, Float:y, Float:w, Float:h, boja)
{
    if (w < TD_BOX_MIN_W || h < TD_BOX_MIN_H) return TdSlika(playerid, x, y, w, h, boja);
    new PlayerText:td = CreatePlayerTextDraw(playerid, x + TD_BOX_X, y + TD_BOX_Y, "_");
    PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(playerid, td, 0.0, (h - TD_BOX_H) / TD_BOX_K);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, boja);
    PlayerTextDrawColour(playerid, td, boja);
    PlayerTextDrawTextSize(playerid, td, x + w - TD_BOX_X, h);
    PlayerTextDrawSetShadow(playerid, td, 0);
    return td;
}

TdBoja(playerid, PlayerText:td, boja)
{
    PlayerTextDrawColour(playerid, td, boja);
    PlayerTextDrawBoxColour(playerid, td, boja);
}

PlayerText:TdTekst(playerid, Float:x, Float:y, const tekst[], boja, Float:sirina, Float:visina, TEXT_DRAW_FONT:font = TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN:poravnanje = TEXT_DRAW_ALIGN_LEFT, obrub = 0)
{
    new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, tekst);
    PlayerTextDrawFont(playerid, td, font);
    PlayerTextDrawLetterSize(playerid, td, sirina, visina);
    PlayerTextDrawColour(playerid, td, boja);
    PlayerTextDrawSetShadow(playerid, td, 0);
    PlayerTextDrawSetOutline(playerid, td, obrub);
    PlayerTextDrawAlignment(playerid, td, poravnanje);
    return td;
}

#define TRAKA_GUMBA         8
#define TRAKA_W             392.0
#define TRAKA_H             14.0
#define TRAKA_GUMB_W        36.0
#define TRAKA_START         -2
#define TRAKA_JEZIK         -3
#define TRAKA_VRH           18

enum { TK_POZADINA, TK_START, TK_LOGO, TK_GUMB = TK_LOGO + 4, TK_OZNAKA = TK_GUMB + TRAKA_GUMBA, TK_JEZIK, TK_SAT, TK_DATUM, TK_BROJ }
enum { TRAKA_NISTA, TRAKA_PC, TRAKA_MDT, TRAKA_IGRA }
new PlayerText:gTraka[MAX_PLAYERS][TK_BROJ], bool:gTrakaIma[MAX_PLAYERS], gTrakaGumba[MAX_PLAYERS], gTrakaVlasnik[MAX_PLAYERS], gTrakaPodatak[MAX_PLAYERS][TRAKA_GUMBA], gTrakaBoja[MAX_PLAYERS], Float:gTrakaX[MAX_PLAYERS], Float:gTrakaY[MAX_PLAYERS];

TrakaConnect(playerid)
{
    gTrakaIma[playerid] = false;
    gTrakaVlasnik[playerid] = TRAKA_NISTA;
}

static TrakaRezerviraj(playerid, k, PlayerText:t)
{
    gTraka[playerid][k] = t;
    PlayerTextDrawSetShadow(playerid, t, 0);
    if (k == TK_OZNAKA || (k >= TK_LOGO && k < TK_GUMB))
    {
        PlayerTextDrawFont(playerid, t, TEXT_DRAW_FONT_SPRITE_DRAW);
        PlayerTextDrawSetString(playerid, t, "LD_SPAC:white");
        return;
    }
    PlayerTextDrawFont(playerid, t, TEXT_DRAW_FONT_1);
    PlayerTextDrawSetProportional(playerid, t, true);
    if (k == TK_POZADINA || k == TK_START)
    {
        PlayerTextDrawUseBox(playerid, t, true);
        if (k == TK_START) PlayerTextDrawSetSelectable(playerid, t, true);
        return;
    }
    if (k == TK_SAT || k == TK_DATUM)
    {
        PlayerTextDrawAlignment(playerid, t, TEXT_DRAW_ALIGN_RIGHT);
        PlayerTextDrawLetterSize(playerid, t, k == TK_SAT ? 0.15 : 0.12, k == TK_SAT ? 0.62 : 0.5);
        PlayerTextDrawColour(playerid, t, k == TK_SAT ? 0xFFFFFFFF : 0x9FB0C2FF);
        return;
    }
    PlayerTextDrawAlignment(playerid, t, TEXT_DRAW_ALIGN_CENTER);
    PlayerTextDrawLetterSize(playerid, t, 0.14, 0.66);
    PlayerTextDrawColour(playerid, t, 0xFFFFFFFF);
    PlayerTextDrawUseBox(playerid, t, true);
    PlayerTextDrawSetSelectable(playerid, t, true);
}

static TrakaKutija(playerid, k, Float:x, Float:y, Float:w, Float:h, boja)
{
    new PlayerText:t = gTraka[playerid][k];
    PlayerTextDrawSetPos(playerid, t, x + TD_BOX_X, y + TD_BOX_Y);
    PlayerTextDrawLetterSize(playerid, t, 0.0, (h - TD_BOX_H) / TD_BOX_K);
    PlayerTextDrawTextSize(playerid, t, x + w - TD_BOX_X, h);
    PlayerTextDrawBoxColour(playerid, t, boja);
    PlayerTextDrawColour(playerid, t, boja);
    PlayerTextDrawShow(playerid, t);
}

static TrakaSlika(playerid, k, Float:x, Float:y, Float:w, Float:h, boja)
{
    new PlayerText:t = gTraka[playerid][k];
    PlayerTextDrawSetPos(playerid, t, x, y);
    PlayerTextDrawTextSize(playerid, t, w, h);
    PlayerTextDrawColour(playerid, t, boja);
    PlayerTextDrawShow(playerid, t);
}

static TrakaUnisti(playerid)
{
    if (!gTrakaIma[playerid]) return;
    gTrakaIma[playerid] = false;
    for (new k = 0; k < TK_BROJ; k++) if (gTraka[playerid][k] != INVALID_PLAYER_TEXT_DRAW) PlayerTextDrawDestroy(playerid, gTraka[playerid][k]);
}

static bool:TrakaTreba(k, gumbi, bool:jezik)
{
    if (k >= TK_GUMB && k < TK_GUMB + TRAKA_GUMBA) return k - TK_GUMB < gumbi;
    return k != TK_JEZIK || jezik;
}

static bool:TrakaStvori(playerid, gumbi, bool:jezik)
{
    TrakaUnisti(playerid);
    new PlayerText:punilo[_:MAX_PLAYER_TEXT_DRAWS], n = 0, k = 0, potrebno = 0;
    for (new i = 0; i < TK_BROJ; i++) if (TrakaTreba(i, gumbi, jezik)) potrebno++;
    new od = _:MAX_PLAYER_TEXT_DRAWS - TRAKA_VRH - potrebno;
    while (k < TK_BROJ)
    {
        if (!TrakaTreba(k, gumbi, jezik))
        {
            gTraka[playerid][k++] = INVALID_PLAYER_TEXT_DRAW;
            continue;
        }
        new PlayerText:t = CreatePlayerTextDraw(playerid, -20.0, -20.0, "_");
        if (t == INVALID_PLAYER_TEXT_DRAW) break;
        if (_:t >= _:MAX_PLAYER_TEXT_DRAWS - TRAKA_VRH)
        {
            PlayerTextDrawDestroy(playerid, t);
            break;
        }
        if (_:t < od)
        {
            punilo[n++] = t;
            continue;
        }
        TrakaRezerviraj(playerid, k++, t);
    }
    while (n) PlayerTextDrawDestroy(playerid, punilo[--n]);
    if (k < TK_BROJ)
    {
        while (k) if (gTraka[playerid][--k] != INVALID_PLAYER_TEXT_DRAW) PlayerTextDrawDestroy(playerid, gTraka[playerid][k]);
        return false;
    }
    gTrakaIma[playerid] = true;
    gTrakaGumba[playerid] = gumbi;
    return true;
}

TrakaPokazi(playerid, vlasnik, Float:x, Float:y, boja, gumbi, bool:jezik)
{
    gTrakaVlasnik[playerid] = TRAKA_NISTA;
    if (IsPlayerNPC(playerid) || !TrakaStvori(playerid, gumbi, jezik)) return;
    new g, m, d, sat, minuta, tekst[12];
    gTrakaVlasnik[playerid] = vlasnik;
    gTrakaX[playerid] = x;
    gTrakaY[playerid] = y;
    gTrakaBoja[playerid] = boja;
    TrakaKutija(playerid, TK_POZADINA, x, y, TRAKA_W, TRAKA_H, 0x111922FF);
    TrakaKutija(playerid, TK_START, x + 3.0, y + 1.0, 13.0, 12.0, 0xFFFFFF01);
    for (new i = 0; i < 4; i++) TrakaSlika(playerid, TK_LOGO + i, x + 5.4 + float(i % 2) * 4.7, y + 2.6 + float(i / 2) * 4.7, 4.1, 4.1, boja);
    new PlayerText:t = gTraka[playerid][TK_JEZIK];
    if (jezik)
    {
        PlayerTextDrawSetPos(playerid, t, x + 344.0, y + 3.6);
        PlayerTextDrawTextSize(playerid, t, 10.0, 16.0);
        PlayerTextDrawBoxColour(playerid, t, 0xFFFFFF01);
        TdTekstAko(playerid, t, T(playerid, "HR"));
        PlayerTextDrawShow(playerid, t);
    }
    VrijemeLokalno(g, m, d, sat, minuta);
    format(tekst, sizeof tekst, "%02d:%02d", sat, minuta);
    PlayerTextDrawSetPos(playerid, gTraka[playerid][TK_SAT], x + 388.0, y + 1.2);
    TdTekstAko(playerid, gTraka[playerid][TK_SAT], tekst);
    PlayerTextDrawShow(playerid, gTraka[playerid][TK_SAT]);
    format(tekst, sizeof tekst, "%02d.%02d.%d", d, m, g);
    PlayerTextDrawSetPos(playerid, gTraka[playerid][TK_DATUM], x + 388.0, y + 7.4);
    TdTekstAko(playerid, gTraka[playerid][TK_DATUM], tekst);
    PlayerTextDrawShow(playerid, gTraka[playerid][TK_DATUM]);
}

TrakaGumbi(playerid, broj, aktivni = -1)
{
    if (gTrakaVlasnik[playerid] == TRAKA_NISTA) return;
    for (new i = broj; i < gTrakaGumba[playerid]; i++) PlayerTextDrawHide(playerid, gTraka[playerid][TK_GUMB + i]);
    if (aktivni < 0 || aktivni >= broj || aktivni >= gTrakaGumba[playerid]) PlayerTextDrawHide(playerid, gTraka[playerid][TK_OZNAKA]);
    else TrakaSlika(playerid, TK_OZNAKA, gTrakaX[playerid] + 31.0 + float(aktivni) * (TRAKA_GUMB_W + 2.0), gTrakaY[playerid] + 12.2, 14.0, 1.2, gTrakaBoja[playerid]);
}

TrakaGumb(playerid, k, const tekst[], bool:aktivan, podatak)
{
    if (gTrakaVlasnik[playerid] == TRAKA_NISTA || k < 0 || k >= gTrakaGumba[playerid]) return;
    new PlayerText:t = gTraka[playerid][TK_GUMB + k], Float:cx = gTrakaX[playerid] + 38.0 + float(k) * (TRAKA_GUMB_W + 2.0);
    gTrakaPodatak[playerid][k] = podatak;
    PlayerTextDrawSetPos(playerid, t, cx, gTrakaY[playerid] + 3.6);
    PlayerTextDrawTextSize(playerid, t, 10.0, TRAKA_GUMB_W);
    PlayerTextDrawBoxColour(playerid, t, aktivan ? 0xFFFFFF30 : 0xFFFFFF0E);
    TdTekstAko(playerid, t, tekst);
    PlayerTextDrawShow(playerid, t);
}

TrakaSakrij(playerid, vlasnik)
{
    if (gTrakaVlasnik[playerid] != vlasnik || vlasnik == TRAKA_NISTA) return;
    gTrakaVlasnik[playerid] = TRAKA_NISTA;
    TrakaUnisti(playerid);
}

TrakaKlik(playerid, vlasnik, PlayerText:td)
{
    if (gTrakaVlasnik[playerid] != vlasnik || vlasnik == TRAKA_NISTA) return -1;
    if (td == gTraka[playerid][TK_START]) return TRAKA_START;
    if (td == gTraka[playerid][TK_JEZIK]) return TRAKA_JEZIK;
    for (new k = 0; k < gTrakaGumba[playerid]; k++) if (td == gTraka[playerid][TK_GUMB + k]) return gTrakaPodatak[playerid][k];
    return -1;
}

TrakaSat(const vrijeme[], const datum[])
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (gTrakaVlasnik[i] == TRAKA_NISTA) continue;
        TdTekstAko(i, gTraka[i][TK_SAT], vrijeme);
        TdTekstAko(i, gTraka[i][TK_DATUM], datum);
    }
}

#define IGRA_TRAKA_X        210.0
#define IGRA_TRAKA_W        220.0

enum { IGTD_POZADINA, IGTD_NASLOV, IGTD_DIO1, IGTD_DIO2, IGTD_DIO3, IGTD_OZNAKA, IGTD_UPUTA, IGTD_SLOJEVI, IGTD_BROJ }
new PlayerText:gIgraTd[MAX_PLAYERS][IGTD_BROJ], bool:gIgraTdIma[MAX_PLAYERS];

IgraTdReset(playerid)
{
    gIgraTdIma[playerid] = false;
}

IgraTdMakni(playerid)
{
    if (!gIgraTdIma[playerid]) return;
    gIgraTdIma[playerid] = false;
    for (new k = 0; k < IGTD_BROJ; k++) if (gIgraTd[playerid][k] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, gIgraTd[playerid][k]), gIgraTd[playerid][k] = PlayerText:INVALID_TEXT_DRAW;
}

IgraPanel(playerid, const naslov[], Float:visina, boja = 0xE74C3CFF)
{
    IgraTdMakni(playerid);
    for (new k = 0; k < IGTD_BROJ; k++) gIgraTd[playerid][k] = PlayerText:INVALID_TEXT_DRAW;
    gIgraTdIma[playerid] = true;
    new Float:y = 400.0 - visina;
    gIgraTd[playerid][IGTD_POZADINA] = TdSlika(playerid, IGRA_TRAKA_X - 10.0, y, IGRA_TRAKA_W + 20.0, visina, 0x101010D0);
    gIgraTd[playerid][IGTD_NASLOV] = TdTekst(playerid, IGRA_TRAKA_X, y + 4.0, naslov, boja, 0.24, 1.1, TEXT_DRAW_FONT_2);
    PlayerTextDrawShow(playerid, gIgraTd[playerid][IGTD_POZADINA]);
    PlayerTextDrawShow(playerid, gIgraTd[playerid][IGTD_NASLOV]);
}

IgraTraka(playerid, Float:od, Float:zelDo, boja1, boja2, boja3, const uputa[], Float:crvenoOd = 100.0, crvenaBoja = 0xC0392BFF)
{
    new Float:y = 372.0;
    gIgraTd[playerid][IGTD_DIO1] = TdSlika(playerid, IGRA_TRAKA_X, y, IGRA_TRAKA_W * od / 100.0, 12.0, boja1);
    gIgraTd[playerid][IGTD_DIO2] = TdSlika(playerid, IGRA_TRAKA_X + IGRA_TRAKA_W * od / 100.0, y, IGRA_TRAKA_W * (zelDo - od) / 100.0, 12.0, boja2);
    gIgraTd[playerid][IGTD_DIO3] = TdSlika(playerid, IGRA_TRAKA_X + IGRA_TRAKA_W * zelDo / 100.0, y, IGRA_TRAKA_W * (crvenoOd - zelDo) / 100.0, 12.0, boja3);
    if (crvenoOd < 100.0)
    {
        gIgraTd[playerid][IGTD_SLOJEVI] = TdSlika(playerid, IGRA_TRAKA_X + IGRA_TRAKA_W * crvenoOd / 100.0, y, IGRA_TRAKA_W * (100.0 - crvenoOd) / 100.0, 12.0, crvenaBoja);
        PlayerTextDrawShow(playerid, gIgraTd[playerid][IGTD_SLOJEVI]);
    }
    gIgraTd[playerid][IGTD_OZNAKA] = TdSlika(playerid, IGRA_TRAKA_X, y - 3.0, 2.0, 18.0, 0xFFFFFFFF);
    gIgraTd[playerid][IGTD_UPUTA] = TdTekst(playerid, IGRA_TRAKA_X, y + 16.0, uputa, 0xFFFFFFFF, 0.2, 0.9, TEXT_DRAW_FONT_1);
    for (new k = IGTD_DIO1; k <= IGTD_UPUTA; k++) PlayerTextDrawShow(playerid, gIgraTd[playerid][k]);
}

IgraTekst(playerid, const tekst[])
{
    gIgraTd[playerid][IGTD_UPUTA] = TdTekst(playerid, IGRA_TRAKA_X, 364.0, tekst, 0xFFFFFFFF, 0.26, 1.2, TEXT_DRAW_FONT_1);
    PlayerTextDrawShow(playerid, gIgraTd[playerid][IGTD_UPUTA]);
}

IgraOznakaPomakni(playerid, Float:poz)
{
    new PlayerText:td = gIgraTd[playerid][IGTD_OZNAKA];
    if (!gIgraTdIma[playerid] || td == PlayerText:INVALID_TEXT_DRAW) return;
    PlayerTextDrawSetPos(playerid, td, IGRA_TRAKA_X + poz / 100.0 * IGRA_TRAKA_W - 1.0, 369.0);
    PlayerTextDrawShow(playerid, td);
}

#define SNAGA_BAR_X         240.0
#define SNAGA_BAR_Y         408.0
#define SNAGA_BAR_W         160.0
#define SNAGA_ZUTA          0xF1C40FFF

SnagaBarStvori(playerid, &PlayerText:pozadina, &PlayerText:traka)
{
    pozadina = TdSlika(playerid, SNAGA_BAR_X - 2.0, SNAGA_BAR_Y - 2.0, SNAGA_BAR_W + 4.0, 12.0, 0x000000AA);
    traka = TdSlika(playerid, SNAGA_BAR_X, SNAGA_BAR_Y, 1.0, 8.0, SNAGA_ZUTA);
    PlayerTextDrawShow(playerid, pozadina);
}

SnagaBarPostavi(playerid, PlayerText:traka, Float:snaga, Float:zelenoOd = 101.0, Float:zelenoDo = -1.0)
{
    if (snaga <= 0.0) return PlayerTextDrawHide(playerid, traka);
    PlayerTextDrawTextSize(playerid, traka, snaga / 100.0 * SNAGA_BAR_W, 8.0);
    PlayerTextDrawColour(playerid, traka, snaga >= zelenoOd && snaga <= zelenoDo ? 0x2ECC71FF : SNAGA_ZUTA);
    return PlayerTextDrawShow(playerid, traka);
}

ZadnjiId()
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT last_insert_rowid()");
    new id = DB_GetFieldInt(res, 0);
    DB_FreeResultSet(res);
    return id;
}

PozicijaIgraca(playerid, &Float:x, &Float:y, &Float:z, &Float:a)
{
    new v = GetPlayerVehicleID(playerid);
    if (v)
    {
        GetVehiclePos(v, x, y, z);
        GetVehicleZAngle(v, a);
    }
    else
    {
        GetPlayerPos(playerid, x, y, z);
        GetPlayerFacingAngle(playerid, a);
    }
}

bool:DialogInterijer(const unos[], &interior, &Float:x, &Float:y, &Float:z)
{
    new idx = 0, p1[8], p2[16], p3[16], p4[16];
    if (!SljedeciParam(unos, idx, p1) || !ProvjeriBroj(p1) || strval(p1) > 255 || !SljedeciParam(unos, idx, p2) || !SljedeciParam(unos, idx, p3) || !SljedeciParam(unos, idx, p4)) return false;
    interior = strval(p1);
    x = floatstr(p2);
    y = floatstr(p3);
    z = floatstr(p4);
    return true;
}

bool:ProvjeriOvlasti(playerid, level)
{
    if (gAdmin[playerid] >= level) return true;
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate ovlasti za ovu naredbu."));
    return false;
}
