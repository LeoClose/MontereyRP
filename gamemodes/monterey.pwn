/*
 __  __  _____  _  _  ____  ____  ____  ____  _  _    ____  _____  __    ____  ____  __      __   _  _
(  \/  )(  _  )( \( )(_  _)( ___)(  _ \( ___)( \/ )  (  _ \(  _  )(  )  ( ___)(  _ \(  )    /__\ ( \/ )
 )    (  )(_)(  )  (   )(   )__)  )   / )__)  \  /    )   / )(_)(  )(__  )__)  )___/ )(__  /(__)\ \  /
(_/\/\_)(_____)(_)\_) (__) (____)(_)\_)(____) (__)   (_)\_)(_____)(____)(____)(__)  (____)(__)(__)(__)

*/
#define MAX_PLAYERS 1000
#define MAX_LJUDI 800
#include <open.mp>
#include <fastcmd>
#include <objekt>
#include <kolizija>
#include <mikser>
#include <lik>

#include <Pawn.RakNet>
#include <anticit>
forward bool:AcUkljuceno(code);
forward AcPrijavi(playerid, code);

#define PRENOS_MS   100
#define PRENOS_MIN  8
#define PRENOS_MIN_INT 25
#define PRENOS_STRAZA_MS 250
#define PRENOS_STRAZA_KORAKA 12
#define PRENOS_STRAZA_POKUSAJA 3
#define PRENOS_STRAZA_DRZI_MS 1200
#define PRENOS_MAX  50

#define ZASTITA_MS     2000
#define PRENOS_SVIJET  130000
#define PRENOS_FADE_MS 450

forward bool:FadeCrno(playerid);
forward bool:LabSanduk(item);
forward bool:LabAktivan(playerid);
forward bool:LabTipke(playerid, KEY:newkeys, KEY:oldkeys);
forward bool:LabMjestoIma(k);
forward bool:ImaIzvadenoOruzje(playerid);
forward bool:PredmetZaAdmina(item);
forward bool:TerCrackhouseBonus(playerid);
forward bool:CivilVozilo(v);
forward bool:AvionVozilo(v);

new gPrenosZamrz[MAX_PLAYERS], gPrenosSvijet[MAX_PLAYERS] = { -1, ... }, bool:gPrenosCekaj[MAX_PLAYERS], bool:gAdminZamrznut[MAX_PLAYERS], gZastitaDo[MAX_PLAYERS];
new bool:gMeko[MAX_PLAYERS], bool:gMekoAnim[MAX_PLAYERS], Float:gMekoPoz[MAX_PLAYERS][3], gMekoMotor[MAX_PLAYERS] = { -1, ... };
static gPrenosToken, gPrenosZadnji[MAX_PLAYERS];
stock PrenosConnect(playerid)
{
    FadeReset(playerid);
    gAdminZamrznut[playerid] = false;
    gMeko[playerid] = false;
    gMekoAnim[playerid] = false;
    gMekoMotor[playerid] = -1;
    gPrenosZamrz[playerid] = 0;
    gPrenosSvijet[playerid] = -1;
    gZastitaDo[playerid] = 0;
    gPrenosZadnji[playerid] = 0;
}

stock PrenosVratiSvijet(playerid)
{
    if (gPrenosSvijet[playerid] == -1) return;
    SetPlayerVirtualWorld(playerid, gPrenosSvijet[playerid]);
    gPrenosSvijet[playerid] = -1;
}

stock bool:Zasticen(playerid)
{
    return gPrenosZamrz[playerid] != 0 || GetTickCount() - gZastitaDo[playerid] < 0;
}

