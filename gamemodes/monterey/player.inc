#define SMG_VJESTINA        200
#define ORUZJE_PROVJERA_MS  250

static gOruzjeProvjera[MAX_PLAYERS], bool:gOruzjeBlok[MAX_PLAYERS];

public OnPlayerConnect(playerid)
{
    FadeConnect(playerid);
    UnosConnect(playerid);
    if (playerid > gIgracZadnji) gIgracZadnji = playerid;
    PrenosConnect(playerid);
    KosConnect(playerid);
    AutomatConnect(playerid);
    IkoneIgracu(playerid);
    MapaIdlewoodUkloni(playerid);
    MapaIdlewoodFlatsUkloni(playerid);
    WilshirePdUkloni(playerid);
    MapaCartierExtUkloni(playerid);
    MapaInternetKaficExtUkloni(playerid);
    MapaCentralBankUkloni(playerid);
    MapaCasinoExtUkloni(playerid);
    MapaMainStreetUkloni(playerid);
    MapaSantaMariaKineziUkloni(playerid);
    MapaItalijaniUkloni(playerid);
    MapaSurenosiUkloni(playerid);
    MapaRuskaMafijaUkloni(playerid);
    MapaGettelSalonUkloni(playerid);
    MapaKamionDepoUkloni(playerid);
    MapaJeffersonFlatsUkloni(playerid);
    MapaSpawnUkloni(playerid);
    MapaMontereyPeakUkloni(playerid);
    MapaGlenParkUkloni(playerid);
    MapaAerodromUkloni(playerid);
    MapaFlatsIntUkloni(playerid);
    MapaGantonUkloni(playerid);
    MapaGantonOkolicaUkloni(playerid);
    MapaJeffersonStanicaUkloni(playerid);
    MapaIstocniLSUkloni(playerid);
    MapaCrenshawBolnicaUkloni(playerid);
    MapaNovinarUkloni(playerid);
    MapaHarborDepotUkloni(playerid);
    MapaFlyToursUkloni(playerid);
    MapaAlhambraUkloni(playerid);
    MapaVagosUkloni(playerid);
    MapaIdlewoodStackUkloni(playerid);
    MapaPershingSquareUkloni(playerid);
    MapaPershingBlokUkloni(playerid);
    MapaCityHallUkloni(playerid);
    MapaSkateparkUkloni(playerid);
    MapaVeronaFdUkloni(playerid);
    KoloUkloni(playerid);
    BrodUkloni(playerid);
    if (IsPlayerNPC(playerid)) return 1;
    gHudSavjetIma[playerid] = false;
    SetPlayerColor(playerid, 0xFFFFFFFF);
    new ljudi = 0;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (IsPlayerConnected(i) && !IsPlayerNPC(i)) ljudi++;
    if (ljudi > MAX_LJUDI)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Server je pun."));
        return KickTimer(playerid);
    }
    StetaConnect(playerid);
    SettingsConnect(playerid);
    PijacaConnect(playerid);
    gAccountId[playerid] = 0;
    gUlogiran[playerid] = false;
    DialogConnect(playerid);
    AdminConnect(playerid);
    JezikConnect(playerid);
    OrgConnect(playerid);
    StatsConnect(playerid);
    NovacConnect(playerid);
    OkladaConnect(playerid);
    PikadoConnect(playerid);
    AntiCheatConnect(playerid);
    SyncConnect(playerid);
    DrogaConnect(playerid);
    KuglanjeConnect(playerid);
    TdConnect(playerid);
    IgraObavijestConnect(playerid);
    ZvukConnect(playerid);
    MeniConnect(playerid);
    SavjetConnect(playerid);
    PokerConnect(playerid);
    InventarConnect(playerid);
    OruzjeConnect(playerid);
    TeritorijConnect(playerid);
    gLoginGreske[playerid] = 0;
    if (ProvjeriBan(playerid)) return 1;

    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof name);

    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT jezik FROM accounts WHERE name = '%q' LIMIT 1", name);
    new exists = DB_GetRowCount(res);
    if (exists && DB_GetFieldInt(res, 0) > 0 && DB_GetFieldInt(res, 0) < BROJ_JEZIKA) gJezik[playerid] = DB_GetFieldInt(res, 0);
    DB_FreeResultSet(res);

    if (exists) PrikaziLogin(playerid, "");
    else if (!ImeIspravno(name))
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ime mora da bude u formatu Ime_Prezime!"));
        return KickTimer(playerid);
    }
    else PrikaziRegistraciju(playerid, "");
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    PovratakSpremi(playerid);
    if (playerid == gIgracZadnji) do gIgracZadnji--; while (gIgracZadnji >= 0 && !IsPlayerConnected(gIgracZadnji));
    SpecDisconnect(playerid);
    RadioDisconnect(playerid);
    UnosDisconnect(playerid);
    ZvukDisconnect(playerid);
    SlucajDisconnect(playerid);
    gPrenosZamrz[playerid] = 0;
    if (IsPlayerNPC(playerid)) return 1;
    JezikDisconnect(playerid);
    HudDisconnect(playerid);
    if (gUlogiran[playerid]) StetaDisconnect(playerid);
    AdminOznakaDisconnect(playerid);
    BankaOnline(playerid, false);
    TaksiPlayerLeft(playerid);
    KurvaDisconnect(playerid);
    MaricaReset(playerid);
    PolicijaDisconnect(playerid, true);
    PljVrecaOdlazak(playerid);
    DrogaUcinakOdlazi(playerid);
    GepekDisconnect(playerid);
    VoziloDisconnect(playerid);
    SalonDisconnect(playerid);
    OruzarnicaDisconnect(playerid);
    TrgovinaDisconnect(playerid);
    NamjestajDisconnect(playerid);
    MdtDisconnect(playerid);
    OdjecaDisconnect(playerid);
    LoginDisconnect(playerid);
    TuningDisconnect(playerid);
    NovacDisconnect(playerid);
    UpitDisconnect(playerid);
    UtrkaDisconnect(playerid);
    FirmaDisconnect(playerid);
    StandDisconnect(playerid);
    FpsDisconnect(playerid);
    KaznaDisconnect(playerid);
    DostavaDisconnect(playerid);
    RibarKraj(playerid);
    SkladisteKraj(playerid);
    RepoKraj(playerid);
    VrtlarKraj(playerid);
    SmetlarKraj(playerid);
    ProvalaKraj(playerid);
    PrijevozKraj(playerid);
    RestoranDisconnect(playerid);
    KaficDisconnect(playerid);
    BilijarIgracOdlazi(playerid);
    KosOdlazi(playerid);
    PikadoOdlazi(playerid);
    DrogaOdlazi(playerid);
    KuglanjeOdlazi(playerid);
    PokerOdlazi(playerid);
    ArkZatvori(playerid);
    KazinoDisconnect(playerid);
    PcDisconnect(playerid);
    SahDisconnect(playerid);
    PcIgraDisconnect(playerid);
    ZlataraDisconnect(playerid);
    KucaDisconnect(playerid);
    MobitelDisconnect(playerid);
    SpremiSvoOruzje(playerid);
    StatsDisconnect(playerid);
    gUlogiran[playerid] = false;
    AdminDisconnect(playerid);
    return 1;
}

