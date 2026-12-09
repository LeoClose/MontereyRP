forward Float:DrogaStetaFaktor(playerid);
forward Float:CigaretaNapad(playerid);
#define STETA_TRESI_RAZINA  2400
#define STETA_TRESI_MS      1200
static gStetaTresiToken[MAX_PLAYERS];

StetaTresi(playerid)
{
    if (GetPlayerDrunkLevel(playerid) >= 2000) return;
    SetPlayerDrunkLevel(playerid, STETA_TRESI_RAZINA);
    SetTimerEx("StetaTresiKraj", STETA_TRESI_MS, false, "ii", playerid, ++gStetaTresiToken[playerid]);
}

forward StetaTresiKraj(playerid, token);
public StetaTresiKraj(playerid, token)
{
    if (!IsPlayerConnected(playerid) || token != gStetaTresiToken[playerid] || GetPlayerDrunkLevel(playerid) > STETA_TRESI_RAZINA) return;
    SetPlayerDrunkLevel(playerid, 0);
}
// HP i armor, serverside, koristi syncfix plugin
#define STETA_BAZA          8000000.0
#define STETA_SYNC_MS       2000
#define STETA_BLOK_MS       1000
#define STETA_ORUZJA        39
#define STETA_NOZ_KRADOM    1000.0
#define STETA_NOZ_MS        3000
#define STETA_NOZ_DOMET     1.5
#define STETA_NOZ_KUT       60.0
#define STETA_VOZILO_MIN    300.0
#define STETA_DIO_POSTO     35
#define STETA_GUMA_DOMET    0.6
#define STETA_TD_X          546.0
#define STETA_TD_Y          66.7
#define STETA_TD_W          61.7
#define STETA_TD_H          8.4
#define STETA_TD_RAZMAK     9.6
#define STETA_INFO_MS       3000

enum { STETA_INFO_PRIMLJENA, STETA_INFO_NANESENA, STETA_INFO_BROJ }

enum E_STETA { Float:stDmg, Float:stDomet, stRazmak, bool:stKlijent }
static const gSteta[STETA_ORUZJA][E_STETA] = {
    { 5.0, 3.0, 150, true },    // fist
    { 5.0, 3.0, 150, true },    // brass knuckles
    { 8.0, 3.0, 150, true },    // golf club
    { 8.0, 3.0, 150, true },    // nightstick
    { 8.0, 3.0, 150, true },    // knife
    { 8.0, 3.0, 150, true },    // bat
    { 8.0, 3.0, 150, true },    // shovel
    { 8.0, 3.0, 150, true },    // pool cue
    { 10.0, 3.0, 150, true },   // katana
    { 27.0, 3.0, 50, true },    // chainsaw
    { 5.0, 3.0, 150, true }, { 5.0, 3.0, 150, true }, { 5.0, 3.0, 150, true }, { 5.0, 3.0, 150, true }, { 5.0, 3.0, 150, true }, { 5.0, 3.0, 150, true }, // dildos, flowers, cane
    { 0.0, 0.0, 0, false }, { 0.0, 0.0, 0, false }, { 0.0, 0.0, 0, false }, { 0.0, 0.0, 0, false }, { 0.0, 0.0, 0, false }, { 0.0, 0.0, 0, false }, // explosives, fire, unused
    { 8.25, 35.0, 120, false },  // colt 45
    { 13.2, 35.0, 120, false },  // silenced
    { 46.2, 35.0, 250, false },  // desert eagle
    { 49.5, 40.0, 500, true },   // shotgun (15 pellets x 3.3)
    { 49.5, 35.0, 120, true },   // sawn-off
    { 39.6, 40.0, 150, true },   // combat shotgun (8 x 4.95)
    { 6.6, 35.0, 40, false },    // uzi
    { 8.25, 45.0, 50, false },   // mp5
    { 9.9, 70.0, 80, false },    // ak-47
    { 9.9, 90.0, 80, false },    // m4
    { 6.6, 35.0, 40, false },    // tec-9
    { 24.75, 100.0, 500, false }, // rifle
    { 41.25, 300.0, 500, false }, // sniper
    { 0.0, 0.0, 0, false }, { 0.0, 0.0, 0, false }, { 0.0, 0.0, 0, false }, // rpg, heat seeker, flamethrower
    { 46.2, 75.0, 20, false }    // minigun
};