forward PrenosOdmrzni(playerid, token, Float:x, Float:y, Float:z, zadnji, korak);
public PrenosOdmrzni(playerid, token, Float:x, Float:y, Float:z, zadnji, korak)
{
    if (gPrenosZamrz[playerid] != token) return;
    new n = Objekt_Vidljivih(playerid);
    if (korak < PRENOS_MAX && (korak < (GetPlayerInterior(playerid) ? PRENOS_MIN_INT : PRENOS_MIN) + n / 100 || n != zadnji))
    {
        new Float:px, Float:py, Float:pz;
        GetPlayerPos(playerid, px, py, pz);
        if (VectorSize(px - x, py - y, pz - z) > 3.0) SetPlayerPos(playerid, x, y, z);
        Objekt_Ucitaj(playerid, x, y, z, gPrenosSvijet[playerid] != -1 ? gPrenosSvijet[playerid] : GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
        SetTimerEx("PrenosOdmrzni", PRENOS_MS, false, "ddfffdd", playerid, token, x, y, z, n, korak + 1);
        return;
    }
    gPrenosZamrz[playerid] = 0;
    gZastitaDo[playerid] = GetTickCount() + ZASTITA_MS;
    if (gPrenosSvijet[playerid] != -1)
    {
        PrenosVratiSvijet(playerid);
        Objekt_Ucitaj(playerid, x, y, z, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
    }
    SetPlayerPos(playerid, x, y, z);
    TogglePlayerControllable(playerid, true);
    PrenosFade(playerid, false);
    gPrenosZadnji[playerid] = token;
    if (GetPlayerInterior(playerid)) SetTimerEx("PrenosStraza", PRENOS_STRAZA_MS, false, "ddfffdd", playerid, token, x, y, z, 0, 0);
}

forward PrenosStraza(playerid, token, Float:x, Float:y, Float:z, korak, pokusaj);
public PrenosStraza(playerid, token, Float:x, Float:y, Float:z, korak, pokusaj)
{
    if (!IsPlayerConnected(playerid) || gPrenosZamrz[playerid] || gPrenosZadnji[playerid] != token || IsPlayerInAnyVehicle(playerid)) return;
    new Float:px, Float:py, Float:pz, Float:vx, Float:vy, Float:vz;
    GetPlayerPos(playerid, px, py, pz);
    GetPlayerVelocity(playerid, vx, vy, vz);
    if (VectorSize(px - x, py - y, 0.0) > 6.0) return;
    if (pz < z - 2.5 && vz < -0.4 && pokusaj < PRENOS_STRAZA_POKUSAJA)
    {
        Objekt_Ucitaj(playerid, x, y, z, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
        SetPlayerPos(playerid, x, y, z);
        TogglePlayerControllable(playerid, false);
        SetTimerEx("PrenosStrazaPusti", PRENOS_STRAZA_DRZI_MS, false, "ddfffd", playerid, token, x, y, z, pokusaj + 1);
        return;
    }
    if (korak < PRENOS_STRAZA_KORAKA) SetTimerEx("PrenosStraza", PRENOS_STRAZA_MS, false, "ddfffdd", playerid, token, x, y, z, korak + 1, pokusaj);
}

forward PrenosStrazaPusti(playerid, token, Float:x, Float:y, Float:z, pokusaj);
public PrenosStrazaPusti(playerid, token, Float:x, Float:y, Float:z, pokusaj)
{
    if (!IsPlayerConnected(playerid) || gPrenosZamrz[playerid] || gPrenosZadnji[playerid] != token) return;
    TogglePlayerControllable(playerid, true);
    SetTimerEx("PrenosStraza", PRENOS_STRAZA_MS, false, "ddfffdd", playerid, token, x, y, z, 0, pokusaj);
}

stock PrenesiIgraca(playerid, Float:x, Float:y, Float:z)
{
    if (gMeko[playerid])
    {
        gMekoPoz[playerid][0] = x;
        gMekoPoz[playerid][1] = y;
        gMekoPoz[playerid][2] = z;
    }
    new Float:px, Float:py, Float:pz, bool:cekaj = gPrenosCekaj[playerid];
    gPrenosCekaj[playerid] = false;
    GetPlayerPos(playerid, px, py, pz);
    if (!cekaj && !gPrenosZamrz[playerid] && VectorSize(x - px, y - py, z - pz) <= 50.0) return SetPlayerPos(playerid, x, y, z);
    Objekt_Ucitaj(playerid, x, y, z, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid));
    if (gPrenosZamrz[playerid] || IsPlayerControllable(playerid))
    {
        gPrenosZamrz[playerid] = ++gPrenosToken ? gPrenosToken : ++gPrenosToken;
        TogglePlayerControllable(playerid, false);
        PrenosFade(playerid, true);
        if (!IsPlayerInAnyVehicle(playerid) && GetPlayerVirtualWorld(playerid) != PRENOS_SVIJET + playerid)
        {
            gPrenosSvijet[playerid] = GetPlayerVirtualWorld(playerid);
            SetPlayerVirtualWorld(playerid, PRENOS_SVIJET + playerid);
        }
        SetTimerEx("PrenosOdmrzni", PRENOS_MS, false, "ddfffdd", playerid, gPrenosZamrz[playerid], x, y, z, -1, 0);
    }
    return SetPlayerPos(playerid, x, y, z);
}
stock bool:IgracZamrznut(playerid)
{
    return gMeko[playerid];
}

static bool:MekoSlobodnaAnim(playerid)
{
    new lib[32], ime[32];
    GetAnimationName(GetPlayerAnimationIndex(playerid), lib, sizeof lib, ime, sizeof ime);
    if (strcmp(lib, "PED", true)) return false;
    return !strfind(ime, "IDLE", true) || !strfind(ime, "WALK", true) || !strfind(ime, "RUN", true) || !strfind(ime, "SPRINT", true) || !strfind(ime, "TURN", true) || !strcmp(ime, "null", true);
}

static MekoAnim(playerid, bool:da)
{
    if (da)
    {
        if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || !MekoSlobodnaAnim(playerid)) return;
        ApplyAnimation(playerid, "PED", "IDLE_stance", 4.1, true, false, false, false, 0, SYNC_ALL);
        gMekoAnim[playerid] = true;
        return;
    }
    if (!gMekoAnim[playerid]) return;
    gMekoAnim[playerid] = false;
    new lib[32], ime[32];
    GetAnimationName(GetPlayerAnimationIndex(playerid), lib, sizeof lib, ime, sizeof ime);
    if (!strcmp(lib, "PED", true) && !strcmp(ime, "IDLE_stance", true)) ClearAnimations(playerid, SYNC_ALL);
}

stock bool:MekoUpdate(playerid)
{
    if (!gMeko[playerid]) return true;
    if (GetPlayerWeapon(playerid) != WEAPON_FIST) SetPlayerArmedWeapon(playerid, WEAPON_FIST);
    new PLAYER_STATE:st = GetPlayerState(playerid);
    if (st == PLAYER_STATE_DRIVER)
    {
        MekoVozilo(playerid);
        return true;
    }
    if (st != PLAYER_STATE_ONFOOT) return true;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    if (VectorSize(x - gMekoPoz[playerid][0], y - gMekoPoz[playerid][1], 0.0) <= 0.25) return true;
    SetPlayerPos(playerid, gMekoPoz[playerid][0], gMekoPoz[playerid][1], gMekoPoz[playerid][2]);
    SetPlayerVelocity(playerid, 0.0, 0.0, 0.0);
    if (gMekoAnim[playerid] || MekoSlobodnaAnim(playerid)) MekoAnim(playerid, true);
    return false;
}

stock MekoSidro(playerid)
{
    if (!gMeko[playerid]) return;
    GetPlayerPos(playerid, gMekoPoz[playerid][0], gMekoPoz[playerid][1], gMekoPoz[playerid][2]);
}

stock ZamrzniIgraca(playerid, bool:moze)
{
    if (gPrenosZamrz[playerid])
    {
        gPrenosZamrz[playerid] = 0;
        gZastitaDo[playerid] = GetTickCount() + ZASTITA_MS;
        PrenosVratiSvijet(playerid);
        PrenosFade(playerid, false);
    }
    if (IsPlayerNPC(playerid)) return TogglePlayerControllable(playerid, moze);
    new bool:zamrzni = !moze || gAdminZamrznut[playerid];
    if (zamrzni)
    {
        if (!gMeko[playerid]) GetPlayerPos(playerid, gMekoPoz[playerid][0], gMekoPoz[playerid][1], gMekoPoz[playerid][2]);
        gMeko[playerid] = true;
        SetPlayerArmedWeapon(playerid, WEAPON_FIST);
        MekoMotor(playerid, true);
        if (!gMekoAnim[playerid]) MekoAnim(playerid, true);
    }
    else if (gMeko[playerid])
    {
        gMeko[playerid] = false;
        MekoMotor(playerid, false);
        MekoAnim(playerid, false);
    }
    return TogglePlayerControllable(playerid, true);
}
#define SetPlayerPos PrenesiIgraca

static PrebaciOdmah(playerid, interijer, svijet, Float:x, Float:y, Float:z, Float:kut, bool:cekaj)
{
    gPrenosSvijet[playerid] = -1;
    gPrenosCekaj[playerid] = cekaj || interijer != GetPlayerInterior(playerid) || svijet != GetPlayerVirtualWorld(playerid);
    if (gPrenosCekaj[playerid]) SavjetPromjena(playerid);
    SetPlayerInterior(playerid, interijer);
    SetPlayerVirtualWorld(playerid, svijet);
    SetPlayerPos(playerid, x, y, z);
    if (kut > -1000.0) SetPlayerFacingAngle(playerid, kut);
    SetCameraBehindPlayer(playerid);
    VrijemeIgrac(playerid);
    return 1;
}

forward PrebaciKraj(playerid, token, interijer, svijet, Float:x, Float:y, Float:z, Float:kut);
public PrebaciKraj(playerid, token, interijer, svijet, Float:x, Float:y, Float:z, Float:kut)
{
    if (gPrenosZamrz[playerid] == token) PrebaciOdmah(playerid, interijer, svijet, x, y, z, kut, true);
}

stock PrebaciIgraca(playerid, interijer, svijet, Float:x, Float:y, Float:z, Float:kut = -1000.0)
{
    if (IsPlayerNPC(playerid) || FadeCrno(playerid) || (interijer == GetPlayerInterior(playerid) && svijet == GetPlayerVirtualWorld(playerid)) || GetPlayerState(playerid) == PLAYER_STATE_WASTED)
        return PrebaciOdmah(playerid, interijer, svijet, x, y, z, kut, false);
    gPrenosZamrz[playerid] = ++gPrenosToken ? gPrenosToken : ++gPrenosToken;
    TogglePlayerControllable(playerid, false);
    PrenosFade(playerid, true);
    SetTimerEx("PrebaciKraj", PRENOS_FADE_MS, false, "ddddffff", playerid, gPrenosZamrz[playerid], interijer, svijet, x, y, z, kut);
    return 1;
}
#define TogglePlayerControllable ZamrzniIgraca

#pragma dynamic 32768

new Text:Ime;
new Text:ImeRp;
new Text:HudWeb;
new PlayerText:gHudSavjet[MAX_PLAYERS];
new bool:gHudSavjetIma[MAX_PLAYERS], gHudSavjetRed[MAX_PLAYERS], gHudSavjetJezik[MAX_PLAYERS];
static const gHudSavjeti[][] = {
    "/pitaj - ako vam je potrebna pomoc",
    "/help - spisak komandi",
    "/report - prijavite krsenje pravila",
    "/stats - pogledajte svoju licnu kartu",
    "/inventory - pogledajte sta imate kod sebe",
    "Y u vozilu - vise opcija"
};

new gVozila[MAX_VEHICLES], gVoziloMjesto[MAX_VEHICLES], gVozilaCount;

CreateVozilo(model, Float:x, Float:y, Float:z, Float:a, c1, c2, respawn, bool:sirena = false)
{
    new v = CreateVehicle(model, x, y, z, a, c1, c2, respawn, sirena);
    if (v != INVALID_VEHICLE_ID)
    {
        gVozila[gVozilaCount] = v;
        gVoziloMjesto[v] = ++gVozilaCount;
        PrikolicaDodaj(v);
        GepekZonaDodaj(v);
        VoziloDodaj(v);
    }
    return v;
}

bool:DestroyVozilo(v)
{
    RentVoziloUnisteno(v);
    if (v > 0 && v < MAX_VEHICLES && gVoziloMjesto[v])
    {
        new m = gVoziloMjesto[v] - 1, zadnji = gVozila[--gVozilaCount];
        gVozila[m] = zadnji;
        gVoziloMjesto[zadnji] = m + 1;
        gVoziloMjesto[v] = 0;
        VoziloKmSpremi(v);
        ClearGepek(v);
        PrikolicaMakni(v);
        GepekZonaMakni(v);
        VlasnikMakni(v);
    }
    return !!DestroyVehicle(v);
}

#define CreateVehicle CreateVozilo
#define DestroyVehicle DestroyVozilo

#define MIN_PASSWORD_LEN    6
#define MAX_PASSWORD_LEN    64
#define SALT_LEN            16
#define HASH_ROUNDS         1000
#define MAX_LOGIN_ATTEMPTS  3

#define SPAWN_X     484.5732
#define SPAWN_Y     -1505.7611
#define SPAWN_Z     20.4466
#define SPAWN_A     356.1030
#define DEFAULT_SKIN  20

new DB:gDB;
new gAccountId[MAX_PLAYERS];
new bool:gUlogiran[MAX_PLAYERS];
new gLoginGreske[MAX_PLAYERS];

main() {}

public OnGameModeInit()
{
    SetGameModeText("©M:RP by Leo and Krti");
    ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
    DisableInteriorEnterExits();
    EnableStuntBonusForAll(false);
    gDB = DB_Open("monterey.db");
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "PRAGMA journal_mode = WAL"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "PRAGMA synchronous = NORMAL"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB,
        "CREATE TABLE IF NOT EXISTS accounts (\
            id INTEGER PRIMARY KEY AUTOINCREMENT,\
            name TEXT NOT NULL UNIQUE COLLATE NOCASE,\
            hash TEXT NOT NULL,\
            salt TEXT NOT NULL,\
            registered INTEGER NOT NULL,\
            last_login INTEGER,\
            admin INTEGER NOT NULL DEFAULT 0,\
            premium INTEGER NOT NULL DEFAULT 0,\
            opis TEXT NOT NULL DEFAULT '',\
            jezik INTEGER NOT NULL DEFAULT 0,\
            jezici INTEGER NOT NULL DEFAULT 1,\
            prijevod INTEGER NOT NULL DEFAULT -1,\
            ucenje INTEGER NOT NULL DEFAULT -1,\
            novac INTEGER NOT NULL DEFAULT 1000,\
            org INTEGER NOT NULL DEFAULT 0,\
            org_rank TEXT NOT NULL DEFAULT '',\
            org_perms INTEGER NOT NULL DEFAULT 0,\
            org_skin INTEGER NOT NULL DEFAULT -1,\
            wanted INTEGER NOT NULL DEFAULT 0,\
            zatvor INTEGER NOT NULL DEFAULT 0,\
            level INTEGER NOT NULL DEFAULT 1,\
            respekti INTEGER NOT NULL DEFAULT 0,\
            playtime INTEGER NOT NULL DEFAULT 0,\
            vozacka INTEGER NOT NULL DEFAULT 0,\
            oruzje_dozvola INTEGER NOT NULL DEFAULT 0,\
            job INTEGER NOT NULL DEFAULT 0,\
            payday_earn INTEGER NOT NULL DEFAULT 0\
        )"));
    TekstPokreni();
    if (!InitSettings()) return 0;
    InitSteta();
    InitDialog();
    InitAdmin();
    if (!InitOrg()) return 0;
    InitInventar();
    InitMobitel();
    InitTeritorij();
    OznakaSpawn(SPAWN_X, SPAWN_Y, SPAWN_Z + 0.6);
    InitTaksi();
    InitKurve();
    InitHq();
    MapaIdlewoodUkloni(INVALID_PLAYER_ID);
    MapaIdlewoodFlatsUkloni(INVALID_PLAYER_ID);
    MapaMarica();
    MapaHitna();
    MapaIdlewood();
    MapaIdlewoodFlats();
    MapaDacoradiona();
    WilshirePdUkloni(INVALID_PLAYER_ID);
    WilshirePd();
    MapaDiamondCasino();
    MapaCartierZlatara();
    MapaInternetKafic();
    MapaInternetKaficExtUkloni(INVALID_PLAYER_ID);
    MapaInternetKaficExt();
    MapaBankaInterijer();
    MapaOruzarnicaInt();
    MapaCartierExtUkloni(INVALID_PLAYER_ID);
    MapaCartierExt();
    MapaCentralBankUkloni(INVALID_PLAYER_ID);
    MapaCentralBank();
    MapaCasinoExtUkloni(INVALID_PLAYER_ID);
    MapaCasinoExt();
    MapaMainStreetUkloni(INVALID_PLAYER_ID);
    MapaMainStreet();
    MapaBbZatvorUkloni(INVALID_PLAYER_ID);
    MapaBbZatvor();
    MapaBbZatvorInt();
    MapaJeffersonFlatsUkloni(INVALID_PLAYER_ID);
    MapaJeffersonFlats();
    MapaSpawnUkloni(INVALID_PLAYER_ID);
    MapaSpawn();
    if (!MapaRent()) return 0;
    MapaMontereyPeakUkloni(INVALID_PLAYER_ID);
    BrodUkloni(INVALID_PLAYER_ID);
    BrodoviStvori();
    MapaMontereyPeak();
    MapaGlenParkUkloni(INVALID_PLAYER_ID);
    MapaGlenPark();
    MapaSantaMariaKineziUkloni(INVALID_PLAYER_ID);
    MapaSantaMariaKinezi();
    MapaItalijaniUkloni(INVALID_PLAYER_ID);
    MapaItalijani();
    MapaSurenosiUkloni(INVALID_PLAYER_ID);
    MapaSurenosi();
    MapaRuskaMafijaUkloni(INVALID_PLAYER_ID);
    MapaRuskaMafija();
    MapaGettelSalonUkloni(INVALID_PLAYER_ID);
    MapaGettelSalon();
    MapaKamionDepoUkloni(INVALID_PLAYER_ID);
    MapaKamionDepo();
    MapaAerodromUkloni(INVALID_PLAYER_ID);
    MapaAerodrom();
    MapaGantonUkloni(INVALID_PLAYER_ID);
    MapaGanton();
    MapaGantonOkolicaUkloni(INVALID_PLAYER_ID);
    MapaGantonOkolica();
    MapaJeffersonStanicaUkloni(INVALID_PLAYER_ID);
    MapaJeffersonStanica();
    MapaIstocniLSUkloni(INVALID_PLAYER_ID);
    MapaIstocniLS();
    MapaWilshirePdInt();
    MapaNovinarUkloni(INVALID_PLAYER_ID);
    MapaNovinar();
    MapaHarborDepotUkloni(INVALID_PLAYER_ID);
    MapaHarborDepot();
    MapaFlyToursUkloni(INVALID_PLAYER_ID);
    MapaFlyTours();
    MapaAlhambraUkloni(INVALID_PLAYER_ID);
    MapaAlhambra();
    MapaVagosUkloni(INVALID_PLAYER_ID);
    MapaVagos();
    MapaIdlewoodStackUkloni(INVALID_PLAYER_ID);
    MapaIdlewoodStack();
    MapaEvergreen();
    MapaPershingSquareUkloni(INVALID_PLAYER_ID);
    MapaPershingSquare();
    MapaPershingBlokUkloni(INVALID_PLAYER_ID);
    MapaPershingBlok();
    MapaCityHallUkloni(INVALID_PLAYER_ID);
    MapaSkateparkUkloni(INVALID_PLAYER_ID);
    MapaVeronaFdUkloni(INVALID_PLAYER_ID);
    MapaGlenParkPdInt();
    MapaBolnicaInt();
    MapaBallasInt();
    MapaGsfInt();
    MapaVagosInt();
    MapaSurenosInt();
    MapaTrijadaInt();
    MapaTalijaniInt();
    MapaCityHall();
    MapaOpstinaInt();
    MapaSkatepark();
    MapaVeronaFd();
    KoloUkloni(INVALID_PLAYER_ID);
    KoloStvori();
    MapaVidljivo();
    MapaFlatsIntUkloni(INVALID_PLAYER_ID);
    MapaGlenParkFlatsInt();
    MapaDowntownFlatsInt();
    Lik_OsvjeziMapu();
    InitNpcGustoca();
    InitKapije();
    InitAutomati();
    InitMarica();
    InitPolicija();
    InitMdt();
    InitSluzbe();
    InitGepek();
    InitVozilo();
    if (!InitRent()) return 0;
    InitFirme();
    InitTrgovina();
    InitKazino();
    InitBanka();
    InitRacunalo();
    InitSah();
    InitPcIgre();
    InitVijesti();
    InitKafic();
    InitBolnicaUlaz();
    InitUtrke();
    InitBilijar();
    InitKosarka();
    InitArkada();
    InitPikado();
    InitKuglanje();
    InitKamp();
    InitKazne();
    InitPlanina();
    InitStandovi();
    InitAntiCheat();
    InitSync();
    InitPoker();
    InitZlatara();
    InitVrijeme();
    InitOruzarnica();
    InitOdjeca();
    InitKuce();
    InitNamjestaj();
    InitTuning();
    InitGaraze();
    InitStanovi();
    InitSalon();
    InitPijaca();
    InitOpstina();
    InitHeli();
    InitVlakovi();
    InitAvioni();
    InitPlaca();
    InitSef();
    InitDroga();
    InitLab();
    InitRibar();
    InitRestoran();
    InitSkladiste();
    InitRepo();
    InitVrtlar();
    InitSmetlar();
    InitZvuk();
    InitRadio();
    InitPrijevoz();
    InitProvala();
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS social_messages_rcv ON social_messages (receiver, seen)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS social_messages_snd ON social_messages (sender)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS social_comments_post ON social_comments (post)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS social_posts_acc ON social_posts (account)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS social_friends_b ON social_friends (b, accepted)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS bet_slips_acc ON bet_slips (account, status)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS bet_slips_status ON bet_slips (status)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS bet_legs_event ON bet_legs (event)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS bet_events_status ON bet_events (status, start)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS furniture_owner ON furniture (owner)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS player_vehicles_owner ON player_vehicles (owner)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS fines_acc ON fines (account)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS police_records_acc ON police_records (account)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS phone_messages_acc ON phone_messages (account)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS stock_candles_stock ON stock_candles (stock)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS social_group_messages_grp ON social_group_messages (grp, id)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE INDEX IF NOT EXISTS locker_log_org ON locker_log (org, id)"));
    SetTimer("Sekunda", 1000, true);

    Ime = TextDrawCreate(580.0, 20.0, "Monterey");
    TextDrawFont(Ime, TEXT_DRAW_FONT_3);
    TextDrawLetterSize(Ime, 0.38, 1.5);
    TextDrawAlignment(Ime, TEXT_DRAW_ALIGN_CENTRE);
    TextDrawColour(Ime, 0x1E5AA8FF);
    TextDrawSetShadow(Ime, 0);
    TextDrawSetOutline(Ime, 1);
    TextDrawBackgroundColour(Ime, 0x000000FF);
    TextDrawSetProportional(Ime, true);

    ImeRp = TextDrawCreate(612.0, 34.0, "RolePlay");
    TextDrawFont(ImeRp, TEXT_DRAW_FONT_3);
    TextDrawLetterSize(ImeRp, 0.28, 1.1);
    TextDrawAlignment(ImeRp, TEXT_DRAW_ALIGN_RIGHT);
    TextDrawColour(ImeRp, 0xFFFFFFFF);
    TextDrawSetShadow(ImeRp, 0);
    TextDrawSetOutline(ImeRp, 1);
    TextDrawBackgroundColour(ImeRp, 0x000000FF);
    TextDrawSetProportional(ImeRp, true);

    HudWeb = TextDrawCreate(625.0, 429.0, "www.monterey-rp.com");
    if (HudWeb == INVALID_TEXT_DRAW)
    {
        return 0;
    }
    TextDrawFont(HudWeb, TEXT_DRAW_FONT_2);
    TextDrawLetterSize(HudWeb, 0.22, 1.0);
    TextDrawAlignment(HudWeb, TEXT_DRAW_ALIGN_RIGHT);
    TextDrawColour(HudWeb, 0x1E5AA8FF);
    TextDrawSetOutline(HudWeb, 1);
    TextDrawBackgroundColour(HudWeb, 0x000000FF);
    TextDrawSetProportional(HudWeb, true);
    HudTick();
    return 1;
}