public OnPlayerRequestClass(playerid, classid)
{
    if (IsPlayerNPC(playerid)) return 1;
    TogglePlayerSpectating(playerid, true);
    if (gUlogiran[playerid]) SetTimerEx("ReturnPlayer", 100, false, "i", playerid);
    return 1;
}

public OnPlayerRequestSpawn(playerid)
{
    return 0;
}

forward ReturnPlayer(playerid);
public ReturnPlayer(playerid)
{
    if (gUlogiran[playerid]) TogglePlayerSpectating(playerid, false);
}

public OnPlayerSpawn(playerid)
{
    if (IsPlayerNPC(playerid)) return 1;
    ShowHud(playerid);
    ZvukSpawn(playerid);
    LoginSpawn(playerid);
    StetaSpawn(playerid);
    AntiCheatSpawn(playerid);
    SetPlayerSkillLevel(playerid, WEAPONSKILL_MICRO_UZI, SMG_VJESTINA);
    SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, SMG_VJESTINA);
    SetPlayerSkin(playerid, OdjecaSkinIgraca(playerid));
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    gPrenosCekaj[playerid] = true;
    SetPlayerPos(playerid, SPAWN_X, SPAWN_Y, SPAWN_Z);
    SetPlayerFacingAngle(playerid, SPAWN_A);
    SetCameraBehindPlayer(playerid);
    AnimPreload(playerid);
    OruzjeIkoneUcitaj(playerid);
    PolicijaSpawn(playerid);
    if (!GepekSpawn(playerid) && !RanjenBolnicaCeka(playerid)) SettingsSpawn(playerid);
    PovratakSpawn(playerid);
    KaznaSpawn(playerid);
    RanjenSpawn(playerid);
    OdjecaSpawn(playerid);
    ZlataraSpawn(playerid);
    VrijemeIgrac(playerid);
    RanjenBolnica(playerid);
    SpecSpawn(playerid);
    FpsSpawn(playerid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    if (IsPlayerNPC(playerid)) return 1;
    MobitelZatvori(playerid);
    TaksiPlayerLeft(playerid);
    KurvaDisconnect(playerid);
    MaricaReset(playerid);
    PolicijaDisconnect(playerid, false);
    if (!RanjenPadni(playerid)) OruzjeDeath(playerid);
    TeritorijDeath(playerid);
    RibarKraj(playerid);
    SkladisteKraj(playerid);
    RepoKraj(playerid);
    VrtlarKraj(playerid);
    SmetlarKraj(playerid);
    ProvalaKraj(playerid);
    PrijevozKraj(playerid);
    RestoranSmjenaKraj(playerid);
    return 1;
}