static Float:gZivot[MAX_PLAYERS], Float:gOklop[MAX_PLAYERS], gStetaPrikaz[MAX_PLAYERS], gStetaPostavljeno[MAX_PLAYERS], gStetaBlok[MAX_PLAYERS];
static gStetaZadnjaZrtva[MAX_PLAYERS] = { INVALID_PLAYER_ID, ... }, gStetaZadnjiMs[MAX_PLAYERS];
static gStetaDrugaBoja[MAX_PLAYERS];
static PlayerText:gStetaTd[MAX_PLAYERS][7], bool:gStetaTdVidljiv[MAX_PLAYERS], bool:gStetaOklopVidljiv[MAX_PLAYERS], bool:gStetaDrogaVidljiva[MAX_PLAYERS];
static gStetaNoz[MAX_PLAYERS], gStetaVozilo[MAX_PLAYERS];
static gStetaNozNapadac[MAX_PLAYERS], gStetaNozSerijal[MAX_PLAYERS], gStetaNozRacun[MAX_PLAYERS];
static PlayerText:gStetaInfoTd[MAX_PLAYERS][STETA_INFO_BROJ];
static bool:gStetaInfoVidljiva[MAX_PLAYERS][STETA_INFO_BROJ];
static gStetaInfoOd[MAX_PLAYERS][STETA_INFO_BROJ];
static gStetaInfoIzvor[MAX_PLAYERS][STETA_INFO_BROJ][MAX_PLAYER_NAME + 16], Float:gStetaInfoHp[MAX_PLAYERS][STETA_INFO_BROJ], Float:gStetaInfoOklop[MAX_PLAYERS][STETA_INFO_BROJ], gStetaInfoBroj[MAX_PLAYERS][STETA_INFO_BROJ];

Float:StetaIzgubljeno(Float:prije, Float:poslije)
{
    if (prije <= 0.0) return 0.0;
    if (poslije < 0.0) poslije = 0.0;
    return poslije < prije ? prije - poslije : 0.0;
}

InitSteta()
{
    new Float:z = 100.0, Float:o = 10.0;
    StetaRacun(z, o, 25.0, true);
    assert(z == 85.0 && o == 0.0);
    z = 100.0, o = 50.0;
    StetaRacun(z, o, 25.0, false);
    assert(z == 75.0 && o == 50.0);
    z = 12.0, o = 10.0;
    StetaRacun(z, o, 30.0, true);
    assert(StetaIzgubljeno(12.0, z) == 12.0 && StetaIzgubljeno(10.0, o) == 10.0);
    assert(StetaIzgubljeno(5.0, 5.0) == 0.0 && StetaIzgubljeno(4.0, 5.0) == 0.0);
    assert(StetaPrikazZa(150.0) == 100 && StetaPrikazZa(42.3) == 43 && StetaPrikazZa(-5.0) == 0 && StetaPrikazZa(FLOAT_INFINITY) == 100);
    assert(gSteta[_:WEAPON_DEAGLE][stDmg] == 46.2 && gSteta[_:WEAPON_MINIGUN][stDomet] == 75.0 && gSteta[_:WEAPON_GRENADE][stDmg] == 0.0);
    assert(STETA_BAZA + 100.0 - STETA_BAZA == 100.0);
    new p = 0x00300000;
    StetaRazina(p, 5);
    assert(p == 0x00300000);
    StetaRazina(p, 4);
    StetaRazina(p, 4);
    assert(p == 0x00320000);
}

static StetaPrikazZa(Float:z)
{
    if (z <= 0.0) return 0;
    if (z >= 100.0) return 100;
    return floatround(z, floatround_ceil);
}

// HP

