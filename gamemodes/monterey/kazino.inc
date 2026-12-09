#define KAZINO_MAX          32
#define KAZINO_ULAZA        8
#define KAZINO_SVIJET       9800
#define KAZINO_DOMET        2.5
#define KAZINO_SKIN         171
#define KAZINO_SKIN_BLAGAJNA 172
#define KAZINO_MIN_ULOG     1
#define KAZINO_MAX_ULOG     5000
#define KZ_TD               80
#define KZ_VRTI_MS          110
#define KZ_KORACI           14
#define KZ_SREDINA          320.0
#define RUL_POLJA           49
#define AV_POVRAT           85.0
#define AV_MAX              3000
#define AV_STUPACA          20
#define AV_TAKT             7
#define KZ_RUNDA_MS         6000
#define AV_SIRINA           272.0
#define AV_VISINA           118.0
#define BJ_KARATA           8
#define BJ_RUKE             4
#define BJ_W                214.0
#define BJ_RED              58.0
#define BJ_RAZMAK           18.0

enum { KZ_BLACKJACK, KZ_RULET, KZ_POKER, KZ_KOCKE, KZ_SLOT, KZ_BLAGAJNA, KZ_BACCARAT, KZ_AVIATOR, KZ_KONJI, KZ_HOLDEM }
enum { KZI_POZADINA, KZI_NASLOV, KZI_STATUS, KZI_LIJEVO, KZI_DESNO, KZI_PRVI }
enum { BTD_DILER = KZI_PRVI, BTD_DOUBLE, BTD_SPLIT, BTD_SURRENDER, BTD_RUKA, BTD_KARTA = BTD_RUKA + BJ_RUKE }
enum { VTD_KARTA = KZI_PRVI, VTD_DRZI = VTD_KARTA + 5 }
enum { TTD_PONISTI = KZI_PRVI, TTD_ZETON, TTD_POLJE = TTD_ZETON + 16 }
enum { RTD_BROJ = TTD_POLJE + RUL_POLJA }
enum { UTD_PONISTI = KZI_PRVI, UTD_ZETON }
enum { DTD_IGRAC = KZI_PRVI, DTD_DILER }
enum { STD_OKVIR = KZI_PRVI, STD_VALJAK = STD_OKVIR + 3 }
enum { BCTD_IGRAC = TTD_POLJE + 3, BCTD_BANKER, BCTD_KARTA }
enum { ATD_GRAF = TTD_POLJE, ATD_STUPAC, ATD_ODLETIO = ATD_STUPAC + AV_STUPACA, ATD_MNOZITELJ }
enum { KR_NEMA, KR_CEKA, KR_LETI }
enum E_KR { krFaza, krKraj, krT, krM, krCrash, krPobjednik, krZadnji, krToken, krKonj[5] }
enum { KTD_STAZA = TTD_POLJE + 5, KTD_CILJ, KTD_KONJ }

enum E_KZULAZ { bool:kuIma, kuDb, Float:kuX, Float:kuY, Float:kuZ, Float:kuA, STREAMER_TAG_PICKUP:kuPickup, STREAMER_TAG_3D_TEXT_LABEL:kuTekst, kuIkona }
enum E_KAZINO { bool:kzIma, kzDb, kzTip, Float:kzX, Float:kzY, Float:kzZ, Float:kzA, kzInt, kzSvijet, kzAktor, STREAMER_TAG_3D_TEXT_LABEL:kzTekst }
enum E_BJ { bjRuke, bjAktivna, bjDilerKarte[BJ_KARATA], bjDilerN, bool:bjOsiguranje, bjOsigUlog, bool:bjPrvi, bool:bjPredao, bool:bjAsovi }

static gKaz[KAZINO_MAX][E_KAZINO], gKr[KAZINO_MAX][E_KR];
static const Float:gKazinoUnutra[4] = { 1514.4, 961.75, -33.0, 270.0 };
static gKu[KAZINO_ULAZA][E_KZULAZ], gKuIgrac[MAX_PLAYERS];
static gApKazino[MAX_PLAYERS], gKzBlagajna[MAX_PLAYERS], bool:gKzBira[MAX_PLAYERS], gKzNovi[MAX_PLAYERS];
static PlayerText:gKzTd[MAX_PLAYERS][KZ_TD], gKzTdN[MAX_PLAYERS], bool:gKzOtvoren[MAX_PLAYERS], bool:gKzIgra[MAX_PLAYERS], gKzStol[MAX_PLAYERS], gKzTip[MAX_PLAYERS], gKzUlog[MAX_PLAYERS], gKzRunda[MAX_PLAYERS];
static gBj[MAX_PLAYERS][E_BJ], gBjKarte[MAX_PLAYERS][BJ_RUKE][BJ_KARATA], gBjN[MAX_PLAYERS][BJ_RUKE], gBjUlog[MAX_PLAYERS][BJ_RUKE];
static gVpKarte[MAX_PLAYERS][5], bool:gVpDrzi[MAX_PLAYERS][5], bool:gVpKoristeno[MAX_PLAYERS][52];
static gRulIshod[MAX_PLAYERS], gKzZeton[MAX_PLAYERS], gTabla[MAX_PLAYERS][RUL_POLJA];
static gBacKarte[MAX_PLAYERS][6], gBacRed[MAX_PLAYERS][6], gBacN[MAX_PLAYERS], gBacPt[MAX_PLAYERS], gBacBt[MAX_PLAYERS];
static gAvIsplaceno[MAX_PLAYERS], Float:gAvDno[MAX_PLAYERS];
static gKocke[MAX_PLAYERS][4], gSlot[MAX_PLAYERS][3];
static Float:gKonjY[MAX_PLAYERS];

static const gKzIme[][] = { "Blackjack", "Rulet", "Video poker", "Kocke", "Slot", "Blagajna", "Baccarat", "Aviator", "Konjske utrke", "Texas Hold'em" };
static const gKonjIme[][] = { "Munja", "Vihor", "Sjena", "Plamen", "Oluja" };
static const gKonjSlovo[] = "bgpry";
static const gBacIme[][] = { "Igrac", "Tie", "Bankar" };
static const gBacKvota[][] = { "1:1", "8:1", "0.95:1" };
static const gBacBoja[] = { 0x1E5AA8FF, 0x2E7D32FF, 0xB22222FF };
static const gKonjBoja[] = { 0x1E88E5FF, 0x43A047FF, 0x8E24AAFF, 0xE53935FF, 0xFDD835FF };
static const gKonjKvota[] = { 3, 4, 5, 6, 8 };
static const gKonjTezina[] = { 40, 30, 24, 20, 15 };
static const gBjBoja[] = "cdhs";
new const gKzZetoni[] = { 1, 5, 10, 25, 100, 500, 1000, 5000 };
new const gKzZetonSprite[][] = { "LD_ROUL:roulred", "LD_ROUL:roulred", "LD_ROUL:roulred", "LD_ROUL:roulgre", "LD_ROUL:roulgre", "LD_ROUL:roulbla", "LD_ROUL:roulbla", "LD_ROUL:roulbla" };
static const gRulVani[][] = { "1-12", "13-24", "25-36", "2:1", "2:1", "2:1", "1-18", "Par", "Crveno", "Crno", "Nepar", "19-36" };
static const gVpIme[][] = { "Nista", "Jacks or Better", "Two Pair", "Three of a Kind", "Straight", "Flush", "Full House", "Four of a Kind", "Straight Flush", "Royal Flush" };
static const gVpIsplata[] = { 0, 1, 2, 3, 4, 6, 9, 25, 50, 250 };
static const gSlotSprite[][] = { "LD_SLOT:cherry", "LD_SLOT:grapes", "LD_SLOT:bell", "LD_SLOT:bar1_o", "LD_SLOT:bar2_o", "LD_SLOT:r_69" };
static const gSlotTezina[] = { 35, 25, 18, 12, 7, 3 };
static const gSlotIsplata[] = { 6, 12, 20, 40, 80, 200 };
enum { VP_NISTA, VP_JOB, VP_2P, VP_3K, VP_STRAIGHT, VP_FLUSH, VP_FH, VP_4K, VP_SF, VP_ROYAL }

static bool:BacBankerVuce(b, p3)
{
    if (p3 == -1) return b <= 5;
    switch (b)
    {
        case 0, 1, 2: return true;
        case 3: return p3 != 8;
        case 4: return p3 >= 2 && p3 <= 7;
        case 5: return p3 >= 4 && p3 <= 7;
        case 6: return p3 >= 6 && p3 <= 7;
    }
    return false;
}

InitKazino()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS casino_entrances (id INTEGER PRIMARY KEY AUTOINCREMENT, x REAL NOT NULL, y REAL NOT NULL, z REAL NOT NULL, a REAL NOT NULL)"));
    new DBResult:ulazi = DB_ExecuteQuery(gDB, "SELECT id, x, y, z, a FROM casino_entrances ORDER BY id LIMIT %d", KAZINO_ULAZA);
    for (new u = 0, n = DB_GetRowCount(ulazi); u < n; u++, DB_SelectNextRow(ulazi))
    {
        gKu[u][kuDb] = DB_GetFieldInt(ulazi, 0);
        gKu[u][kuX] = DB_GetFieldFloat(ulazi, 1);
        gKu[u][kuY] = DB_GetFieldFloat(ulazi, 2);
        gKu[u][kuZ] = DB_GetFieldFloat(ulazi, 3);
        gKu[u][kuA] = DB_GetFieldFloat(ulazi, 4);
        KazinoUlazStvori(u);
    }
    DB_FreeResultSet(ulazi);
    CreateDynamicPickup(HQ_PICKUP, 1, gKazinoUnutra[0], gKazinoUnutra[1], gKazinoUnutra[2], KAZINO_SVIJET, KAZINO_MAPA_INT);
    InterakcijaOznaka(CreateDynamic3DTextLabel("Izlaz", COLOR_ORG, gKazinoUnutra[0], gKazinoUnutra[1], gKazinoUnutra[2] + 0.5, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, KAZINO_SVIJET, KAZINO_MAPA_INT), KAZINO_DOMET, SAVJET_IZLAZ);
    new k1[] = { 0, 25 }, k2[] = { 13, 39, 8 }, k3[] = { 9, 18, 45 };
    assert(BjVrijednost(k1, 2) == 21 && BjVrijednost(k2, 3) == 21 && BjVrijednost(k3, 3) == 23);
    new r1[] = { 0, 9, 10, 11, 12 }, r2[] = { 0, 1, 2, 3, 17 }, r3[] = { 10, 23, 4, 5, 7 }, r4[] = { 1, 14, 27, 4, 17 }, r5[] = { 9, 22, 2, 16, 30 }, r6[] = { 5, 18, 7, 20, 32 };
    assert(VpOcjena(r1) == VP_ROYAL && VpOcjena(r2) == VP_STRAIGHT && VpOcjena(r3) == VP_JOB && VpOcjena(r4) == VP_FH && VpOcjena(r5) == VP_NISTA && VpOcjena(r6) == VP_2P);
    assert(BacBankerVuce(5, -1) && !BacBankerVuce(6, -1) && !BacBankerVuce(3, 8) && BacBankerVuce(6, 7) && !BacBankerVuce(4, 1) && BacBankerVuce(2, 9));
    assert(RulDobitak(45, 1) == 2 && RulDobitak(45, 2) == 0 && RulDobitak(39, 36) == 3 && RulDobitak(17, 17) == 36 && RulDobitak(44, 0) == 0 && RulDobitak(0, 0) == 36 && RulDobitak(40, 4) == 3 && RulDobitak(42, 36) == 3 && RulDobitak(41, 36) == 0);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS casino_dealers (id INTEGER PRIMARY KEY AUTOINCREMENT, x REAL NOT NULL, y REAL NOT NULL, z REAL NOT NULL, a REAL NOT NULL, interior INTEGER NOT NULL, world INTEGER NOT NULL, igra INTEGER NOT NULL DEFAULT 0)"));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id, x, y, z, a, interior, world, igra FROM casino_dealers ORDER BY id LIMIT %d", KAZINO_MAX);
    for (new k = 0, n = DB_GetRowCount(res); k < n; k++)
    {
        gKaz[k][kzDb] = DB_GetFieldInt(res, 0);
        gKaz[k][kzX] = DB_GetFieldFloat(res, 1);
        gKaz[k][kzY] = DB_GetFieldFloat(res, 2);
        gKaz[k][kzZ] = DB_GetFieldFloat(res, 3);
        gKaz[k][kzA] = DB_GetFieldFloat(res, 4);
        gKaz[k][kzInt] = DB_GetFieldInt(res, 5);
        gKaz[k][kzSvijet] = DB_GetFieldInt(res, 6);
        gKaz[k][kzTip] = clamp(DB_GetFieldInt(res, 7), 0, sizeof gKzIme - 1);
        KazinoStvori(k);
        DB_SelectNextRow(res);
    }
    DB_FreeResultSet(res);
}