public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
    OruzjeStrelice(playerid);
    RadioOdmah(playerid);
    if (newstate == PLAYER_STATE_DRIVER && !RentVoziloPristup(playerid, GetPlayerVehicleID(playerid)))
    {
        RemovePlayerFromVehicle(playerid);
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo je iznajmio drugi igrac."));
        return 1;
    }
    if (newstate == PLAYER_STATE_DRIVER) VoziloVozacZapamti(playerid, GetPlayerVehicleID(playerid));
    KaznaStanje(playerid, newstate);
    TaksiStateChange(playerid, newstate, oldstate);
    PolicijaStateChange(playerid, newstate);
    MdtStateChange(playerid, oldstate);
    TuningStateChange(playerid, oldstate);
    MaricaEnter(playerid, newstate);
    SlucajStateChange(playerid, newstate);
    VoziloStateChange(playerid, newstate);
    RibarStateChange(playerid, newstate, oldstate);
    SkladisteStateChange(playerid, newstate);
    RepoStateChange(playerid, newstate);
    VrtlarStateChange(playerid, newstate);
    SmetlarStateChange(playerid, newstate);
    ProvalaStateChange(playerid, newstate);
    PrijevozStateChange(playerid, newstate);
    VlakStateChange(playerid, newstate);
    GarazaStateChange(playerid, newstate, oldstate);
    if (newstate == PLAYER_STATE_DRIVER) VoziloVozac(playerid);
    return 1;
}

public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (UnosKey(playerid, newkeys, oldkeys)) return 1;
    if (GepekAltIzlaz(playerid, newkeys, oldkeys)) return 1;
    if (MobitelPrednost(playerid, newkeys, oldkeys)) return 1;
    if (KaznaKey(playerid, newkeys, oldkeys)) return 1;
    if (KurvaOdgovorKey(playerid, newkeys, oldkeys)) return 1;
    if (UpitKey(playerid, newkeys, oldkeys)) return 1;
    if (MeniDlgKey(playerid, newkeys, oldkeys)) return 1;
    if (PredajaKey(playerid, newkeys, oldkeys)) return 1;
    if (ArkadaTipke(playerid, newkeys, oldkeys) || DrogaTipke(playerid, newkeys, oldkeys) || TuningKey(playerid, newkeys, oldkeys) || PrijevozMeniKey(playerid, newkeys, oldkeys) || AtcKey(playerid, newkeys, oldkeys) || MobitelKey(playerid, newkeys, oldkeys) || MdtKey(playerid, newkeys, oldkeys)) return 1;
    if (RestoranKey(playerid, newkeys, oldkeys) || RibarKey(playerid, newkeys, oldkeys) || RepoKey(playerid, newkeys, oldkeys) || VrtlarKey(playerid, newkeys, oldkeys) || PrijevozKey(playerid, newkeys, oldkeys) || PosaoIgraKey(playerid, newkeys, oldkeys)) return 1;
    if (KradjaKey(playerid, newkeys, oldkeys)) return 1;
    if (PdMeniKey(playerid, newkeys, oldkeys)) return 1;
    if (RadioKey(playerid, newkeys, oldkeys)) return 1;
    if (KapijaKey(playerid, newkeys, oldkeys)) return 1;
    if (PdAltKey(playerid, newkeys, oldkeys)) return 1;
    if (CigaretaKey(playerid, newkeys, oldkeys)) return 1;
    if (OruzjeHudKey(playerid, newkeys, oldkeys)) return 1;
    if (UtrkaKey(playerid, newkeys, oldkeys)) return 1;
    TaksiKey(playerid, newkeys, oldkeys);
    MaricaKey(playerid, newkeys, oldkeys);
    AnimKey(playerid, newkeys, oldkeys);
    VoziloKey(playerid, newkeys, oldkeys);
    KurvaPotrubiKey(playerid, newkeys, oldkeys);
    PolicijaKey(playerid, newkeys, oldkeys);
    PrikolicaAlt(playerid, newkeys, oldkeys);
    TuningNitroKey(playerid, newkeys, oldkeys);
    if (BilijarTipke(playerid, newkeys, oldkeys) || KosTipke(playerid, newkeys, oldkeys) || PikadoTipke(playerid, newkeys, oldkeys) || KuglanjeTipke(playerid, newkeys, oldkeys)) return 1;
    if ((newkeys & KEY_SECONDARY_ATTACK) && !(oldkeys & KEY_SECONDARY_ATTACK)) InterakcijaF(playerid);
    if ((newkeys & KEY_ACTION) && !(oldkeys & KEY_ACTION) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER) PijacaKey(playerid);
    if ((newkeys & KEY_YES) && !(oldkeys & KEY_YES)) Interakcija(playerid);
    if ((newkeys & KEY_WALK) && !(oldkeys & KEY_WALK) && !IsRanjen(playerid) && !PrRadioAlt(playerid) && !KosKey(playerid) && !BacenoPodigni(playerid) && !InterakcijaAlt(playerid) && !VoziloMeniAlt(playerid)) KosPodigni(playerid);
    if ((newkeys & KEY_FIRE) && !(oldkeys & KEY_FIRE) && IsPlayerInAnyVehicle(playerid)) VoziloMeniAlt(playerid);
    return 1;
}