static StetaTraka(playerid)
{
    if (gStetaTd[playerid][0] == PlayerText:INVALID_TEXT_DRAW)
    {
        gStetaTd[playerid][0] = TdSlika(playerid, STETA_TD_X, STETA_TD_Y, STETA_TD_W, STETA_TD_H, 0x000000FF);
        gStetaTd[playerid][1] = TdSlika(playerid, STETA_TD_X + 2.0, STETA_TD_Y + 1.9, STETA_TD_W - 3.7, STETA_TD_H - 3.5, 0x5A0C0EFF);
        gStetaTd[playerid][2] = TdSlika(playerid, STETA_TD_X + 2.0, STETA_TD_Y + 1.9, STETA_TD_W - 3.7, STETA_TD_H - 3.5, 0xB4191DFF);
        gStetaTd[playerid][3] = TdSlika(playerid, STETA_TD_X, STETA_TD_Y - STETA_TD_RAZMAK, STETA_TD_W, STETA_TD_H, 0x000000FF);
        gStetaTd[playerid][4] = TdSlika(playerid, STETA_TD_X + 2.0, STETA_TD_Y - STETA_TD_RAZMAK + 1.9, STETA_TD_W - 3.7, STETA_TD_H - 3.5, 0xE1E1E1FF);
        gStetaTd[playerid][5] = TdSlika(playerid, STETA_TD_X, STETA_TD_Y - STETA_TD_RAZMAK * 2.0, STETA_TD_W, STETA_TD_H, 0x000000FF);
        gStetaTd[playerid][6] = TdSlika(playerid, STETA_TD_X + 2.0, STETA_TD_Y - STETA_TD_RAZMAK * 2.0 + 1.9, STETA_TD_W - 3.7, STETA_TD_H - 3.5, 0x2ECC71FF);
        gStetaDrugaBoja[playerid] = 0x2ECC71FF;
        gStetaTdVidljiv[playerid] = false;
        gStetaOklopVidljiv[playerid] = false;
        gStetaDrogaVidljiva[playerid] = false;
    }
    PlayerTextDrawTextSize(playerid, gStetaTd[playerid][2], (STETA_TD_W - 3.7) * float(gStetaPrikaz[playerid]) / 100.0, STETA_TD_H - 3.5);
    if (gStetaTdVidljiv[playerid]) PlayerTextDrawShow(playerid, gStetaTd[playerid][2]);
    StetaOsvjeziTrake(playerid);
}

static StetaDodatna(playerid, prvi, bool:vidljiva, &bool:stanje, Float:postotak)
{
    if (vidljiva)
    {
        PlayerTextDrawTextSize(playerid, gStetaTd[playerid][prvi + 1], (STETA_TD_W - 3.7) * postotak / 100.0, STETA_TD_H - 3.5);
        if (!stanje) PlayerTextDrawShow(playerid, gStetaTd[playerid][prvi]);
        PlayerTextDrawShow(playerid, gStetaTd[playerid][prvi + 1]);
    }
    else if (stanje)
    {
        PlayerTextDrawHide(playerid, gStetaTd[playerid][prvi]);
        PlayerTextDrawHide(playerid, gStetaTd[playerid][prvi + 1]);
    }
    stanje = vidljiva;
}

StetaOsvjeziTrake(playerid)
{
    if (gStetaTd[playerid][0] == PlayerText:INVALID_TEXT_DRAW) return;
    new droga = DrogaPostotak(playerid), cigareta = droga ? 0 : CigaretaPostotak(playerid), taser = TaserPunjenje(playerid), Float:oklop = gOklop[playerid] > 100.0 ? 100.0 : gOklop[playerid];
    StetaDodatna(playerid, 3, gStetaTdVidljiv[playerid] && oklop > 0.0, gStetaOklopVidljiv[playerid], oklop);
    new boja = taser >= 0 ? 0x1E5AA8FF : droga ? 0x2ECC71FF : 0xC8A27AFF;
    if (taser < 0 && !droga) droga = cigareta;
    if (gStetaDrugaBoja[playerid] != boja)
    {
        gStetaDrugaBoja[playerid] = boja;
        PlayerTextDrawColour(playerid, gStetaTd[playerid][6], boja);
    }
    StetaDodatna(playerid, 5, gStetaTdVidljiv[playerid] && (taser >= 0 || droga > 0), gStetaDrogaVidljiva[playerid], float(taser >= 0 ? taser : droga));
}

static StetaTrakaVidljiva(playerid, bool:vidljiva)
{
    if (gStetaTd[playerid][0] == PlayerText:INVALID_TEXT_DRAW || gStetaTdVidljiv[playerid] == vidljiva) return;
    gStetaTdVidljiv[playerid] = vidljiva;
    for (new i = 0; i < 3; i++)
    {
        if (vidljiva) PlayerTextDrawShow(playerid, gStetaTd[playerid][i]);
        else PlayerTextDrawHide(playerid, gStetaTd[playerid][i]);
    }
    StetaOsvjeziTrake(playerid);
}

// HP i armor

bool:SetHP(playerid, Float:z)
{
    if (IsPlayerNPC(playerid)) return !!SetPlayerHealth(playerid, z);
    gZivot[playerid] = z;
    gStetaPrikaz[playerid] = IsRanjen(playerid) ? 0 : StetaPrikazZa(z);
    gStetaPostavljeno[playerid] = GetTickCount();
    StetaTraka(playerid);
    return !!SetPlayerHealth(playerid, STETA_BAZA + float(gStetaPrikaz[playerid]));
}