static KazinoUlazStvori(u)
{
    gKu[u][kuIma] = true;
    gKu[u][kuPickup] = CreateDynamicPickup(HQ_PICKUP, 1, gKu[u][kuX], gKu[u][kuY], gKu[u][kuZ], 0, 0);
    gKu[u][kuIkona] = MapaIkona(gKu[u][kuX], gKu[u][kuY], gKu[u][kuZ], 25);
    gKu[u][kuTekst] = CreateDynamic3DTextLabel("Diamond Casino", COLOR_ORG, gKu[u][kuX], gKu[u][kuY], gKu[u][kuZ] + 0.5, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0);
    InterakcijaOznaka(gKu[u][kuTekst], KAZINO_DOMET, SAVJET_ULAZ);
}

KazinoUlaz(playerid)
{
    if (GetPlayerVirtualWorld(playerid) == KAZINO_SVIJET && GetPlayerInterior(playerid) == KAZINO_MAPA_INT)
    {
        if (!IsPlayerInRangeOfPoint(playerid, 2.0, gKazinoUnutra[0], gKazinoUnutra[1], gKazinoUnutra[2])) return 0;
        new u = gKuIgrac[playerid];
        if (u < 0 || u >= KAZINO_ULAZA || !gKu[u][kuIma])
        {
            u = 0;
            while (u < KAZINO_ULAZA && !gKu[u][kuIma]) u++;
        }
        if (u == KAZINO_ULAZA) return 0;
        PrebaciIgraca(playerid, 0, 0, gKu[u][kuX], gKu[u][kuY], gKu[u][kuZ], gKu[u][kuA] + 180.0);
        return 1;
    }
    if (GetPlayerInterior(playerid) || GetPlayerVirtualWorld(playerid)) return 0;
    for (new u = 0; u < KAZINO_ULAZA; u++)
    {
        if (!gKu[u][kuIma] || !IsPlayerInRangeOfPoint(playerid, 2.0, gKu[u][kuX], gKu[u][kuY], gKu[u][kuZ])) continue;
        gKuIgrac[playerid] = u;
        PrebaciIgraca(playerid, KAZINO_MAPA_INT, KAZINO_SVIJET, gKazinoUnutra[0], gKazinoUnutra[1], gKazinoUnutra[2], gKazinoUnutra[3]);
        return 1;
    }
    return 0;
}

static bool:KzRundaIgra(tip)
{
    return tip == KZ_AVIATOR || tip == KZ_KONJI;
}

static bool:KzGleda(i, k)
{
    return IsPlayerConnected(i) && gKzOtvoren[i] && gKzStol[i] == k && gKzTip[i] == gKaz[k][kzTip];
}

static bool:KzSudjeluje(i, k)
{
    return IsPlayerConnected(i) && gKzIgra[i] && gKzStol[i] == k && gKzTip[i] == gKaz[k][kzTip];
}

static bool:KzTabla(tip)
{
    return tip == KZ_RULET || tip == KZ_BACCARAT || tip == KZ_KONJI || tip == KZ_AVIATOR;
}

static bool:KazinoMasina(tip)
{
    return tip == KZ_POKER || tip == KZ_SLOT || tip == KZ_AVIATOR || tip == KZ_KONJI;
}

static KazinoStvori(k)
{
    new tekst[32];
    gKaz[k][kzIma] = true;
    gKaz[k][kzAktor] = INVALID_ACTOR_ID;
    gKr[k][krFaza] = KR_NEMA;
    gKr[k][krToken]++;
    if (!KazinoMasina(gKaz[k][kzTip]))
    {
        gKaz[k][kzAktor] = CreateActor(gKaz[k][kzTip] == KZ_BLAGAJNA ? KAZINO_SKIN_BLAGAJNA : KAZINO_SKIN, gKaz[k][kzX], gKaz[k][kzY], gKaz[k][kzZ], gKaz[k][kzA]);
        SetActorVirtualWorld(gKaz[k][kzAktor], gKaz[k][kzSvijet]);
        SetActorInvulnerable(gKaz[k][kzAktor], true);
    }
    format(tekst, sizeof tekst, "%s", gKzIme[gKaz[k][kzTip]]);
    gKaz[k][kzTekst] = CreateDynamic3DTextLabel(tekst, COLOR_ORG, gKaz[k][kzX], gKaz[k][kzY], gKaz[k][kzZ] + (KazinoMasina(gKaz[k][kzTip]) ? 0.5 : 1.2), 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, gKaz[k][kzSvijet], gKaz[k][kzInt]);
    InterakcijaOznaka(gKaz[k][kzTekst]);
    if (gKaz[k][kzTip] == KZ_HOLDEM) PokerStvori(k, gKaz[k][kzX], gKaz[k][kzY], gKaz[k][kzZ], gKaz[k][kzA], gKaz[k][kzInt], gKaz[k][kzSvijet], gKaz[k][kzAktor]);
}

static bool:KazinoBlizu(playerid, k)
{
    return k >= 0 && k < KAZINO_MAX && gKaz[k][kzIma] && GetPlayerVirtualWorld(playerid) == gKaz[k][kzSvijet] && GetPlayerInterior(playerid) == gKaz[k][kzInt] && IsPlayerInRangeOfPoint(playerid, KAZINO_DOMET, gKaz[k][kzX], gKaz[k][kzY], gKaz[k][kzZ]);
}

static KzDiler(playerid, const anim[])
{
    new k = gKzStol[playerid];
    if (k >= 0 && k < KAZINO_MAX && gKaz[k][kzIma] && gKaz[k][kzAktor] != INVALID_ACTOR_ID) ApplyActorAnimation(gKaz[k][kzAktor], "CASINO", anim, 4.1, false, false, false, false, 0);
}

static KzKarta(playerid)
{
    new c;
    do c = random(52);
    while (gVpKoristeno[playerid][c]);
    gVpKoristeno[playerid][c] = true;
    return c;
}

static KzSprite(playerid, idx, Float:x, Float:y, Float:w, Float:h, const sprite[], boja = -1)
{
    gKzTd[playerid][idx] = TdSlika(playerid, x, y, w, h, boja, sprite);
    if (idx >= gKzTdN[playerid]) gKzTdN[playerid] = idx + 1;
}

static KzTekst(playerid, idx, Float:x, Float:y, const tekst[], boja, Float:sirina, Float:visina, TEXT_DRAW_ALIGN:poravnanje = TEXT_DRAW_ALIGN_LEFT)
{
    new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, tekst);
    PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_2);
    PlayerTextDrawLetterSize(playerid, td, sirina, visina);
    PlayerTextDrawColour(playerid, td, boja);
    PlayerTextDrawSetShadow(playerid, td, 0);
    PlayerTextDrawSetOutline(playerid, td, 1);
    PlayerTextDrawBackgroundColour(playerid, td, 0x000000AA);
    PlayerTextDrawAlignment(playerid, td, poravnanje);
    gKzTd[playerid][idx] = td;
    if (idx >= gKzTdN[playerid]) gKzTdN[playerid] = idx + 1;
}

static KzGumb(playerid, idx, Float:x, Float:y, Float:w, boja)
{
    KzTekst(playerid, idx, x, y, "_", 0xFFFFFFFF, 0.2, 1.0, TEXT_DRAW_ALIGN_CENTER);
    new PlayerText:td = gKzTd[playerid][idx];
    PlayerTextDrawSetOutline(playerid, td, 0);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, boja);
    PlayerTextDrawTextSize(playerid, td, 12.0, w);
    PlayerTextDrawSetSelectable(playerid, td, true);
}

static Float:KzPanel(playerid, Float:w, Float:h, boja = 0x0F4D2AEE)
{
    new Float:x = KZ_SREDINA - w / 2.0, Float:y = 224.0 - h / 2.0;
    KzSprite(playerid, KZI_POZADINA, x, y, w, h, "LD_SPAC:white", boja);
    KzTekst(playerid, KZI_NASLOV, KZ_SREDINA, y + 4.0, gKzIme[gKzTip[playerid]], 0xE8C15AFF, 0.4, 1.6, TEXT_DRAW_ALIGN_CENTER);
    TdTekstAko(playerid, gKzTd[playerid][KZI_NASLOV], T(playerid, gKzIme[gKzTip[playerid]]));
    KzTekst(playerid, KZI_STATUS, KZ_SREDINA, y + h - 58.0, "_", 0xFFFFFFFF, 0.18, 0.85, TEXT_DRAW_ALIGN_CENTER);
    KzGumb(playerid, KZI_LIJEVO, x + 38.0, y + h - 38.0, 60.0, 0x1E5AA8FF);
    KzGumb(playerid, KZI_DESNO, x + w - 38.0, y + h - 38.0, 60.0, 0x8B2E2EFF);
    for (new i = KZI_POZADINA; i <= KZI_STATUS; i++) PlayerTextDrawShow(playerid, gKzTd[playerid][i]);
    return y;
}

static KzPostavi(playerid, idx, const tekst[], bool:vidljivo = true)
{
    TdTekstAko(playerid, gKzTd[playerid][idx], tekst);
    if (vidljivo) TdPokaziAko(playerid, gKzTd[playerid][idx]);
    else if (TdVidljiv(playerid, gKzTd[playerid][idx])) PlayerTextDrawHide(playerid, gKzTd[playerid][idx]);
}

static KzUnisti(playerid)
{
    for (new i = 0; i < gKzTdN[playerid]; i++) PlayerTextDrawDestroy(playerid, gKzTd[playerid][i]);
    gKzTdN[playerid] = 0;
}

static KzKraj(playerid, const ishod[], ulog, isplata, bool:placeno = false)
{
    new tekst[128];
    gKzIgra[playerid] = false;
    if (isplata && !placeno && !GiveItem(playerid, ITEM_ZETONI, isplata)) DajNovac(playerid, isplata);
    KzDiler(playerid, isplata > ulog ? ("cards_lose") : ("cards_win"));
    if (isplata > ulog) PlayerPlaySound(playerid, 4201, 0.0, 0.0, 0.0);
    else if (isplata < ulog) PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
    format(tekst, sizeof tekst, T(playerid, "%s Ulog: $%d, isplata: $%d"), T(playerid, ishod), ulog, isplata);
    SendClientMessage(playerid, isplata > ulog ? COLOR_INFO : COLOR_ERROR, "%s: %s", T(playerid, gKzIme[gKzTip[playerid]]), tekst);
    if (!gKzOtvoren[playerid]) return;
    format(tekst, sizeof tekst, T(playerid, "%s~n~Ulog: $%d, isplata: $%d"), T(playerid, ishod), ulog, isplata);
    KzPostavi(playerid, KZI_STATUS, tekst);
    KzPostavi(playerid, KZI_LIJEVO, T(playerid, "Ponovno"));
    KzPostavi(playerid, KZI_DESNO, T(playerid, "Zatvori"));
}

