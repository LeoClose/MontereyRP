#define OZNAKA_FAKTOR       0.75
#define OZNAKA_MAX          8192

static gOznakaZona[OZNAKA_MAX];
static gInterakcijaZadnja[MAX_PLAYERS], gInterakcijaVrijeme[MAX_PLAYERS];

#define INTERAKCIJA_ZONA    0x494E54
enum { SAVJET_ALT, SAVJET_KUCA, SAVJET_GARAZA, SAVJET_IZLAZ, SAVJET_ULAZ, SAVJET_PODIGNI, SAVJET_GEPEK, SAVJET_DIO }
#define INTERAKCIJA_MS      5000
#define INTERAKCIJA_PAUZA_MS 5000
#define SAVJET_X            39.0
#define SAVJET_DNO          324.0
#define SAVJET_DESNO        106.0
#define SAVJET_BLOK_MS      2000

static bool:gSavjetStvoren[MAX_PLAYERS], Float:gSavjetY[MAX_PLAYERS];
static PlayerText:gSavjetTd[MAX_PLAYERS], bool:gSavjetIma[MAX_PLAYERS], gSavjetToken[MAX_PLAYERS], gSavjetBlok[MAX_PLAYERS], gSavjetZona[MAX_PLAYERS];

SavjetConnect(playerid)
{
    gSavjetIma[playerid] = false;
    gSavjetStvoren[playerid] = false;
    gSavjetToken[playerid]++;
    gSavjetBlok[playerid] = 0;
}

SavjetMakni(playerid)
{
    gSavjetToken[playerid]++;
    if (!gSavjetIma[playerid]) return;
    PlayerTextDrawHide(playerid, gSavjetTd[playerid]);
    gSavjetIma[playerid] = false;
}

SavjetPromjena(playerid)
{
    SavjetMakni(playerid);
    gSavjetBlok[playerid] = GetTickCount() + SAVJET_BLOK_MS;
}

public OnPlayerInteriorChange(playerid, newinteriorid, oldinteriorid)
{
    SavjetPromjena(playerid);
    OruzjeStrelice(playerid);
    VrijemeIgrac(playerid);
    return 1;
}

Savjet(playerid, const tekst[], ms = 3000)
{
    if (GetTickCount() - gSavjetBlok[playerid] < 0) return;
    new redova = 1;
    for (new p = strfind(tekst, "~n~"); p != -1; p = strfind(tekst, "~n~", false, p + 3)) redova++;
    new Float:y = SAVJET_DNO - float(redova) * 9.0;
    if (!gSavjetStvoren[playerid])
    {
        new PlayerText:td = TdTekst(playerid, SAVJET_X, y, tekst, 0xFFFFFFFF, 0.2, 0.9, TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_LEFT);
        PlayerTextDrawUseBox(playerid, td, true);
        PlayerTextDrawBoxColour(playerid, td, 0x000000AA);
        PlayerTextDrawTextSize(playerid, td, SAVJET_DESNO, 0.0);
        gSavjetTd[playerid] = td;
        gSavjetStvoren[playerid] = true;
        gSavjetY[playerid] = y;
        PlayerTextDrawShow(playerid, td);
    }
    else
    {
        TdTekstAko(playerid, gSavjetTd[playerid], tekst);
        if (gSavjetY[playerid] != y || !gSavjetIma[playerid])
        {
            PlayerTextDrawSetPos(playerid, gSavjetTd[playerid], SAVJET_X, y);
            gSavjetY[playerid] = y;
            PlayerTextDrawShow(playerid, gSavjetTd[playerid]);
        }
    }
    gSavjetIma[playerid] = true;
    gSavjetZona[playerid] = 0;
    SetTimerEx("SavjetSkrij", ms, false, "ii", playerid, ++gSavjetToken[playerid]);
}

forward SavjetSkrij(playerid, token);
public SavjetSkrij(playerid, token)
{
    if (token != gSavjetToken[playerid] || !gSavjetIma[playerid]) return;
    PlayerTextDrawHide(playerid, gSavjetTd[playerid]);
    gSavjetIma[playerid] = false;
}

static OznakaPrevedi(l, const hr[], out[], len)
{
    out[0] = EOS;
    new cijelo[TEKST_LEN];
    strcat(cijelo, TJ(l, hr));
    if (strcmp(cijelo, hr)) return strcat(out, cijelo, len);
    new red[TEKST_LEN], n = 0;
    for (new i = 0; ; i++)
    {
        if (hr[i] && hr[i] != '\n' && n < sizeof red - 1)
        {
            red[n++] = hr[i];
            continue;
        }
        red[n] = EOS;
        strcat(out, TJ(l, red), len);
        n = 0;
        if (!hr[i]) break;
        if (hr[i] == '\n') strcat(out, "\n", len);
    }
    return 1;
}

static OznakaPrijevodi(id, const text[])
{
    new prijevod[TEKST_LEN];
    for (new l = 1; l < BROJ_JEZIKA; l++)
    {
        OznakaPrevedi(l, text, prijevod, sizeof prijevod);
        Oznaka_Prijevod(id, l, prijevod);
    }
}