forward Sekunda();
public Sekunda()
{
    HudTick();
    StatsTick();
    KurvaTick();
    PolicijaTick();
    SlucajTick();
    StetaTick();
    TaksiTick();
    TeritorijTick();
    VoziloTick();
    RentTick();
    KapijeTick();
    BrodTick();
    BrodoviTick();
    LabTick();
    RibarTick();
    RestoranTick();
    SkladisteTick();
    RepoTick();
    VrtlarTick();
    SmetlarTick();
    PrijevozTick();
    MapaKamionDepoTick();
    CivilVozilaTick();
    VlakTick();
    BankaTick();
    RacunaloTick();
    VijestiTick();
    ZlataraTick();
    VrijemeTick();
    IkoneTick();
    PlacaTick();
    KaficTick();
    BilijarTick();
    KosTick();
    PikadoTick();
    KuglanjeTick();
    PokerTick();
    SatTick();
    AvionAtcTick();
    DrogaTick();
    UtrkaTick();
    StandTick();
    FirmaTick();
    KaznaTick();
    SpecTick();
    UpitTick();
}

public OnGameModeExit()
{
    StandUgasi();
    OkladaVratiSve();
    PokerVratiSve();
    StatsSaveAll();
    VlasnikStetaSpremiSve();
    VoziloKmSpremiSve();
    DB_Close(gDB);
    return 1;
}