// Interakcija je na ALT
static InterakcijaF(playerid)
{
    if (!gUlogiran[playerid] || PrikolicaUnutra(playerid)) return;
    if (GarazaKey(playerid)) return;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return;
    if (ProvalaF(playerid)) return;
    if (HqUlazIzlaz(playerid)) return;
    if (StanF(playerid)) return;
    if (ToranjF(playerid)) return;
    KucaKey(playerid);
}

static InterakcijaAlt(playerid)
{
    if (PikadoCilja(playerid) || KuglanjeCilja(playerid) || BilijarCilja(playerid)) return 1;
    return PolicijaAlt(playerid) || AutomatAlt(playerid) || VrtlarAlt(playerid) || SmetlarAlt(playerid) || PrijevozAlt(playerid) || RestoranAlt(playerid) || RacunaloKey(playerid) || StandMeni(playerid) || KurvaUlica(playerid) || TrgovinaKasa(playerid) || OruzarnicaKasa(playerid) || NamjestajKasa(playerid) || OdjecaKasa(playerid) || OpstinaSalter(playerid) || DilerKey(playerid) || KazinoKey(playerid) || BankaKasa(playerid) || ZlataraKasa(playerid) || KaficKasa(playerid) || BilijarKey(playerid) || PikadoKey(playerid) || KuglanjeKey(playerid) || PokerKey(playerid) || ArkadaKey(playerid) || PreprodavacKey(playerid) || DrogaKey(playerid) || KampKey(playerid) || SalonUlaz(playerid) || PijacaKey(playerid) || ProvalaAlt(playerid) || GepekAlt(playerid) || BankaPljackaAlt(playerid) || VrecaAlt(playerid) || ZlataraAlt(playerid) || LabAlt(playerid) || RibarAlt(playerid) || AtcAlt(playerid) || SkladisteAlt(playerid) || RepoAlt(playerid) || JamcevinaAlt(playerid);
}

static VoziloMeniAlt(playerid)
{
    if (!gUlogiran[playerid] || IsRanjen(playerid) || MobitelOtvoren(playerid) || MdtOtvoren(playerid) || MeniDlgAktivan(playerid)) return 0;
    if (IsPlayerInAnyVehicle(playerid) && GetPlayerWeapon(playerid) != WEAPON_FIST) return 0;
    return VoziloMeni(playerid);
}

static Interakcija(playerid)
{
    if (TuningUlaz(playerid)) return;
    if (!gUlogiran[playerid] || IsRanjen(playerid) || MobitelOtvoren(playerid) || MdtOtvoren(playerid)) return;
    PrikaziInventar(playerid);
}

public OnPlayerWeaponShot(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
    if (TaserPogodak(playerid, weaponid, hittype, hitid)) return 0;
    if (!OruzjePucanj(playerid, weaponid)) return 0;
    RanjenPogodak(playerid, hittype, hitid);
    HeliPucnjava(playerid, hittype);
    if (IsShootingBlocked(playerid))
    {
        StetaBlokiraj(playerid);
        return 0;
    }
    StetaVozilo(playerid, weaponid, hittype, hitid, fX, fY, fZ);
    return 1;
}