KazinoKey(playerid)
{
    if (!gUlogiran[playerid] || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || IsRanjen(playerid) || ImaLisice(playerid)) return 0;
    new k = 0;
    while (k < KAZINO_MAX && !KazinoBlizu(playerid, k)) k++;
    if (k == KAZINO_MAX) return 0;
    if (gKzBira[playerid] || (gKzOtvoren[playerid] && KzTabla(gKzTip[playerid]))) return 1;
    if (gKzIgra[playerid] && (!KzRundaIgra(gKzTip[playerid]) || gKzStol[playerid] != k)) return 1;
    if (gKaz[k][kzTip] == KZ_HOLDEM) return PokerKazino(playerid, k);
    gKzStol[playerid] = k;
    gKzTip[playerid] = gKaz[k][kzTip];
    if (gKzTip[playerid] == KZ_BLAGAJNA)
    {
        AktorKaze(playerid, gKaz[k][kzAktor], "Blagajnica", "Izvolite, zetoni ili isplata?");
        new list[128], len = 0;
        DodajStupac(list, len, T(playerid, "Kupi zetone"));
        DodajStupac(list, len, T(playerid, "Zamijeni zetone za novac"));
        return PrikaziDialog(playerid, DLG_KAZINO_BLAGAJNA, DIALOG_STYLE_LIST, T(playerid, "Blagajna"), list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
    }
    if (!gInv[playerid][ITEM_ZETONI] && !gKzIgra[playerid]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate zetona. Kupite ih na blagajni kazina."));
    if (gKaz[k][kzAktor] != INVALID_ACTOR_ID) AktorKaze(playerid, gKaz[k][kzAktor], "Krupije", "Dobrodosli za stol, koliko ulazete?");
    if (gKzTip[playerid] == KZ_RULET) return RulOtvori(playerid);
    if (gKzTip[playerid] == KZ_BACCARAT) return BacOtvori(playerid);
    if (gKzTip[playerid] == KZ_KONJI) return KonjiOtvori(playerid);
    if (gKzTip[playerid] == KZ_AVIATOR) return AvOtvori(playerid);
    return KzUlogOtvori(playerid);
}

DLG:kazino_blagajna(playerid, response, listitem)
{
    if (!response || listitem < 0 || listitem > 1 || !KazinoBlizu(playerid, gKzStol[playerid])) return 1;
    new body[128];
    gKzBlagajna[playerid] = listitem;
    if (listitem) format(body, sizeof body, T(playerid, "Imate %d zetona. Koliko zamjenjujete za novac?"), gInv[playerid][ITEM_ZETONI]);
    else format(body, sizeof body, T(playerid, "Imate $%d. Koliko zetona kupujete? (1 zeton = $1)"), gNovac[playerid]);
    return PrikaziDialog(playerid, DLG_KAZINO_BLAGAJNA_UNOS, DIALOG_STYLE_INPUT, T(playerid, "Blagajna"), body, T(playerid, "Potvrdi"), T(playerid, "Natrag"));
}

DLG:kazino_blagajna_unos(playerid, response, const inputtext[])
{
    if (!KazinoBlizu(playerid, gKzStol[playerid])) return 1;
    if (!response) return KazinoKey(playerid);
    new n = ProvjeriBroj(inputtext) && strlen(inputtext) < 9 ? strval(inputtext) : 0;
    if (n <= 0) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Iznos mora biti veci od 0."));
    if (gKzBlagajna[playerid])
    {
        if (gInv[playerid][ITEM_ZETONI] < n) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno zetona."));
        if (!DajNovac(playerid, n)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete nositi toliko."));
        GiveItem(playerid, ITEM_ZETONI, -n);
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Zamijenili ste %d zetona za $%d."), n, n);
    }
    if (gNovac[playerid] < n) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno novca."));
    if (!GiveItem(playerid, ITEM_ZETONI, n)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete nositi toliko."));
    DajNovac(playerid, -n);
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Kupili ste %d zetona za $%d."), n, n);
}

static bool:KzPokreni(playerid, ulog)
{
    if (ulog < KAZINO_MIN_ULOG || ulog > KAZINO_MAX_ULOG)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ulog mora biti izmedu $%d i $%d."), KAZINO_MIN_ULOG, KAZINO_MAX_ULOG);
        return false;
    }
    if (gInv[playerid][ITEM_ZETONI] < ulog)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno zetona."));
        return false;
    }
    GiveItem(playerid, ITEM_ZETONI, -ulog);
    PlayerPlaySound(playerid, 1083, 0.0, 0.0, 0.0);
    gKzBira[playerid] = false;
    gKzUlog[playerid] = ulog;
    gKzIgra[playerid] = true;
    gKzRunda[playerid]++;
    KzUnisti(playerid);
    if (!gKzOtvoren[playerid])
    {
        gKzOtvoren[playerid] = true;
        SelectTextDraw(playerid, 0xE8C15AFF);
    }
    switch (gKzTip[playerid])
    {
        case KZ_BLACKJACK: BjPocni(playerid);
        case KZ_POKER: VpPocni(playerid);
        case KZ_KOCKE: KockePocni(playerid);
        case KZ_SLOT: SlotPocni(playerid);
    }
    return true;
}

static KzSlobodno(playerid, ulozeno)
{
    return (gInv[playerid][ITEM_ZETONI] < KAZINO_MAX_ULOG ? gInv[playerid][ITEM_ZETONI] : KAZINO_MAX_ULOG) - ulozeno;
}

static KzZetoniNapravi(playerid, prvi, Float:x, Float:y)
{
    new tekst[8];
    for (new i = 0; i < sizeof gKzZetoni; i++)
    {
        new Float:cx = x + float(i) * 40.0;
        KzSprite(playerid, prvi + i, cx - 13.0, y, 26.0, 26.0, gKzZetonSprite[i]);
        PlayerTextDrawSetSelectable(playerid, gKzTd[playerid][prvi + i], true);
        format(tekst, sizeof tekst, "$%d", gKzZetoni[i]);
        KzTekst(playerid, prvi + sizeof gKzZetoni + i, cx, y + 8.0, tekst, 0xFFFFFFFF, 0.16, 0.75, TEXT_DRAW_ALIGN_CENTER);
    }
}

static KzZetoniSakrij(playerid, prvi)
{
    for (new i = 0; i < sizeof gKzZetoni * 2; i++) PlayerTextDrawHide(playerid, gKzTd[playerid][prvi + i]);
}

static KzZetoniPrikazi(playerid, prvi, slobodno, odabran = -1)
{
    for (new i = 0; i < sizeof gKzZetoni; i++)
    {
        new PlayerText:td = gKzTd[playerid][prvi + i], PlayerText:tekst = gKzTd[playerid][prvi + sizeof gKzZetoni + i];
        if (gKzZetoni[i] > slobodno)
        {
            PlayerTextDrawHide(playerid, td);
            PlayerTextDrawHide(playerid, tekst);
            continue;
        }
        PlayerTextDrawColour(playerid, td, i == odabran ? 0xFFD54FFF : 0xFFFFFFFF);
        PlayerTextDrawColour(playerid, tekst, i == odabran ? 0xFFD54FFF : 0xFFFFFFFF);
        PlayerTextDrawShow(playerid, td);
        PlayerTextDrawShow(playerid, tekst);
    }
}

static KzUlogCrtaj(playerid)
{
    new tekst[64];
    KzZetoniPrikazi(playerid, UTD_ZETON, KzSlobodno(playerid, gKzNovi[playerid]));
    format(tekst, sizeof tekst, T(playerid, "Zetoni: %d~n~Ulog: $%d"), gInv[playerid][ITEM_ZETONI] - gKzNovi[playerid], gKzNovi[playerid]);
    KzPostavi(playerid, KZI_STATUS, tekst);
}

static KzUlogOtvori(playerid)
{
    KzUnisti(playerid);
    if (!gKzOtvoren[playerid])
    {
        gKzOtvoren[playerid] = true;
        SelectTextDraw(playerid, 0xE8C15AFF);
    }
    gKzBira[playerid] = true;
    gKzNovi[playerid] = 0;
    new Float:y = KzPanel(playerid, 340.0, 120.0);
    KzGumb(playerid, UTD_PONISTI, KZ_SREDINA, y + 82.0, 60.0, 0x555555FF);
    KzZetoniNapravi(playerid, UTD_ZETON, KZ_SREDINA - 140.0, y + 34.0);
    KzPostavi(playerid, KZI_LIJEVO, T(playerid, "Igraj"));
    KzPostavi(playerid, KZI_DESNO, T(playerid, "Zatvori"));
    KzPostavi(playerid, UTD_PONISTI, T(playerid, "Ponisti"));
    KzUlogCrtaj(playerid);
    return 1;
}

static KzUlogKlik(playerid, PlayerText:td)
{
    if (td == gKzTd[playerid][KZI_DESNO]) KazinoZatvori(playerid);
    else if (td == gKzTd[playerid][KZI_LIJEVO])
    {
        if (!KazinoBlizu(playerid, gKzStol[playerid])) KazinoZatvori(playerid);
        else if (gKzNovi[playerid] < KAZINO_MIN_ULOG) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Odaberite zetone za ulog."));
        else KzPokreni(playerid, gKzNovi[playerid]);
    }
    else if (td == gKzTd[playerid][UTD_PONISTI])
    {
        gKzNovi[playerid] = 0;
        KzUlogCrtaj(playerid);
    }
    else
    {
        for (new i = 0; i < sizeof gKzZetoni; i++)
        {
            if (td != gKzTd[playerid][UTD_ZETON + i]) continue;
            if (gKzZetoni[i] <= KzSlobodno(playerid, gKzNovi[playerid])) gKzNovi[playerid] += gKzZetoni[i];
            KzUlogCrtaj(playerid);
            return 1;
        }
        return 0;
    }
    return 1;
}

static KzTablaBroj(playerid)
{
    switch (gKzTip[playerid])
    {
        case KZ_BACCARAT: return 3;
        case KZ_KONJI: return sizeof gKonjIme;
        case KZ_AVIATOR: return 1;
    }
    return RUL_POLJA;
}

static KzTablaUkupno(playerid)
{
    new ukupno = 0;
    for (new i = 0, n = KzTablaBroj(playerid); i < n; i++) ukupno += gTabla[playerid][i];
    return ukupno;
}

static KzTablaBoja(playerid, polje)
{
    switch (gKzTip[playerid])
    {
        case KZ_BACCARAT: return gBacBoja[polje];
        case KZ_KONJI: return gKonjBoja[polje];
    }
    return RulBoja(polje);
}

static KzTablaAkcija(playerid, akcija[], size = sizeof (akcija))
{
    akcija[0] = EOS;
    strcat(akcija, T(playerid, gKzTip[playerid] == KZ_RULET ? ("Spin") : gKzTip[playerid] == KZ_BACCARAT ? ("Deal") : ("Start")), size);
}

static KzTablaOsvjezi(playerid, polje)
{
    new PlayerText:td = gKzTd[playerid][TTD_POLJE + polje], bool:ima = gTabla[playerid][polje] > 0;
    PlayerTextDrawBoxColour(playerid, td, ima ? 0xE8C15AFF : KzTablaBoja(playerid, polje));
    PlayerTextDrawColour(playerid, td, ima || (gKzTip[playerid] == KZ_KONJI && polje == 4) ? 0x000000FF : 0xFFFFFFFF);
    PlayerTextDrawShow(playerid, td);
}

static KzTablaPolje(playerid, polje, Float:x, Float:y, Float:w, const tekst[])
{
    KzGumb(playerid, TTD_POLJE + polje, x, y, w, KzTablaBoja(playerid, polje));
    TdTekstAko(playerid, gKzTd[playerid][TTD_POLJE + polje], tekst);
    KzTablaOsvjezi(playerid, polje);
}

static KzTablaZetoni(playerid)
{
    new slobodno = KzSlobodno(playerid, KzTablaUkupno(playerid));
    while (gKzZeton[playerid] > 0 && gKzZetoni[gKzZeton[playerid]] > slobodno) gKzZeton[playerid]--;
    KzZetoniPrikazi(playerid, TTD_ZETON, slobodno, gKzZeton[playerid]);
}

static KzTablaStatus(playerid, polje)
{
    new tekst[128], ime[24], ostalo = gInv[playerid][ITEM_ZETONI] - KzTablaUkupno(playerid);
    KzTablaZetoni(playerid);
    if (KzRundaIgra(gKzTip[playerid]))
    {
        KzRundaStatus(playerid);
        return;
    }
    if (polje < 0)
    {
        KzTablaAkcija(playerid, ime);
        format(tekst, sizeof tekst, T(playerid, "Zetoni: %d~n~Postavite zetone i kliknite %s."), ostalo, ime);
        KzPostavi(playerid, KZI_STATUS, tekst);
        return;
    }
    switch (gKzTip[playerid])
    {
        case KZ_BACCARAT: strcat(ime, T(playerid, gBacIme[polje]));
        case KZ_KONJI: strcat(ime, T(playerid, gKonjIme[polje]));
        default:
        {
            if (polje <= 36) valstr(ime, polje);
            else strcat(ime, T(playerid, gRulVani[polje - 37]));
        }
    }
    format(tekst, sizeof tekst, T(playerid, "Zetoni: %d, ukupni ulog: $%d~n~%s: $%d"), ostalo, KzTablaUkupno(playerid), ime, gTabla[playerid][polje]);
    KzPostavi(playerid, KZI_STATUS, tekst);
}

static Float:KzTablaOtvori(playerid, Float:w, Float:h, Float:zetoniY, boja = 0x0F4D2AEE)
{
    new akcija[8];
    KzUnisti(playerid);
    if (!gKzOtvoren[playerid])
    {
        gKzOtvoren[playerid] = true;
        SelectTextDraw(playerid, 0xE8C15AFF);
    }
    if (!gKzIgra[playerid]) for (new i = 0; i < RUL_POLJA; i++) gTabla[playerid][i] = 0;
    new Float:y = KzPanel(playerid, w, h, boja);
    KzGumb(playerid, TTD_PONISTI, KZ_SREDINA, y + h - 38.0, 60.0, 0x555555FF);
    KzZetoniNapravi(playerid, TTD_ZETON, KZ_SREDINA - 140.0, y + zetoniY);
    KzTablaAkcija(playerid, akcija);
    KzPostavi(playerid, KZI_LIJEVO, akcija);
    KzPostavi(playerid, KZI_DESNO, T(playerid, "Zatvori"));
    KzPostavi(playerid, TTD_PONISTI, T(playerid, "Ponisti"));
    return y;
}

static bool:KzTablaKreni(playerid)
{
    new ukupno = KzTablaUkupno(playerid);
    if (!KazinoBlizu(playerid, gKzStol[playerid]))
    {
        KazinoZatvori(playerid);
        return false;
    }
    if (ukupno < KAZINO_MIN_ULOG)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Odaberite zetone za ulog."));
        return false;
    }
    if (gInv[playerid][ITEM_ZETONI] < ukupno)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno zetona."));
        return false;
    }
    GiveItem(playerid, ITEM_ZETONI, -ukupno);
    gKzUlog[playerid] = ukupno;
    gKzIgra[playerid] = true;
    gKzRunda[playerid]++;
    KzPostavi(playerid, KZI_LIJEVO, "_", false);
    KzPostavi(playerid, KZI_DESNO, "_", false);
    KzPostavi(playerid, TTD_PONISTI, "_", false);
    KzZetoniSakrij(playerid, TTD_ZETON);
    KzDiler(playerid, "dealone");
    return true;
}