StetaPrikaz(playerid)
{
    return gStetaPrikaz[playerid];
}

bool:SetArmor(playerid, Float:o)
{
    if (!IsPlayerNPC(playerid))
    {
        gOklop[playerid] = o;
        gStetaPostavljeno[playerid] = GetTickCount();
        StetaOsvjeziTrake(playerid);
        return !!SetPlayerArmour(playerid, 0.0);
    }
    return !!SetPlayerArmour(playerid, o);
}

bool:GetHP(playerid, &Float:z)
{
    if (IsPlayerNPC(playerid)) return GetPlayerHealth(playerid, z);
    z = gZivot[playerid];
    return true;
}

bool:GetArmor(playerid, &Float:o)
{
    if (IsPlayerNPC(playerid)) return GetPlayerArmour(playerid, o);
    o = gOklop[playerid];
    return true;
}

StetaConnect(playerid)
{
    DrogaUcinakConnect(playerid);
    for (new i = 0; i < 7; i++) gStetaTd[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    gStetaTdVidljiv[playerid] = false;
    gStetaPrikaz[playerid] = 0;
    gStetaNoz[playerid] = 0;
    gStetaNozNapadac[playerid] = INVALID_PLAYER_ID;
    for (new i = 0; i < STETA_INFO_BROJ; i++)
    {
        gStetaInfoTd[playerid][i] = INVALID_PLAYER_TEXT_DRAW;
        gStetaInfoVidljiva[playerid][i] = false;
    }
}

StetaDisconnect(playerid)
{
    for (new i = 0; i < STETA_INFO_BROJ; i++)
    {
        if (gStetaInfoTd[playerid][i] != INVALID_PLAYER_TEXT_DRAW) PlayerTextDrawDestroy(playerid, gStetaInfoTd[playerid][i]);
        gStetaInfoTd[playerid][i] = INVALID_PLAYER_TEXT_DRAW;
        gStetaInfoVidljiva[playerid][i] = false;
    }
}

StetaSpawn(playerid)
{
    DrogaUcinakReset(playerid);
    SetHP(playerid, 100.0);
    SetArmor(playerid, 0.0);
    StetaTrakaVidljiva(playerid, true);
}

StetaBlokiraj(playerid)
{
    gStetaBlok[playerid] = GetTickCount();
}

// DMG

static StetaRacun(&Float:zivot, &Float:oklop, Float:dmg, bool:krozOklop)
{
    if (krozOklop && oklop > 0.0)
    {
        new Float:upio = dmg < oklop ? dmg : oklop;
        oklop -= upio;
        dmg -= upio;
    }
    zivot -= dmg;
}

static StetaInfoPrikazi(playerid, smjer, Float:hp, Float:oklop, const izvor[])
{
    if (gStetaInfoTd[playerid][smjer] == INVALID_PLAYER_TEXT_DRAW)
    {
        new PlayerText:td = CreatePlayerTextDraw(playerid, 625.0, smjer == STETA_INFO_PRIMLJENA ? 372.0 : 396.0, "_");
        if (td == INVALID_PLAYER_TEXT_DRAW)
        {
            printf("[Steta] Stvaranje damage info za igraca %d nije uspjelo.", playerid);
            return;
        }
        gStetaInfoTd[playerid][smjer] = td;
        PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_1);
        PlayerTextDrawLetterSize(playerid, td, 0.19, 0.85);
        PlayerTextDrawAlignment(playerid, td, TEXT_DRAW_ALIGN_RIGHT);
        PlayerTextDrawColour(playerid, td, smjer == STETA_INFO_PRIMLJENA ? 0xFF7070FF : 0x70E090FF);
        PlayerTextDrawSetOutline(playerid, td, 1);
        PlayerTextDrawBackgroundColour(playerid, td, 0x000000FF);
        PlayerTextDrawSetProportional(playerid, td, true);
    }
    if (gStetaInfoVidljiva[playerid][smjer] && !strcmp(gStetaInfoIzvor[playerid][smjer], izvor))
    {
        gStetaInfoHp[playerid][smjer] += hp;
        gStetaInfoOklop[playerid][smjer] += oklop;
        gStetaInfoBroj[playerid][smjer]++;
    }
    else
    {
        gStetaInfoIzvor[playerid][smjer][0] = EOS;
        strcat(gStetaInfoIzvor[playerid][smjer], izvor);
        gStetaInfoHp[playerid][smjer] = hp;
        gStetaInfoOklop[playerid][smjer] = oklop;
        gStetaInfoBroj[playerid][smjer] = 1;
    }
    new poruka[160], naslov[MAX_PLAYER_NAME + 24];
    if (gStetaInfoBroj[playerid][smjer] > 1) format(naslov, sizeof naslov, "%s x%d", izvor, gStetaInfoBroj[playerid][smjer]);
    else strcat(naslov, izvor);
    format(poruka, sizeof poruka, T(playerid, smjer == STETA_INFO_PRIMLJENA ? ("%s~n~-%.1f HP / -%.1f pancir") : ("%s~n~%.1f HP / %.1f pancir")), naslov, gStetaInfoHp[playerid][smjer], gStetaInfoOklop[playerid][smjer]);
    { new tdTekst[256]; format(tdTekst, sizeof tdTekst, "%s", poruka); TdTekstAko(playerid, gStetaInfoTd[playerid][smjer], tdTekst); }
    if (!gStetaInfoVidljiva[playerid][smjer]) PlayerTextDrawShow(playerid, gStetaInfoTd[playerid][smjer]);
    gStetaInfoVidljiva[playerid][smjer] = true;
    gStetaInfoOd[playerid][smjer] = GetTickCount();
}