#define MAX_ADMIN_LEVEL     5
#define MAX_RANK_NAME       32
#define ALVL_KICK           1
#define ALVL_VEH            1
#define PRIKOLICA_MODEL     611
#define PRIKOLICA_VELIKA    607
#define ALVL_BAN            2
#define ALVL_ORG            3
#define ALVL_MONEY          4
#define ALVL_MANAGE         MAX_ADMIN_LEVEL
#define COLOR_ADMIN         0xFF9900FF
#define COLOR_ERROR         0xFF6347FF
#define COLOR_INFO          0xCCCCCCFF
new gAdmin[MAX_PLAYERS];
new gIgracZadnji = -1;
new bool:gPremium[MAX_PLAYERS];
new gAdminVeh[MAX_PLAYERS] = {INVALID_VEHICLE_ID, ...};
new gRankName[MAX_ADMIN_LEVEL + 1][MAX_RANK_NAME];
#define AP_ORG_LIST_FIXED   2

#include "monterey/poruke.inc"
#include "monterey/dialog.inc"
#include "monterey/upit.inc"
#include "monterey/chat.inc"
#include "monterey/tekst.inc"
#include "monterey/oznake.inc"
#include "monterey/vrijeme.inc"
#include "monterey/steta.inc"
#include "monterey/hod.inc"
#include "monterey/org.inc"
#include "monterey/inventar.inc"
#include "monterey/admin.inc"
#include "monterey/tiketi.inc"
#include "monterey/zone.inc"
#include "monterey/taxi.inc"
#include "monterey/unos.inc"
#include "monterey/kurve.inc"
#include "monterey/zatvor_mreza.inc"
#include "monterey/policija.inc"
#include "monterey/sluzbe.inc"
#include "monterey/vozila.inc"
#include "monterey/vlakovi.inc"
#include "monterey/avioni.inc"
#include "monterey/firme.inc"
#include "monterey/trgovina.inc"
#include "monterey/kazino.inc"
#include "monterey/banka.inc"
#include "monterey/vijesti.inc"
#include "monterey/racunalo.inc"
#include "monterey/pcigre.inc"
#include "monterey/sah.inc"
#include "monterey/kafic.inc"
#include "monterey/oklada.inc"
#include "monterey/obavijest.inc"
#include "monterey/meni.inc"
#include "monterey/zvuk.inc"
#include "monterey/bilijar.inc"
#include "monterey/kosarka.inc"
#include "monterey/arkada.inc"
#include "monterey/pikado.inc"
#include "monterey/kuglanje.inc"
#include "monterey/anticheat.inc"
#include "monterey/poker.inc"
#include "monterey/fit_tablica.inc"
#include "monterey/zlatara.inc"
#include "monterey/oruzarnica.inc"
#include "monterey/odjeca.inc"
#include "monterey/kuce.inc"
#include "monterey/sef.inc"
#include "monterey/droga.inc"
#include "monterey/spec.inc"
#include "monterey/sync.inc"
#include "monterey/namjestaj.inc"
#include "monterey/salon.inc"
#include "monterey/kamp.inc"
#include "monterey/pijaca.inc"
#include "monterey/opstina.inc"
#include "monterey/mape/mapa.inc"
#include "monterey/mape/mapa_marica.inc"
#include "monterey/mape/mapa_hitna.inc"
#include "monterey/mape/mapa_idlewood.inc"
#include "monterey/mape/mapa_santa_maria_kinezi.inc"
#include "monterey/kapije.inc"
#include "monterey/mape/mapa_italijani.inc"
#include "monterey/mape/mapa_idlewood_flats.inc"
#include "monterey/mape/mapa_dacoradiona.inc"
#include "monterey/mape/wilshire_pd.inc"
#include "monterey/mape/mapa_diamond_casino.inc"
#include "monterey/mape/mapa_cartier_zlatara.inc"
#include "monterey/mape/mapa_internet_kafic.inc"
#include "monterey/mape/mapa_internet_kafic_ext.inc"
#include "monterey/mape/mapa_banka_interijer.inc"
#include "monterey/mape/mapa_oruzarnica_int.inc"
#include "monterey/mape/mapa_cartier_ext.inc"
#include "monterey/mape/mapa_central_bank.inc"
#include "monterey/mape/mapa_casino_ext.inc"
#include "monterey/mape/mapa_main_street.inc"
#include "monterey/mape/mapa_bb_zatvor.inc"
#include "monterey/mape/mapa_bb_zatvor_int.inc"
#include "monterey/mape/mapa_jefferson_flats.inc"
#include "monterey/mape/mapa_spawn.inc"
#include "monterey/mape/mapa_rent.inc"
#include "monterey/mape/mapa_monterey_peak.inc"
#include "monterey/mape/mapa_glen_park.inc"
#include "monterey/mape/mapa_surenosi.inc"
#include "monterey/mape/mapa_ruska_mafija.inc"
#include "monterey/mape/mapa_gettel_salon.inc"
#include "monterey/mape/mapa_kamion_depo.inc"
#include "monterey/mape/mapa_aerodrom.inc"
#include "monterey/mape/mapa_flats_int.inc"
#include "monterey/mape/mapa_ganton.inc"
#include "monterey/mape/mapa_ganton_okolica.inc"
#include "monterey/mape/mapa_jefferson_stanica.inc"
#include "monterey/mape/mapa_istocni_ls.inc"
#include "monterey/mape/mapa_novinar.inc"
#include "monterey/mape/mapa_harbor_depot.inc"
#include "monterey/mape/mapa_fly_tours.inc"
#include "monterey/mape/mapa_alhambra.inc"
#include "monterey/mape/mapa_vagos.inc"
#include "monterey/mape/mapa_wilshire_pd_int.inc"
#include "monterey/mape/mapa_idlewood_stack.inc"
#include "monterey/mape/mapa_evergreen.inc"
#include "monterey/mape/mapa_pershing_square.inc"
#include "monterey/mape/mapa_pershing_blok.inc"
#include "monterey/mape/mapa_glenpark_pd_int.inc"
#include "monterey/mape/mapa_bolnica_int.inc"
#include "monterey/mape/mapa_ballas_int.inc"
#include "monterey/mape/mapa_gsf_int.inc"
#include "monterey/mape/mapa_vagos_int.inc"
#include "monterey/mape/mapa_surenos_int.inc"
#include "monterey/mape/mapa_trijada_int.inc"
#include "monterey/mape/mapa_talijani_int.inc"
#include "monterey/mape/mapa_city_hall.inc"
#include "monterey/mape/mapa_opstina_int.inc"
#include "monterey/mape/mapa_skatepark.inc"
#include "monterey/mape/mapa_verona_fd.inc"
#include "monterey/kolo.inc"
#include "monterey/brodovi_rute.inc"
#include "monterey/brodovi.inc"
#include "monterey/brod.inc"
#include "monterey/lab.inc"
#include "monterey/teritorij.inc"
#include "monterey/mobitel.inc"
#include "monterey/utrke.inc"
#include "monterey/fps.inc"
#include "monterey/standovi.inc"
#include "monterey/kazne.inc"
#include "monterey/planina.inc"
#include "monterey/mdt.inc"
#include "monterey/tuning.inc"
#include "monterey/garaze.inc"
#include "monterey/stanovi.inc"
#include "monterey/lokacije.inc"
#include "monterey/placa.inc"
#include "monterey/ribar.inc"
#include "monterey/restoran.inc"
#include "monterey/skladiste.inc"
#include "monterey/repo.inc"
#include "monterey/vrtlar.inc"
#include "monterey/smetlar.inc"
#include "monterey/radio.inc"
#include "monterey/provala.inc"
#include "monterey/prijevoz.inc"
#include "monterey/login.inc"
#include "monterey/registracija.inc"
#include "monterey/stats.inc"
#include "monterey/settings.inc"
#include "monterey/rent.inc"
#include "monterey/automati.inc"
#include "monterey/player.inc"
#include "monterey/civili.inc"
#include "monterey/likovi.inc"