static KzTablaKraj(playerid, const ishod[], isplata)
{
    new akcija[8];
    KzKraj(playerid, ishod, gKzUlog[playerid], isplata);
    if (!gKzOtvoren[playerid]) return;
    KzTablaAkcija(playerid, akcija);
    KzPostavi(playerid, KZI_LIJEVO, akcija);
    KzPostavi(playerid, TTD_PONISTI, T(playerid, "Ponisti"));
    KzTablaZetoni(playerid);
}

static KzTablaKlik(playerid, PlayerText:td)
{
    if (KzRundaIgra(gKzTip[playerid]))
    {
        if (td == gKzTd[playerid][KZI_DESNO])
        {
            KazinoZatvori(playerid);
            return 1;
        }
        if (td == gKzTd[playerid][KZI_LIJEVO])
        {
            AvIsplati(playerid);
            return 1;
        }
        if (gKr[gKzStol[playerid]][krFaza] == KR_LETI || gKzIgra[playerid]) return 1;
        if (gKzTip[playerid] == KZ_AVIATOR)
        {
            if (td == gKzTd[playerid][TTD_PONISTI]) gTabla[playerid][0] = 0;
            else
            {
                new i = 0;
                while (i < sizeof gKzZetoni && td != gKzTd[playerid][TTD_ZETON + i]) i++;
                if (i == sizeof gKzZetoni) return 0;
                if (gKzZetoni[i] <= KzSlobodno(playerid, gTabla[playerid][0])) gTabla[playerid][0] += gKzZetoni[i];
            }
            KzRundaCrtaj(playerid);
            return 1;
        }
    }
    if (gKzIgra[playerid]) return 1;
    if (td == gKzTd[playerid][KZI_DESNO]) KazinoZatvori(playerid);
    else if (td == gKzTd[playerid][KZI_LIJEVO])
    {
        if (!KzTablaKreni(playerid)) return 1;
        switch (gKzTip[playerid])
        {
            case KZ_RULET: RulVrti(playerid);
            case KZ_BACCARAT: BacDijeli(playerid);
        }
    }
    else if (td == gKzTd[playerid][TTD_PONISTI])
    {
        for (new i = 0, n = KzTablaBroj(playerid); i < n; i++)
        {
            if (!gTabla[playerid][i]) continue;
            gTabla[playerid][i] = 0;
            KzTablaOsvjezi(playerid, i);
        }
        KzTablaStatus(playerid, -1);
    }
    else
    {
        for (new i = 0; i < sizeof gKzZetoni; i++)
        {
            if (td != gKzTd[playerid][TTD_ZETON + i]) continue;
            gKzZeton[playerid] = i;
            KzTablaZetoni(playerid);
            return 1;
        }
        for (new p = 0, n = KzTablaBroj(playerid); p < n; p++)
        {
            if (td != gKzTd[playerid][TTD_POLJE + p]) continue;
            new zeton = gKzZetoni[gKzZeton[playerid]], ukupno = KzTablaUkupno(playerid);
            if (zeton > KzSlobodno(playerid, ukupno))
            {
                if (ukupno + zeton > KAZINO_MAX_ULOG) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Najveci ukupni ulog je $%d."), KAZINO_MAX_ULOG);
                else SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno zetona."));
                return 1;
            }
            gTabla[playerid][p] += zeton;
            KzTablaOsvjezi(playerid, p);
            KzTablaStatus(playerid, p);
            return 1;
        }
        return 0;
    }
    return 1;
}

static BacVrijednost(c)
{
    new r = c % 13 + 1;
    return r >= 10 ? 0 : r;
}

static BacZbroj(const karte[], od, n)
{
    new s = 0;
    for (new i = 0; i < n; i++) s += BacVrijednost(karte[od + i]);
    return s % 10;
}

static BacOtvori(playerid)
{
    new Float:x = KZ_SREDINA - 160.0, Float:y = KzTablaOtvori(playerid, 320.0, 236.0, 120.0), tekst[24];
    for (new i = 0; i < 3; i++)
    {
        format(tekst, sizeof tekst, "%s %s", T(playerid, gBacIme[i]), gBacKvota[i]);
        KzTablaPolje(playerid, i, x + 60.0 + float(i) * 100.0, y + 92.0, i == 1 ? 80.0 : 96.0, tekst);
    }
    KzTekst(playerid, BCTD_IGRAC, x + 16.0, y + 24.0, T(playerid, "Igrac"), 0xFFFFFFFF, 0.2, 0.9);
    KzTekst(playerid, BCTD_BANKER, x + 176.0, y + 24.0, T(playerid, "Bankar"), 0xFFFFFFFF, 0.2, 0.9);
    PlayerTextDrawShow(playerid, gKzTd[playerid][BCTD_IGRAC]);
    PlayerTextDrawShow(playerid, gKzTd[playerid][BCTD_BANKER]);
    for (new s = 0; s < 2; s++)
        for (new i = 0; i < 3; i++)
            KzSprite(playerid, BCTD_KARTA + s * 3 + i, x + (s ? 176.0 : 16.0) + float(i) * 36.0, y + 36.0, 34.0, 46.0, "LD_CARD:cdback");
    KzTablaStatus(playerid, -1);
    return 1;
}

static BacCrtaj(playerid, otkriveno)
{
    new sprite[16], tekst[24], vidi[2], zbroj[2];
    for (new k = 0; k < gBacN[playerid]; k++)
    {
        new mjesto = gBacRed[playerid][k], PlayerText:td = gKzTd[playerid][BCTD_KARTA + mjesto], c = gBacKarte[playerid][mjesto];
        if (k >= otkriveno)
        {
            PlayerTextDrawHide(playerid, td);
            continue;
        }
        format(sprite, sizeof sprite, "LD_CARD:cd%d%c", c % 13 + 1, gBjBoja[c / 13]);
        KzPostavi(playerid, BCTD_KARTA + mjesto, sprite);
        vidi[mjesto / 3]++;
        zbroj[mjesto / 3] += BacVrijednost(c);
    }
    for (new s = 0; s < 2; s++)
    {
        if (vidi[s]) format(tekst, sizeof tekst, "%s: %d", T(playerid, s ? ("Bankar") : ("Igrac")), zbroj[s] % 10);
        else strcat(tekst, T(playerid, s ? ("Bankar") : ("Igrac")));
        KzPostavi(playerid, s ? BCTD_BANKER : BCTD_IGRAC, tekst);
        tekst[0] = EOS;
    }
}

static BacDijeli(playerid)
{
    new ni = 2, nb = 2, p3 = -1;
    for (new i = 0; i < 6; i++) gBacKarte[playerid][i] = random(52);
    if (BacZbroj(gBacKarte[playerid], 0, 2) < 8 && BacZbroj(gBacKarte[playerid], 3, 2) < 8)
    {
        if (BacZbroj(gBacKarte[playerid], 0, 2) <= 5)
        {
            ni = 3;
            p3 = BacVrijednost(gBacKarte[playerid][2]);
        }
        if (BacBankerVuce(BacZbroj(gBacKarte[playerid], 3, 2), p3)) nb = 3;
    }
    gBacN[playerid] = 0;
    gBacRed[playerid][gBacN[playerid]++] = 0;
    gBacRed[playerid][gBacN[playerid]++] = 3;
    gBacRed[playerid][gBacN[playerid]++] = 1;
    gBacRed[playerid][gBacN[playerid]++] = 4;
    if (ni == 3) gBacRed[playerid][gBacN[playerid]++] = 2;
    if (nb == 3) gBacRed[playerid][gBacN[playerid]++] = 5;
    gBacPt[playerid] = BacZbroj(gBacKarte[playerid], 0, ni);
    gBacBt[playerid] = BacZbroj(gBacKarte[playerid], 3, nb);
    BacCrtaj(playerid, 0);
    KzVrti(playerid);
}

static bool:BacKorak(playerid, korak)
{
    if (korak % 3) return true;
    if (korak / 3 >= gBacN[playerid])
    {
        BacKraj(playerid);
        return false;
    }
    BacCrtaj(playerid, korak / 3 + 1);
    KzDiler(playerid, "dealone");
    return true;
}

static BacKraj(playerid)
{
    new pt = gBacPt[playerid], bt = gBacBt[playerid], isplata = 0, tekst[32];
    if (gKzOtvoren[playerid]) BacCrtaj(playerid, gBacN[playerid]);
    if (pt == bt) isplata = gTabla[playerid][0] + gTabla[playerid][1] * 9 + gTabla[playerid][2];
    else if (pt > bt) isplata = gTabla[playerid][0] * 2;
    else isplata = gTabla[playerid][2] + gTabla[playerid][2] * 95 / 100;
    if (pt == bt) format(tekst, sizeof tekst, T(playerid, "Tie %d - %d"), pt, bt);
    else format(tekst, sizeof tekst, "%s %d - %d", T(playerid, pt > bt ? ("Igrac") : ("Bankar")), pt > bt ? pt : bt, pt > bt ? bt : pt);
    KzTablaKraj(playerid, tekst, isplata);
}

static AvMnozitelj(t)
{
    new m = 100;
    for (new i = 0; i < t; i++) m += m / 60 > 0 ? m / 60 : 1;
    return m;
}

static Float:AvVisina(m)
{
    new Float:h = floatlog(float(m) / 100.0, 10.0) * AV_VISINA;
    return h < 1.0 ? 1.0 : h > AV_VISINA ? AV_VISINA : h;
}

static AvStupac(playerid, j, m)
{
    new Float:sirina = AV_SIRINA / float(AV_STUPACA), Float:h = AvVisina(m);
    PlayerTextDrawDestroy(playerid, gKzTd[playerid][ATD_STUPAC + j]);
    KzSprite(playerid, ATD_STUPAC + j, KZ_SREDINA - 136.0 + float(j) * sirina, gAvDno[playerid] - h, sirina, h, "LD_SPAC:white", 0xD32F2FAA);
    PlayerTextDrawShow(playerid, gKzTd[playerid][ATD_STUPAC + j]);
}

static AvGraf(playerid, k)
{
    new t = gKr[k][krT];
    for (new j = 0; j < AV_STUPACA; j++)
    {
        if (gKr[k][krFaza] != KR_LETI && gKr[k][krZadnji] == -1) PlayerTextDrawHide(playerid, gKzTd[playerid][ATD_STUPAC + j]);
        else if ((j + 1) * AV_TAKT <= t) AvStupac(playerid, j, AvMnozitelj((j + 1) * AV_TAKT));
        else PlayerTextDrawHide(playerid, gKzTd[playerid][ATD_STUPAC + j]);
    }
}