public OnPlayerUpdate(playerid)
{
    AfkUpdate(playerid);
    PdMeniUpdate(playerid);
    MeniDlgUpdate(playerid);
    OruzjeHudUpdate(playerid);
    SpecUpdate(playerid);
    IkoneUpdate(playerid);
    RanjenUpdate(playerid);
    MobitelUpdate(playerid);
    VoziloUpdate(playerid);
    TuningUpdate(playerid);
    PrijevozMeniUpdate(playerid);
    AtcUpdate(playerid);
    VrtlarUpdate(playerid);
    TrgovinaUpdate(playerid);
    BankaUpdate(playerid);
    ZlataraUpdate(playerid);
    TaksiPovratak(playerid);
    new WEAPON:w = GetPlayerWeapon(playerid);
    if (w != WEAPON_FIST && w != WEAPON:-1 && gUlogiran[playerid])
    {
        new sad = GetTickCount(), bool:puska = w >= WEAPON_COLT45 && w <= WEAPON_MINIGUN;
        if (sad - gOruzjeProvjera[playerid] >= ORUZJE_PROVJERA_MS)
        {
            gOruzjeProvjera[playerid] = sad;
            if (puska) gOruzjeBlok[playerid] = IsShootingBlocked(playerid);
        }
        if (puska && gOruzjeBlok[playerid]) SetPlayerArmedWeapon(playerid, WEAPON_FIST);
    }
    if (w != WEAPON_FIST && ImaLisice(playerid)) SetPlayerArmedWeapon(playerid, WEAPON_FIST);
    return 1;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    AfkAktivan(playerid);
    if (KaznaBlokira(playerid)) return 1;
    new cmd[32] = "cmd_", pos = 1, len = 4;
    while (cmdtext[pos] && cmdtext[pos] != ' ')
    {
        if (len >= sizeof cmd - 1)
            return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Komanda ne postoji, /help za spisak svih komandi"));
        cmd[len++] = tolower(cmdtext[pos++]);
    }
    cmd[len] = EOS;
    while (cmdtext[pos] == ' ') pos++;
    if (ArkadaIgra(playerid)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete koristiti komande dok igrate na automatu (ENTER - izlaz)."));
    if (len > 4 && funcidx(cmd) != -1 && CallLocalFunction(cmd, "is", playerid, cmdtext[pos])) return 1;
    return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Komanda ne postoji, /help za spisak svih komandi"));
}

static PomocPisi(out[], &len, const dio[])
{
    for (new i = 0; dio[i] && len < 4094; i++) out[len++] = dio[i];
    out[len] = EOS;
}

static PomocRed(out[], &len, const red[])
{
    new n = strlen(red), i = 0, dv = strfind(red, ":"), kom = strfind(red, "/"), bool:komanda = false;
    while (i < n && red[i] == ' ') i++;
    if (dv != -1 && (kom == -1 || dv < kom))
    {
        PomocPisi(out, len, "{8AB4F8}");
        for (; i <= dv && len < 4094; i++) out[len++] = red[i];
        PomocPisi(out, len, "{FFFFFF}");
    }
    for (; i < n && len < 4080; i++)
    {
        new c = red[i];
        if (c == '/' && (i == 0 || red[i - 1] == ' ' || red[i - 1] == '(' || red[i - 1] == ','))
        {
            PomocPisi(out, len, "{FFD54F}");
            komanda = true;
        }
        else if (komanda && (c == ' ' || c == ',' || c == ')'))
        {
            PomocPisi(out, len, "{FFFFFF}");
            komanda = false;
        }
        out[len++] = c;
    }
    out[len] = EOS;
    if (komanda) PomocPisi(out, len, "{FFFFFF}");
    PomocPisi(out, len, "\n");
}

static PomocKat(out[], &len, playerid, const kategorija[], const komande[])
{
    new red[256];
    format(red, sizeof red, "  %s: %s", T(playerid, kategorija), komande);
    PomocRed(out, len, red);
}

CMD:help(playerid, params[])
{
    new tekst[4096], len = 0, tip = gOrg[playerid] ? GetOrgTip(gOrg[playerid]) : -1;
    PomocKat(tekst, len, playerid, "Chat", "/me, /do, /try, /setme, /showme, /w, /s, /ooc, /t, /wt, /st, /pitaj, /report");
    PomocKat(tekst, len, playerid, "Animacije", "/anim, /sit, /lay, /wave, /hug, /kiss, /handshake, /smoke");
    PomocKat(tekst, len, playerid, "Igrac", "/stats, /settings, /kontrole, /fps, /inv, /spremi, /plati, /frisk, /odustani, /phone, /namjestinaocale, /namjestisat, /admini");
    PomocKat(tekst, len, playerid, "Vozilo", "/motor, /svjetla, /prozor, /pojas, /zakljucaj, /prometna, /trunk, /trunkout, /hood, /zakaci, /tankaj, /ukradi, /parkiraj, /rent, /unrent");
    PomocKat(tekst, len, playerid, "Imovina", "/kuca, /firma, /sef");
    PomocKat(tekst, len, playerid, "Ostalo", "/diler, /kurva, /oklada, /racunalo");
    if (PosaoIgraca(playerid) != POSAO_NEMA) PomocKat(tekst, len, playerid, "Posao", "/posao, /otkaz");
    if (gOrg[playerid]) PomocKat(tekst, len, playerid, "Organizacija", "/org, /f, /r, /ulaz");
    if (tip >= ORG_LEGALNA) PomocKat(tekst, len, playerid, "Radio", "/d");
    if (tip == ORG_LSPD || tip == ORG_MEDICINSKA || tip == ORG_VATROGASCI || tip == ORG_TAKSI || tip == ORG_MEHANICAR) PomocKat(tekst, len, playerid, "Sluzba", "/duty");
    if (tip == ORG_VATROGASCI) PomocKat(tekst, len, playerid, "Vatrogasci", "/heal, /aparat");
    if (tip == ORG_LSPD)
    {
        PomocKat(tekst, len, playerid, "LSPD", "/wanted, /unwanted, /cuff, /uncuff, /drag, /detain, /dragout, /taser, /oprema, /stop, /arrest, /m");
        PomocKat(tekst, len, playerid, "LSPD", "/kazna, /provjeripojas, /frisktrunk, /zaplijeni, /mdt");
        if (gOrgPerms[playerid] & PERM_LEADER) PomocKat(tekst, len, playerid, "Lider LSPD", "/lockerlog");
    }
    if (gAdmin[playerid]) PomocKat(tekst, len, playerid, "Admin", "/ahelp");
    return PrikaziDialog(playerid, DLG_NONE, DIALOG_STYLE_MSGBOX, T(playerid, "Komande:"), tekst, T(playerid, "Zatvori"));
}

CMD:kontrole(playerid, params[])
{
    new tekst[4096], len = 0;
    PomocRed(tekst, len, T(playerid, "Interakcija:"));
    PomocRed(tekst, len, T(playerid, "  Pjeske: F ili ENTER - ulaz, izlaz i vrata, ALT - interakcija (posao, kasa, podigni, prtljaznik), Y - inventar"));
    PomocRed(tekst, len, T(playerid, "  U vozilu: ENTER ili F - izlaz iz vozila, ALT - opcije vozila, Y - inventar"));
    PomocRed(tekst, len, T(playerid, "Vozilo (vozac):"));
    PomocRed(tekst, len, T(playerid, "  U vozilu: 2 - upali ili ugasi motor, H - truba, ALT - nitro, NUM2 ili NUM8 - radio stanica, CTRL - prodaja na pijaci"));
    PomocRed(tekst, len, T(playerid, "Oruzje:"));
    PomocRed(tekst, len, T(playerid, "  Pjeske: H - izvadi ili spremi oruzje, NUM4 ili NUM6 - odabir oruzja"));
    PomocRed(tekst, len, T(playerid, "  U vozilu: NUM4 ili NUM6 - odabir oruzja"));
    PomocRed(tekst, len, T(playerid, "Mobitel (ima prednost dok je otvoren):"));
    PomocRed(tekst, len, T(playerid, "  Pjeske: strelice ili NUM8 i NUM2 - kretanje, desna strelica, NUM6 ili ENTER - odaberi, lijeva strelica, NUM4 ili ALT - natrag"));
    PomocRed(tekst, len, T(playerid, "  U vozilu: NUM8 i NUM2 - kretanje, NUM6 - odaberi, NUM4 ili ALT - natrag"));
    PomocRed(tekst, len, T(playerid, "  Pozivi: Y - odgovori, N - prekini poziv ili zatvori obavijest, /phone - otvori ili zatvori"));
    PomocRed(tekst, len, T(playerid, "Ostalo:"));
    PomocRed(tekst, len, T(playerid, "  Pjeske: SPACE - prekini animaciju, LMB - povuci dim cigarete"));
    PomocRed(tekst, len, T(playerid, "  Chat: T - pisi u chat"));
    return PrikaziDialog(playerid, DLG_NONE, DIALOG_STYLE_MSGBOX, T(playerid, "Kontrole"), tekst, T(playerid, "Zatvori"));
}

CMD:controls(playerid, params[]) return cmd_kontrole(playerid, params);

CMD:ahelp(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, 1)) return 1;
    new tekst[4096], len = 0, naslov[96];
    format(naslov, sizeof naslov, T(playerid, "Admin komande (razina %d - %s):"), gAdmin[playerid], gRankName[gAdmin[playerid]]);
    PomocRed(tekst, len, T(playerid, "  /a [poruka] - admin chat"));
    PomocRed(tekst, len, T(playerid, "  /goto [id/ime] - teleport do igraca"));
    PomocRed(tekst, len, T(playerid, "  /gotomark - teleport do oznake na karti"));
    PomocRed(tekst, len, T(playerid, "  /jetpack - ukljuci ili iskljuci jetpack"));
    PomocRed(tekst, len, T(playerid, "  /afix - popravi vozilo u kojem se nalazis"));
    PomocRed(tekst, len, T(playerid, "  /veh [ime vozila] - stvori vozilo"));
    PomocRed(tekst, len, T(playerid, "  /wound [id/ime] - odmah rani igraca"));
    PomocRed(tekst, len, T(playerid, "  /unjail [id/ime] - pusti iz zatvora, /unwanted [id/ime] - skini potjernicu"));
    PomocRed(tekst, len, T(playerid, "  /dozvola [id/ime] - daj ili oduzmi vozacku dozvolu"));
    PomocRed(tekst, len, T(playerid, "  /pm [id/ime] [poruka] - privatna poruka igracu"));
    PomocRed(tekst, len, T(playerid, "  /apanel - igraci, vozila, organizacije, teritoriji, administracija"));
    PomocRed(tekst, len, T(playerid, "  /freeze [id/ime], /unfreeze [id/ime] - zamrzni ili odmrzni igraca"));
    PomocRed(tekst, len, T(playerid, "  Banke: /pljacka (postavke pljacke). Kapije: /kapija, /kapijaorg, /kapijabrisi"));
    if (gAdmin[playerid] >= ALVL_MANAGE)
    {
        PomocRed(tekst, len, T(playerid, "  /time [0-23] - sat, /weather [0-22] - vrijeme na serveru"));
    }
    PomocRed(tekst, len, T(playerid, "  /kazni [id/ime] [1 plivanje / 2 metenje] [kolicina] [razlog], /oslobodi [id/ime]"));
    PomocRed(tekst, len, T(playerid, "  /kick, /ban, /unban, /dajnovac, /dajpredmet, /dajoruzje, /obrisivozilo, /premium, /postavibroj"));
    PomocRed(tekst, len, T(playerid, "  RCON konzola: setadmin [ime] [razina], nazivranka [razina] [naziv], rankovi, unban [ime]"));
    return PrikaziDialog(playerid, DLG_NONE, DIALOG_STYLE_MSGBOX, naslov, tekst, T(playerid, "Zatvori"));
}