StetaInfo(zrtva, napadac, Float:hp, Float:oklop, bool:npc = false, bool:nepoznatNapadac = false)
{
    if (hp <= 0.0 && oklop <= 0.0) return;
    new izvor[MAX_PLAYER_NAME + 16];
    if (napadac != INVALID_PLAYER_ID && IsPlayerConnected(napadac))
        format(izvor, sizeof izvor, "%s", GetRPIme(napadac));
    else if (npc) strcopy(izvor, "NPC", sizeof izvor);
    else if (nepoznatNapadac) strcopy(izvor, T(zrtva, "Nepoznat napadac"), sizeof izvor);
    else strcopy(izvor, T(zrtva, "Okolina"), sizeof izvor);
    StetaInfoPrikazi(zrtva, STETA_INFO_PRIMLJENA, hp, oklop, izvor);
    if (napadac != INVALID_PLAYER_ID && napadac != zrtva && IsPlayerConnected(napadac) && !IsPlayerNPC(napadac) && gUlogiran[napadac])
        StetaInfoPrikazi(napadac, STETA_INFO_NANESENA, hp, oklop, GetRPIme(zrtva));
}

static bool:StetaUNozu(playerid)
{
    return gStetaNoz[playerid] && GetTickCount() - gStetaNoz[playerid] < STETA_NOZ_MS + 500;
}

static StetaPrimijeni(playerid, Float:dmg, WEAPON:w, napadac = INVALID_PLAYER_ID, bool:npc = false)
{
    if (!gUlogiran[playerid] || IsRanjen(playerid) || ZatvorProvjera(playerid) || StetaUNozu(playerid) || Zasticen(playerid) || dmg <= 0.0) return;
    dmg *= DrogaStetaFaktor(playerid);
    if (w == WEAPON_VEHICLE) StetaTresi(playerid);
    if (!npc && napadac >= 0 && napadac < MAX_PLAYERS && IsPlayerConnected(napadac)) dmg *= CigaretaNapad(napadac);
    new Float:stariHp = gZivot[playerid], Float:stariOklop = gOklop[playerid];
    StetaRacun(gZivot[playerid], gOklop[playerid], dmg, w != WEAPON_COLLISION && w != WEAPON_DROWN);
    StetaInfo(playerid, napadac, StetaIzgubljeno(stariHp, gZivot[playerid]), StetaIzgubljeno(stariOklop, gOklop[playerid]), npc);
    SetArmor(playerid, gOklop[playerid]);
    if (RanjenProvjeri(playerid, gZivot[playerid]))
    {
        AdminFeed(npc ? INVALID_PLAYER_ID : napadac, playerid, _:w);
        return;
    }
    SetHP(playerid, gZivot[playerid]);
}