static KonjPostavi(playerid, i, frame)
{
    new sprite[20], Float:x = KZ_SREDINA - 150.0 + float(gKr[gKzStol[playerid]][krKonj][i]) * 2.6;
    PlayerTextDrawDestroy(playerid, gKzTd[playerid][KTD_KONJ + i]);
    format(sprite, sizeof sprite, "LD_OTB:%cride%d", gKonjSlovo[i], frame % 8 + 1);
    KzSprite(playerid, KTD_KONJ + i, x, gKonjY[playerid] + float(i) * 22.0, 40.0, 22.0, sprite);
    PlayerTextDrawShow(playerid, gKzTd[playerid][KTD_KONJ + i]);
}

static KzRundaStatus(playerid)
{
    new k = gKzStol[playerid], tekst[160], red[64], m = gKr[k][krM];
    if (gKr[k][krFaza] == KR_LETI)
    {
        if (!gKzIgra[playerid]) strcat(tekst, T(playerid, "Runda u tijeku"));
        else if (gKzTip[playerid] == KZ_KONJI) format(tekst, sizeof tekst, T(playerid, "Vas ulog: $%d"), gKzUlog[playerid]);
        else if (gAvIsplaceno[playerid]) format(tekst, sizeof tekst, T(playerid, "Isplaceno: $%d (%d.%02dx)"), gKzUlog[playerid] * gAvIsplaceno[playerid] / 100, gAvIsplaceno[playerid] / 100, gAvIsplaceno[playerid] % 100);
        else format(tekst, sizeof tekst, T(playerid, "Isplata: $%d"), gKzUlog[playerid] * m / 100);
        KzPostavi(playerid, KZI_STATUS, tekst);
        return;
    }
    if (gKr[k][krZadnji] == -1) strcat(red, T(playerid, "Postavite zetone za sljedecu rundu."));
    else if (gKzTip[playerid] == KZ_KONJI) format(red, sizeof red, T(playerid, "Pobjednik: %s"), T(playerid, gKonjIme[gKr[k][krZadnji]]));
    else format(red, sizeof red, T(playerid, "Odletio na %d.%02dx"), gKr[k][krZadnji] / 100, gKr[k][krZadnji] % 100);
    new sekundi = (gKr[k][krKraj] - GetTickCount() + 999) / 1000;
    format(tekst, sizeof tekst, T(playerid, "%s~n~Pocetak za %d s  |  Zetoni: %d  |  Ulog: $%d"), red, sekundi < 0 ? 0 : sekundi, gInv[playerid][ITEM_ZETONI] - KzTablaUkupno(playerid), KzTablaUkupno(playerid));
    KzPostavi(playerid, KZI_STATUS, tekst);
}

static KzRundaCrtaj(playerid)
{
    new k = gKzStol[playerid], bool:leti = gKr[k][krFaza] == KR_LETI;
    if (leti) KzZetoniSakrij(playerid, TTD_ZETON);
    else KzTablaZetoni(playerid);
    KzPostavi(playerid, TTD_PONISTI, T(playerid, "Ponisti"), !leti);
    KzPostavi(playerid, KZI_LIJEVO, T(playerid, "Isplati"), leti && gKzTip[playerid] == KZ_AVIATOR && gKzIgra[playerid] && !gAvIsplaceno[playerid]);
    KzPostavi(playerid, KZI_DESNO, T(playerid, "Zatvori"));
    if (gKzTip[playerid] == KZ_AVIATOR)
    {
        new tekst[16], m = leti ? gKr[k][krM] : gKr[k][krZadnji] == -1 ? 100 : gKr[k][krZadnji];
        format(tekst, sizeof tekst, "%d.%02dx", m / 100, m % 100);
        PlayerTextDrawColour(playerid, gKzTd[playerid][ATD_MNOZITELJ], leti ? 0xFFFFFFFF : gKr[k][krZadnji] == -1 ? 0x8899AAFF : 0xE53935FF);
        KzPostavi(playerid, ATD_MNOZITELJ, tekst);
        if (!leti && gKr[k][krZadnji] != -1) PlayerTextDrawShow(playerid, gKzTd[playerid][ATD_ODLETIO]);
        else PlayerTextDrawHide(playerid, gKzTd[playerid][ATD_ODLETIO]);
    }
    KzRundaStatus(playerid);
}

static KzRundaUdi(playerid)
{
    new k = gKzStol[playerid];
    if (gKr[k][krFaza] == KR_NEMA)
    {
        gKr[k][krFaza] = KR_CEKA;
        gKr[k][krKraj] = GetTickCount() + KZ_RUNDA_MS;
        gKr[k][krZadnji] = -1;
        SetTimerEx("KazinoRunda", 500, false, "ii", k, ++gKr[k][krToken]);
    }
    if (gKzTip[playerid] == KZ_AVIATOR) AvGraf(playerid, k);
    KzRundaCrtaj(playerid);
}

static KonjiOtvori(playerid)
{
    new Float:x = KZ_SREDINA - 160.0, Float:y = KzTablaOtvori(playerid, 320.0, 262.0, 166.0), tekst[24];
    for (new i = 0; i < sizeof gKonjIme; i++)
    {
        format(tekst, sizeof tekst, "%s %d:1", T(playerid, gKonjIme[i]), gKonjKvota[i] - 1);
        KzTablaPolje(playerid, i, x + 36.0 + float(i) * 62.0, y + 146.0, 58.0, tekst);
    }
    gKonjY[playerid] = y + 26.0;
    KzSprite(playerid, KTD_STAZA, x + 6.0, y + 24.0, 308.0, 114.0, "LD_OTB:bckgrnd");
    KzSprite(playerid, KTD_CILJ, x + 300.0, y + 24.0, 2.0, 114.0, "LD_SPAC:white");
    PlayerTextDrawShow(playerid, gKzTd[playerid][KTD_STAZA]);
    PlayerTextDrawShow(playerid, gKzTd[playerid][KTD_CILJ]);
    for (new i = 0; i < sizeof gKonjIme; i++)
    {
        KzSprite(playerid, KTD_KONJ + i, x, y, 1.0, 1.0, "_");
        KonjPostavi(playerid, i, 0);
    }
    KzRundaUdi(playerid);
    return 1;
}

static AvOtvori(playerid)
{
    new Float:x = KZ_SREDINA - 150.0, Float:y = KzTablaOtvori(playerid, 320.0, 262.0, 150.0, 0x0E0E16F0);
    gAvDno[playerid] = y + 28.0 + AV_VISINA;
    KzSprite(playerid, ATD_GRAF, x + 14.0, y + 28.0, AV_SIRINA, AV_VISINA, "LD_SPAC:white", 0x1B1B2BFF);
    PlayerTextDrawShow(playerid, gKzTd[playerid][ATD_GRAF]);
    for (new j = 0; j < AV_STUPACA; j++) KzSprite(playerid, ATD_STUPAC + j, x + 14.0, gAvDno[playerid] - 1.0, 1.0, 1.0, "LD_SPAC:white", 0x00000000);
    KzTekst(playerid, ATD_ODLETIO, KZ_SREDINA, y + 40.0, T(playerid, "ODLETIO!"), 0xE53935FF, 0.4, 1.6, TEXT_DRAW_ALIGN_CENTER);
    KzTekst(playerid, ATD_MNOZITELJ, KZ_SREDINA, y + 66.0, "_", 0xFFFFFFFF, 0.7, 2.8, TEXT_DRAW_ALIGN_CENTER);
    KzRundaUdi(playerid);
    return 1;
}

static AvIsplati(playerid)
{
    new k = gKzStol[playerid];
    if (gAvIsplaceno[playerid] || !gKzIgra[playerid] || gKr[k][krFaza] != KR_LETI) return;
    new isplata = gKzUlog[playerid] * gKr[k][krM] / 100;
    gAvIsplaceno[playerid] = gKr[k][krM];
    if (!GiveItem(playerid, ITEM_ZETONI, isplata)) DajNovac(playerid, isplata);
    if (gKzOtvoren[playerid]) KzRundaCrtaj(playerid);
}

static KzRundaPoruka(playerid, const ishod[], ulog, isplata, bool:placeno)
{
    new tekst[128];
    if (isplata && !placeno && !GiveItem(playerid, ITEM_ZETONI, isplata)) DajNovac(playerid, isplata);
    format(tekst, sizeof tekst, T(playerid, "%s Ulog: $%d, isplata: $%d"), ishod, ulog, isplata);
    SendClientMessage(playerid, isplata > ulog ? COLOR_INFO : COLOR_ERROR, "%s: %s", T(playerid, gKzIme[gKzTip[playerid]]), tekst);
}

static KzRundaKreni(k)
{
    new tip = gKaz[k][kzTip];
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!KzGleda(i, k)) continue;
        new u = KzTablaUkupno(i);
        gAvIsplaceno[i] = 0;
        if (!u) continue;
        if (gInv[i][ITEM_ZETONI] < u)
        {
            SendClientMessage(i, COLOR_ERROR, T(i, "Nemate dovoljno zetona."));
            continue;
        }
        GiveItem(i, ITEM_ZETONI, -u);
        gKzUlog[i] = u;
        gKzIgra[i] = true;
    }
    gKr[k][krT] = 0;
    gKr[k][krM] = 100;
    if (tip == KZ_AVIATOR)
    {
        new Float:u = float(random(1000000)) / 1000000.0;
        gKr[k][krCrash] = clamp(floatround(AV_POVRAT / (1.0 - u), floatround_floor), 100, AV_MAX);
    }
    else
    {
        new r = random(129), w = 0;
        while (r >= gKonjTezina[w]) r -= gKonjTezina[w++];
        gKr[k][krPobjednik] = w;
        for (new i = 0; i < sizeof gKonjIme; i++) gKr[k][krKonj][i] = 0;
    }
    gKr[k][krFaza] = KR_LETI;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!KzGleda(i, k)) continue;
        if (tip == KZ_AVIATOR) AvGraf(i, k);
        else for (new h = 0; h < sizeof gKonjIme; h++) KonjPostavi(i, h, h);
        KzRundaCrtaj(i);
    }
}

static KzRundaKraj(k)
{
    new tip = gKaz[k][kzTip], tekst[48];
    gKr[k][krZadnji] = tip == KZ_AVIATOR ? gKr[k][krM] : gKr[k][krPobjednik];
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!KzSudjeluje(i, k)) continue;
        if (tip == KZ_AVIATOR)
        {
            new m = gAvIsplaceno[i] ? gAvIsplaceno[i] : gKr[k][krM];
            format(tekst, sizeof tekst, "%s %d.%02dx", T(i, gAvIsplaceno[i] ? ("Isplati") : ("Odletio")), m / 100, m % 100);
            KzRundaPoruka(i, tekst, gKzUlog[i], gAvIsplaceno[i] ? gKzUlog[i] * m / 100 : 0, true);
        }
        else
        {
            new w = gKr[k][krPobjednik];
            format(tekst, sizeof tekst, T(i, "Pobjednik: %s"), T(i, gKonjIme[w]));
            KzRundaPoruka(i, tekst, gKzUlog[i], gTabla[i][w] * gKonjKvota[w], false);
        }
        gKzIgra[i] = false;
        for (new p = 0; p < RUL_POLJA; p++) gTabla[i][p] = 0;
        if (!gKzOtvoren[i] || tip != KZ_KONJI) continue;
        for (new p = 0; p < sizeof gKonjIme; p++) KzTablaOsvjezi(i, p);
    }
    gKr[k][krFaza] = KR_CEKA;
    gKr[k][krKraj] = GetTickCount() + KZ_RUNDA_MS;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (KzGleda(i, k)) KzRundaCrtaj(i);
}

static bool:KzRundaKorak(k)
{
    new tip = gKaz[k][kzTip], t = ++gKr[k][krT];
    if (tip == KZ_AVIATOR)
    {
        new m = gKr[k][krM];
        gKr[k][krM] = m + (m / 60 > 0 ? m / 60 : 1);
        if (gKr[k][krM] >= gKr[k][krCrash])
        {
            gKr[k][krM] = gKr[k][krCrash];
            return false;
        }
        for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
        {
            if (!KzGleda(i, k)) continue;
            if (!(t % AV_TAKT) && t / AV_TAKT <= AV_STUPACA) AvStupac(i, t / AV_TAKT - 1, gKr[k][krM]);
            KzRundaCrtaj(i);
        }
        return true;
    }
    new w = gKr[k][krPobjednik];
    for (new h = 0; h < sizeof gKonjIme; h++)
    {
        gKr[k][krKonj][h] += 1 + random(3) + (h == w && random(10) < 3 ? 1 : 0);
        if (h != w && gKr[k][krKonj][h] > 98) gKr[k][krKonj][h] = 98;
    }
    if (gKr[k][krKonj][w] >= 100) gKr[k][krKonj][w] = 100;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!KzGleda(i, k)) continue;
        for (new h = 0; h < sizeof gKonjIme; h++) KonjPostavi(i, h, t + h);
    }
    return gKr[k][krKonj][w] < 100;
}