CMD:pay(playerid, params[]) return cmd_plati(playerid, params);
CMD:holster(playerid, params[]) return cmd_spremi(playerid, params);
CMD:dealer(playerid, params[]) return cmd_diler(playerid, params);
CMD:admins(playerid, params[]) return cmd_admini(playerid, params);
CMD:inventory(playerid, params[]) return cmd_inventar(playerid, params);

enum E_ANIMACIJA { aIme[20], aLib[12], aNaziv[20], bool:aPetlja, bool:aDrzi }

static const gAnimacije[][E_ANIMACIJA] = {
    { "Ruke gore", "ROB_BANK", "SHP_HandsUp_Scr", false, true },
    { "Sjedenje", "PED", "SEAT_idle", true, false },
    { "Lezanje", "BEACH", "bather", true, false },
    { "Pusenje", "SMOKING", "M_smklean_loop", true, false },
    { "Naslanjanje", "GANGS", "leanIDLE", true, false },
    { "Pijenje", "BAR", "dnk_stndM_loop", true, false },
    { "Ples 1", "DANCING", "DAN_Down_A", true, false },
    { "Ples 2", "DANCING", "DAN_Left_A", true, false },
    { "Ples 3", "DANCING", "DAN_Loop_A", true, false },
    { "Mahanje", "ON_LOOKERS", "wave_loop", true, false },
    { "Klecanje", "CAMERA", "camcrch_idleloop", true, false },
    { "Cucanje", "BOMBER", "BOM_Plant_Loop", true, false },
    { "Razgovor", "PED", "IDLE_CHAT", true, false },
    { "Razmisljanje", "COP_AMBIENT", "Coplook_think", true, false },
    { "Povracanje", "FOOD", "EAT_Vomit_P", false, false }
};