DLG:registracija(playerid, response, const inputtext[])
{
    if (!response) return KickTimer(playerid);

    new len = strlen(inputtext);
    if (len < MIN_PASSWORD_LEN || len > MAX_PASSWORD_LEN)
        return PrikaziRegistraciju(playerid, "{FF6347}Lozinka mora imati 6-64 znakova.\n\n");

    new name[MAX_PLAYER_NAME + 1], salt[SALT_LEN + 1], hash[65];
    GenerirajSol(salt);
    HashPassword(inputtext, salt, hash);
    GetPlayerName(playerid, name, sizeof name);

    DB_FreeResultSet(DB_ExecuteQuery(gDB,
        "INSERT INTO accounts (name, hash, salt, registered, last_login, jezik) VALUES ('%q', '%q', '%q', %d, %d, -1)",
        name, hash, salt, gettime(), gettime()));

    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id FROM accounts WHERE name = '%q' LIMIT 1", name);
    if (!DB_GetRowCount(res))
    {
        DB_FreeResultSet(res);
        SendClientMessage(playerid, 0xFF6347FF, T(playerid, "Registracija nije uspjela. Ponovno se spojite."));
        return KickTimer(playerid);
    }
    gAccountId[playerid] = DB_GetFieldInt(res, 0);
    DB_FreeResultSet(res);

    SendClientMessage(playerid, COLOR_INFO, T(playerid, "Racun je registriran. Dobrodosli na Monterey RolePlay!"));
    return ZavrsiLogin(playerid);
}