// stealth kill
static StetaNoz(zrtva, napadac)
{
    if (!gUlogiran[zrtva] || IsRanjen(zrtva) || ZatvorProvjera(zrtva) || StetaUNozu(zrtva) || Zasticen(zrtva)) return;
    gStetaNoz[zrtva] = GetTickCount();
    gStetaNozNapadac[zrtva] = napadac;
    gStetaNozSerijal[zrtva] = gConnSerial[napadac];
    gStetaNozRacun[zrtva] = gAccountId[napadac];
    SetPlayerHealth(zrtva, Float:0x7F7FFFFF);
    new Float:a;
    GetPlayerFacingAngle(zrtva, a);
    SetPlayerFacingAngle(napadac, a);
    SetPlayerVelocity(zrtva, 0.0, 0.0, 0.0);
    SetPlayerVelocity(napadac, 0.0, 0.0, 0.0);
    ApplyAnimation(zrtva, "KNIFE", "KILL_Knife_Ped_Die", 4.1, false, true, true, true, 0, SYNC_ALL);
    ApplyAnimation(napadac, "KNIFE", "KILL_Knife_Player", 4.1, false, true, true, false, 1800, SYNC_ALL);
    SetTimerEx("StetaNozKraj", STETA_NOZ_MS, false, "iii", zrtva, gAccountId[zrtva], gConnSerial[zrtva]);
}

forward StetaNozKraj(playerid, racun, serijal);
public StetaNozKraj(playerid, racun, serijal)
{
    if (gAccountId[playerid] != racun || gConnSerial[playerid] != serijal || !gUlogiran[playerid]) return;
    gStetaNoz[playerid] = 0;
    new napadac = gStetaNozNapadac[playerid];
    if (napadac == INVALID_PLAYER_ID || !IsPlayerConnected(napadac) || gConnSerial[napadac] != gStetaNozSerijal[playerid] || gAccountId[napadac] != gStetaNozRacun[playerid]) napadac = INVALID_PLAYER_ID;
    StetaInfo(playerid, napadac, StetaIzgubljeno(gZivot[playerid], 0.0), 0.0, false, true);
    AdminFeed(napadac, playerid, _:WEAPON_KNIFE);
    gStetaNozNapadac[playerid] = INVALID_PLAYER_ID;
    gZivot[playerid] = 0.0;
    RanjenProvjeri(playerid, 0.0);
}

static bool:StetaIza(napadac, zrtva)
{
    new Float:x, Float:y, Float:z, Float:a, Float:b;
    GetPlayerPos(zrtva, x, y, z);
    if (!IsPlayerInRangeOfPoint(napadac, STETA_NOZ_DOMET, x, y, z)) return false;
    GetPlayerFacingAngle(napadac, a);
    GetPlayerFacingAngle(zrtva, b);
    new Float:r = floatabs(a - b);
    if (r > 180.0) r = 360.0 - r;
    return r <= STETA_NOZ_KUT;
}

static bool:NapadValidanProvjera(playerid, damagedid, WEAPON:weaponid)
{
    new i = _:weaponid;
    if (damagedid == playerid || !IsPlayerConnected(damagedid) || !gUlogiran[damagedid] || !gUlogiran[playerid]) return false;
    if (i < 0 || i >= STETA_ORUZJA || gSteta[i][stDmg] == 0.0 || IsRanjen(playerid) || ImaLisice(playerid) || !OruzjeLegit(playerid, weaponid)) return false;
    if (GetTickCount() - gStetaBlok[playerid] < STETA_BLOK_MS || GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(damagedid)) return false;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(damagedid, x, y, z);
    return IsPlayerInRangeOfPoint(playerid, gSteta[i][stDomet] + (gSteta[i][stDomet] <= 3.0 ? 2.0 : 10.0), x, y, z);
}

#define STETA_NPC_UDARAC    5.0
#define STETA_NPC_HLADNO    8.0

StetaOdLika(playerid, WEAPON:oruzje, dio)
{
    if (!IsPlayerConnected(playerid) || !gUlogiran[playerid] || IsRanjen(playerid)) return;
    new i = _:oruzje, Float:dmg = STETA_NPC_UDARAC;
    if (i >= 0 && i < STETA_ORUZJA && gSteta[i][stDmg] > 0.0 && gSteta[i][stDomet] > 3.0) dmg = gSteta[i][stDmg];
    else if (i > 0) dmg = STETA_NPC_HLADNO;
    RanjenRana(playerid, dio, dmg);
    StetaPrimijeni(playerid, dmg, oruzje, INVALID_PLAYER_ID, true);
}
#define STETA_NPC_RAZMAK    500
static gStetaNpc[MAX_PLAYERS];

public OnPlayerGiveDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart)
{
    new i = _:weaponid, sad = GetTickCount();
    if (!NapadValidanProvjera(playerid, damagedid, weaponid)) return 1;
    if (weaponid == WEAPON_KNIFE && amount >= STETA_NOZ_KRADOM)
    {
        if (StetaIza(playerid, damagedid)) StetaNoz(damagedid, playerid);
        return 1;
    }
    if (gStetaZadnjaZrtva[playerid] == damagedid && sad - gStetaZadnjiMs[playerid] < gSteta[i][stRazmak]) return 1;
    gStetaZadnjaZrtva[playerid] = damagedid;
    gStetaZadnjiMs[playerid] = sad;
    new Float:dmg = gSteta[i][stDmg];
    if (gSteta[i][stKlijent] && amount < dmg) dmg = amount;
    RanjenRana(damagedid, bodypart, dmg);
    StetaPrimijeni(damagedid, dmg, weaponid, playerid);
    return 1;
}

public OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
    MobitelZatvori(playerid);
    new i = _:weaponid;
    if (issuerid != INVALID_PLAYER_ID && IsPlayerNPC(issuerid) && i >= 0 && i < STETA_ORUZJA && gSteta[i][stDmg] > 0.0 && gSteta[i][stDomet] <= 3.0)
    {
        new sad = GetTickCount();
        if (sad - gStetaNpc[issuerid] < STETA_NPC_RAZMAK) return 1;
        gStetaNpc[issuerid] = sad;
        RanjenRana(playerid, bodypart, STETA_NPC_UDARAC);
        StetaPrimijeni(playerid, STETA_NPC_UDARAC, weaponid, issuerid);
        return 1;
    }
    if (weaponid == WEAPON_KNIFE && amount == 0.0 && issuerid != INVALID_PLAYER_ID)
    {
        if (NapadValidanProvjera(issuerid, playerid, weaponid) && StetaIza(issuerid, playerid)) StetaNoz(playerid, issuerid);
        return 1;
    }
    if (issuerid != INVALID_PLAYER_ID && i >= 0 && i < STETA_ORUZJA && gSteta[i][stDmg] > 0.0) return 1;
    if (weaponid == WEAPON_COLLISION && 1061 <= GetPlayerAnimationIndex(playerid) <= 1067) return 1;
    RanjenRana(playerid, bodypart, amount);
    StetaPrimijeni(playerid, amount, weaponid, issuerid);
    return 1;
}

static StetaRazina(&panel, n)
{
    new s = n * 4, l = (panel >> s) & 0xF;
    if (l < 3) panel = (panel & ~(0xF << s)) | ((l + 1) << s);
}

static bool:StetaGuma(model, Float:fx, Float:fy, Float:fz, &gume)
{
    new Float:wx, Float:wy, Float:wz;
    for (new prednja = 0; prednja < 2; prednja++)
    {
        GetVehicleModelInfo(model, prednja ? VEHICLE_MODEL_INFO_WHEELSFRONT : VEHICLE_MODEL_INFO_WHEELSREAR, wx, wy, wz);
        if (VectorSize(floatabs(fx) - floatabs(wx), fy - wy, fz - wz) > STETA_GUMA_DOMET) continue;
        new bool:desno = fx > 0.0 || floatabs(wx) < 0.1;
        gume |= prednja ? (desno ? 2 : 8) : (desno ? 1 : 4);
        return true;
    }
    return false;
}

static StetaVoziloDio(v, Float:fx, Float:fy, Float:fz)
{
    new VEHICLE_PANEL_STATUS:pan, VEHICLE_DOOR_STATUS:vrata, VEHICLE_LIGHT_STATUS:svj, VEHICLE_TYRE_STATUS:gum, model = GetVehicleModel(v), Float:sx, Float:sy, Float:sz;
    GetVehicleDamageStatus(v, pan, vrata, svj, gum);
    new p = _:pan, d = _:vrata, l = _:svj, t = _:gum;
    if (!StetaGuma(model, fx, fy, fz, t))
    {
        if (random(100) >= STETA_DIO_POSTO) return;
        GetVehicleModelInfo(model, VEHICLE_MODEL_INFO_SIZE, sx, sy, sz);
        new dio = random(3);
        if (fy > sy * 0.25)
        {
            if (fz > sz * 0.1 && dio == 0) StetaRazina(p, 4);   // soferka
            else if (dio == 1) d |= 0x00000002;                 // hauba
            else if (dio == 2) l |= fx < 0.0 ? 1 : 4;           // prednja svjetla
            else StetaRazina(p, 5);                             // prednji bumper
        }
        else if (fy < -sy * 0.25)
        {
            if (dio == 0) StetaRazina(p, 6);                    // zadnji bumper
            else if (dio == 1) d |= 0x00000200;                 // gepek
            else l |= 64;                                       // zadnja svjetla
        }
        else if (fx < 0.0)
        {
            if (dio == 0) d |= 0x00020000;                      // vrata vozaca
            else StetaRazina(p, fy > 0.0 ? 0 : 2);              // lijeva strana
        }
        else
        {
            if (dio == 0) d |= 0x02000000;                      // vrata suvozaca
            else StetaRazina(p, fy > 0.0 ? 1 : 3);              // desna strana
        }
    }
    UpdateVehicleDamageStatus(v, VEHICLE_PANEL_STATUS:p, VEHICLE_DOOR_STATUS:d, VEHICLE_LIGHT_STATUS:l, VEHICLE_TYRE_STATUS:t);
}