static const gAnimLib[][] = { "KISSING", "ROB_BANK", "BEACH", "SMOKING", "GANGS", "BAR", "DANCING", "ON_LOOKERS", "CAMERA", "BOMBER", "COP_AMBIENT", "FOOD", "SHOP", "BSKTBALL", "BD_FIRE", "GRENADE", "KNIFE", "POOL", "CARRY", "COLT45", "SILENCED", "POLICE", "INT_SHOP", "INT_HOUSE", "FIGHT_D" };
static bool:gAnimAktivna[MAX_PLAYERS];

AnimPreload(playerid)
{
    gAnimAktivna[playerid] = false;
    ApplyAnimation(playerid, "DEALER", "null", 4.1, false, false, false, false, 0);
    ApplyAnimation(playerid, "BLOWJOBZ", "null", 4.1, false, false, false, false, 0);
    ApplyAnimation(playerid, "CRACK", "null", 4.1, false, false, false, false, 0);
    ApplyAnimation(playerid, "PED", "null", 4.1, false, false, false, false, 0);
    ApplyAnimation(playerid, "VENDING", "null", 4.1, false, false, false, false, 0);
    ApplyAnimation(playerid, "CAR", "null", 4.1, false, false, false, false, 0);
    ApplyAnimation(playerid, "HAIRCUTS", "null", 4.1, false, false, false, false, 0);
    for (new i = 0; i < sizeof gAnimLib; i++) ApplyAnimation(playerid, gAnimLib[i], "null", 4.1, false, false, false, false, 0);
}

static AnimStop(playerid)
{
    if (!gAnimAktivna[playerid]) return;
    gAnimAktivna[playerid] = false;
    ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, false, false, false, false, 0, SYNC_ALL);
}

RukeGore(playerid)
{
    return AnimPusti(playerid, 0);
}

static AnimSavjet(playerid)
{
    gAnimAktivna[playerid] = true;
    Savjet(playerid, T(playerid, "~y~SPACE ~w~prekini animaciju"), 4000);
}

static AnimPusti(playerid, i)
{
    if (!gUlogiran[playerid] || IsRanjen(playerid) || ImaLisice(playerid)) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjeske."));
    if (i < 0)
    {
        AnimStop(playerid);
        return 1;
    }
    AnimSavjet(playerid);
    ApplyAnimation(playerid, gAnimacije[i][aLib], gAnimacije[i][aNaziv], 4.1, gAnimacije[i][aPetlja], false, false, gAnimacije[i][aDrzi], 0, SYNC_ALL);
    return 1;
}

AnimKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if ((newkeys & KEY_SPRINT) && !(oldkeys & KEY_SPRINT)) AnimStop(playerid);
}