DLG:prijava(playerid, response, const inputtext[])
{
    if (!response) return KickTimer(playerid);

    new name[MAX_PLAYER_NAME + 1], salt[SALT_LEN + 1], stored[65], hash[65];
    GetPlayerName(playerid, name, sizeof name);

    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id, hash, salt FROM accounts WHERE name = '%q' LIMIT 1", name);
    if (!DB_GetRowCount(res))
    {
        DB_FreeResultSet(res);
        return PrikaziRegistraciju(playerid, "");
    }
    new id = DB_GetFieldInt(res, 0);
    DB_GetFieldString(res, 1, stored, sizeof stored);
    DB_GetFieldString(res, 2, salt, sizeof salt);
    DB_FreeResultSet(res);

    if (!inputtext[0] || strlen(inputtext) > MAX_PASSWORD_LEN)
        return NevazecaLozinka(playerid);

    HashPassword(inputtext, salt, hash);
    if (strcmp(hash, stored) != 0) return NevazecaLozinka(playerid);
    return PrijavaUspjela(playerid, id);
}

PrijavaUspjela(playerid, id)
{
    gAccountId[playerid] = id;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET last_login = %d WHERE id = %d", gettime(), id));
    SendClientMessage(playerid, COLOR_INFO, T(playerid, "Uspjesno ste se prijavili. Dobrodosli natrag!"));
    return ZavrsiLogin(playerid);
}