forward KazinoRunda(k, token);
public KazinoRunda(k, token)
{
    if (gKr[k][krToken] != token || !gKaz[k][kzIma]) return;
    if (gKr[k][krFaza] == KR_LETI)
    {
        if (KzRundaKorak(k))
        {
            SetTimerEx("KazinoRunda", KZ_VRTI_MS, false, "ii", k, token);
            return;
        }
        KzRundaKraj(k);
    }
    new gledatelja = 0;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!KzGleda(i, k)) continue;
        gledatelja++;
        KzRundaStatus(i);
    }
    if (!gledatelja)
    {
        gKr[k][krFaza] = KR_NEMA;
        return;
    }
    if (GetTickCount() - gKr[k][krKraj] < 0)
    {
        SetTimerEx("KazinoRunda", 500, false, "ii", k, token);
        return;
    }
    KzRundaKreni(k);
    SetTimerEx("KazinoRunda", KZ_VRTI_MS, false, "ii", k, token);
}

static KzVrti(playerid)
{
    SetTimerEx("KazinoVrti", KZ_VRTI_MS, false, "iii", playerid, gKzRunda[playerid], 0);
}

forward KazinoVrti(playerid, runda, korak);
public KazinoVrti(playerid, runda, korak)
{
    if (!gKzIgra[playerid] || gKzRunda[playerid] != runda) return;
    if (gKzTip[playerid] == KZ_BACCARAT)
    {
        if (BacKorak(playerid, korak)) SetTimerEx("KazinoVrti", KZ_VRTI_MS, false, "iii", playerid, runda, korak + 1);
        return;
    }
    if (korak >= KZ_KORACI)
    {
        KzZavrsi(playerid);
        return;
    }
    switch (gKzTip[playerid])
    {
        case KZ_RULET: RulCrtaj(playerid, random(37));
        case KZ_KOCKE: KockeCrtaj(playerid, true);
        case KZ_SLOT: SlotCrtaj(playerid, korak);
    }
    SetTimerEx("KazinoVrti", KZ_VRTI_MS, false, "iii", playerid, runda, korak + 1);
}

static KzZavrsi(playerid)
{
    switch (gKzTip[playerid])
    {
        case KZ_BLACKJACK: BjKraj(playerid);
        case KZ_POKER: VpVuci(playerid);
        case KZ_RULET: RulKraj(playerid);
        case KZ_KOCKE: KockeKraj(playerid);
        case KZ_SLOT: SlotKraj(playerid);
        case KZ_BACCARAT: BacKraj(playerid);
    }
}

bool:KazinoAktivan(playerid)
{
    return gKzOtvoren[playerid];
}

KazinoZatvori(playerid)
{
    if (!gKzOtvoren[playerid]) return;
    if (KzRundaIgra(gKzTip[playerid])) AvIsplati(playerid);
    else if (gKzIgra[playerid]) KzZavrsi(playerid);
    gKzOtvoren[playerid] = false;
    gKzBira[playerid] = false;
    KzUnisti(playerid);
    CancelSelectTextDraw(playerid);
}

KazinoDisconnect(playerid)
{
    gKzOtvoren[playerid] = false;
    gKzBira[playerid] = false;
    gKzIgra[playerid] = false;
    gKzTdN[playerid] = 0;
}

KazinoKlik(playerid, PlayerText:td)
{
    if (!gKzOtvoren[playerid]) return 0;
    if (KzTabla(gKzTip[playerid])) return KzTablaKlik(playerid, td);
    if (gKzBira[playerid]) return KzUlogKlik(playerid, td);
    if (!gKzIgra[playerid])
    {
        if (td == gKzTd[playerid][KZI_DESNO]) KazinoZatvori(playerid);
        else if (td == gKzTd[playerid][KZI_LIJEVO])
        {
            if (!KazinoBlizu(playerid, gKzStol[playerid])) KazinoZatvori(playerid);
            else if (!KzPokreni(playerid, gKzUlog[playerid])) KzUlogOtvori(playerid);
        }
        else return 0;
        return 1;
    }
    switch (gKzTip[playerid])
    {
        case KZ_BLACKJACK: return BjKlik(playerid, td);
        case KZ_POKER: return VpKlik(playerid, td);
    }
    return 0;
}

static BjVrijednost(const karte[], n)
{
    new zbroj = 0, asovi = 0;
    for (new i = 0; i < n; i++)
    {
        new r = karte[i] % 13 + 1;
        if (r == 1) asovi++;
        zbroj += r == 1 ? 11 : r > 10 ? 10 : r;
    }
    while (zbroj > 21 && asovi-- > 0) zbroj -= 10;
    return zbroj;
}

static BjRed(playerid, red, const karte[], n, skrivena)
{
    new sprite[16];
    for (new i = 0; i < BJ_KARATA; i++)
    {
        new idx = BTD_KARTA + red * BJ_KARATA + i;
        if (i >= n)
        {
            PlayerTextDrawHide(playerid, gKzTd[playerid][idx]);
            continue;
        }
        if (i == skrivena) sprite = "LD_CARD:cdback";
        else format(sprite, sizeof sprite, "LD_CARD:cd%d%c", karte[i] % 13 + 1, gBjBoja[karte[i] / 13]);
        KzPostavi(playerid, idx, sprite);
    }
}

static BjNapravi(playerid)
{
    new Float:s = float(gBj[playerid][bjRuke] - 1) * BJ_RED, Float:x = KZ_SREDINA - BJ_W / 2.0, Float:y = KzPanel(playerid, BJ_W, 222.0 + s);
    KzTekst(playerid, BTD_DILER, x + 12.0, y + 24.0, "_", 0xFFFFFFFF, 0.2, 0.9);
    KzGumb(playerid, BTD_DOUBLE, KZ_SREDINA, y + 184.0 + s, 60.0, 0x2E7D32FF);
    KzGumb(playerid, BTD_SPLIT, KZ_SREDINA - 34.0, y + 202.0 + s, 62.0, 0x8A6D1EFF);
    KzGumb(playerid, BTD_SURRENDER, KZ_SREDINA + 34.0, y + 202.0 + s, 62.0, 0x555555FF);
    for (new h = 0; h < BJ_RUKE; h++) KzTekst(playerid, BTD_RUKA + h, x + 12.0, y + 84.0 + float(h) * BJ_RED, "_", 0xFFFFFFFF, 0.2, 0.9);
    for (new r = 0; r <= BJ_RUKE; r++)
        for (new i = 0; i < BJ_KARATA; i++)
            KzSprite(playerid, BTD_KARTA + r * BJ_KARATA + i, x + 12.0 + float(i) * BJ_RAZMAK, y + (r ? 96.0 + float(r - 1) * BJ_RED : 36.0), 32.0, 46.0, "LD_CARD:cdback");
    PlayerTextDrawShow(playerid, gKzTd[playerid][BTD_DILER]);
}

static bool:BjMozeSplit(playerid)
{
    new h = gBj[playerid][bjAktivna];
    return !gBj[playerid][bjOsiguranje] && gBj[playerid][bjRuke] < BJ_RUKE && gBjN[playerid][h] == 2 && gBjKarte[playerid][h][0] % 13 == gBjKarte[playerid][h][1] % 13 && gInv[playerid][ITEM_ZETONI] >= gBjUlog[playerid][h];
}

static bool:BjMozeDouble(playerid)
{
    new h = gBj[playerid][bjAktivna];
    return !gBj[playerid][bjOsiguranje] && gBjN[playerid][h] == 2 && gInv[playerid][ITEM_ZETONI] >= gBjUlog[playerid][h];
}

static bool:BjMozeSurrender(playerid)
{
    return !gBj[playerid][bjOsiguranje] && gBj[playerid][bjPrvi] && gBj[playerid][bjRuke] == 1;
}

static BjCrtaj(playerid)
{
    new tekst[64], ruke = gBj[playerid][bjRuke], bool:kraj = !gKzIgra[playerid], bool:osig = gBj[playerid][bjOsiguranje];
    BjRed(playerid, 0, gBj[playerid][bjDilerKarte], gBj[playerid][bjDilerN], kraj ? -1 : 1);
    format(tekst, sizeof tekst, T(playerid, "Diler: %d"), BjVrijednost(gBj[playerid][bjDilerKarte], kraj ? gBj[playerid][bjDilerN] : 1));
    KzPostavi(playerid, BTD_DILER, tekst);
    for (new h = 0; h < ruke; h++)
    {
        new v = BjVrijednost(gBjKarte[playerid][h], gBjN[playerid][h]);
        BjRed(playerid, h + 1, gBjKarte[playerid][h], gBjN[playerid][h], -1);
        if (ruke == 1) format(tekst, sizeof tekst, T(playerid, "Vi: %d"), v);
        else format(tekst, sizeof tekst, T(playerid, "Ruka %d: %d"), h + 1, v);
        PlayerTextDrawColour(playerid, gKzTd[playerid][BTD_RUKA + h], !kraj && ruke > 1 && h == gBj[playerid][bjAktivna] ? 0xE8C15AFF : 0xFFFFFFFF);
        KzPostavi(playerid, BTD_RUKA + h, tekst);
    }
    KzPostavi(playerid, BTD_DOUBLE, T(playerid, "Double"), !kraj && BjMozeDouble(playerid));
    KzPostavi(playerid, BTD_SPLIT, T(playerid, "Podijeli"), !kraj && BjMozeSplit(playerid));
    KzPostavi(playerid, BTD_SURRENDER, T(playerid, "Surrender"), !kraj && BjMozeSurrender(playerid));
    if (kraj) return;
    KzPostavi(playerid, KZI_LIJEVO, T(playerid, osig ? ("Insurance") : ("Hit")));
    KzPostavi(playerid, KZI_DESNO, T(playerid, osig ? ("No") : ("Stand")));
    new ukupno = gBj[playerid][bjOsigUlog];
    for (new h = 0; h < ruke; h++) ukupno += gBjUlog[playerid][h];
    if (osig) format(tekst, sizeof tekst, T(playerid, "Diler ima asa. Osiguranje za $%d?"), gBjUlog[playerid][0] / 2);
    else format(tekst, sizeof tekst, T(playerid, "Ulog: $%d"), ukupno);
    KzPostavi(playerid, KZI_STATUS, tekst);
}

static BjPocni(playerid)
{
    gBj[playerid][bjRuke] = 1;
    gBj[playerid][bjAktivna] = 0;
    gBj[playerid][bjDilerN] = 2;
    gBj[playerid][bjOsigUlog] = 0;
    gBj[playerid][bjPrvi] = true;
    gBj[playerid][bjPredao] = false;
    gBj[playerid][bjAsovi] = false;
    gBjN[playerid][0] = 2;
    gBjUlog[playerid][0] = gKzUlog[playerid];
    for (new i = 0; i < 2; i++)
    {
        gBjKarte[playerid][0][i] = random(52);
        gBj[playerid][bjDilerKarte][i] = random(52);
    }
    gBj[playerid][bjOsiguranje] = gBj[playerid][bjDilerKarte][0] % 13 == 0;
    KzDiler(playerid, "dealone");
    BjNapravi(playerid);
    BjCrtaj(playerid);
    if (!gBj[playerid][bjOsiguranje]) BjProvjeri(playerid);
}

static BjProvjeri(playerid)
{
    gBj[playerid][bjOsiguranje] = false;
    if (BjVrijednost(gBj[playerid][bjDilerKarte], 2) == 21 || BjVrijednost(gBjKarte[playerid][0], 2) == 21) BjKraj(playerid);
    else BjCrtaj(playerid);
}

static BjStani(playerid)
{
    gBj[playerid][bjPrvi] = false;
    if (++gBj[playerid][bjAktivna] >= gBj[playerid][bjRuke] || gBj[playerid][bjAsovi])
    {
        BjKraj(playerid);
        return;
    }
    new h = gBj[playerid][bjAktivna];
    BjCrtaj(playerid);
    if (BjVrijednost(gBjKarte[playerid][h], gBjN[playerid][h]) == 21) BjStani(playerid);
}