CMD:anim(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjeske."));
    if (params[0])
    {
        new n = strval(params);
        if (!ProvjeriBroj(params) || n > sizeof gAnimacije) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Koristenje: /anim [0-%d]"), sizeof gAnimacije);
        return AnimPusti(playerid, n - 1);
    }
    new list[640], row[32], len = 0;
    DodajStupac(list, len, T(playerid, "{8AB4F8}Prekini animaciju"));
    for (new i = 0; i < sizeof gAnimacije; i++)
    {
        format(row, sizeof row, "%d. %s", i + 1, T(playerid, gAnimacije[i][aIme]));
        DodajStupac(list, len, row);
    }
    return PrikaziDialog(playerid, DLG_ANIM, DIALOG_STYLE_LIST, T(playerid, "Animacije"), list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
}

DLG:anim(playerid, response, listitem)
{
    if (response && listitem >= 0 && listitem <= sizeof gAnimacije) AnimPusti(playerid, listitem - 1);
    return 1;
}

CMD:animation(playerid, params[]) return cmd_anim(playerid, params);
CMD:sit(playerid, params[]) return AnimPusti(playerid, 1);
CMD:lay(playerid, params[]) return AnimPusti(playerid, 2);
CMD:wave(playerid, params[]) return AnimPusti(playerid, 9);

#define PAR_DOMET           2.0
#define PAR_PRIHVAT_DOMET   3.0

enum { PAR_ZAGRLJAJ, PAR_RUKOVANJE, PAR_POLJUBAC }
static const gParPitanje[][] = { "%s vas zeli zagrliti.", "%s se zeli rukovati s vama.", "%s vas zeli poljubiti." };
static const gParMe[][] = { "* %s grli %s.", "* %s se rukuje s %s.", "* %s ljubi %s." };
static const gParAnim[][4][] = { { "KISSING", "Playa_Kiss_01", "KISSING", "Grlfrd_Kiss_01" }, { "GANGS", "hndshkfa", "GANGS", "hndshkfa" }, { "KISSING", "Playa_Kiss_02", "KISSING", "Grlfrd_Kiss_02" } };
static const Float:gParRazmak[] = { 0.8, 1.0, 0.8 };

static bool:ParSlobodan(playerid)
{
    return gUlogiran[playerid] && !IsRanjen(playerid) && !ImaLisice(playerid) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT;
}

static bool:ParBlizu(a, b, Float:domet)
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(b, x, y, z);
    return GetPlayerVirtualWorld(a) == GetPlayerVirtualWorld(b) && GetPlayerInterior(a) == GetPlayerInterior(b) && IsPlayerInRangeOfPoint(a, domet, x, y, z);
}

static ParZahtjev(playerid, const params[], tip)
{
    if (!gUlogiran[playerid]) return 1;
    if (!ParSlobodan(playerid)) return ObavijestGreska(playerid, T(playerid, "Morate biti pjeske."));
    new idx = 0, p1[32];
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [id/ime]"));
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || target == playerid || !gUlogiran[target]) return ObavijestGreska(playerid, T(playerid, "Igrac nije pronaden."));
    if (!ParBlizu(playerid, target, PAR_DOMET)) return ObavijestGreska(playerid, T(playerid, "Igrac nije blizu vas."));
    new info[96];
    format(info, sizeof info, T(target, gParPitanje[tip]), GetRPIme(playerid));
    UpitDaNe(target, UPIT_PAR, playerid, gAccountId[playerid] * 4 + tip, T(target, "Interakcija"), info);
    return ObavijestInfo(playerid, T(playerid, "Interakcija"), T(playerid, "Zahtjev je poslan."));
}

ParUpit(playerid, meta, opcija, bool:da)
{
    new tip = opcija % 4;
    if (meta < 0 || meta >= MAX_PLAYERS || !IsPlayerConnected(meta) || gAccountId[meta] != opcija / 4) return;
    if (!da)
    {
        new poruka[96];
        format(poruka, sizeof poruka, T(meta, "%s je odbio vas zahtjev."), GetRPIme(playerid));
        ObavijestGreska(meta, poruka);
        return;
    }
    if (!ParSlobodan(playerid) || !ParSlobodan(meta) || !ParBlizu(playerid, meta, PAR_PRIHVAT_DOMET))
    {
        ObavijestGreska(playerid, T(playerid, "Igrac nije blizu vas."));
        return;
    }
    new Float:x, Float:y, Float:z, Float:a, Float:d = gParRazmak[tip], ime[MAX_PLAYER_NAME + 1];
    GetPlayerPos(meta, x, y, z);
    GetPlayerFacingAngle(meta, a);
    SetPlayerPos(playerid, x - floatsin(a, degrees) * d, y + floatcos(a, degrees) * d, z);
    SetPlayerFacingAngle(playerid, a + 180.0);
    ApplyAnimation(meta, gParAnim[tip][0], gParAnim[tip][1], 4.1, false, false, false, false, 0, SYNC_ALL);
    ApplyAnimation(playerid, gParAnim[tip][2], gParAnim[tip][3], 4.1, false, false, false, false, 0, SYNC_ALL);
    AnimSavjet(meta);
    AnimSavjet(playerid);
    strcopy(ime, GetRPIme(playerid));
    PosaljiBlizu(meta, CHAT_RANGE, COLOR_ME, gParMe[tip], GetRPIme(meta), ime, 1);
}

CMD:hug(playerid, params[]) return ParZahtjev(playerid, params, PAR_ZAGRLJAJ);
CMD:handshake(playerid, params[]) return ParZahtjev(playerid, params, PAR_RUKOVANJE);
CMD:kiss(playerid, params[]) return ParZahtjev(playerid, params, PAR_POLJUBAC);