PrikaziRegistraciju(playerid, const error[])
{
    new body[160];
    RegistracijaTd(playerid);
    format(body, sizeof body, T(playerid, "%sOvo ime nije registrirano.\nUnesite lozinku (6-64 znakova):"), error);
    return PrikaziDialog(playerid, DLG_REGISTRACIJA, DIALOG_STYLE_PASSWORD, T(playerid, "Registracija"), body, T(playerid, "Registriraj"), T(playerid, "Izlaz"));
}

PrikaziLogin(playerid, const error[])
{
    new body[160];
    LoginTd(playerid);
    format(body, sizeof body, T(playerid, "%sOvo ime je registrirano.\nUnesite svoju lozinku:"), error);
    return PrikaziDialog(playerid, DLG_PRIJAVA, DIALOG_STYLE_PASSWORD, T(playerid, "Prijava"), body, T(playerid, "Prijava"), T(playerid, "Izlaz"));
}

NevazecaLozinka(playerid)
{
    if (++gLoginGreske[playerid] >= MAX_LOGIN_ATTEMPTS)
    {
        SendClientMessage(playerid, 0xFF6347FF, T(playerid, "Previse neuspjelih pokusaja prijave."));
        return KickTimer(playerid);
    }
    new error[64];
    format(error, sizeof error, T(playerid, "{FF6347}Pogresna lozinka (%d/%d).\n\n"), gLoginGreske[playerid], MAX_LOGIN_ATTEMPTS);
    return PrikaziLogin(playerid, error);
}