static bool:StetaImaVozaca(v)
{
    for (new p = 0, pZadnji = gIgracZadnji; p <= pZadnji; p++) if (IsPlayerConnected(p) && GetPlayerState(p) == PLAYER_STATE_DRIVER && GetPlayerVehicleID(p) == v) return true;
    return false;
}

StetaVozilo(playerid, WEAPON:w, BULLET_HIT_TYPE:hittype, v, Float:fx, Float:fy, Float:fz)
{
    new i = _:w, sad = GetTickCount(), Float:x, Float:y, Float:z, Float:h;
    if (hittype != BULLET_HIT_TYPE_VEHICLE || i < 0 || i >= STETA_ORUZJA || gSteta[i][stDomet] <= 3.0 || !gUlogiran[playerid]) return;
    if (IsRanjen(playerid) || ImaLisice(playerid) || !OruzjeLegit(playerid, w) || sad - gStetaVozilo[playerid] < gSteta[i][stRazmak]) return;
    if (StetaImaVozaca(v)) return;
    GetVehiclePos(v, x, y, z);
    if (GetVehicleVirtualWorld(v) != GetPlayerVirtualWorld(playerid) || !IsPlayerInRangeOfPoint(playerid, gSteta[i][stDomet] + 10.0, x, y, z)) return;
    gStetaVozilo[playerid] = sad;
    GetVehicleHealth(v, h);
    h -= gSteta[i][stDmg];
    if (h < STETA_VOZILO_MIN) h = STETA_VOZILO_MIN;
    SetVehicleHealth(v, h);
    StetaVoziloDio(v, fx, fy, fz);
}

StetaTick()
{
    new sad = GetTickCount(), Float:o, Float:h;
    for (new n = 0; n < gVozilaCount; n++)
    {
        new v = gVozila[n];
        if (GetVehicleHealth(v, h) && h < STETA_VOZILO_MIN && !StetaImaVozaca(v)) SetVehicleHealth(v, STETA_VOZILO_MIN);
    }
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i]) continue;
        for (new s = 0; s < STETA_INFO_BROJ; s++)
            if (gStetaInfoVidljiva[i][s] && sad - gStetaInfoOd[i][s] >= STETA_INFO_MS)
            {
                TdTekstAko(i, gStetaInfoTd[i][s], "_");
                PlayerTextDrawHide(i, gStetaInfoTd[i][s]);
                gStetaInfoVidljiva[i][s] = false;
            }
        DrogaUcinakTick(i);
        new PLAYER_STATE:st = GetPlayerState(i);
        new bool:ziv = st == PLAYER_STATE_ONFOOT || st == PLAYER_STATE_DRIVER || st == PLAYER_STATE_PASSENGER;
        StetaTrakaVidljiva(i, ziv);
        if (ziv && gStetaDrogaVidljiva[i] != (DrogaPostotak(i) > 0 || CigaretaPostotak(i) > 0) || gStetaDrogaVidljiva[i]) StetaOsvjeziTrake(i);
        if (!ziv || sad - gStetaPostavljeno[i] < STETA_SYNC_MS) continue;
        GetPlayerArmour(i, o);
        if (o <= 1.0) continue;
        SetPlayerArmour(i, 0.0);
        OnCheatDetected(i, "", 0, 13);
    }
}

#undef SetPlayerHealth
#undef SetPlayerArmour
#define SetPlayerHealth SetHP
#define SetPlayerArmour SetArmor
#define GetPlayerHealth GetHP
#define GetPlayerArmour GetArmor