static BjKraj(playerid)
{
    new ruke = gBj[playerid][bjRuke], bool:prirodni = ruke == 1 && gBjN[playerid][0] == 2 && BjVrijednost(gBjKarte[playerid][0], 2) == 21, bool:vuci = false;
    gBj[playerid][bjOsiguranje] = false;
    for (new h = 0; h < ruke; h++) if (BjVrijednost(gBjKarte[playerid][h], gBjN[playerid][h]) <= 21) vuci = true;
    if (vuci && !prirodni && !gBj[playerid][bjPredao] && BjVrijednost(gBj[playerid][bjDilerKarte], 2) != 21)
        while (BjVrijednost(gBj[playerid][bjDilerKarte], gBj[playerid][bjDilerN]) < 17 && gBj[playerid][bjDilerN] < BJ_KARATA)
            gBj[playerid][bjDilerKarte][gBj[playerid][bjDilerN]++] = random(52);
    new dl = BjVrijednost(gBj[playerid][bjDilerKarte], gBj[playerid][bjDilerN]), bool:dilerPrirodni = dl == 21 && gBj[playerid][bjDilerN] == 2;
    new ulozeno = gBj[playerid][bjOsigUlog], ukupno = 0, ishod[64], tekst[128];
    if (gBj[playerid][bjOsigUlog] && dilerPrirodni)
    {
        ukupno += gBj[playerid][bjOsigUlog] * 3;
        SendClientMessage(playerid, COLOR_INFO, T(playerid, "Osiguranje isplaceno: $%d."), gBj[playerid][bjOsigUlog] * 3);
    }
    for (new h = 0; h < ruke; h++)
    {
        new u = gBjUlog[playerid][h], ig = BjVrijednost(gBjKarte[playerid][h], gBjN[playerid][h]), isplata = 0;
        ulozeno += u;
        if (gBj[playerid][bjPredao]) { isplata = u / 2; ishod = "Predali ste, vraca vam se pola uloga."; }
        else if (ig > 21) ishod = "Prebacili ste 21. Gubite ulog.";
        else if (prirodni && !dilerPrirodni) { isplata = u * 5 / 2; ishod = "Blackjack! Isplata 3:2."; }
        else if (dilerPrirodni && !prirodni) ishod = "Diler ima blackjack. Gubite ulog.";
        else if (dl > 21 || ig > dl) { isplata = u * 2; ishod = "Pobijedili ste!"; }
        else if (ig == dl) { isplata = u; ishod = "Nerijeseno, ulog vam se vraca."; }
        else ishod = "Diler pobjeduje.";
        ukupno += isplata;
        if (ruke == 1) continue;
        format(tekst, sizeof tekst, T(playerid, "%s Ulog: $%d, isplata: $%d"), T(playerid, ishod), u, isplata);
        SendClientMessage(playerid, isplata > u ? COLOR_INFO : COLOR_ERROR, "Blackjack (%d/%d): %s", h + 1, ruke, tekst);
    }
    KzKraj(playerid, ruke == 1 ? ishod : ("Podijeli"), ulozeno, ukupno);
    if (gKzOtvoren[playerid]) BjCrtaj(playerid);
}

static BjKlik(playerid, PlayerText:td)
{
    new h = gBj[playerid][bjAktivna];
    if (gBj[playerid][bjOsiguranje])
    {
        if (td == gKzTd[playerid][KZI_LIJEVO])
        {
            new cijena = gBjUlog[playerid][0] / 2;
            if (gInv[playerid][ITEM_ZETONI] < cijena)
            {
                SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno zetona."));
                return 1;
            }
            GiveItem(playerid, ITEM_ZETONI, -cijena);
            gBj[playerid][bjOsigUlog] = cijena;
        }
        else if (td != gKzTd[playerid][KZI_DESNO]) return 0;
        BjProvjeri(playerid);
        return 1;
    }
    if (td == gKzTd[playerid][KZI_LIJEVO])
    {
        gBj[playerid][bjPrvi] = false;
        gBjKarte[playerid][h][gBjN[playerid][h]++] = random(52);
        KzDiler(playerid, "dealone");
        BjCrtaj(playerid);
        if (BjVrijednost(gBjKarte[playerid][h], gBjN[playerid][h]) >= 21 || gBjN[playerid][h] == BJ_KARATA) BjStani(playerid);
    }
    else if (td == gKzTd[playerid][KZI_DESNO]) BjStani(playerid);
    else if (td == gKzTd[playerid][BTD_DOUBLE])
    {
        if (!BjMozeDouble(playerid)) return 1;
        GiveItem(playerid, ITEM_ZETONI, -gBjUlog[playerid][h]);
        gBjUlog[playerid][h] *= 2;
        gBjKarte[playerid][h][gBjN[playerid][h]++] = random(52);
        KzDiler(playerid, "dealone");
        BjStani(playerid);
    }
    else if (td == gKzTd[playerid][BTD_SURRENDER])
    {
        if (!BjMozeSurrender(playerid)) return 1;
        gBj[playerid][bjPredao] = true;
        BjKraj(playerid);
    }
    else if (td == gKzTd[playerid][BTD_SPLIT])
    {
        if (!BjMozeSplit(playerid)) return 1;
        new n = gBj[playerid][bjRuke]++;
        GiveItem(playerid, ITEM_ZETONI, -gBjUlog[playerid][h]);
        gBjUlog[playerid][n] = gBjUlog[playerid][h];
        gBjKarte[playerid][n][0] = gBjKarte[playerid][h][1];
        gBjKarte[playerid][h][1] = random(52);
        gBjKarte[playerid][n][1] = random(52);
        gBjN[playerid][n] = 2;
        gBj[playerid][bjPrvi] = false;
        gBj[playerid][bjAsovi] = gBjKarte[playerid][h][0] % 13 == 0;
        KzDiler(playerid, "dealone");
        KzUnisti(playerid);
        BjNapravi(playerid);
        BjCrtaj(playerid);
        if (gBj[playerid][bjAsovi]) BjKraj(playerid);
        else if (BjVrijednost(gBjKarte[playerid][h], 2) == 21) BjStani(playerid);
    }
    else return 0;
    return 1;
}

static VpOcjena(const karte[])
{
    new broj[13], boja = karte[0] / 13, bool:flush = true, parovi = 0, trica = 0, poker = 0, bool:job = false, najmanji = 13, najveci = -1;
    for (new i = 0; i < 5; i++)
    {
        new r = karte[i] % 13;
        broj[r]++;
        if (karte[i] / 13 != boja) flush = false;
    }
    for (new r = 0; r < 13; r++)
    {
        if (!broj[r]) continue;
        if (r < najmanji) najmanji = r;
        if (r > najveci) najveci = r;
        if (broj[r] == 4) poker++;
        else if (broj[r] == 3) trica++;
        else if (broj[r] == 2)
        {
            parovi++;
            if (r == 0 || r >= 10) job = true;
        }
    }
    new bool:razliciti = !parovi && !trica && !poker, bool:skala = razliciti && (najveci - najmanji == 4 || (broj[0] && broj[9] && broj[10] && broj[11] && broj[12]));
    if (skala && flush) return broj[0] && broj[12] ? VP_ROYAL : VP_SF;
    if (poker) return VP_4K;
    if (trica && parovi) return VP_FH;
    if (flush) return VP_FLUSH;
    if (skala) return VP_STRAIGHT;
    if (trica) return VP_3K;
    if (parovi == 2) return VP_2P;
    return job ? VP_JOB : VP_NISTA;
}

static VpCrtaj(playerid)
{
    new sprite[16];
    for (new i = 0; i < 5; i++)
    {
        format(sprite, sizeof sprite, "LD_CARD:cd%d%c", gVpKarte[playerid][i] % 13 + 1, gBjBoja[gVpKarte[playerid][i] / 13]);
        KzPostavi(playerid, VTD_KARTA + i, sprite);
        KzPostavi(playerid, VTD_DRZI + i, T(playerid, "DRZI"), gKzIgra[playerid] && gVpDrzi[playerid][i]);
    }
}

static VpPocni(playerid)
{
    new Float:x = KZ_SREDINA - 120.0, Float:y = KzPanel(playerid, 240.0, 168.0);
    for (new c = 0; c < 52; c++) gVpKoristeno[playerid][c] = false;
    for (new i = 0; i < 5; i++)
    {
        gVpKarte[playerid][i] = KzKarta(playerid);
        gVpDrzi[playerid][i] = false;
        KzSprite(playerid, VTD_KARTA + i, x + 14.0 + float(i) * 44.0, y + 28.0, 40.0, 58.0, "LD_CARD:cdback");
        PlayerTextDrawSetSelectable(playerid, gKzTd[playerid][VTD_KARTA + i], true);
    }
    for (new i = 0; i < 5; i++) KzTekst(playerid, VTD_DRZI + i, x + 34.0 + float(i) * 44.0, y + 90.0, "_", 0xE8C15AFF, 0.18, 0.85, TEXT_DRAW_ALIGN_CENTER);
    VpCrtaj(playerid);
    KzPostavi(playerid, KZI_STATUS, T(playerid, "Kliknite karte koje zadrzavate."));
    KzPostavi(playerid, KZI_LIJEVO, T(playerid, "Dijeli"));
    KzPostavi(playerid, KZI_DESNO, "_", false);
}

static VpVuci(playerid)
{
    for (new i = 0; i < 5; i++) if (!gVpDrzi[playerid][i]) gVpKarte[playerid][i] = KzKarta(playerid);
    new ruka = VpOcjena(gVpKarte[playerid]);
    gKzIgra[playerid] = false;
    if (gKzOtvoren[playerid]) VpCrtaj(playerid);
    KzKraj(playerid, gVpIme[ruka], gKzUlog[playerid], gKzUlog[playerid] * gVpIsplata[ruka]);
}

static VpKlik(playerid, PlayerText:td)
{
    if (td == gKzTd[playerid][KZI_LIJEVO])
    {
        VpVuci(playerid);
        return 1;
    }
    for (new i = 0; i < 5; i++)
    {
        if (td != gKzTd[playerid][VTD_KARTA + i]) continue;
        gVpDrzi[playerid][i] = !gVpDrzi[playerid][i];
        VpCrtaj(playerid);
        return 1;
    }
    return 0;
}

static bool:RulCrveni(n)
{
    static const crveni[] = { 1, 3, 5, 7, 9, 12, 14, 16, 18, 19, 21, 23, 25, 27, 30, 32, 34, 36 };
    for (new i = 0; i < sizeof crveni; i++) if (crveni[i] == n) return true;
    return false;
}

static RulDobitak(polje, n)
{
    if (polje <= 36) return polje == n ? 36 : 0;
    if (!n) return 0;
    if (polje <= 39) return (n - 1) / 12 == polje - 37 ? 3 : 0;
    if (polje <= 42) return n % 3 == (polje - 39) % 3 ? 3 : 0;
    switch (polje)
    {
        case 43: return n <= 18 ? 2 : 0;
        case 44: return n % 2 ? 0 : 2;
        case 45: return RulCrveni(n) ? 2 : 0;
        case 46: return RulCrveni(n) ? 0 : 2;
        case 47: return n % 2 ? 2 : 0;
    }
    return n > 18 ? 2 : 0;
}

static RulBoja(polje)
{
    if (!polje) return 0x1B7F3AFF;
    if (polje <= 36) return RulCrveni(polje) ? 0xB22222FF : 0x161616FF;
    if (polje == 45) return 0xB22222FF;
    if (polje == 46) return 0x161616FF;
    return 0x1B5E35FF;
}

static RulOtvori(playerid)
{
    new tekst[16], Float:x = KZ_SREDINA - 190.0, Float:y = KzTablaOtvori(playerid, 380.0, 200.0, 114.0);
    KzTekst(playerid, RTD_BROJ, x + 362.0, y + 112.0, "_", 0xFFFFFFFF, 0.4, 1.8, TEXT_DRAW_ALIGN_CENTER);
    PlayerTextDrawUseBox(playerid, gKzTd[playerid][RTD_BROJ], true);
    PlayerTextDrawTextSize(playerid, gKzTd[playerid][RTD_BROJ], 20.0, 28.0);
    KzTablaPolje(playerid, 0, x + 24.0, y + 30.0, 30.0, "_~n~0~n~_");
    PlayerTextDrawLetterSize(playerid, gKzTd[playerid][TTD_POLJE], 0.2, 1.55);
    PlayerTextDrawTextSize(playerid, gKzTd[playerid][TTD_POLJE], 49.0, 30.0);
    PlayerTextDrawShow(playerid, gKzTd[playerid][TTD_POLJE]);
    for (new n = 1; n <= 36; n++)
    {
        valstr(tekst, n);
        KzTablaPolje(playerid, n, x + 54.0 + float((n - 1) / 3) * 24.0, y + 30.0 + float(2 - (n - 1) % 3) * 17.0, 22.0, tekst);
    }
    for (new i = 0; i < 3; i++)
    {
        KzTablaPolje(playerid, 37 + i, x + 54.0 + (float(i) * 4.0 + 1.5) * 24.0, y + 83.0, 94.0, gRulVani[i]);
        KzTablaPolje(playerid, 40 + i, x + 348.0, y + 30.0 + float(2 - i) * 17.0, 34.0, gRulVani[3 + i]);
    }
    for (new i = 0; i < 6; i++) KzTablaPolje(playerid, 43 + i, x + 54.0 + (float(i) * 2.0 + 0.5) * 24.0, y + 101.0, 46.0, T(playerid, gRulVani[6 + i]));
    KzTablaStatus(playerid, -1);
    return 1;
}