ZavrsiLogin(playerid)
{
    if (!UcitajJezik(playerid)) return PokaziJezike(playerid);
    LoginUlaz(playerid);
    return 1;
}

ZavrsiUlaz(playerid)
{
    gUlogiran[playerid] = true;
    if (!SettingsUcitaj(playerid))
    {
        gUlogiran[playerid] = false;
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
        return KickTimer(playerid);
    }
    if (!StatsLoad(playerid)) return 0;
    LoadAdmina(playerid);
    UcitajClana(playerid);
    UcitajNovac(playerid);
    LoadInventar(playerid);
    MobitelPrijava(playerid);
    OdjecaPrijava(playerid);
    KucaPrijava(playerid);
    PolicijaPrijava(playerid);
    TeritorijPrijava(playerid);
    SetSpawnInfo(playerid, NO_TEAM, DEFAULT_SKIN, SPAWN_X, SPAWN_Y, SPAWN_Z, SPAWN_A);
    TogglePlayerSpectating(playerid, false);
    AdminPrijava(playerid);
    return 1;
}

GenerirajSol(salt[SALT_LEN + 1])
{
    static const znakovi[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (new i = 0; i < SALT_LEN; i++) salt[i] = znakovi[random(sizeof znakovi - 1)];
    salt[SALT_LEN] = EOS;
}

HashPassword(const password[], const salt[], hash[65])
{
    new tmp[65];
    SHA256_Hash(password, salt, hash, 65);
    for (new i = 1; i < HASH_ROUNDS; i++)
    {
        SHA256_Hash(hash, salt, tmp, 65);
        hash = tmp;
    }
}

KickTimer(playerid)
{
    SetTimerEx("KickajIgraca", 200, false, "i", playerid);
    return 1;
}

stock ShowHud(playerid)
{
    if (!SettingsLogo(playerid)) return 1;
    TextDrawShowForPlayer(playerid, Ime);
    TextDrawShowForPlayer(playerid, ImeRp);
    if (!MobitelOtvoren(playerid)) TextDrawShowForPlayer(playerid, HudWeb);
    if (!gHudSavjetIma[playerid])
    {
        gHudSavjet[playerid] = CreatePlayerTextDraw(playerid, 15.0, 429.0, "_");
        if (gHudSavjet[playerid] == INVALID_PLAYER_TEXT_DRAW)
        {
            return 0;
        }
        PlayerTextDrawFont(playerid, gHudSavjet[playerid], TEXT_DRAW_FONT_1);
        PlayerTextDrawLetterSize(playerid, gHudSavjet[playerid], 0.19, 1.0);
        PlayerTextDrawAlignment(playerid, gHudSavjet[playerid], TEXT_DRAW_ALIGN_LEFT);
        PlayerTextDrawColour(playerid, gHudSavjet[playerid], 0xFFFFFFFF);
        PlayerTextDrawSetOutline(playerid, gHudSavjet[playerid], 1);
        PlayerTextDrawBackgroundColour(playerid, gHudSavjet[playerid], 0x000000FF);
        PlayerTextDrawSetProportional(playerid, gHudSavjet[playerid], true);
        gHudSavjetIma[playerid] = true;
    }
    HudSavjetOsvjezi(playerid, gettime() / 10 % sizeof gHudSavjeti);
    PlayerTextDrawShow(playerid, gHudSavjet[playerid]);
    return 1;
}

HideHud(playerid)
{
    TextDrawHideForPlayer(playerid, Ime);
    TextDrawHideForPlayer(playerid, ImeRp);
    TextDrawHideForPlayer(playerid, HudWeb);
    if (gHudSavjetIma[playerid]) PlayerTextDrawHide(playerid, gHudSavjet[playerid]);
}

HudDisconnect(playerid)
{
    if (gHudSavjetIma[playerid]) PlayerTextDrawDestroy(playerid, gHudSavjet[playerid]);
    gHudSavjetIma[playerid] = false;
}

HudSavjetOsvjezi(playerid, red)
{
    gHudSavjetRed[playerid] = red;
    gHudSavjetJezik[playerid] = gJezik[playerid];
    PlayerTextDrawSetString(playerid, gHudSavjet[playerid], "%s", T(playerid, gHudSavjeti[red]));
}

HudTick()
{
    new red = gettime() / 10 % sizeof gHudSavjeti;
    for (new p = 0, zadnji = gIgracZadnji; p <= zadnji; p++)
        if (IsPlayerConnected(p) && gHudSavjetIma[p] && SettingsLogo(p) && (gHudSavjetRed[p] != red || gHudSavjetJezik[p] != gJezik[p]))
            HudSavjetOsvjezi(p, red);
}

forward KickajIgraca(playerid);
public KickajIgraca(playerid)
{
    Kick(playerid);
}