OznakaStvori(const text[], color, Float:x, Float:y, Float:z, Float:drawdistance, attachedplayer = INVALID_PLAYER_ID, attachedvehicle = INVALID_VEHICLE_ID, testlos = 0, worldid = -1, interiorid = -1, playerid = -1, Float:streamdistance = 200.0, areaid = -1, priority = 0)
{
    #pragma unused areaid, priority
    drawdistance *= OZNAKA_FAKTOR;
    if (streamdistance > drawdistance + 10.0) streamdistance = drawdistance + 10.0;
    new id = Oznaka_Stvori(text, color, x, y, z, drawdistance, attachedplayer, attachedvehicle, testlos, worldid, interiorid, playerid, streamdistance);
    OznakaPrijevodi(id, text);
    return id;
}

OznakaUnisti(id)
{
    if (id > 0 && id < OZNAKA_MAX && gOznakaZona[id])
    {
        Zona_Unisti(gOznakaZona[id]);
        gOznakaZona[id] = 0;
    }
    return Oznaka_Unisti(id);
}

OznakaSakrijZa(playerid, id, bool:sakrij)
{
    Oznaka_SakrijZa(playerid, id, sakrij);
}

OznakaTekst(id, color, const text[])
{
    OznakaPrijevodi(id, text);
    return Oznaka_Tekst(id, color, text);
}

InterakcijaZona(Float:x, Float:y, Float:z, Float:r, svijet = -1, interijer = -1, tip = SAVJET_ALT)
{
    new a = Zona_Kugla(x, y, z, r, svijet, interijer);
    Zona_PostaviDodatak(a, INTERAKCIJA_ZONA + tip);
    return a;
}

InterakcijaOznaka(id, Float:r = 2.5, tip = SAVJET_ALT)
{
    if (id <= 0 || id >= OZNAKA_MAX) return;
    new Float:x, Float:y, Float:z;
    Oznaka_Poz(id, x, y, z);
    gOznakaZona[id] = InterakcijaZona(x, y, z - 1.0, r, Oznaka_Svijet(id), Oznaka_Interijer(id), tip);
}

InterakcijaUsao(playerid, areaid)
{
    new tip = Zona_Dodatak(areaid) - INTERAKCIJA_ZONA;
    if (tip < SAVJET_ALT || tip > SAVJET_DIO) return 0;
    if (!gUlogiran[playerid] || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || MeniPanelOtvoren(playerid) || PdMeniAktivan(playerid)) return 1;
    new sad = GetTickCount();
    if (sad - gSavjetBlok[playerid] < 0) return 1;
    if (areaid == gInterakcijaZadnja[playerid] && sad - gInterakcijaVrijeme[playerid] < INTERAKCIJA_PAUZA_MS) return 1;
    gInterakcijaZadnja[playerid] = areaid;
    gInterakcijaVrijeme[playerid] = sad;
    switch (tip)
    {
        case SAVJET_KUCA: Savjet(playerid, T(playerid, "~y~F~w~ - kuca"), INTERAKCIJA_MS);
        case SAVJET_GARAZA: Savjet(playerid, T(playerid, "~y~F~w~ - garaza"), INTERAKCIJA_MS);
        case SAVJET_IZLAZ: Savjet(playerid, T(playerid, "~y~F~w~ - izlaz"), INTERAKCIJA_MS);
        case SAVJET_ULAZ: Savjet(playerid, T(playerid, "~y~F~w~ - ulaz"), INTERAKCIJA_MS);
        case SAVJET_PODIGNI: Savjet(playerid, T(playerid, "~y~ALT~w~ - podigni"), INTERAKCIJA_MS);
        case SAVJET_GEPEK: Savjet(playerid, T(playerid, "~y~ALT~w~ - prtljaznik"), INTERAKCIJA_MS);
        case SAVJET_DIO: Savjet(playerid, T(playerid, "~y~ALT~w~ - skini dio"), INTERAKCIJA_MS);
        default: Savjet(playerid, T(playerid, "~y~ALT~w~ - interakcija"), INTERAKCIJA_MS);
    }
    if (gSavjetIma[playerid]) gSavjetZona[playerid] = areaid;
    return 1;
}

InterakcijaIzasao(playerid, areaid)
{
    if (!gSavjetIma[playerid] || gSavjetZona[playerid] != areaid) return 0;
    SavjetMakni(playerid);
    return 1;
}

OznakeIgrac(playerid)
{
    Oznaka_Jezik(playerid, gJezik[playerid]);
}

OznakaSpawn(Float:x, Float:y, Float:z)
{
    OznakaStvori("Naziv moda: Monterey RolePlay
Skripta: Leo & Krti
Mape: Benedetto & Roman & Randy
Verzija moda: v1.0
{8AB4F8}www.monterey-rp.com", 0xFFFFFFFF, x, y, z, 20.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 1, 0, 0);
}