static RulCrtaj(playerid, n)
{
    new tekst[8];
    valstr(tekst, n);
    PlayerTextDrawBoxColour(playerid, gKzTd[playerid][RTD_BROJ], RulBoja(n));
    KzPostavi(playerid, RTD_BROJ, tekst);
}

static RulVrti(playerid)
{
    gRulIshod[playerid] = random(37);
    KzVrti(playerid);
}

static RulKraj(playerid)
{
    new n = gRulIshod[playerid], isplata = 0, ishod[48];
    for (new i = 0; i < RUL_POLJA; i++) isplata += gTabla[playerid][i] * RulDobitak(i, n);
    if (gKzOtvoren[playerid]) RulCrtaj(playerid, n);
    if (!n) valstr(ishod, n);
    else format(ishod, sizeof ishod, "%d %s", n, T(playerid, RulCrveni(n) ? ("crveno") : ("crno")));
    KzTablaKraj(playerid, ishod, isplata);
}

static KockeCrtaj(playerid, bool:vrti)
{
    new tekst[64];
    if (vrti) for (new i = 0; i < 4; i++) gKocke[playerid][i] = 1 + random(6);
    format(tekst, sizeof tekst, T(playerid, "Vi: %d + %d = %d"), gKocke[playerid][0], gKocke[playerid][1], gKocke[playerid][0] + gKocke[playerid][1]);
    KzPostavi(playerid, DTD_IGRAC, tekst);
    format(tekst, sizeof tekst, T(playerid, "Diler: %d + %d = %d"), gKocke[playerid][2], gKocke[playerid][3], gKocke[playerid][2] + gKocke[playerid][3]);
    KzPostavi(playerid, DTD_DILER, tekst);
}

static KockePocni(playerid)
{
    new Float:y = KzPanel(playerid, 200.0, 140.0);
    KzTekst(playerid, DTD_DILER, KZ_SREDINA, y + 30.0, "_", 0xFFFFFFFF, 0.3, 1.4, TEXT_DRAW_ALIGN_CENTER);
    KzTekst(playerid, DTD_IGRAC, KZ_SREDINA, y + 54.0, "_", 0xE8C15AFF, 0.3, 1.4, TEXT_DRAW_ALIGN_CENTER);
    KzPostavi(playerid, KZI_LIJEVO, "_", false);
    KzPostavi(playerid, KZI_DESNO, "_", false);
    KockeCrtaj(playerid, true);
    KzDiler(playerid, "dealone");
    KzVrti(playerid);
}

static KockeKraj(playerid)
{
    new ig, dl, isplata = 0;
    if (gKzOtvoren[playerid]) KockeCrtaj(playerid, false);
    ig = gKocke[playerid][0] + gKocke[playerid][1];
    dl = gKocke[playerid][2] + gKocke[playerid][3];
    if (ig > dl) isplata = gKzUlog[playerid] * 2;
    KzKraj(playerid, ig > dl ? ("Pobijedili ste!") : ig == dl ? ("Nerijeseno, kuca dobiva.") : ("Diler pobjeduje."), gKzUlog[playerid], isplata);
}

static SlotSimbol()
{
    new r = random(100), s = 0;
    while (r >= gSlotTezina[s]) r -= gSlotTezina[s++];
    return s;
}

static SlotCrtaj(playerid, korak)
{
    for (new i = 0; i < 3; i++)
    {
        new stani = KZ_KORACI - (2 - i) * 4;
        KzPostavi(playerid, STD_VALJAK + i, gSlotSprite[korak >= stani ? gSlot[playerid][i] : random(sizeof gSlotSprite)]);
    }
}

static SlotPocni(playerid)
{
    new Float:x = KZ_SREDINA - 100.0, Float:y = KzPanel(playerid, 200.0, 146.0);
    for (new i = 0; i < 3; i++)
    {
        gSlot[playerid][i] = SlotSimbol();
        KzSprite(playerid, STD_OKVIR + i, x + 20.0 + float(i) * 56.0, y + 26.0, 54.0, 54.0, "LD_SPAC:white", 0x111111FF);
        PlayerTextDrawShow(playerid, gKzTd[playerid][STD_OKVIR + i]);
    }
    for (new i = 0; i < 3; i++) KzSprite(playerid, STD_VALJAK + i, x + 22.0 + float(i) * 56.0, y + 28.0, 50.0, 50.0, gSlotSprite[0]);
    KzPostavi(playerid, KZI_LIJEVO, "_", false);
    KzPostavi(playerid, KZI_DESNO, "_", false);
    SlotCrtaj(playerid, 0);
    KzVrti(playerid);
}

static SlotKraj(playerid)
{
    new a = gSlot[playerid][0], b = gSlot[playerid][1], c = gSlot[playerid][2], puta = 0;
    if (gKzOtvoren[playerid]) SlotCrtaj(playerid, KZ_KORACI);
    if (a == b && b == c) puta = gSlotIsplata[a];
    else if (!a && !b) puta = 3;
    KzKraj(playerid, puta >= 40 ? ("Jackpot!") : puta ? ("Pobijedili ste!") : ("Bez dobitka."), gKzUlog[playerid], gKzUlog[playerid] * puta);
}

ShowKazino(playerid)
{
    new list[1024], row[96], len = 0;
    DodajStupac(list, len, T(playerid, "{8AB4F8}+ Nova igra na mojoj poziciji"));
    DodajStupac(list, len, T(playerid, "{8AB4F8}+ Novi ulaz u kazino na mojoj poziciji"));
    for (new u = 0; u < KAZINO_ULAZA; u++)
    {
        if (!gKu[u][kuIma]) continue;
        format(row, sizeof row, T(playerid, "[%d] Ulaz u kazino - %s"), gKu[u][kuDb], CestaZona(gKu[u][kuX], gKu[u][kuY]));
        DodajStupac(list, len, row);
    }
    for (new k = 0; k < KAZINO_MAX; k++)
    {
        if (!gKaz[k][kzIma]) continue;
        format(row, sizeof row, T(playerid, "[%d] %s - %s (int %d, svijet %d)"), gKaz[k][kzDb], T(playerid, gKzIme[gKaz[k][kzTip]]), CestaZona(gKaz[k][kzX], gKaz[k][kzY]), gKaz[k][kzInt], gKaz[k][kzSvijet]);
        DodajStupac(list, len, row);
    }
    return PrikaziDialog(playerid, DLG_APANEL_KAZINO, DIALOG_STYLE_LIST, T(playerid, "Kazino"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

static KazinoNovi(playerid, tip)
{
    new k = 0;
    while (k < KAZINO_MAX && gKaz[k][kzIma]) k++;
    if (k == KAZINO_MAX) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Dosegnut je maksimalan broj dilera."));
    GetPlayerPos(playerid, gKaz[k][kzX], gKaz[k][kzY], gKaz[k][kzZ]);
    GetPlayerFacingAngle(playerid, gKaz[k][kzA]);
    gKaz[k][kzInt] = GetPlayerInterior(playerid);
    gKaz[k][kzSvijet] = GetPlayerVirtualWorld(playerid);
    gKaz[k][kzTip] = tip;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO casino_dealers (x, y, z, a, interior, world, igra) VALUES (%f, %f, %f, %f, %d, %d, %d)", gKaz[k][kzX], gKaz[k][kzY], gKaz[k][kzZ], gKaz[k][kzA], gKaz[k][kzInt], gKaz[k][kzSvijet], tip));
    gKaz[k][kzDb] = ZadnjiId();
    KazinoStvori(k);
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Igra postavljena: %s."), T(playerid, gKzIme[tip]));
}

DLG:apanel_kazino(playerid, response, listitem)
{
    if (!response) return ShowKategoriju(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    if (listitem == 0)
    {
        new list[256], len = 0;
        for (new i = 0; i < sizeof gKzIme; i++) DodajStupac(list, len, T(playerid, gKzIme[i]));
        return PrikaziDialog(playerid, DLG_APANEL_KAZINO_TIP, DIALOG_STYLE_LIST, T(playerid, "Kazino"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
    }
    if (listitem == 1) return KazinoUlazNovi(playerid);
    new n = listitem - 1;
    for (new u = 0; u < KAZINO_ULAZA; u++)
    {
        if (!gKu[u][kuIma] || --n) continue;
        gApKazino[playerid] = -1 - u;
        return PrikaziDialog(playerid, DLG_APANEL_KAZINO_BRISI, DIALOG_STYLE_MSGBOX, T(playerid, "Kazino"), T(playerid, "Obrisati ovaj ulaz?"), T(playerid, "Obrisi"), T(playerid, "Natrag"));
    }
    for (new k = 0; k < KAZINO_MAX; k++)
    {
        if (!gKaz[k][kzIma] || --n) continue;
        gApKazino[playerid] = k;
        return PrikaziDialog(playerid, DLG_APANEL_KAZINO_BRISI, DIALOG_STYLE_MSGBOX, T(playerid, "Kazino"), T(playerid, "Obrisati ovu igru?"), T(playerid, "Obrisi"), T(playerid, "Natrag"));
    }
    return ShowKazino(playerid);
}

DLG:apanel_kazino_tip(playerid, response, listitem)
{
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    if (response && listitem >= 0 && listitem < sizeof gKzIme) KazinoNovi(playerid, listitem);
    return ShowKazino(playerid);
}

static KazinoUlazNovi(playerid)
{
    if (GetPlayerInterior(playerid) || GetPlayerVirtualWorld(playerid))
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ulaz se postavlja samo izvana."));
        return ShowKazino(playerid);
    }
    new u = 0;
    while (u < KAZINO_ULAZA && gKu[u][kuIma]) u++;
    if (u == KAZINO_ULAZA)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Dosegnut je maksimalan broj ulaza."));
        return ShowKazino(playerid);
    }
    GetPlayerPos(playerid, gKu[u][kuX], gKu[u][kuY], gKu[u][kuZ]);
    GetPlayerFacingAngle(playerid, gKu[u][kuA]);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO casino_entrances (x, y, z, a) VALUES (%f, %f, %f, %f)", gKu[u][kuX], gKu[u][kuY], gKu[u][kuZ], gKu[u][kuA]));
    gKu[u][kuDb] = ZadnjiId();
    KazinoUlazStvori(u);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Ulaz u kazino postavljen."));
    return ShowKazino(playerid);
}

DLG:apanel_kazino_brisi(playerid, response)
{
    if (gApKazino[playerid] < 0)
    {
        new u = -1 - gApKazino[playerid];
        if (!response || !gKu[u][kuIma]) return ShowKazino(playerid);
        if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
        DestroyDynamicPickup(gKu[u][kuPickup]);
        MapaIkonaMakni(gKu[u][kuIkona]);
        DestroyDynamic3DTextLabel(gKu[u][kuTekst]);
        gKu[u][kuIma] = false;
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM casino_entrances WHERE id = %d", gKu[u][kuDb]));
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Ulaz obrisan."));
        return ShowKazino(playerid);
    }
    new k = gApKazino[playerid];
    if (!response || !gKaz[k][kzIma]) return ShowKazino(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    if (gKaz[k][kzTip] == KZ_HOLDEM) PokerUkloni(k);
    if (gKaz[k][kzAktor] != INVALID_ACTOR_ID) DestroyActor(gKaz[k][kzAktor]);
    DestroyDynamic3DTextLabel(gKaz[k][kzTekst]);
    gKaz[k][kzIma] = false;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM casino_dealers WHERE id = %d", gKaz[k][kzDb]));
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Igra obrisana."));
    return ShowKazino(playerid);
}

KazinoLokacija(i, &Float:x, &Float:y, &Float:z, &Float:a)
{
    if (i >= KAZINO_ULAZA) return -1;
    if (!gKu[i][kuIma]) return 0;
    x = gKu[i][kuX];
    y = gKu[i][kuY];
    z = gKu[i][kuZ];
    a = gKu[i][kuA];
    return 1;
}
