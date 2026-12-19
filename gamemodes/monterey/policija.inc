#define KAZNA_MAX           1000
#define PD_BLIZU            4.0
#define PD_STOP_DOMET       30.0
#define PD_STOP_SIRINA      6.0
#define WANTED_MAX          6
#define PREKRSAJ_PROZOR_MS  60000
#define PREKRSAJ_ISTI_MS    2000
#define VUCA_RAZMAK         1.0
#define VUCA_MS             250
#define VUCA_HOD            1.2
#define LISICE_PAD_MS       2500
#define PD_VOZILO_DOMET     5.0
#define VUCA_TELEPORT       10.0
#define VUCA_TRCI           3.0
#define PRITVOR_MS          200
#define IZVLACI_MS          700
#define IZVLACI_ZATVORI_MS  2500
#define NISAN_MS            500
#define NISAN_PONOVNO_MS    15000
#define PREDAJA_MS          10000
#define PRITVOR_VRATA       1.0
#define PRITVOR_MAX_MS      10000
#define PRITVOR_ZATVORI_MS  1500
#define PRITVOR_ULAZ_MS     1000
#define PRITVOR_CEKAJ_MS    30000
#define PRITVOR_PROSTOR     0.9
#define IZVLACI_CEKAJ       100
#define TASER_DOMET         15.0
#define TASER_MS            7000
#define TASER_METAK         1
#define TASER_NAPUNI_MS     150
#define LSPD_INT            6
#define DUTY_POS            1393.2286, -42.4317, 1000.9260
#define LOCKER_POS          1386.1423, -42.7723, 1000.9260
#define ZATVOR_POS          279.6776, -223.3173, 1.5816
#define ZATVOR_A            185.4716
#define ZATVOR_INT          0
#define ZATVOR_DOMET        3.0
#define ZATVOR_ZGRADA_INT   27
#define ZATVOR_ZGRADA_POS   166.1066, -199.4635, -68.3932
#define ZATVOR_ZGRADA_A     90.3151
#define ZATVOR_ZGRADA_DOMET 2.0
#define ZATVOR_Z            -68.3932
#define ZATVOR_VRATA_Z      -68.193168
#define ZATVOR_STAKLO       163.942428, -199.831115, -69.833175
#define ZATVOR_STAKLO_DOLJE 3.0
#define ZATVOR_STAKLO_S     1.5
#define ZATVOR_STAKLO_MS    8000
#define ZATVOR_LOZINKA_MS   5000
#define ZATVOR_TIPKOVNICA   1.5
#define ZATVOR_NPC_SKIN     280
#define ZATVOR_NPC_DOMET    4.0
#define ZATVOR_PRETRES_MS   4000
#define ZATVOR_PUT_MAX      48
#define ZATVOR_TRAG         128
#define ZATVOR_MAX_MIN      60
#define WANTED_PAD_S        900
#define ZATVOR_MIN_PO_ZVJEZDICI 6
#define ZATVOR_GLOBA_PO_ZVJEZDICI 150
#define BIJEG_DODATNO_MIN   10
#define LOCATE_LS_MS        5000
#define LOCATE_VAN_MS       10000
#define LOCATE_IKONA        99
#define TRAG_MOBITEL_S      900
#define TRAG_POLICIJA_DOMET 60.0
#define JAMCEVINA_MAX       8
#define JAMCEVINA_DOMET     2.5
#define JAMCEVINA_SKIN      141
#define DOZVOLA_CIJENA      2500
#define DOZVOLA_SATI        4
#define UHICENJE_NAGRADA    250
#define PAPUCA_KAZNA        500
#define PAPUCA_MAX          10
#define PAPUCA_ORMAR        5
#define PAPUCA_DOMET        1.3
#define PAPUCA_MS           3000
#define PAPUCA_BOJA         0xFFFFCC00
#define PAPUCA_ODMAK        0.17
#define PAPUCA_NPC_ODMAK    0.8
#define ZAPLJENA_POPIS      16
#define JAMCEVINA_POPIS     50
#define JAMCEVINA_PO_ZVJEZDICI 2000
#define JAMCEVINA_PO_MINUTI 100
#define PD_MENI_DOMET       50.0
#define PD_MENI_MS          15000
#define PD_DISPECER_JAVI_MS 1500
#define PD_DISPECER_MS      6000
#define PD_RADIO_WANTED     2
#define PD_RADIO_BOJA       0x8DA9C4FF
#define MEGAFON_DOMET       60.0
#define MEGAFON_VOZILO      4.0
#define MEGAFON_BOJA        0xFF5A4AFF
#define MEGAFON_ZVUK_MS     8000
#define TASER_PUNJENJE_MS   3000
#define PD_BOJA             0x1E5AA8E6
#define PD_BLJESAK_MS       250
#define PD_BLJESAK_PUTA     8
#define PD_ZLOCIN_TABLICE   15
#define PD_ZLOCIN_WANTED    18
#define PD_PRESVLACI_MS     700
#define PD_SKIN_POLICAJAC   280
#define PD_SKIN_SERIF       283

forward bool:VoziloRegistrirano(v);
forward bool:IgraObavijestVidljiva(playerid);

static bool:gOnDuty[MAX_PLAYERS], gWanted[MAX_PLAYERS], gJailTime[MAX_PLAYERS], gJailZvjezdice[MAX_PLAYERS];
static bool:gCuffed[MAX_PLAYERS], bool:gTased[MAX_PLAYERS], bool:gTaser[MAX_PLAYERS];
static gDragBy[MAX_PLAYERS], gDragging[MAX_PLAYERS], gDragCount, gDragHoda[MAX_PLAYERS], gDragNakon[MAX_PLAYERS], bool:gPritvoren[MAX_PLAYERS];
static gLockerUzeo[MAX_PLAYERS];
static gNisanObavijest[MAX_PLAYERS], gPredajaDo[MAX_PLAYERS], gIzvlaci[MAX_PLAYERS];
static gTaserZadnji[MAX_PLAYERS], gTaserPoruka[MAX_PLAYERS], gMegafonZvuk[MAX_PLAYERS];
static gPritvorMakni[MAX_PLAYERS], gPritvorV[MAX_PLAYERS], gPritvorSjedalo[MAX_PLAYERS], gPritvorTimer[MAX_PLAYERS], gPritvorPocetak[MAX_PLAYERS], bool:gPritvorHoda[MAX_PLAYERS];
static gTragOd[MAX_PLAYERS], gTragVrijeme[MAX_PLAYERS], Float:gTrag[MAX_PLAYERS][3], Float:gVani[MAX_PLAYERS][3], bool:gImaVani[MAX_PLAYERS];
static gWantedSat[MAX_PLAYERS], gLocate[MAX_PLAYERS], gLocateRacun[MAX_PLAYERS], gLocateGen[MAX_PLAYERS];
static gPdMeni[MAX_PLAYERS], gPdMeniOdabir[MAX_PLAYERS], gPdMeniToken[MAX_PLAYERS], gPdMeniStrelica[MAX_PLAYERS];
static gPdPoziv[MAX_PLAYERS], gPdPozivVozilo[MAX_PLAYERS], gPdPozivModel[MAX_PLAYERS], gPdPozivMeta[MAX_PLAYERS], gPdPozivRacun[MAX_PLAYERS], gPdPozivGen[MAX_PLAYERS], gPdPozivTablica[MAX_PLAYERS][12];

enum { PD_MENI_TABLICE, PD_MENI_STOP, PD_MENI_WANTED, PD_MENI_BROJ }
enum { PD_POZIV_NEMA, PD_POZIV_TABLICE, PD_POZIV_WANTED }
static gPdSkin[MAX_PLAYERS], gPdPresvlaci[MAX_PLAYERS], gZapljenaPopis[MAX_PLAYERS][ZAPLJENA_POPIS];
static gPapucaObj[MAX_VEHICLES][3], bool:gPapucaUklanja[MAX_VEHICLES], gPapucaRadi[MAX_PLAYERS];
forward bool:DozvolaOruzje(t);
forward bool:SefNovacDodaj(org, n);
static const gPdSkinovi[] = { PD_SKIN_POLICAJAC, 300, 306, 284, 285, PD_SKIN_SERIF };
static const gPdSkinIme[sizeof gPdSkinovi][] = { "Uniforma: policajac", "Uniforma: policajac (bez opreme)", "Uniforma: policajka", "Uniforma: motorist", "Uniforma: SWAT", "Uniforma: serif" };
static const gPdMeniOpcija[PD_MENI_BROJ][] = { "Provjeri tablice", "Zaustavi vozilo", "Izdaj potjernicu (razina %d)" };

enum { ORMAR_PREDMET, ORMAR_METCI, ORMAR_LIMIT }
enum { ZAPIS_POTJERNICA, ZAPIS_UHICENJE }
static const gLocker[][3] = { { ITEM_PENDREK, 0, 12 }, { ITEM_DEAGLE, 35, 10 }, { ITEM_SACMARICA, 30, 6 }, { ITEM_MP5, 120, 4 }, { ITEM_M4, 150, 3 }, { ITEM_PAPUCA, 0, PAPUCA_MAX } };
static gLockerVani[sizeof gLocker];
enum E_JAMCEVINA { jmDb, Float:jmX, Float:jmY, Float:jmZ, jmInt, jmSvijet, jmAktor, jmTekst }
static gJam[JAMCEVINA_MAX][E_JAMCEVINA], gJamPopis[MAX_PLAYERS][JAMCEVINA_POPIS], gJamRacun[MAX_PLAYERS][JAMCEVINA_POPIS], gJamCijena[MAX_PLAYERS][JAMCEVINA_POPIS], gJamBroj[MAX_PLAYERS];
enum { ZE_NISTA, ZE_PRILAZI, ZE_PRETRES, ZE_VODI, ZE_ULAZI, ZE_VRACA }
static gZatvorCelija[MAX_PLAYERS] = { -1, ... }, gZatvorLozinka[MAX_PLAYERS], gZatvorVrata[sizeof gZatvorCelije] = { -1, ... };
static gZatvorStaklo, Float:gZatvorStakloPoz[6], bool:gZatvorStakloDolje, gZatvorStakloToken;
static gZatvorNpc = INVALID_LIK, gZatvorNpcTekst, Float:gZatvorNpcPoz[4];
static gZeStanje, gZeMeta, gZeRacun, gZePolicajac, gZePolicajacRacun, gZeCelija, gZeTik, gZeHod, bool:gZeUlaz, Float:gZeTrag[ZATVOR_TRAG][2], gZeTragBroj, Float:gZeZadnji[2];
static const Float:gZatvorTipkovnice[][2] = { { 164.04, -196.05 }, { 164.04, -197.89 }, { 164.04, -199.52 }, { 164.04, -201.34 }, { 164.04, -203.04 } };

InitPolicija()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS locker_log (\
        id INTEGER PRIMARY KEY AUTOINCREMENT, org INTEGER NOT NULL, vrijeme INTEGER NOT NULL, ime TEXT NOT NULL, item INTEGER NOT NULL, kolicina INTEGER NOT NULL, uzeo INTEGER NOT NULL)"));
    AddPdIcon("Duznost\nALT ili /duty", DUTY_POS, LSPD_INT);
    AddPdIcon("Oprema\nALT ili /oprema", LOCKER_POS, LSPD_INT);
    Pickup_Stvori(HQ_PICKUP, 1, ZATVOR_POS, 0, 0);
    InterakcijaOznaka(OznakaStvori("Istrazni zatvor", COLOR_ORG, 279.6776, -223.3173, 2.08, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0), ZATVOR_ZGRADA_DOMET, SAVJET_ULAZ);
    InterakcijaOznaka(OznakaStvori("Izlaz", COLOR_ORG, 166.1066, -199.4635, -67.9, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, ZATVOR_ZGRADA_INT), ZATVOR_ZGRADA_DOMET, SAVJET_IZLAZ);
    ZatvorInit();
    SetTimer("DragTick", VUCA_MS, true);
    SetTimer("NisanTick", NISAN_MS, true);
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT 1 FROM pragma_table_info('accounts') WHERE name = 'zatvor_zvjezdice'");
    new bool:ima = DB_GetRowCount(res) > 0;
    DB_FreeResultSet(res);
    if (!ima) DB_FreeResultSet(DB_ExecuteQuery(gDB, "ALTER TABLE accounts ADD COLUMN zatvor_zvjezdice INTEGER NOT NULL DEFAULT 1"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS bail_points (id INTEGER PRIMARY KEY AUTOINCREMENT, x REAL NOT NULL, y REAL NOT NULL, z REAL NOT NULL, interior INTEGER NOT NULL, world INTEGER NOT NULL)"));
    res = DB_ExecuteQuery(gDB, "SELECT 1 FROM pragma_table_info('bail_points') WHERE name = 'a'");
    ima = DB_GetRowCount(res) > 0;
    DB_FreeResultSet(res);
    if (!ima) DB_FreeResultSet(DB_ExecuteQuery(gDB, "ALTER TABLE bail_points ADD COLUMN a REAL NOT NULL DEFAULT 0"));
    res = DB_ExecuteQuery(gDB, "SELECT id, x, y, z, interior, world, a FROM bail_points ORDER BY id LIMIT %d", JAMCEVINA_MAX);
    for (new i = 0, n = DB_GetRowCount(res); i < n; i++, DB_SelectNextRow(res))
        JamcevinaStvori(i, DB_GetFieldInt(res, 0), DB_GetFieldFloat(res, 1), DB_GetFieldFloat(res, 2), DB_GetFieldFloat(res, 3), DB_GetFieldInt(res, 4), DB_GetFieldInt(res, 5), DB_GetFieldFloat(res, 6));
    DB_FreeResultSet(res);
}

static JamcevinaStvori(j, db, Float:x, Float:y, Float:z, unutra, svijet, Float:a)
{
    gJam[j][jmDb] = db;
    gJam[j][jmX] = x;
    gJam[j][jmY] = y;
    gJam[j][jmZ] = z;
    gJam[j][jmInt] = unutra;
    gJam[j][jmSvijet] = svijet;
    gJam[j][jmAktor] = CreateActor(JAMCEVINA_SKIN, x, y, z, a);
    SetActorVirtualWorld(gJam[j][jmAktor], svijet);
    SetActorInvulnerable(gJam[j][jmAktor], true);
    gJam[j][jmTekst] = OznakaStvori("Jamcevina", COLOR_ORG, x, y, z + 1.2, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, svijet, unutra);
    InterakcijaOznaka(gJam[j][jmTekst], JAMCEVINA_DOMET);
}

static JamcevinaBlizu(playerid)
{
    for (new j = 0; j < JAMCEVINA_MAX; j++)
        if (gJam[j][jmDb] && GetPlayerInterior(playerid) == gJam[j][jmInt] && GetPlayerVirtualWorld(playerid) == gJam[j][jmSvijet] && IsPlayerInRangeOfPoint(playerid, JAMCEVINA_DOMET, gJam[j][jmX], gJam[j][jmY], gJam[j][jmZ])) return j;
    return -1;
}

static JamcevinaCijena(i)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT IFNULL(SUM(CAST(reason AS INTEGER)), 0) FROM police_records WHERE account = %d AND type = %d AND id < (SELECT IFNULL(MAX(id), 0) FROM police_records WHERE account = %d AND type = %d)", gAccountId[i], ZAPIS_UHICENJE, gAccountId[i], ZAPIS_UHICENJE);
    new prije = DB_GetFieldInt(res, 0);
    DB_FreeResultSet(res);
    return gJailZvjezdice[i] * JAMCEVINA_PO_ZVJEZDICI + prije * JAMCEVINA_PO_MINUTI;
}

bool:PdSalterBlizu(playerid)
{
    return gUlogiran[playerid] && !gJailTime[playerid] && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && JamcevinaBlizu(playerid) != -1;
}

bool:JamcevinaAlt(playerid)
{
    if (!PdSalterBlizu(playerid) || IsRanjen(playerid) || ImaLisice(playerid)) return false;
    PdSalterMeni(playerid);
    return true;
}

static PdSalterKaze(playerid, const poruka[])
{
    new j = JamcevinaBlizu(playerid);
    if (j != -1) ApplyActorAnimation(gJam[j][jmAktor], "PED", "IDLE_chat", 4.1, false, false, false, false, 2500);
    SendClientMessage(playerid, COLOR_CHAT, T(playerid, "%s kaze: %s"), T(playerid, "Sluzbenik"), poruka);
    return 1;
}

static PdZaplijenjena(playerid)
{
    new vozila[ZAPLJENA_POPIS], n = VlasnistvaIgraca(playerid, vozila), k = 0;
    for (new i = 0; i < n; i++) if (VlasnikPapuca(vozila[i]) && !gPapucaUklanja[vozila[i]]) gZapljenaPopis[playerid][k++] = vozila[i];
    if (!gOrg[playerid] || !(gOrgPerms[playerid] & PERM_LEADER)) return k;
    for (new i = 0; i < gVozilaCount && k < ZAPLJENA_POPIS; i++)
    {
        new u = gVozila[i];
        if (gOrgVehOrg[u] == gOrg[playerid] && OrgVoziloPapuca(u) && !gPapucaUklanja[u]) gZapljenaPopis[playerid][k++] = u;
    }
    return k;
}

PdSalterMeni(playerid)
{
    new list[512], row[96], len = 0, broj, ukupno;
    DodajStupac(list, len, T(playerid, "Jamcevina"));
    if (gWanted[playerid]) format(row, sizeof row, T(playerid, "Predaja policiji (razina %d, pola kazne)"), gWanted[playerid]);
    else strcopy(row, T(playerid, "Predaja policiji"));
    DodajStupac(list, len, row);
    KazneStanje(playerid, broj, ukupno);
    format(row, sizeof row, T(playerid, "Plati kazne (%d, ukupno $%d)"), broj, ukupno);
    DodajStupac(list, len, row);
    format(row, sizeof row, T(playerid, "Dozvola za oruzje ($%d)"), DOZVOLA_CIJENA);
    DodajStupac(list, len, row);
    format(row, sizeof row, T(playerid, "Vozila s papucom (%d)"), PdZaplijenjena(playerid));
    DodajStupac(list, len, row);
    return PrikaziDialog(playerid, DLG_PD_SALTER, DIALOG_STYLE_LIST, T(playerid, "Policijski salter"), list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
}

static PdJamcevina(playerid)
{
    gJamBroj[playerid] = 0;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji && gJamBroj[playerid] < JAMCEVINA_POPIS; i++)
    {
        if (i == playerid || !IsPlayerConnected(i) || !gUlogiran[i] || !gJailTime[i]) continue;
        new k = gJamBroj[playerid]++;
        gJamPopis[playerid][k] = i;
        gJamRacun[playerid][k] = gAccountId[i];
        gJamCijena[playerid][k] = JamcevinaCijena(i);
    }
    if (!gJamBroj[playerid]) PdSalterKaze(playerid, T(playerid, "Nitko trenutno nije u zatvoru."));
    else TuningJamcevina(playerid);
    return 1;
}

static PdGlavniOrg()
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id FROM orgs WHERE type = %d ORDER BY id LIMIT 1", ORG_LSPD), org = DB_GetRowCount(res) ? DB_GetFieldInt(res, 0) : 0;
    DB_FreeResultSet(res);
    return org;
}

PdSefDodaj(org, iznos)
{
    if (org <= 0 || GetOrgTip(org) != ORG_LSPD) org = PdGlavniOrg();
    if (org > 0 && iznos > 0) SefNovacDodaj(org, iznos);
}

PdKaznaPlacena(const policajac[], iznos)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT org FROM accounts WHERE REPLACE(name, '_', ' ') = '%q' LIMIT 1", policajac), org = DB_GetRowCount(res) ? DB_GetFieldInt(res, 0) : 0;
    DB_FreeResultSet(res);
    PdSefDodaj(org, iznos);
}

static PdPredaja(playerid)
{
    if (!gWanted[playerid]) return PdSalterKaze(playerid, T(playerid, "Niste trazeni."));
    new zvjezdice = gWanted[playerid], minuta = zvjezdice * ZATVOR_MIN_PO_ZVJEZDICI / 2, zapis[32];
    if (minuta < 1) minuta = 1;
    if (minuta > ZATVOR_MAX_MIN) minuta = ZATVOR_MAX_MIN;
    SpremiSvoOruzje(playerid);
    ResetPlayerWeapons(playerid);
    VratiOpremu(playerid, true);
    if (gOnDuty[playerid]) LockerVrati(playerid);
    gOnDuty[playerid] = false;
    SetWanted(playerid, 0);
    gJailTime[playerid] = minuta * 60;
    gJailZvjezdice[playerid] = zvjezdice;
    SaveJail(playerid);
    format(zapis, sizeof zapis, "%d min", minuta);
    MdtZapis(gAccountId[playerid], ZAPIS_UHICENJE, zapis, playerid, "Predaja");
    PdSefDodaj(0, zvjezdice * UHICENJE_NAGRADA);
    IgracUCeliju(playerid);
    return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Predali ste se policiji. Zatvor: %d min, bez globe."), minuta);
}

static PdDozvola(playerid)
{
    if (DozvolaOruzje(playerid)) return PdSalterKaze(playerid, T(playerid, "Vec imate dozvolu za oruzje."));
    if (gWanted[playerid]) return PdSalterKaze(playerid, T(playerid, "Trazeni ste. Dozvola vam ne moze biti izdana."));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT COUNT(*) FROM police_records WHERE account = %d AND type = %d AND created > %d", gAccountId[playerid], ZAPIS_UHICENJE, gettime() - DOZVOLA_SATI * 3600), uhicen = DB_GetFieldInt(res, 0), poruka[128];
    DB_FreeResultSet(res);
    if (uhicen)
    {
        format(poruka, sizeof poruka, T(playerid, "Uhiceni ste u zadnja %d sata. Dozvola vam ne moze biti izdana."), DOZVOLA_SATI);
        return PdSalterKaze(playerid, poruka);
    }
    if (!DajNovac(playerid, -DOZVOLA_CIJENA))
    {
        format(poruka, sizeof poruka, T(playerid, "Nemate dovoljno novca ($%d)."), DOZVOLA_CIJENA);
        return PdSalterKaze(playerid, poruka);
    }
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET oruzje_dozvola = 1 WHERE id = %d", gAccountId[playerid]));
    BlagajnaDodaj(DOZVOLA_CIJENA);
    format(poruka, sizeof poruka, T(playerid, "Kupili ste dozvolu za oruzje ($%d)."), DOZVOLA_CIJENA);
    return PdSalterKaze(playerid, poruka);
}

static PdZapljenaPopis(playerid)
{
    new n = PdZaplijenjena(playerid);
    if (!n)
    {
        PdSalterKaze(playerid, T(playerid, "Nemate vozila s papucom."));
        return PdSalterMeni(playerid);
    }
    new list[1024], row[96], tablica[12], len = 0;
    format(list, sizeof list, "%s\t%s\t%s\n", T(playerid, "Vozilo"), T(playerid, "Tablice"), T(playerid, "Cijena"));
    len = strlen(list);
    for (new i = 0; i < n; i++)
    {
        new v = gZapljenaPopis[playerid][i];
        VoziloTablica(v, tablica);
        if (OrgVoziloPapuca(v)) format(row, sizeof row, "%s\t%s\t$%d (%s)", gImenaVozila[GetVehicleModel(v) - 400], tablica, PAPUCA_KAZNA, T(playerid, "sef organizacije"));
        else format(row, sizeof row, "%s\t%s\t$%d", gImenaVozila[GetVehicleModel(v) - 400], tablica, PAPUCA_KAZNA);
        DodajStupac(list, len, row);
    }
    return PrikaziDialog(playerid, DLG_PD_ZAPLJENA, DIALOG_STYLE_TABLIST_HEADERS, T(playerid, "Vozila s papucom"), list, T(playerid, "Plati"), T(playerid, "Natrag"));
}

DLG:pd_salter(playerid, response, listitem)
{
    if (!response || !PdSalterBlizu(playerid)) return 1;
    switch (listitem)
    {
        case 0: return PdJamcevina(playerid);
        case 1: return PdPredaja(playerid);
        case 2: return KazneUPolicji(playerid);
        case 3: return PdDozvola(playerid);
        case 4: return PdZapljenaPopis(playerid);
    }
    return 1;
}

DLG:pd_zapljena(playerid, response, listitem)
{
    if (!response) return PdSalterMeni(playerid);
    if (!PdSalterBlizu(playerid) || listitem < 0 || listitem >= PdZaplijenjena(playerid)) return 1;
    new v = gZapljenaPopis[playerid][listitem], poruka[128], org = OrgVoziloPapuca(v) ? gOrgVehOrg[v] : 0;
    if (org)
    {
        if (!SefNovacDodaj(org, -PAPUCA_KAZNA))
        {
            format(poruka, sizeof poruka, T(playerid, "U sefu organizacije nema dovoljno novca ($%d)."), PAPUCA_KAZNA);
            PdSalterKaze(playerid, poruka);
            return PdZapljenaPopis(playerid);
        }
        new tablica[12];
        VoziloTablica(v, tablica);
        OrgDnevnik(org, playerid, DNEVNIK_PAPUCA, PAPUCA_KAZNA, -1, tablica);
    }
    else if (!DajNovac(playerid, -PAPUCA_KAZNA))
    {
        format(poruka, sizeof poruka, T(playerid, "Nemate dovoljno novca ($%d)."), PAPUCA_KAZNA);
        PdSalterKaze(playerid, poruka);
        return PdZapljenaPopis(playerid);
    }
    BlagajnaDodaj(PAPUCA_KAZNA);
    gPapucaUklanja[v] = true;
    PapucaPlati(v);
    if (MehanicarPapuca(v)) PdSalterKaze(playerid, T(playerid, "Poslali smo mehanicara, skinut ce papucu s vaseg vozila."));
    else PapucaSkiniMehanicar(v);
    return 1;
}

static bool:PapucaKotac(v, kotac, &Float:x, &Float:y, &Float:z, &Float:ox, &Float:oy, &Float:oz)
{
    new model = GetVehicleModel(v), Float:vx, Float:vy, Float:vz, Float:a;
    if (!model) return false;
    GetVehicleModelInfo(model, kotac < 2 ? VEHICLE_MODEL_INFO_WHEELSFRONT : VEHICLE_MODEL_INFO_WHEELSREAR, ox, oy, oz);
    if (floatabs(ox) < 0.1) return false;
    ox = (kotac % 2 ? 1.0 : -1.0) * floatabs(ox);
    GetVehiclePos(v, vx, vy, vz);
    GetVehicleZAngle(v, a);
    x = vx + ox * floatcos(a, degrees) - oy * floatsin(a, degrees);
    y = vy + ox * floatsin(a, degrees) + oy * floatcos(a, degrees);
    z = vz + oz;
    return true;
}

PapucaNa(v)
{
    new p = VlasnikPapuca(v);
    return p ? p : OrgVoziloPapuca(v);
}

static PapucaZapisi(v, kotac)
{
    if (VlasnikVozila(v) > 0) VlasnikPostaviPapucu(v, kotac);
    else OrgVoziloPostaviPapucu(v, kotac);
}

static PapucaPlati(v)
{
    if (VlasnikVozila(v) > 0) VlasnikPapucaPlacena(v);
    else OrgVoziloPapucaPlacena(v);
}

static PapucaLideri(org, const tablica[])
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id FROM accounts WHERE org = %d AND (org_perms & %d)", org, PERM_LEADER);
    if (DB_GetRowCount(res)) do
    {
        MobitelPolicijaSms(DB_GetFieldInt(res, 0), "Policija je stavila papucu na vozilo organizacije (%s). Kaznu od $%d lider placa na policijskom salteru iz sefa organizacije.", tablica, PAPUCA_KAZNA);
    } while (DB_SelectNextRow(res));
    DB_FreeResultSet(res);
}

static PapucaObjektiMakni(v)
{
    for (new i = 0; i < sizeof gPapucaObj[]; i++)
    {
        if (gPapucaObj[v][i]) Objekt_Unisti(gPapucaObj[v][i]);
        gPapucaObj[v][i] = 0;
    }
}

static PapucaObjekti(v)
{
    PapucaObjektiMakni(v);
    new k = PapucaNa(v) - 1, Float:x, Float:y, Float:z, Float:ox, Float:oy, Float:oz;
    if (k < 0 || !PapucaKotac(v, k, x, y, z, ox, oy, oz)) return;
    new Float:s = ox > 0.0 ? 1.0 : -1.0, Float:px = ox + s * PAPUCA_ODMAK, Float:lijevo = ox > 0.0 ? 0.0 : 180.0;
    gPapucaObj[v][0] = Objekt_Stvori(19580, x, y, z, 0.0, 0.0, 0.0);
    gPapucaObj[v][1] = Objekt_Stvori(18634, x, y, z, 0.0, 0.0, 0.0);
    gPapucaObj[v][2] = Objekt_Stvori(18634, x, y, z, 0.0, 0.0, 0.0);
    for (new i = 0; i < sizeof gPapucaObj[]; i++)
    {
        Objekt_Materijal(gPapucaObj[v][i], 0, -1, "none", "none", PAPUCA_BOJA);
        Objekt_Materijal(gPapucaObj[v][i], 1, -1, "none", "none", PAPUCA_BOJA);
    }
    Objekt_NaVozilo(gPapucaObj[v][0], v, px, oy, oz, 0.0, s * 90.0, 0.0);
    Objekt_NaVozilo(gPapucaObj[v][1], v, px + s * 0.035, oy, oz - 0.04, 90.0, 0.0, 90.0 + lijevo);
    Objekt_NaVozilo(gPapucaObj[v][2], v, px + s * 0.05, oy - s * 0.04, oz, 0.0, 90.0, lijevo);
}

PapucaUcitana(v)
{
    PapucaObjekti(v);
    gLockerVani[PAPUCA_ORMAR]++;
}

PapucaVoziloMaknuto(v)
{
    PapucaObjektiMakni(v);
    gPapucaUklanja[v] = false;
}

static PapucaUkloni(v)
{
    PapucaZapisi(v, 0);
    PapucaObjektiMakni(v);
    gPapucaUklanja[v] = false;
}

bool:PapucaTocka(v, &Float:x, &Float:y, &Float:z)
{
    new k = PapucaNa(v) - 1, Float:ox, Float:oy, Float:oz, Float:a;
    if (k < 0 || !PapucaKotac(v, k, x, y, z, ox, oy, oz)) return false;
    GetVehicleZAngle(v, a);
    new Float:s = ox > 0.0 ? 1.0 : -1.0;
    x += s * PAPUCA_NPC_ODMAK * floatcos(a, degrees);
    y += s * PAPUCA_NPC_ODMAK * floatsin(a, degrees);
    return true;
}

PapucaSkiniMehanicar(v)
{
    gPapucaUklanja[v] = false;
    if (!PapucaNa(v)) return;
    new tablica[12], vlasnik = VlasnikVozila(v), org = vlasnik > 0 ? 0 : gOrgVehOrg[v];
    VoziloTablica(v, tablica);
    PapucaUkloni(v);
    if (gLockerVani[PAPUCA_ORMAR] > 0) gLockerVani[PAPUCA_ORMAR]--;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i]) continue;
        if (org && gOrg[i] == org && (gOrgPerms[i] & PERM_LEADER)) SendClientMessage(i, COLOR_INFO, T(i, "Mehanicar je skinuo papucu s vozila organizacije (%s)."), tablica);
        else if (!org && gAccountId[i] == vlasnik) SendClientMessage(i, COLOR_INFO, T(i, "Mehanicar je skinuo papucu s vaseg vozila (%s)."), tablica);
    }
}

static bool:PapucaVoziloPrazno(v)
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (IsPlayerConnected(i) && IsPlayerInVehicle(i, v)) return false;
    return true;
}

static bool:PapucaNajbliza(playerid, &v, &kotac)
{
    new Float:px, Float:py, Float:pz, Float:naj = PAPUCA_DOMET, Float:x, Float:y, Float:z, Float:ox, Float:oy, Float:oz;
    GetPlayerPos(playerid, px, py, pz);
    v = 0;
    for (new i = 0; i < gVozilaCount; i++)
    {
        new u = gVozila[i];
        if ((VlasnikVozila(u) <= 0 && !gOrgVehOrg[u]) || GetVehicleVirtualWorld(u) != GetPlayerVirtualWorld(playerid) || GetVehicleDistanceFromPoint(u, px, py, pz) > 8.0) continue;
        new p = PapucaNa(u);
        for (new k = 0; k < 4; k++)
        {
            if ((p && p != k + 1) || !PapucaKotac(u, k, x, y, z, ox, oy, oz)) continue;
            new Float:d = VectorSize(px - x, py - y, pz - z);
            if (d >= naj) continue;
            naj = d;
            v = u;
            kotac = k;
        }
    }
    return v != 0;
}

bool:PapucaAlt(playerid)
{
    if (!PolicajacNaDuznosti(playerid) || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return false;
    new v, k;
    if (!PapucaNajbliza(playerid, v, k)) return false;
    new bool:postavi = !PapucaNa(v);
    if (postavi && !gInv[playerid][ITEM_PAPUCA]) return false;
    if (gPapucaRadi[playerid]) return true;
    if (postavi && !PapucaVoziloPrazno(v)) return ObavijestGreska(playerid, T(playerid, "Vozilo mora biti prazno.")), true;
    new Float:x, Float:y, Float:z, Float:ox, Float:oy, Float:oz, Float:px, Float:py, Float:pz;
    PapucaKotac(v, k, x, y, z, ox, oy, oz);
    GetPlayerPos(playerid, px, py, pz);
    gPapucaRadi[playerid] = SetTimerEx("PapucaGotovo", PAPUCA_MS, false, "iiiii", playerid, gAccountId[playerid], v, k, postavi ? 1 : 0);
    TogglePlayerControllable(playerid, false);
    SetPlayerFacingAngle(playerid, atan2(px - x, y - py));
    ApplyAnimation(playerid, "BOMBER", "BOM_Plant_Loop", 4.1, true, false, false, false, 0, SYNC_ALL);
    return true;
}

forward PapucaGotovo(playerid, racun, v, k, postavi);
public PapucaGotovo(playerid, racun, v, k, postavi)
{
    gPapucaRadi[playerid] = 0;
    if (!IsPlayerConnected(playerid) || gAccountId[playerid] != racun) return;
    ClearAnimations(playerid, SYNC_ALL);
    if (!gCuffed[playerid] && !gTased[playerid]) TogglePlayerControllable(playerid, true);
    new vlasnik = VlasnikVozila(v), org = vlasnik > 0 ? 0 : gOrgVehOrg[v], tablica[12];
    if (vlasnik <= 0 && !org) return;
    VoziloTablica(v, tablica);
    if (postavi)
    {
        if (PapucaNa(v) || !gInv[playerid][ITEM_PAPUCA] || !PapucaVoziloPrazno(v)) return;
        GiveItem(playerid, ITEM_PAPUCA, -1);
        gLockerUzeo[playerid] &= ~(1 << PAPUCA_ORMAR);
        PapucaZapisi(v, k + 1);
        VoziloUgasi(v);
        PapucaObjekti(v);
        gPapucaUklanja[v] = false;
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s stavlja papucu na vozilo %s.", GetRPIme(playerid), tablica, 1);
        if (org) PapucaLideri(org, tablica);
        else MobitelPolicijaSms(vlasnik, "Policija je stavila papucu na vase vozilo (%s). Kaznu od $%d platite na policijskom salteru.", tablica, PAPUCA_KAZNA);
        return;
    }
    if (PapucaNa(v) != k + 1) return;
    PapucaUkloni(v);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s skida papucu s vozila %s.", GetRPIme(playerid), tablica, 1);
    if (!(gLockerUzeo[playerid] & (1 << PAPUCA_ORMAR)) && GiveItem(playerid, ITEM_PAPUCA, 1)) gLockerUzeo[playerid] |= 1 << PAPUCA_ORMAR;
    else if (gLockerVani[PAPUCA_ORMAR] > 0) gLockerVani[PAPUCA_ORMAR]--;
}



JamcevinaBroj(playerid)
{
    return gJamBroj[playerid];
}

JamcevinaStavka(playerid, k, &cijena, ime[], size)
{
    new i = gJamPopis[playerid][k];
    cijena = gJamCijena[playerid][k];
    if (IsPlayerConnected(i) && gAccountId[i] == gJamRacun[playerid][k]) format(ime, size, T(playerid, "%s, jos %d min"), GetRPIme(i), (gJailTime[i] + 59) / 60);
    else format(ime, size, "-");
}

JamcevinaOdaberi(playerid, k)
{
    if (k < 0 || k >= gJamBroj[playerid] || JamcevinaBlizu(playerid) == -1) return 1;
    new i = gJamPopis[playerid][k], cijena = gJamCijena[playerid][k], poruka[144];
    if (!IsPlayerConnected(i) || gAccountId[i] != gJamRacun[playerid][k] || !gJailTime[i]) return PdSalterKaze(playerid, T(playerid, "Igrac vise nije u zatvoru."));
    if (gNovac[playerid] < cijena) return format(poruka, sizeof poruka, T(playerid, "Nemate dovoljno novca ($%d)."), cijena), PdSalterKaze(playerid, poruka);
    DajNovac(playerid, -cijena);
    OslobodiIzZatvora(i);
    format(poruka, sizeof poruka, T(playerid, "Platili ste jamcevinu za %s ($%d)."), GetRPIme(i), cijena);
    PdSalterKaze(playerid, poruka);
    SendClientMessage(i, COLOR_INFO, T(i, "%s je platio vasu jamcevinu. Slobodni ste."), GetRPIme(playerid));
    return 1;
}

ShowJamcevinaAdmin(playerid)
{
    new list[128], len = 0;
    DodajStupac(list, len, T(playerid, "{8AB4F8}+ Jamcevina na mojoj poziciji"));
    DodajStupac(list, len, T(playerid, "Ukloni najblizu jamcevinu"));
    return PrikaziDialog(playerid, DLG_APANEL_JAMCEVINA, DIALOG_STYLE_LIST, T(playerid, "Jamcevina"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

DLG:apanel_jamcevina(playerid, response, listitem)
{
    if (!response) return ShowKategoriju(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    if (listitem == 1)
    {
        new j = JamcevinaBlizu(playerid);
        if (j == -1) ObavijestGreska(playerid, T(playerid, "Nema jamcevine u blizini."));
        else
        {
            DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM bail_points WHERE id = %d", gJam[j][jmDb]));
            DestroyActor(gJam[j][jmAktor]);
            OznakaUnisti(gJam[j][jmTekst]);
            gJam[j][jmDb] = 0;
            SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Jamcevina uklonjena."));
        }
        return ShowJamcevinaAdmin(playerid);
    }
    if (listitem != 0) return 1;
    new j = 0;
    while (j < JAMCEVINA_MAX && gJam[j][jmDb]) j++;
    if (j == JAMCEVINA_MAX) return ObavijestGreska(playerid, T(playerid, "Dosegnut je maksimalan broj jamcevina.")), ShowJamcevinaAdmin(playerid);
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO bail_points (x, y, z, interior, world, a) VALUES (%f, %f, %f, %d, %d, %f)", x, y, z, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid), a));
    JamcevinaStvori(j, ZadnjiId(), x, y, z, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid), a);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Jamcevina postavljena."));
    return ShowJamcevinaAdmin(playerid);
}

static AddPdIcon(const natpis[], Float:x, Float:y, Float:z, unutra)
{
    Pickup_Stvori(HQ_PICKUP, 1, x, y, z, -1, unutra);
    OznakaStvori(natpis, COLOR_ORG, x, y, z + 0.5, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, -1, unutra);
}

PolicijaPrijava(playerid)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT wanted, zatvor, zatvor_zvjezdice FROM accounts WHERE id = %d", gAccountId[playerid]);
    gWanted[playerid] = DB_GetFieldInt(res, 0);
    gJailTime[playerid] = DB_GetFieldInt(res, 1);
    gJailZvjezdice[playerid] = DB_GetFieldInt(res, 2);
    DB_FreeResultSet(res);
    gWantedSat[playerid] = 0;
    gTragOd[playerid] = gWanted[playerid] ? gettime() : 0;
    gTragVrijeme[playerid] = 0;
    gImaVani[playerid] = false;
}

GetDragged(playerid)
{
    return gDragging[playerid] ? gDragging[playerid] - 1 : INVALID_PLAYER_ID;
}

GetWanted(playerid)
{
    return gWanted[playerid];
}

ZatvorProvjera(playerid)
{
    return gJailTime[playerid];
}

ImaLisice(playerid)
{
    return gCuffed[playerid];
}

PolicijaKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gCuffed[playerid] || gDragBy[playerid] || !(newkeys & KEY_JUMP) || (oldkeys & KEY_JUMP) || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return;
    ApplyAnimation(playerid, "PED", "KO_skid_front", 4.1, false, true, true, true, 0, SYNC_ALL);
    SetTimerEx("LisiceUstani", LISICE_PAD_MS, false, "ii", playerid, gAccountId[playerid]);
}

forward LisiceUstani(playerid, racun);
public LisiceUstani(playerid, racun)
{
    if (!IsPlayerConnected(playerid) || gAccountId[playerid] != racun || !gCuffed[playerid] || gDragBy[playerid] || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return;
    ClearAnimations(playerid, SYNC_ALL);
    VratiLisice(playerid);
}

VratiLisice(playerid)
{
    if (gCuffed[playerid]) SetPlayerSpecialAction(playerid, SPECIAL_ACTION_CUFFED);
}

static SetWanted(playerid, razina)
{
    if (!gWanted[playerid] && razina) gTragOd[playerid] = gettime();
    if (!razina) gTragVrijeme[playerid] = 0;
    gWanted[playerid] = razina;
    gWantedSat[playerid] = 0;
    SetPlayerWantedLevel(playerid, razina);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET wanted = %d WHERE id = %d", razina, gAccountId[playerid]));
}

NaDuznosti(playerid)
{
    return gOnDuty[playerid] ? 1 : 0;
}

bool:SluzbenoOruzje(playerid, WEAPON:w)
{
    if (w == WEAPON_SILENCED) return gTaser[playerid];
    return w == WEAPON_FIREEXTINGUISHER && (gOnDuty[playerid] || VrtCrijevo(playerid));
}

static ZatvorInit()
{
    gZatvorStaklo = ObjektBlizu(ZATVOR_STAKLO, 0.5, 8674);
    if (gZatvorStaklo)
    {
        Objekt_Poz(gZatvorStaklo, gZatvorStakloPoz[0], gZatvorStakloPoz[1], gZatvorStakloPoz[2]);
        Objekt_Rot(gZatvorStaklo, gZatvorStakloPoz[3], gZatvorStakloPoz[4], gZatvorStakloPoz[5]);
    }
    for (new c = 0; c < sizeof gZatvorCelije; c++) gZatvorVrata[c] = KapijaNaMjestu(gZatvorCelije[c][0], gZatvorCelije[c][1], ZATVOR_VRATA_Z);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS jail_officer (x REAL NOT NULL, y REAL NOT NULL, z REAL NOT NULL, a REAL NOT NULL)"));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT x, y, z, a FROM jail_officer LIMIT 1");
    if (DB_GetRowCount(res)) ZatvorNpcStvori(DB_GetFieldFloat(res, 0), DB_GetFieldFloat(res, 1), DB_GetFieldFloat(res, 2), DB_GetFieldFloat(res, 3));
    DB_FreeResultSet(res);
}

static ZatvorNpcUkloni()
{
    if (gZatvorNpc == INVALID_LIK) return;
    Lik_Ukloni(gZatvorNpc);
    OznakaUnisti(gZatvorNpcTekst);
    gZatvorNpc = INVALID_LIK;
}

static ZatvorNpcStvori(Float:x, Float:y, Float:z, Float:a)
{
    ZatvorNpcUkloni();
    gZatvorNpcPoz[0] = x;
    gZatvorNpcPoz[1] = y;
    gZatvorNpcPoz[2] = z;
    gZatvorNpcPoz[3] = a;
    gZatvorNpc = Lik_Stvori(ZATVOR_NPC_SKIN, x, y, z, a, 0, ZATVOR_ZGRADA_INT);
    if (gZatvorNpc == INVALID_LIK) return;
    Lik_Neranjiv(gZatvorNpc, true);
    gZatvorNpcTekst = OznakaStvori("Zatvorski policajac", COLOR_ORG, x, y, z + 1.2, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, ZATVOR_ZGRADA_INT);
}

ShowZatvorNpcAdmin(playerid)
{
    new list[160], len = 0;
    DodajStupac(list, len, T(playerid, "{8AB4F8}+ Zatvorski policajac na mojoj poziciji"));
    DodajStupac(list, len, T(playerid, "Ukloni zatvorskog policajca"));
    return PrikaziDialog(playerid, DLG_APANEL_ZATVOR, DIALOG_STYLE_LIST, T(playerid, "Zatvorski policajac"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

DLG:apanel_zatvor(playerid, response, listitem)
{
    if (!response) return ShowKategoriju(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG) || (listitem != 0 && listitem != 1)) return 1;
    if (gZeStanje != ZE_NISTA) return ObavijestGreska(playerid, T(playerid, "Zatvorski policajac je zauzet.")), ShowZatvorNpcAdmin(playerid);
    if (listitem == 1)
    {
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM jail_officer"));
        ZatvorNpcUkloni();
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Zatvorski policajac uklonjen."));
        return ShowZatvorNpcAdmin(playerid);
    }
    if (GetPlayerInterior(playerid) != ZATVOR_ZGRADA_INT || GetPlayerVirtualWorld(playerid)) return ObavijestGreska(playerid, T(playerid, "Morate biti unutar zatvora.")), ShowZatvorNpcAdmin(playerid);
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM jail_officer"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO jail_officer (x, y, z, a) VALUES (%f, %f, %f, %f)", x, y, z, a));
    ZatvorNpcStvori(x, y, z, a);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Zatvorski policajac postavljen."));
    return ShowZatvorNpcAdmin(playerid);
}

static ZatvorStaklo(bool:dolje)
{
    gZatvorStakloDolje = dolje;
    if (gZatvorStaklo) ObjektPomakni(gZatvorStaklo, gZatvorStakloPoz[0], gZatvorStakloPoz[1], dolje ? gZatvorStakloPoz[2] - ZATVOR_STAKLO_DOLJE : gZatvorStakloPoz[2], gZatvorStakloPoz[3], gZatvorStakloPoz[4], gZatvorStakloPoz[5], ZATVOR_STAKLO_S);
    if (dolje) SetTimerEx("ZatvorStakloGore", ZATVOR_STAKLO_MS, false, "i", ++gZatvorStakloToken);
}

forward ZatvorStakloGore(token);
public ZatvorStakloGore(token)
{
    if (token == gZatvorStakloToken) ZatvorStaklo(false);
}

bool:ZatvorAlt(playerid)
{
    if (GetPlayerInterior(playerid) != ZATVOR_ZGRADA_INT || GetPlayerVirtualWorld(playerid) || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || !gOrg[playerid] || GetOrgTip(gOrg[playerid]) != ORG_LSPD) return false;
    new bool:blizu = false;
    for (new i = 0; i < sizeof gZatvorTipkovnice && !blizu; i++) blizu = IsPlayerInRangeOfPoint(playerid, ZATVOR_TIPKOVNICA, gZatvorTipkovnice[i][0], gZatvorTipkovnice[i][1], ZATVOR_Z);
    if (!blizu) return false;
    if (gZatvorLozinka[playerid] || gZatvorStakloDolje) return true;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    gZatvorLozinka[playerid] = SetTimerEx("ZatvorLozinka", ZATVOR_LOZINKA_MS, false, "ii", playerid, gAccountId[playerid]);
    TogglePlayerControllable(playerid, false);
    SetPlayerFacingAngle(playerid, x > gZatvorTipkovnice[0][0] ? 90.0 : 270.0);
    ApplyAnimation(playerid, "PED", "ATM", 4.1, true, false, false, false, 0, SYNC_ALL);
    return true;
}

forward ZatvorLozinka(playerid, racun);
public ZatvorLozinka(playerid, racun)
{
    gZatvorLozinka[playerid] = 0;
    if (!IsPlayerConnected(playerid) || gAccountId[playerid] != racun) return;
    ClearAnimations(playerid, SYNC_ALL);
    if (!gCuffed[playerid] && !gTased[playerid]) TogglePlayerControllable(playerid, true);
    if (!gZatvorStakloDolje) ZatvorStaklo(true);
}

static bool:ZatvorSlobodno(i, j)
{
    if (i < 0 || j < 0 || i >= ZM_NX || j >= ZM_NY) return false;
    new b = j * ZM_NX + i;
    return (gZatvorMreza[b >>> 5] & (1 << (b & 31))) != 0;
}

static bool:ZatvorSlobodnoXY(Float:x, Float:y)
{
    return ZatvorSlobodno(floatround((x - ZM_X0) / ZM_R, floatround_floor), floatround((y - ZM_Y0) / ZM_R, floatround_floor));
}

static bool:ZatvorVidi(Float:ax, Float:ay, Float:bx, Float:by)
{
    new n = floatround(VectorSize(bx - ax, by - ay, 0.0) / 0.2, floatround_ceil);
    for (new s = 1; s <= n; s++) if (!ZatvorSlobodnoXY(ax + (bx - ax) * s / n, ay + (by - ay) * s / n)) return false;
    return true;
}

static Float:ZatvorMrezaX(c) return ZM_X0 + (float(c % ZM_NX) + 0.5) * ZM_R;
static Float:ZatvorMrezaY(c) return ZM_Y0 + (float(c / ZM_NX) + 0.5) * ZM_R;

static ZatvorTockaMreze(Float:x, Float:y)
{
    new ci = floatround((x - ZM_X0) / ZM_R, floatround_floor), cj = floatround((y - ZM_Y0) / ZM_R, floatround_floor), naj = -1, nd = 99;
    for (new dj = -2; dj <= 2; dj++) for (new di = -2; di <= 2; di++)
    {
        if (di * di + dj * dj >= nd || !ZatvorSlobodno(ci + di, cj + dj)) continue;
        nd = di * di + dj * dj;
        naj = (cj + dj) * ZM_NX + ci + di;
    }
    return naj;
}

static ZatvorPut(Float:ax, Float:ay, Float:bx, Float:by, Float:put[], max = sizeof put)
{
    static prev[ZM_NX * ZM_NY], red[ZM_NX * ZM_NY];
    new start = ZatvorTockaMreze(ax, ay), cilj = ZatvorTockaMreze(bx, by);
    if (start == -1 || cilj == -1) return 0;
    for (new i = 0; i < sizeof prev; i++) prev[i] = -1;
    prev[start] = start;
    new glava = 0, rep = 0;
    red[rep++] = start;
    while (glava < rep && prev[cilj] == -1)
    {
        new c = red[glava++], ci = c % ZM_NX, cj = c / ZM_NX;
        for (new dj = -1; dj <= 1; dj++) for (new di = -1; di <= 1; di++)
        {
            if ((!di && !dj) || !ZatvorSlobodno(ci + di, cj + dj)) continue;
            if (di && dj && (!ZatvorSlobodno(ci + di, cj) || !ZatvorSlobodno(ci, cj + dj))) continue;
            new n = (cj + dj) * ZM_NX + ci + di;
            if (prev[n] != -1) continue;
            prev[n] = c;
            red[rep++] = n;
        }
    }
    if (prev[cilj] == -1) return 0;
    new broj = 0;
    for (new c = cilj; c != start; c = prev[c]) red[broj++] = c;
    new Float:cx = ax, Float:cy = ay, n = 0, i = broj - 1;
    while (i >= 0 && (n + 2) * 3 <= max && !ZatvorVidi(cx, cy, bx, by))
    {
        new j = i;
        while (j > 0 && ZatvorVidi(cx, cy, ZatvorMrezaX(red[j - 1]), ZatvorMrezaY(red[j - 1]))) j--;
        cx = ZatvorMrezaX(red[j]);
        cy = ZatvorMrezaY(red[j]);
        put[n * 3] = cx;
        put[n * 3 + 1] = cy;
        put[n * 3 + 2] = ZATVOR_Z;
        n++;
        i = j - 1;
    }
    put[n * 3] = bx;
    put[n * 3 + 1] = by;
    put[n * 3 + 2] = ZATVOR_Z;
    return n + 1;
}

static ZatvorIdi(Float:x, Float:y)
{
    new Float:nx, Float:ny, Float:nz, Float:put[ZATVOR_PUT_MAX * 3];
    Lik_Pozicija(gZatvorNpc, nx, ny, nz);
    new n = ZatvorPut(nx, ny, x, y, put);
    if (n) Lik_IdiPutem(gZatvorNpc, put, n);
    else Lik_Idi(gZatvorNpc, x, y, ZATVOR_Z);
}

bool:ZatvorVodi(playerid)
{
    return gZeStanje != ZE_NISTA && gZeStanje != ZE_VRACA && gZeMeta == playerid;
}

static bool:ZatvorKodNpca(playerid)
{
    if (gZatvorNpc == INVALID_LIK || GetPlayerInterior(playerid) != ZATVOR_ZGRADA_INT || GetPlayerVirtualWorld(playerid)) return false;
    new Float:x, Float:y, Float:z;
    Lik_Pozicija(gZatvorNpc, x, y, z);
    return IsPlayerInRangeOfPoint(playerid, ZATVOR_NPC_DOMET, x, y, z);
}

static ZatvorOdaberiCeliju()
{
    new broj[sizeof gZatvorCelije], naj = random(sizeof gZatvorCelije);
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (IsPlayerConnected(i) && gZatvorCelija[i] != -1) broj[gZatvorCelija[i]]++;
    if (gZeStanje != ZE_NISTA && gZeStanje != ZE_VRACA) broj[gZeCelija]++;
    for (new k = 1; k < sizeof gZatvorCelije; k++)
    {
        new c = (naj + k) % sizeof gZatvorCelije;
        if (broj[c] < broj[naj]) naj = c;
    }
    return naj;
}

static bool:ZatvorUCeliji(playerid)
{
    new c = gZatvorCelija[playerid];
    return c != -1 && GetPlayerInterior(playerid) == ZATVOR_ZGRADA_INT && !GetPlayerVirtualWorld(playerid) && IsPlayerInRangeOfPoint(playerid, ZATVOR_DOMET, gZatvorCelije[c][2], gZatvorCelije[c][3], ZATVOR_Z);
}

static bool:ZatvorPrati(t, Float:x, Float:y, Float:razmak, bool:trci = false)
{
    new Float:px, Float:py, Float:pz;
    GetPlayerPos(t, px, py, pz);
    if (VectorSize(x - px, y - py, 0.0) <= razmak)
    {
        if (gZeHod)
        {
            gZeHod = 0;
            ClearAnimations(t, SYNC_ALL);
            VratiLisice(t);
            TogglePlayerControllable(t, false);
        }
        return true;
    }
    new hod = trci ? 2 : 1;
    SetPlayerFacingAngle(t, atan2(px - x, y - py));
    if (gZeHod != hod)
    {
        if (!gZeHod) TogglePlayerControllable(t, true);
        ApplyAnimation(t, "PED", hod == 2 ? ("run_civi") : ("WALK_civi"), 4.1, true, true, true, false, 0, SYNC_ALL);
        gZeHod = hod;
    }
    return false;
}

static ZatvorSlijedi(t, Float:x, Float:y, Float:nx, Float:ny)
{
    while (gZeTragBroj && (VectorSize(gZeTrag[0][0] - x, gZeTrag[0][1] - y, 0.0) < 0.6 || (gZeTragBroj > 1 && VectorSize(gZeTrag[1][0] - x, gZeTrag[1][1] - y, 0.0) < VectorSize(gZeTrag[0][0] - x, gZeTrag[0][1] - y, 0.0))))
    {
        for (new k = 1; k < gZeTragBroj; k++)
        {
            gZeTrag[k - 1][0] = gZeTrag[k][0];
            gZeTrag[k - 1][1] = gZeTrag[k][1];
        }
        gZeTragBroj--;
    }
    new Float:d = VectorSize(nx - x, ny - y, 0.0);
    if (!gZeTragBroj || d <= 1.4) ZatvorPrati(t, nx, ny, 1.4, d > VUCA_TRCI);
    else ZatvorPrati(t, gZeTrag[0][0], gZeTrag[0][1], 0.0, d > VUCA_TRCI);
}

static ZatvorEskortaPocni(t, policajac)
{
    new Float:x, Float:y, Float:z, Float:a, Float:nx, Float:ny, Float:nz;
    gZeCelija = ZatvorOdaberiCeliju();
    gZeMeta = t;
    gZeRacun = gAccountId[t];
    gZePolicajac = policajac;
    gZePolicajacRacun = gAccountId[policajac];
    gZeHod = 0;
    gZeTik = 0;
    gZeUlaz = false;
    gZeStanje = ZE_PRILAZI;
    TogglePlayerControllable(t, false);
    GetPlayerPos(t, x, y, z);
    GetPlayerFacingAngle(t, a);
    new Float:bx = x + floatsin(a, degrees) * 0.9, Float:by = y - floatcos(a, degrees) * 0.9;
    if (!ZatvorSlobodnoXY(bx, by))
    {
        Lik_Pozicija(gZatvorNpc, nx, ny, nz);
        new Float:d = VectorSize(nx - x, ny - y, 0.0);
        bx = d > 0.1 ? x + (nx - x) / d * 0.9 : nx;
        by = d > 0.1 ? y + (ny - y) / d * 0.9 : ny;
    }
    ZatvorIdi(bx, by);
}

static ZatvorEskortaKraj(bool:uspjeh)
{
    new t = gZeMeta;
    KapijaOtvori(gZatvorVrata[gZeCelija], false);
    Lik_OcistiAnimaciju(gZatvorNpc);
    if (IsPlayerConnected(t) && gAccountId[t] == gZeRacun)
    {
        if (gZeHod) ClearAnimations(t, SYNC_ALL);
        gZeHod = 0;
        SkiniLisice(t);
        if (gJailTime[t])
        {
            gZatvorCelija[t] = gZeCelija;
            if (!uspjeh) IgracUCeliju(t);
        }
    }
    gZeStanje = ZE_VRACA;
    ZatvorIdi(gZatvorNpcPoz[0], gZatvorNpcPoz[1]);
}

static ZatvorEskortaTick()
{
    if (gZeStanje == ZE_NISTA || gZatvorNpc == INVALID_LIK) return;
    new t = gZeMeta, Float:nx, Float:ny, Float:nz, Float:x, Float:y, Float:z;
    Lik_Pozicija(gZatvorNpc, nx, ny, nz);
    if (gZeStanje == ZE_VODI || gZeStanje == ZE_VRACA) KapijeOtvoriBlizu(nx, ny, nz, 1.8);
    if (gZeStanje == ZE_VRACA)
    {
        if (Lik_Krece(gZatvorNpc)) return;
        Lik_Kut(gZatvorNpc, gZatvorNpcPoz[3]);
        gZeStanje = ZE_NISTA;
        return;
    }
    if (!IsPlayerConnected(t) || gAccountId[t] != gZeRacun || !gJailTime[t] || !gCuffed[t] || GetPlayerInterior(t) != ZATVOR_ZGRADA_INT || GetPlayerVirtualWorld(t) || GetPlayerState(t) != PLAYER_STATE_ONFOOT)
    {
        ZatvorEskortaKraj(false);
        return;
    }
    gZeTik++;
    GetPlayerPos(t, x, y, z);
    switch (gZeStanje)
    {
        case ZE_PRILAZI:
        {
            if (Lik_Krece(gZatvorNpc) && gZeTik < 60) return;
            new Float:a = atan2(nx - x, y - ny);
            Lik_Stani(gZatvorNpc);
            Lik_Kut(gZatvorNpc, a);
            SetPlayerFacingAngle(t, a);
            Lik_Animacija(gZatvorNpc, "POLICE", "plc_drgbst_01", 4.1, 1);
            ApplyAnimation(t, "POLICE", "crm_drgbst_01", 4.1, true, false, false, false, 0, SYNC_ALL);
            gZeStanje = ZE_PRETRES;
            gZeTik = 0;
        }
        case ZE_PRETRES:
        {
            if (gZeTik * VUCA_MS < ZATVOR_PRETRES_MS) return;
            Lik_OcistiAnimaciju(gZatvorNpc);
            ClearAnimations(t, SYNC_ALL);
            VratiLisice(t);
            FriskOduzmi(IsPlayerConnected(gZePolicajac) && gAccountId[gZePolicajac] == gZePolicajacRacun ? gZePolicajac : INVALID_PLAYER_ID, t);
            gZeTragBroj = 0;
            gZeZadnji[0] = nx;
            gZeZadnji[1] = ny;
            gZeStanje = ZE_VODI;
            gZeTik = 0;
            ZatvorIdi(gZatvorCelije[gZeCelija][6], gZatvorCelije[gZeCelija][7]);
        }
        case ZE_VODI:
        {
            if (VectorSize(nx - gZeZadnji[0], ny - gZeZadnji[1], 0.0) >= 0.5 && gZeTragBroj < ZATVOR_TRAG)
            {
                gZeZadnji[0] = gZeTrag[gZeTragBroj][0] = nx;
                gZeZadnji[1] = gZeTrag[gZeTragBroj][1] = ny;
                gZeTragBroj++;
            }
            new Float:d = VectorSize(nx - x, ny - y, 0.0);
            if (d > VUCA_TELEPORT)
            {
                ZatvorPrati(t, x, y, 99.0);
                SetPlayerPos(t, gZeZadnji[0], gZeZadnji[1], ZATVOR_Z);
                gZeTragBroj = 0;
            }
            else ZatvorSlijedi(t, x, y, nx, ny);
            if (Lik_Krece(gZatvorNpc) || (d > 2.5 && gZeTik < 240)) return;
            new c = gZeCelija;
            KapijaOtvori(gZatvorVrata[c], true);
            Lik_Kut(gZatvorNpc, atan2(nx - gZatvorCelije[c][0], gZatvorCelije[c][1] - ny));
            gZeStanje = ZE_ULAZI;
            gZeTik = 0;
        }
        case ZE_ULAZI:
        {
            new c = gZeCelija;
            if (gZeTik < 3)
            {
                ZatvorPrati(t, x, y, 99.0);
                return;
            }
            if (!gZeUlaz) gZeUlaz = VectorSize(x - gZatvorCelije[c][4], y - gZatvorCelije[c][5], 0.0) < 0.5;
            new bool:stigao = ZatvorPrati(t, gZatvorCelije[c][gZeUlaz ? 2 : 4], gZatvorCelije[c][gZeUlaz ? 3 : 5], gZeUlaz ? 0.4 : 0.0);
            if (!stigao && gZeTik < 40) return;
            if (!stigao)
            {
                ZatvorPrati(t, x, y, 99.0);
                SetPlayerPos(t, gZatvorCelije[c][2], gZatvorCelije[c][3], ZATVOR_Z);
            }
            ZatvorEskortaKraj(true);
        }
    }
}

bool:ZatvorUlaz(playerid)
{
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || GetPlayerVirtualWorld(playerid)) return false;
    new bool:unutra = GetPlayerInterior(playerid) == ZATVOR_ZGRADA_INT;
    if (unutra ? !IsPlayerInRangeOfPoint(playerid, ZATVOR_ZGRADA_DOMET, ZATVOR_ZGRADA_POS) : (GetPlayerInterior(playerid) != ZATVOR_INT || !IsPlayerInRangeOfPoint(playerid, ZATVOR_ZGRADA_DOMET, ZATVOR_POS))) return false;
    if (!gOrg[playerid] || GetOrgTip(gOrg[playerid]) != ORG_LSPD)
    {
        ObavijestGreska(playerid, T(playerid, "Ulaz u zatvor je dozvoljen samo pripadnicima LSPD-a."));
        return true;
    }
    if (unutra) PrebaciIgraca(playerid, ZATVOR_INT, 0, ZATVOR_POS, ZATVOR_A);
    else PrebaciIgraca(playerid, ZATVOR_ZGRADA_INT, 0, ZATVOR_ZGRADA_POS, ZATVOR_ZGRADA_A);
    return true;
}

bool:PolicajacNaDuznosti(playerid)
{
    return gOnDuty[playerid] && GetOrgTip(gOrg[playerid]) == ORG_LSPD;
}

static gPrekrsajPrvi[MAX_PLAYERS], gPrekrsajZadnji[MAX_PLAYERS];

bool:Prekrsaj(playerid)
{
    new sad = GetTickCount();
    if (gPrekrsajZadnji[playerid] && sad - gPrekrsajZadnji[playerid] < PREKRSAJ_ISTI_MS) return false;
    gPrekrsajZadnji[playerid] = sad;
    if (!gPrekrsajPrvi[playerid] || sad - gPrekrsajPrvi[playerid] > PREKRSAJ_PROZOR_MS)
    {
        gPrekrsajPrvi[playerid] = sad;
        return false;
    }
    new prije = gWanted[playerid];
    DodajWanted(playerid);
    return gWanted[playerid] > prije;
}

DodajWanted(playerid)
{
    if (gWanted[playerid] < WANTED_MAX) SetWanted(playerid, gWanted[playerid] + 1);
    return gWanted[playerid];
}

static SaveJail(playerid)
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET zatvor = %d, zatvor_zvjezdice = %d WHERE id = %d", gJailTime[playerid], gJailZvjezdice[playerid], gAccountId[playerid]));
}

static IgracUCeliju(playerid)
{
    if (gZatvorCelija[playerid] == -1) gZatvorCelija[playerid] = ZatvorOdaberiCeliju();
    new c = gZatvorCelija[playerid];
    PrebaciIgraca(playerid, ZATVOR_ZGRADA_INT, 0, gZatvorCelije[c][2], gZatvorCelije[c][3], ZATVOR_Z, atan2(gZatvorCelije[c][0] - gZatvorCelije[c][2], gZatvorCelije[c][3] - gZatvorCelije[c][1]));
}

static OslobodiIzZatvora(playerid)
{
    gJailTime[playerid] = 0;
    gZatvorCelija[playerid] = -1;
    SaveJail(playerid);
    PrebaciIgraca(playerid, 0, 0, ZATVOR_POS, ZATVOR_A);
    SendClientMessage(playerid, COLOR_INFO, T(playerid, "Pusteni ste iz zatvora."));
}

PolicijaSpawn(playerid)
{
    SetPlayerWantedLevel(playerid, gWanted[playerid]);
    if (gJailTime[playerid]) IgracUCeliju(playerid);
}

static TragPrati(i)
{
    new Float:x, Float:y, Float:z, bool:vani = !GetPlayerInterior(i) && !GetPlayerVirtualWorld(i);
    GetPlayerPos(i, x, y, z);
    if (vani)
    {
        gVani[i][0] = x;
        gVani[i][1] = y;
        gVani[i][2] = z;
        gImaVani[i] = true;
    }
    if (!gWanted[i] || gJailTime[i]) return;
    new bool:vidljiv = gInv[i][ITEM_MOBITEL] > 0 && gettime() - gTragOd[i] >= TRAG_MOBITEL_S;
    for (new c = 0; c < MAX_PLAYERS && !vidljiv; c++)
        if (c != i && IsPlayerConnected(c) && PolicajacNaDuznosti(c) && GetPlayerVirtualWorld(c) == GetPlayerVirtualWorld(i) && GetPlayerInterior(c) == GetPlayerInterior(i) && GetPlayerDistanceFromPoint(c, x, y, z) <= TRAG_POLICIJA_DOMET) vidljiv = true;
    if (!vidljiv && vani && HeliVidiIgraca(i)) vidljiv = true;
    if (!vidljiv || (!vani && !gImaVani[i])) return;
    gTrag[i][0] = vani ? x : gVani[i][0];
    gTrag[i][1] = vani ? y : gVani[i][1];
    gTrag[i][2] = vani ? z : gVani[i][2];
    gTragVrijeme[i] = gettime();
}


PolicijaTick()
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (gUlogiran[i] && !IsPlayerNPC(i)) TragPrati(i);
        if (gUlogiran[i] && gWanted[i] && !gJailTime[i] && ++gWantedSat[i] >= WANTED_PAD_S)
            SetWanted(i, gWanted[i] - 1);
        if (!gUlogiran[i] || !gJailTime[i]) continue;
        if (--gJailTime[i] <= 0)
        {
            OslobodiIzZatvora(i);
            continue;
        }
        if (GetPlayerState(i) == PLAYER_STATE_ONFOOT && !ZatvorVodi(i) && !ZatvorUCeliji(i)) IgracUCeliju(i);
        if (gJailTime[i] % 60 == 0)
        {
            SaveJail(i);
            SendClientMessage(i, COLOR_INFO, T(i, "Preostalo u zatvoru: %d min."), gJailTime[i] / 60);
        }
    }
}

static bool:SluzbaProvjera(playerid, tip)
{
    if (gUlogiran[playerid] && gOrg[playerid] && GetOrgTip(gOrg[playerid]) == tip) return true;
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate ovlasti za ovu naredbu."));
    return false;
}

static bool:DutyProvjera(playerid, tip)
{
    if (!SluzbaProvjera(playerid, tip)) return false;
    if (gOnDuty[playerid]) return true;
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste na duznosti."));
    return false;
}

bool:PDNaDuznosti(playerid)
{
    return DutyProvjera(playerid, ORG_LSPD);
}

static SluzbaTarget(playerid, const params[])
{
    new idx = 0, p1[32], Float:x, Float:y, Float:z;
    if (!SljedeciParam(params, idx, p1))
    {
        SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [id/ime]"));
        return INVALID_PLAYER_ID;
    }
    new target = ProvjetiBlizinuIgraca(playerid, p1);
    if (target == INVALID_PLAYER_ID) return target;
    GetPlayerPos(target, x, y, z);
    if (IsPlayerInRangeOfPoint(playerid, PD_BLIZU, x, y, z)) return target;
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije dovoljno blizu."));
    return INVALID_PLAYER_ID;
}

static bool:HqProvjera(playerid)
{
    if (GetPlayerVirtualWorld(playerid) == HQ_SVIJET + gOrg[playerid]) return true;
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti unutar HQ-a organizacije."));
    return false;
}

static VratiOpremu(playerid, bool:skini)
{
    if (!gTaser[playerid]) return;
    gTaser[playerid] = false;
    if (skini) RemovePlayerWeapon(playerid, WEAPON_SILENCED);
}

StopDrag(target)
{
    new p = gDragBy[target] - 1;
    if (p < 0) return;
    gDragBy[target] = 0;
    gDragging[p] = 0;
    gDragCount--;
    if (gDragHoda[target])
    {
        gDragHoda[target] = 0;
        ClearAnimations(target, SYNC_ALL);
        VratiLisice(target);
    }
    if (!gTased[target]) TogglePlayerControllable(target, true);
}

static SkiniLisice(target)
{
    StopDrag(target);
    if (gPritvorV[target]) PritvorStani(target, true);
    gPritvoren[target] = false;
    gCuffed[target] = false;
    SetPlayerSpecialAction(target, SPECIAL_ACTION_NONE);
    if (!gTased[target]) TogglePlayerControllable(target, true);
}

static LockerVrati(playerid)
{
    for (new i = 0; i < sizeof gLocker; i++)
    {
        if (!(gLockerUzeo[playerid] & (1 << i))) continue;
        new item = gLocker[i][ORMAR_PREDMET], ammoItem = gItems[item][ITEM_AMMO];
        if (gInv[playerid][item]) GiveItem(playerid, item, -1);
        if (ammoItem != -1)
        {
            new n = min(gLocker[i][ORMAR_METCI], gInv[playerid][ammoItem]);
            if (n) GiveItem(playerid, ammoItem, -n);
        }
        if (gLockerVani[i] > 0) gLockerVani[i]--;
        LogLocker(playerid, item, 1, 0);
    }
    gLockerUzeo[playerid] = 0;
}

PolicijaDisconnect(playerid, bool:izlaz)
{
    gPdMeni[playerid] = 0;
    gPdMeniToken[playerid]++;
    gPdPoziv[playerid] = PD_POZIV_NEMA;
    gPdPozivGen[playerid]++;
    if (izlaz && (gCuffed[playerid] || gTased[playerid] || gDragBy[playerid]) && !gJailTime[playerid])
    {
        new zvjezdice = gWanted[playerid] > 0 ? gWanted[playerid] : 1, globa = zvjezdice * ZATVOR_GLOBA_PO_ZVJEZDICI;
        gJailTime[playerid] = (zvjezdice * ZATVOR_MIN_PO_ZVJEZDICI + BIJEG_DODATNO_MIN) * 60;
        gJailZvjezdice[playerid] = zvjezdice;
        SaveJail(playerid);
        SetWanted(playerid, 0);
        if (globa > gNovac[playerid]) globa = gNovac[playerid];
        if (globa > 0) DajNovac(playerid, -globa);
        new zapis[24];
        format(zapis, sizeof zapis, "%d min (bijeg)", gJailTime[playerid] / 60);
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO police_records (account, type, reason, officer, created) VALUES (%d, %d, '%q', 'LSPD', %d)", gAccountId[playerid], ZAPIS_UHICENJE, zapis, gettime()));
    }
    if (gTased[playerid]) TogglePlayerControllable(playerid, true);
    gTased[playerid] = false;
    if (gDragging[playerid]) StopDrag(gDragging[playerid] - 1);
    StopDrag(playerid);
    gDragNakon[playerid] = 0;
    gPredajaDo[playerid] = 0;
    gNisanObavijest[playerid] = 0;
    gIzvlaci[playerid] = 0;
    gTaserZadnji[playerid] = 0;
    gMegafonZvuk[playerid] = 0;
    if (gPritvorV[playerid]) PritvorStani(playerid, true);
    gPritvoren[playerid] = false;
    gCuffed[playerid] = false;
    VratiOpremu(playerid, false);
    if (!izlaz) return;
    LocateStop(playerid);
    if (gOnDuty[playerid]) LockerVrati(playerid);
    gOnDuty[playerid] = false;
    gLockerUzeo[playerid] = 0;
    gPdSkin[playerid] = 0;
    gPdPresvlaci[playerid]++;
    if (gJailTime[playerid]) SaveJail(playerid);
    gWanted[playerid] = 0;
    gPrekrsajPrvi[playerid] = gPrekrsajZadnji[playerid] = 0;
    gJailTime[playerid] = 0;
    gZatvorCelija[playerid] = -1;
}

forward DragTick();
public DragTick()
{
    ZatvorEskortaTick();
    if (!gDragCount) return;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gDragging[i]) continue;
        new t = gDragging[i] - 1, Float:x, Float:y, Float:z, Float:a, Float:tx, Float:ty, Float:tz;
        GetPlayerPos(i, x, y, z);
        GetPlayerPos(t, tx, ty, tz);
        new Float:d = VectorSize(x - tx, y - ty, 0.0);
        if (GetPlayerInterior(t) == GetPlayerInterior(i) && GetPlayerVirtualWorld(t) == GetPlayerVirtualWorld(i) && d <= VUCA_TELEPORT && floatabs(z - tz) < 2.0)
        {
            if (d > VUCA_HOD)
            {
                new hod = d > VUCA_TRCI ? 2 : 1;
                SetPlayerFacingAngle(t, atan2(tx - x, y - ty));
                if (gDragHoda[t] != hod)
                {
                    if (!gDragHoda[t]) TogglePlayerControllable(t, true);
                    ApplyAnimation(t, "PED", hod == 2 ? ("run_civi") : ("WALK_civi"), 4.1, true, true, true, false, 0, SYNC_ALL);
                }
                gDragHoda[t] = hod;
            }
            else if (gDragHoda[t])
            {
                gDragHoda[t] = 0;
                ClearAnimations(t, SYNC_ALL);
                VratiLisice(t);
                TogglePlayerControllable(t, false);
            }
            continue;
        }
        GetPlayerFacingAngle(i, a);
        x += VUCA_RAZMAK * floatsin(a, degrees);
        y -= VUCA_RAZMAK * floatcos(a, degrees);
        if (GetPlayerInterior(t) != GetPlayerInterior(i)) SetPlayerInterior(t, GetPlayerInterior(i));
        if (GetPlayerVirtualWorld(t) != GetPlayerVirtualWorld(i)) SetPlayerVirtualWorld(t, GetPlayerVirtualWorld(i));
        if (gDragHoda[t]) TogglePlayerControllable(t, false);
        gDragHoda[t] = 0;
        ClearAnimations(t, SYNC_ALL);
        VratiLisice(t);
        SetPlayerPos(t, x, y, z);
        SetPlayerFacingAngle(t, a);
    }
}

static bool:SjedaloSlobodno(v, sjedalo)
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (IsPlayerConnected(i) && IsPlayerInVehicle(i, v) && GetPlayerVehicleSeat(i) == sjedalo) return false;
    return true;
}

PolicijaStateChange(playerid, PLAYER_STATE:newstate)
{
    if (newstate != PLAYER_STATE_DRIVER) PdMeniZatvori(playerid);
    if (newstate == PLAYER_STATE_ONFOOT)
    {
        VratiLisice(playerid);
        if (gPritvoren[playerid])
        {
            gPritvoren[playerid] = false;
            if (!gTased[playerid]) TogglePlayerControllable(playerid, true);
        }
        new p = gDragNakon[playerid] - 1;
        gDragNakon[playerid] = 0;
        if (p >= 0 && IsPlayerConnected(p) && gCuffed[playerid] && !gDragging[p] && !gDragBy[playerid] && GetPlayerState(p) == PLAYER_STATE_ONFOOT) PocniDrag(p, playerid);
    }
    if ((newstate != PLAYER_STATE_DRIVER && newstate != PLAYER_STATE_PASSENGER) || !gDragging[playerid]) return;
    new t = gDragging[playerid] - 1, v = GetPlayerVehicleID(playerid);
    StopDrag(t);
    for (new s = GetVehicleSeats(GetVehicleModel(v)) - 1; s >= 1; s--)
    {
        if (!SjedaloSlobodno(v, s)) continue;
        PritvorKreni(t, v, s);
        return;
    }
}

static bool:PritvorBlokiran(t, Float:x, Float:y, Float:z, izuzmi = INVALID_PLAYER_ID)
{
    new bool:blok = false, sad = GetTickCount();
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (i == t || i == izuzmi || !IsPlayerConnected(i) || GetPlayerState(i) != PLAYER_STATE_ONFOOT || GetPlayerVirtualWorld(i) != GetPlayerVirtualWorld(t)) continue;
        new Float:ix, Float:iy, Float:iz;
        GetPlayerPos(i, ix, iy, iz);
        if (VectorSize(ix - x, iy - y, 0.0) > PRITVOR_PROSTOR || floatabs(iz - z) > 2.0) continue;
        blok = true;
        if (IsPlayerNPC(i) || sad - gPritvorMakni[i] < 2000) continue;
        gPritvorMakni[i] = sad;
        IgraObavijest(i, T(i, "POLICIJA"), PD_BOJA, T(i, "Maknite se od vrata vozila."), 2000);
    }
    return blok;
}

static PritvorUlazi(t, v, s, Float:x, Float:y, Float:z)
{
    new Float:a;
    GetVehicleZAngle(v, a);
    SetPlayerSpecialAction(t, SPECIAL_ACTION_NONE);
    ClearAnimations(t, SYNC_ALL);
    SetPlayerPos(t, x, y, z);
    SetPlayerFacingAngle(t, a);
    TogglePlayerControllable(t, true);
    gPritvoren[t] = true;
    ApplyAnimation(t, "PED", s % 2 ? ("CAR_getin_RHS") : ("CAR_getin_LHS"), 4.1, false, true, true, true, 0, SYNC_ALL);
    SetTimerEx("PolicijaUbaciKraj", PRITVOR_ULAZ_MS, false, "iiiii", t, gAccountId[t], v, s, 0);
    SetTimerEx("PritvorZatvori", PRITVOR_ULAZ_MS + PRITVOR_ZATVORI_MS, false, "ii", v, s);
}

Pritvoren(playerid)
{
    return gPritvoren[playerid];
}

forward PolicijaUbaciKraj(t, racun, v, sjedalo, pokusaj);
public PolicijaUbaciKraj(t, racun, v, sjedalo, pokusaj)
{
    if (!IsPlayerConnected(t) || gAccountId[t] != racun || !gPritvoren[t] || !GetVehicleModel(v) || IsPlayerInVehicle(t, v)) return;
    if (pokusaj >= 4 || (!pokusaj && !SjedaloSlobodno(v, sjedalo)))
    {
        gPritvoren[t] = false;
        VratiLisice(t);
        TogglePlayerControllable(t, true);
        return;
    }
    SetPlayerSpecialAction(t, SPECIAL_ACTION_NONE);
    TogglePlayerControllable(t, false);
    PutPlayerInVehicle(t, v, sjedalo);
    SetTimerEx("PolicijaUbaciKraj", 400, false, "iiiii", t, racun, v, sjedalo, pokusaj + 1);
}

bool:TaserPogodak(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid)
{
    if (!gTaser[playerid] || weaponid != WEAPON_SILENCED) return false;
    SetTimerEx("TaserNapuni", TASER_NAPUNI_MS, false, "ii", playerid, gAccountId[playerid]);
    SetTimerEx("TaserNapuni", TASER_NAPUNI_MS * 5, false, "ii", playerid, gAccountId[playerid]);
    new sad = GetTickCount();
    if (gTaserZadnji[playerid] && sad - gTaserZadnji[playerid] < TASER_PUNJENJE_MS)
    {
        if (sad - gTaserPoruka[playerid] >= 1000)
        {
            new tekst[64];
            gTaserPoruka[playerid] = sad;
            format(tekst, sizeof tekst, T(playerid, "Taser se puni... %.1f s"), float(TASER_PUNJENJE_MS - (sad - gTaserZadnji[playerid])) / 1000.0);
            IgraObavijest(playerid, T(playerid, "Taser"), PD_BOJA, tekst, 1200);
        }
        return true;
    }
    gTaserZadnji[playerid] = sad;
    SetTimerEx("TaserPunjenjeTick", 100, false, "ii", playerid, gAccountId[playerid]);
    if (hittype != BULLET_HIT_TYPE_PLAYER || !gUlogiran[hitid] || gTased[hitid] || IsPlayerInAnyVehicle(hitid) || IsRanjen(hitid)) return true;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(hitid, x, y, z);
    if (!IsPlayerInRangeOfPoint(playerid, TASER_DOMET, x, y, z)) return true;
    gTased[hitid] = true;
    TogglePlayerControllable(hitid, false);
    ApplyAnimation(hitid, "PED", "FLOOR_hit_f", 4.1, false, false, false, true, 0);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s pogada %s taserom.", GetRPIme(playerid), GetRPIme(hitid), 1);
    SetTimerEx("TaserEnd", TASER_MS, false, "ii", hitid, gAccountId[hitid]);
    return true;
}

TaserPunjenje(playerid)
{
    if (!gTaserZadnji[playerid]) return -1;
    new proslo = GetTickCount() - gTaserZadnji[playerid];
    if (proslo >= TASER_PUNJENJE_MS) return -1;
    return proslo * 100 / TASER_PUNJENJE_MS;
}

forward TaserPunjenjeTick(playerid, racun);
public TaserPunjenjeTick(playerid, racun)
{
    if (!IsPlayerConnected(playerid) || gAccountId[playerid] != racun) return;
    StetaOsvjeziTrake(playerid);
    if (TaserPunjenje(playerid) >= 0) SetTimerEx("TaserPunjenjeTick", 100, false, "ii", playerid, racun);
}

forward TaserNapuni(playerid, racun);
public TaserNapuni(playerid, racun)
{
    if (!IsPlayerConnected(playerid) || gAccountId[playerid] != racun || !gTaser[playerid]) return;
    GivePlayerWeapon(playerid, WEAPON_SILENCED, TASER_METAK);
    SetPlayerAmmo(playerid, WEAPON_SILENCED, TASER_METAK);
}

forward TaserEnd(playerid, racun);
public TaserEnd(playerid, racun)
{
    if (gAccountId[playerid] != racun || !gTased[playerid]) return;
    gTased[playerid] = false;
    ClearAnimations(playerid);
    if (!gDragBy[playerid]) TogglePlayerControllable(playerid, true);
    VratiLisice(playerid);
}

static bool:LockerProvjera(playerid)
{
    if (!HqProvjera(playerid)) return false;
    if (IsPlayerInRangeOfPoint(playerid, HQ_DOMET, LOCKER_POS)) return true;
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod ormara."));
    return false;
}

CMD:duty(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    new tip = gOrg[playerid] ? GetOrgTip(gOrg[playerid]) : -1;
    if (tip != ORG_LSPD && tip != ORG_MEDICINSKA && tip != ORG_VATROGASCI && tip != ORG_TAKSI && tip != ORG_MEHANICAR) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate ovlasti za ovu naredbu."));
    if (IsRanjen(playerid) || ImaLisice(playerid)) return 1;
    if (tip != ORG_TAKSI && tip != ORG_MEHANICAR && !HqProvjera(playerid)) return 1;
    if (tip == ORG_LSPD && !IsPlayerInRangeOfPoint(playerid, HQ_DOMET, DUTY_POS)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod mjesta za duznost."));
    gOnDuty[playerid] = !gOnDuty[playerid];
    if (!gOnDuty[playerid])
    {
        VratiOpremu(playerid, true);
        LockerVrati(playerid);
    }
    if (tip == ORG_LSPD) PdPresvuci(playerid);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, gOnDuty[playerid] ? ("* %s dolazi na duznost.") : ("* %s odlazi s duznosti."), GetRPIme(playerid), "", 1);
    return 1;
}

CMD:wanted(playerid, params[])
{
    if (!DutyProvjera(playerid, ORG_LSPD)) return 1;
    if (!params[0])
    {
        new list[1024], row[64], len, broj = 0;
        format(list, sizeof list, "%s	%s
", T(playerid, "Ime"), T(playerid, "Potjernica"));
        len = strlen(list);
        for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
        {
            if (!gUlogiran[i] || !gWanted[i]) continue;
            format(row, sizeof row, "%s	{FF3B3B}%d", GetRPIme(i), gWanted[i]);
            if (DodajStupac(list, len, row)) broj++;
        }
        if (!broj) return ObavijestInfo(playerid, T(playerid, "Trazeni"), T(playerid, "Nitko nije trazen."));
        return PrikaziDialog(playerid, DLG_NONE, DIALOG_STYLE_TABLIST_HEADERS, T(playerid, "Trazeni"), list, T(playerid, "Zatvori"));
    }
    new idx = 0, p1[32], p2[8], razlog[64];
    if (!SljedeciParam(params, idx, p1) || !SljedeciParam(params, idx, p2) || !ProvjeriBroj(p2))
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /wanted [id/ime] [razina 1-6] [razlog]"));
    RestParam(params, idx, razlog);
    RemoveBoje(razlog);
    if (!razlog[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /wanted [id/ime] [razina 1-6] [razlog]"));
    new target = FindPlayer(p1), razina = strval(p2);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    if (razina < 1 || razina > WANTED_MAX) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /wanted [id/ime] [razina 1-6] [razlog]"));
    if (razina <= gWanted[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Razina mora biti veca od trenutne (%d)."), gWanted[target]);
    SetWanted(target, razina);
    new zapis[80];
    format(zapis, sizeof zapis, "%d - %s", razina, razlog);
    MdtZapis(gAccountId[target], ZAPIS_POTJERNICA, zapis, playerid);
    SendClientMessage(playerid, COLOR_INFO, T(playerid, "%s je sada trazen, razina %d."), GetRPIme(target), razina);
    SendClientMessage(target, COLOR_ERROR, T(target, "Policija vas trazi, razina %d."), razina);
    return 1;
}

CMD:unwanted(playerid, params[])
{
    if (!gAdmin[playerid])
    {
        if (!DutyProvjera(playerid, ORG_LSPD)) return 1;
        if (!(gOrgPerms[playerid] & PERM_LEADER)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Potjernicu moze skinuti samo lider."));
    }
    new idx = 0, p1[32];
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [id/ime]"));
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    SetWanted(target, 0);
    SendClientMessage(playerid, COLOR_INFO, T(playerid, "%s vise nije trazen."), GetRPIme(target));
    return 1;
}

CMD:cuff(playerid, params[])
{
    if (!SluzbaProvjera(playerid, ORG_LSPD)) return 1;
    new target = SluzbaTarget(playerid, params);
    if (target == INVALID_PLAYER_ID) return 1;
    if (IsRanjen(target)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac je ranjen."));
    if (target == playerid) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete to napraviti sami sebi."));
    if (GetPlayerState(target) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac mora biti pjeske."));
    gCuffed[target] = true;
    SetPlayerArmedWeapon(target, WEAPON_FIST);
    SetPlayerSpecialAction(target, SPECIAL_ACTION_CUFFED);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s stavlja lisice na %s.", GetRPIme(playerid), GetRPIme(target), 1);
    return 1;
}

CMD:uncuff(playerid, params[])
{
    if (!SluzbaProvjera(playerid, ORG_LSPD)) return 1;
    new target = SluzbaTarget(playerid, params);
    if (target == INVALID_PLAYER_ID) return 1;
    if (!gCuffed[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "%s nema lisice."), GetRPIme(target));
    SkiniLisice(target);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s skida lisice s %s.", GetRPIme(playerid), GetRPIme(target), 1);
    return 1;
}

CMD:drag(playerid, params[])
{
    if (!SluzbaProvjera(playerid, ORG_LSPD)) return 1;
    if (gDragging[playerid])
    {
        new t = gDragging[playerid] - 1;
        StopDrag(t);
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s pusta %s.", GetRPIme(playerid), GetRPIme(t), 1);
        return 1;
    }
    new target = SluzbaTarget(playerid, params);
    if (target == INVALID_PLAYER_ID) return 1;
    if (target == playerid) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete to napraviti sami sebi."));
    if (!gCuffed[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "%s nema lisice."), GetRPIme(target));
    if (ZatvorVodi(target)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Osumnjicenog vodi zatvorski policajac."));
    if (gDragBy[target] || GetPlayerState(target) != PLAYER_STATE_ONFOOT || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac mora biti pjeske."));
    PocniDrag(playerid, target);
    return 1;
}

static PocniDrag(playerid, target)
{
    gDragBy[target] = playerid + 1;
    gDragging[playerid] = target + 1;
    gDragCount++;
    TogglePlayerControllable(target, false);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s vuce %s.", GetRPIme(playerid), GetRPIme(target), 1);
}

static bool:CetiriSjedala(model)
{
    new s = GetVehicleSeats(model);
    return s == 3 || s == 4;
}

static PolicijaVozilo(playerid)
{
    new najblize = 0, Float:naj = PD_VOZILO_DOMET, Float:x, Float:y, Float:z;
    for (new v = 1; v < MAX_VEHICLES; v++)
    {
        if (!GetVehicleModel(v) || GetOrgTip(gOrgVehOrg[v]) != ORG_LSPD || GetVehicleVirtualWorld(v) != GetPlayerVirtualWorld(playerid) || !CetiriSjedala(GetVehicleModel(v))) continue;
        GetVehiclePos(v, x, y, z);
        new Float:d = GetPlayerDistanceFromPoint(playerid, x, y, z);
        if (d >= naj) continue;
        naj = d;
        najblize = v;
    }
    return najblize;
}

CMD:detain(playerid, params[])
{
    if (!SluzbaProvjera(playerid, ORG_LSPD)) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjeske."));
    new target = SluzbaTarget(playerid, params);
    if (target == INVALID_PLAYER_ID) return 1;
    if (target == playerid) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete to napraviti sami sebi."));
    if (!gCuffed[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "%s nema lisice."), GetRPIme(target));
    if (GetPlayerState(target) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac mora biti pjeske."));
    if (gPritvorV[target] || gPritvoren[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac se vec odvodi do vozila."));
    new v = PolicijaVozilo(playerid);
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod policijskog vozila s cetiri sjedala."));
    new s = PritvorSjedalo(v, playerid);
    if (s == -1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "U vozilu nema slobodnog mjesta."));
    if (gDragBy[target]) StopDrag(target);
    PritvorKreni(target, v, s);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s smjesta %s u vozilo.", GetRPIme(playerid), GetRPIme(target), 1);
    return 1;
}

static PritvorSjedalo(v, playerid)
{
    new Float:vx, Float:vy, Float:vz, Float:a, Float:px, Float:py, Float:pz;
    GetVehiclePos(v, vx, vy, vz);
    GetVehicleZAngle(v, a);
    GetPlayerPos(playerid, px, py, pz);
    new prvo = (px - vx) * floatcos(a, degrees) + (py - vy) * floatsin(a, degrees) < 0.0 ? 2 : 3;
    for (new k = 0; k < 2; k++)
    {
        new s = k ? 5 - prvo : prvo;
        if (!SjedaloSlobodno(v, s)) continue;
        new zauzeto = false;
        for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gPritvorV[i] == v && gPritvorSjedalo[i] == s) { zauzeto = true; break; }
        if (!zauzeto) return s;
    }
    return -1;
}

static PritvorVrata(v, s, stanje)
{
    new fl, fr, rl, rr;
    GetVehicleParamsCarDoors(v, fl, fr, rl, rr);
    switch (s)
    {
        case 0: fl = stanje;
        case 1: fr = stanje;
        case 2: rl = stanje;
        default: rr = stanje;
    }
    SetVehicleParamsCarDoors(v, fl, fr, rl, rr);
}

static PritvorTocka(v, s, &Float:px, &Float:py)
{
    new Float:sx, Float:sy, Float:sz, Float:vx, Float:vy, Float:vz, Float:a;
    GetVehicleModelInfo(GetVehicleModel(v), s < 2 ? VEHICLE_MODEL_INFO_FRONTSEAT : VEHICLE_MODEL_INFO_REAR_SEAT, sx, sy, sz);
    GetVehiclePos(v, vx, vy, vz);
    GetVehicleZAngle(v, a);
    new Float:ox = (s % 2 ? 1.0 : -1.0) * (floatabs(sx) + 1.0);
    px = vx + ox * floatcos(a, degrees) - sy * floatsin(a, degrees);
    py = vy + ox * floatsin(a, degrees) + sy * floatcos(a, degrees);
}

static PritvorKreni(t, v, s)
{
    gPritvorV[t] = v;
    gPritvorSjedalo[t] = s;
    gPritvorPocetak[t] = GetTickCount();
    gPritvorHoda[t] = false;
    TogglePlayerControllable(t, false);
    PritvorVrata(v, s, 1);
    gPritvorTimer[t] = SetTimerEx("PritvorTick", PRITVOR_MS, true, "ii", t, gAccountId[t]);
}

static PritvorStani(t, bool:pusti)
{
    KillTimer(gPritvorTimer[t]);
    if (gPritvorHoda[t]) ClearAnimations(t, SYNC_ALL);
    gPritvorHoda[t] = false;
    VratiLisice(t);
    if (pusti)
    {
        if (GetVehicleModel(gPritvorV[t])) PritvorVrata(gPritvorV[t], gPritvorSjedalo[t], 0);
        if (IsPlayerConnected(t) && !gTased[t]) TogglePlayerControllable(t, true);
    }
    gPritvorV[t] = 0;
}

forward PritvorTick(t, racun);
public PritvorTick(t, racun)
{
    if (!IsPlayerConnected(t) || gAccountId[t] != racun || !gPritvorV[t]) return;
    new v = gPritvorV[t], s = gPritvorSjedalo[t];
    if (!GetVehicleModel(v) || !gCuffed[t] || gDragBy[t] || GetPlayerState(t) != PLAYER_STATE_ONFOOT || GetVehicleVirtualWorld(v) != GetPlayerVirtualWorld(t))
    {
        PritvorStani(t, true);
        return;
    }
    new Float:px, Float:py, Float:x, Float:y, Float:z;
    PritvorTocka(v, s, px, py);
    GetPlayerPos(t, x, y, z);
    new Float:d = VectorSize(px - x, py - y, 0.0);
    new trajanje = GetTickCount() - gPritvorPocetak[t];
    if (d <= PRITVOR_VRATA || d > VUCA_TELEPORT || trajanje > PRITVOR_MAX_MS)
    {
        if (!SjedaloSlobodno(v, s))
        {
            PritvorStani(t, true);
            return;
        }
        if (trajanje < PRITVOR_CEKAJ_MS && PritvorBlokiran(t, px, py, z))
        {
            if (!gPritvorHoda[t]) return;
            gPritvorHoda[t] = false;
            ClearAnimations(t, SYNC_ALL);
            VratiLisice(t);
            TogglePlayerControllable(t, false);
            return;
        }
        PritvorStani(t, false);
        PritvorUlazi(t, v, s, px, py, z);
        return;
    }
    SetPlayerFacingAngle(t, atan2(x - px, py - y));
    if (gPritvorHoda[t]) return;
    gPritvorHoda[t] = true;
    TogglePlayerControllable(t, true);
    ApplyAnimation(t, "PED", "WALK_civi", 4.1, true, true, true, false, 0, SYNC_ALL);
}

forward NisanTick();
public NisanTick()
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i] || !gOnDuty[i] || GetPlayerState(i) != PLAYER_STATE_ONFOOT) continue;
        new WEAPON:w = GetPlayerWeapon(i);
        if (w < WEAPON_COLT45 || w > WEAPON_SNIPER) continue;
        new t = GetPlayerTargetPlayer(i);
        if (t == INVALID_PLAYER_ID || t == i || !gUlogiran[t] || gCuffed[t] || gOnDuty[t] || IsRanjen(t) || GetPlayerState(t) != PLAYER_STATE_ONFOOT) continue;
        new sad = GetTickCount();
        gPredajaDo[t] = sad + PREDAJA_MS;
        if (gNisanObavijest[t] && sad - gNisanObavijest[t] < NISAN_PONOVNO_MS) continue;
        gNisanObavijest[t] = sad;
        IgraObavijest(t, T(t, "POLICIJA"), PD_BOJA, T(t, "Policajac je uperio oruzje u vas."));
        Savjet(t, T(t, "~y~Y ~w~predaj se"), PREDAJA_MS);
    }
}

bool:PredajaKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!(newkeys & KEY_YES) || (oldkeys & KEY_YES) || !gPredajaDo[playerid] || GetTickCount() - gPredajaDo[playerid] >= 0) return false;
    if (gCuffed[playerid] || IsRanjen(playerid) || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return false;
    gPredajaDo[playerid] = 0;
    SavjetMakni(playerid);
    RukeGore(playerid);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s dize ruke i predaje se.", GetRPIme(playerid), "", 1);
    return true;
}

forward PritvorZatvori(v, s);
public PritvorZatvori(v, s)
{
    if (GetVehicleModel(v)) PritvorVrata(v, s, 0);
}

CMD:dragout(playerid, params[])
{
    if (!SluzbaProvjera(playerid, ORG_LSPD)) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjeske."));
    if (gDragging[playerid]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vec nekoga vucete."));
    new target = SluzbaTarget(playerid, params);
    if (target == INVALID_PLAYER_ID) return 1;
    if (target == playerid) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete to napraviti sami sebi."));
    if (!IsPlayerInAnyVehicle(target)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije u vozilu."));
    if (gIzvlaci[target]) return 1;
    new v = GetPlayerVehicleID(target), s = GetPlayerVehicleSeat(target), Float:x, Float:y, Float:z, Float:px, Float:py, Float:pz;
    if (gPritvoren[target]) TogglePlayerControllable(target, true);
    if (s >= 0 && s <= 3) PritvorVrata(v, s, 1);
    GetPlayerPos(target, x, y, z);
    GetPlayerPos(playerid, px, py, pz);
    SetPlayerFacingAngle(playerid, atan2(px - x, y - py));
    if (!gCuffed[target]) ApplyAnimation(playerid, "PED", s % 2 ? ("CAR_pullout_RHS") : ("CAR_pullout_LHS"), 4.1, false, false, false, false, 0, SYNC_ALL);
    gIzvlaci[target] = playerid + 1;
    SetTimerEx("IzvlaciKraj", IZVLACI_MS, false, "iiiiii", target, gAccountId[target], playerid, v, s, 0);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, gCuffed[target] ? ("* %s otvara vrata i izvodi %s iz vozila.") : ("* %s izvlaci %s iz vozila."), GetRPIme(playerid), GetRPIme(target), 1);
    return 1;
}

forward IzvlaciKraj(target, racun, playerid, v, s, pokusaj);
public IzvlaciKraj(target, racun, playerid, v, s, pokusaj)
{
    new bool:ceka = IsPlayerConnected(target) && gAccountId[target] == racun && IsPlayerInVehicle(target, v);
    if (ceka && s >= 0 && s <= 3 && pokusaj < IZVLACI_CEKAJ)
    {
        new Float:px, Float:py, Float:vx, Float:vy, Float:vz;
        PritvorTocka(v, s, px, py);
        GetVehiclePos(v, vx, vy, vz);
        if (PritvorBlokiran(target, px, py, vz, playerid))
        {
            SetTimerEx("IzvlaciKraj", 300, false, "iiiiii", target, racun, playerid, v, s, pokusaj + 1);
            return;
        }
    }
    if (s >= 0 && s <= 3) SetTimerEx("PritvorZatvori", IZVLACI_ZATVORI_MS, false, "ii", v, s);
    if (!IsPlayerConnected(target) || gAccountId[target] != racun) return;
    gIzvlaci[target] = 0;
    if (!ceka) return;
    RemovePlayerFromVehicle(target);
    if (gCuffed[target] && IsPlayerConnected(playerid)) gDragNakon[target] = playerid + 1;
}

CMD:taser(playerid, params[])
{
    if (!DutyProvjera(playerid, ORG_LSPD)) return 1;
    if (gTaser[playerid])
    {
        VratiOpremu(playerid, true);
        if (GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) ApplyAnimation(playerid, "SILENCED", "Silence_reload", 4.1, false, true, true, false, 0, SYNC_ALL);
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s sprema taser.", GetRPIme(playerid), "", 1);
        return 1;
    }
    TaserIzvadi(playerid);
    return 1;
}

TaserIzvadi(playerid)
{
    if (gTaser[playerid]) return;
    if (PrRadioNaRamenu(playerid))
    {
        ObavijestGreska(playerid, T(playerid, "Ne mozete dok nosite radio."));
        return;
    }
    CigaretaUgasi(playerid);
    OruzjeSpremiSve(playerid);
    gTaser[playerid] = true;
    if (GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) ApplyAnimation(playerid, "COLT45", "colt45_reload", 4.1, false, true, true, false, 0, SYNC_ALL);
    GivePlayerWeapon(playerid, WEAPON_SILENCED, TASER_METAK);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s vadi taser.", GetRPIme(playerid), "", 1);
}

TaserSpremi(playerid)
{
    VratiOpremu(playerid, true);
}

bool:Zaustavljen(playerid)
{
    return gTased[playerid] || gCuffed[playerid] || IsRanjen(playerid);
}

TaserAktivan(playerid)
{
    return gTaser[playerid];
}

PolicijaSkin(playerid)
{
    if (!gOrg[playerid] || GetOrgTip(gOrg[playerid]) != ORG_LSPD) return -1;
    if (!gOnDuty[playerid]) return 0;
    if (gPdSkin[playerid]) return gPdSkin[playerid];
    return gOrgPerms[playerid] & PERM_LEADER ? PD_SKIN_SERIF : PD_SKIN_POLICAJAC;
}

static PdSkinBroj(playerid)
{
    return gOrgPerms[playerid] & PERM_LEADER ? sizeof gPdSkinovi : sizeof gPdSkinovi - 1;
}

static PdPresvuci(playerid)
{
    ApplyAnimation(playerid, "COP_AMBIENT", "Copbrowse_in", 4.1, false, false, false, true, 0, SYNC_ALL);
    SetTimerEx("PdPresvuciTama", PD_PRESVLACI_MS, false, "iii", playerid, gAccountId[playerid], ++gPdPresvlaci[playerid]);
}

forward PdPresvuciTama(playerid, racun, token);
public PdPresvuciTama(playerid, racun, token)
{
    if (!IsPlayerConnected(playerid) || gAccountId[playerid] != racun || token != gPdPresvlaci[playerid]) return;
    Fade(playerid, 0);
    SetTimerEx("PdPresvuciKraj", FADE_SLOJEVA * FADE_KORAK_MS + 100, false, "iii", playerid, racun, token);
}

forward PdPresvuciKraj(playerid, racun, token);
public PdPresvuciKraj(playerid, racun, token)
{
    if (!IsPlayerConnected(playerid) || gAccountId[playerid] != racun) return;
    if (token == gPdPresvlaci[playerid])
    {
        ClearAnimations(playerid, SYNC_ALL);
        SetPlayerSkin(playerid, OdjecaSkinIgraca(playerid));
    }
    Fade(playerid, FADE_SLOJEVA + 1);
}

bool:PolicijaAlt(playerid)
{
    if (!gOrg[playerid] || GetOrgTip(gOrg[playerid]) != ORG_LSPD || GetPlayerInterior(playerid) != LSPD_INT) return false;
    new p[1];
    if (IsPlayerInRangeOfPoint(playerid, HQ_DOMET, DUTY_POS)) cmd_duty(playerid, p);
    else if (IsPlayerInRangeOfPoint(playerid, HQ_DOMET, LOCKER_POS)) cmd_oprema(playerid, p);
    else return false;
    return true;
}

CMD:oprema(playerid, params[])
{
    if (!DutyProvjera(playerid, ORG_LSPD) || !LockerProvjera(playerid)) return 1;
    return PrikaziLocker(playerid);
}

CMD:equipment(playerid, params[]) return cmd_oprema(playerid, params);

static PrikaziLocker(playerid)
{
    new list[256], row[64], len = 0;
    for (new i = 0; i < sizeof gLocker; i++)
    {
        format(row, sizeof row, "%s%s\t%d/%d", (gLockerUzeo[playerid] & (1 << i)) ? ("* ") : (""), T(playerid, gItems[gLocker[i][ORMAR_PREDMET]][ITEM_NAME]), gLocker[i][ORMAR_LIMIT] - gLockerVani[i], gLocker[i][ORMAR_LIMIT]);
        DodajStupac(list, len, row);
    }
    new skin = PolicijaSkin(playerid);
    for (new i = 0, n = PdSkinBroj(playerid); i < n; i++)
    {
        format(row, sizeof row, "%s%s\t", gPdSkinovi[i] == skin ? ("* ") : (""), T(playerid, gPdSkinIme[i]));
        DodajStupac(list, len, row);
    }
    return PrikaziDialog(playerid, DLG_ORMAR, DIALOG_STYLE_TABLIST, T(playerid, "Ormar s oruzjem"), list, T(playerid, "Uzmi/vrati"), T(playerid, "Zatvori"));
}

static LogLocker(playerid, item, kolicina, uzeo)
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO locker_log (org, vrijeme, ime, item, kolicina, uzeo) VALUES (%d, %d, '%q', %d, %d, %d)", gOrg[playerid], gettime(), GetRPIme(playerid), item, kolicina, uzeo));
}

DLG:ormar(playerid, response, listitem)
{
    if (!response || listitem < 0 || !DutyProvjera(playerid, ORG_LSPD) || !LockerProvjera(playerid)) return 1;
    if (listitem >= sizeof gLocker)
    {
        new k = listitem - sizeof gLocker;
        if (k >= PdSkinBroj(playerid) || gPdSkinovi[k] == PolicijaSkin(playerid)) return 1;
        gPdSkin[playerid] = gPdSkinovi[k];
        PdPresvuci(playerid);
        return 1;
    }
    new item = gLocker[listitem][ORMAR_PREDMET], ammoItem = gItems[item][ITEM_AMMO], metci = gLocker[listitem][ORMAR_METCI];
    if (gLockerUzeo[playerid] & (1 << listitem))
    {
        gLockerUzeo[playerid] &= ~(1 << listitem);
        if (!GiveItem(playerid, item, -1)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate tog predmeta."));
        gLockerVani[listitem]--;
        LogLocker(playerid, item, 1, 0);
        new n = ammoItem == -1 ? 0 : min(metci, gInv[playerid][ammoItem]);
        if (n)
        {
            GiveItem(playerid, ammoItem, -n);
            LogLocker(playerid, ammoItem, n, 0);
        }
        return PrikaziLocker(playerid);
    }
    if (gLockerVani[listitem] >= gLocker[listitem][ORMAR_LIMIT]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Tog oruzja vise nema u ormaru."));
    if (!GiveItem(playerid, item, 1)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete nositi toliko."));
    gLockerUzeo[playerid] |= 1 << listitem;
    gLockerVani[listitem]++;
    LogLocker(playerid, item, 1, 1);
    new n = ammoItem == -1 ? 0 : min(metci, gItems[ammoItem][ITEM_MAX] - gInv[playerid][ammoItem]);
    if (n)
    {
        GiveItem(playerid, ammoItem, n);
        LogLocker(playerid, ammoItem, n, 1);
    }
    return PrikaziLocker(playerid);
}

CMD:lockerlog(playerid, params[])
{
    if (!gUlogiran[playerid] || !gOrg[playerid] || GetOrgTip(gOrg[playerid]) < ORG_LEGALNA || !(gOrgPerms[playerid] & PERM_LEADER))
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate ovlasti za ovu naredbu."));
    new list[3072], row[160], vrijeme[16], ime[MAX_PLAYER_NAME + 1], oruzje[64];
    for (new i = 0; i < sizeof gLocker; i++) format(oruzje, sizeof oruzje, "%s%s%d", oruzje, i ? (",") : (""), gLocker[i][ORMAR_PREDMET]);
    format(list, sizeof list, "%s\t%s\t%s\n", T(playerid, "Ime"), T(playerid, "Oruzje"), T(playerid, "Uzeto"));
    new len = strlen(list), DBResult:res = DB_ExecuteQuery(gDB, "SELECT ime, item, SUM(CASE WHEN uzeo THEN kolicina ELSE -kolicina END) AS n, strftime('%%d.%%m. %%H:%%M', MAX(CASE WHEN uzeo THEN vrijeme END), 'unixepoch') FROM locker_log WHERE org = %d AND item IN (%s) GROUP BY ime, item HAVING n > 0 ORDER BY ime, item LIMIT 40", gOrg[playerid], oruzje);
    new bool:ima = DB_GetRowCount(res) > 0;
    if (ima) do
    {
        DB_GetFieldString(res, 0, ime, sizeof ime);
        DB_GetFieldString(res, 3, vrijeme, sizeof vrijeme);
        new n = DB_GetFieldInt(res, 2);
        if (n > 1) format(row, sizeof row, "{FFFFFF}%s\t{FF8A80}%s x%d\t{AAAAAA}%s", ime, T(playerid, gItems[DB_GetFieldInt(res, 1)][ITEM_NAME]), n, vrijeme);
        else format(row, sizeof row, "{FFFFFF}%s\t{FF8A80}%s\t{AAAAAA}%s", ime, T(playerid, gItems[DB_GetFieldInt(res, 1)][ITEM_NAME]), vrijeme);
        DodajStupac(list, len, row);
    } while (DB_SelectNextRow(res));
    DB_FreeResultSet(res);
    if (!ima) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Sve oruzje je vraceno u ormar."));
    return PrikaziDialog(playerid, DLG_NONE, DIALOG_STYLE_TABLIST_HEADERS, T(playerid, "Nevraceno oruzje"), list, T(playerid, "Zatvori"));
}

static GetVozac(v)
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gUlogiran[i] && GetPlayerState(i) == PLAYER_STATE_DRIVER && GetPlayerVehicleID(i) == v) return i;
    return INVALID_PLAYER_ID;
}

CMD:provjeripojas(playerid, params[])
{
    if (!DutyProvjera(playerid, ORG_LSPD)) return 1;
    new target = SluzbaTarget(playerid, params);
    if (target == INVALID_PLAYER_ID) return 1;
    if (!IsPlayerInAnyVehicle(target)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije u vozilu."));
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s provjerava je li %s vezan pojasom.", GetRPIme(playerid), GetRPIme(target), 1);
    return SendClientMessage(playerid, COLOR_INFO, ImaPojas(target) ? T(playerid, "%s je vezan pojasom.") : T(playerid, "%s nije vezan pojasom."), GetRPIme(target));
}

CMD:checkbelt(playerid, params[]) return cmd_provjeripojas(playerid, params);

CMD:stop(playerid, params[])
{
    if (!DutyProvjera(playerid, ORG_LSPD)) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate voziti."));
    new Float:naj = PD_STOP_DOMET, Float:kut, w = PdIspred(playerid, naj);
    GetVehicleZAngle(GetPlayerVehicleID(playerid), kut);
    if (Lik_ZaustaviPromet(playerid, kut, naj, PD_STOP_SIRINA)) PdSignal(playerid);
    else if (w) PdZaustavi(playerid, w);
    else SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ispred vas nema vozila."));
    return 1;
}

static PdIspred(playerid, &Float:naj)
{
    new v = GetPlayerVehicleID(playerid), w = 0, Float:x, Float:y, Float:z, Float:fx, Float:fy;
    VoziloSmjer(v, x, y, z, fx, fy);
    for (new i = 0; i < gVozilaCount; i++)
    {
        new u = gVozila[i], Float:vx, Float:vy, Float:vz;
        if (u == v) continue;
        GetVehiclePos(u, vx, vy, vz);
        vx -= x;
        vy -= y;
        new Float:uz = vx * fx + vy * fy;
        if (uz <= 0.0 || uz >= naj || floatabs(vx * fy - vy * fx) > PD_STOP_SIRINA || floatabs(vz - z) > 4.0) continue;
        if (!TaksiUVoznji(u) && GetVozac(u) == INVALID_PLAYER_ID) continue;
        naj = uz;
        w = u;
    }
    return w;
}

static PdPutnik(v)
{
    new p = GetVozac(v);
    if (p != INVALID_PLAYER_ID) return p;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gUlogiran[i] && GetPlayerVehicleID(i) == v) return i;
    return INVALID_PLAYER_ID;
}

static PdSignal(playerid)
{
    new v = GetPlayerVehicleID(playerid), e, l, a, d, bn, bt, o;
    GetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    SetTimerEx("PdBljesak", PD_BLJESAK_MS, false, "iii", v, PD_BLJESAK_PUTA, l);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s signalizira vozacu da se zaustavi.", GetRPIme(playerid), "", 1);
}

forward PdBljesak(v, n, svjetla);
public PdBljesak(v, n, svjetla)
{
    if (!GetVehicleModel(v)) return;
    new e, l, a, d, bn, bt, o;
    GetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    SetVehicleParamsEx(v, e, n ? n % 2 : svjetla, a, d, bn, bt, o);
    if (n) SetTimerEx("PdBljesak", PD_BLJESAK_MS, false, "iii", v, n - 1, svjetla);
}

static PdZaustavi(playerid, w)
{
    new taksi = TaksiUVoznji(w);
    if (taksi) TaksiNaRub(taksi - 1);
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
        if (gUlogiran[i] && GetPlayerVehicleID(i) == w) IgraObavijest(i, T(i, "POLICIJA"), PD_BOJA, T(i, "Policija vam nalaze da se zaustavite uz rub ceste."));
    PdSignal(playerid);
}

static PdRadio(const msg[], const a[] = "", const b[] = "", const c[] = "")
{
    new tekst[192], red[200];
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i] || !gOrg[i] || GetOrgTip(gOrg[i]) < ORG_LEGALNA || !gOnDuty[i]) continue;
        format(tekst, sizeof tekst, T(i, msg), a, b, c);
        new k = tekst[0] == '[' ? strfind(tekst, "] ") : -1;
        if (k == -1) format(red, sizeof red, "[D] %s", tekst);
        else format(red, sizeof red, "[D] %s", tekst[k + 2]);
        SendLong(i, COLOR_ORG_RADIO, red);
    }
    return 1;
}

RadioZvukBlizu(playerid)
{
    ZvukBlizu(playerid, "radio", CHAT_RANGE);
}

static bool:MegafonVozilo(playerid)
{
    new v = GetPlayerVehicleID(playerid);
    if (v) return GetOrgTip(gOrgVehOrg[v]) == ORG_LSPD;
    new Float:x, Float:y, Float:z;
    for (new u = 1; u < MAX_VEHICLES; u++)
    {
        if (!GetVehicleModel(u) || GetOrgTip(gOrgVehOrg[u]) != ORG_LSPD || GetVehicleVirtualWorld(u) != GetPlayerVirtualWorld(playerid)) continue;
        GetVehiclePos(u, x, y, z);
        if (IsPlayerInRangeOfPoint(playerid, MEGAFON_VOZILO, x, y, z)) return true;
    }
    return false;
}

CMD:megafon(playerid, params[])
{
    if (!DutyProvjera(playerid, ORG_LSPD)) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /m [poruka]"));
    if (!MegafonVozilo(playerid)) return ObavijestGreska(playerid, T(playerid, "Megafon mozete koristiti samo u policijskom vozilu ili pored njega."));
    RemoveBoje(params);
    PosaljiBlizu(playerid, MEGAFON_DOMET, MEGAFON_BOJA, "%s (megafon): %s", GetRPIme(playerid), params, 1);
    new sad = GetTickCount();
    if (gMegafonZvuk[playerid] && sad - gMegafonZvuk[playerid] < MEGAFON_ZVUK_MS) return 1;
    gMegafonZvuk[playerid] = sad;
    ZvukBlizu(playerid, "megafon", MEGAFON_DOMET);
    return 1;
}

CMD:m(playerid, params[]) return cmd_megafon(playerid, params);
CMD:megaphone(playerid, params[]) return cmd_megafon(playerid, params);
CMD:megafono(playerid, params[]) return cmd_megafon(playerid, params);

static bool:PdTipka(KEY:newkeys, KEY:oldkeys, KEY:k)
{
    return (newkeys & k) && !(oldkeys & k);
}

static PdMeniPrikazi(playerid)
{
    new w = gPdMeni[playerid], tablica[12], naslov[48], tekst[320], red[80];
    VoziloTablica(w, tablica);
    format(naslov, sizeof naslov, "%s - %s", gImenaVozila[GetVehicleModel(w) - 400], tablica);
    for (new k = 0; k < PD_MENI_BROJ; k++)
    {
        format(red, sizeof red, T(playerid, gPdMeniOpcija[k]), PD_RADIO_WANTED);
        strcat(tekst, k == gPdMeniOdabir[playerid] ? ("~y~> ") : ("~w~"));
        strcat(tekst, red);
        if (k < PD_MENI_BROJ - 1) strcat(tekst, "~n~");
    }
    MeniPanelPrikazi(playerid, naslov, PD_BOJA, tekst);
}

PdMeniAktivan(playerid)
{
    return gPdMeni[playerid] != 0;
}

static PdMeniZatvori(playerid)
{
    if (!gPdMeni[playerid]) return;
    gPdMeni[playerid] = 0;
    gPdMeniToken[playerid]++;
    MeniPanelSkrij(playerid);
    SavjetMakni(playerid);
}

forward PdMeniIstek(playerid, token);
public PdMeniIstek(playerid, token)
{
    if (token == gPdMeniToken[playerid]) PdMeniZatvori(playerid);
}

bool:PdAltKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!PdTipka(newkeys, oldkeys, KEY_FIRE) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !PolicajacNaDuznosti(playerid)) return false;
    new Float:naj = PD_STOP_DOMET, w = PdIspred(playerid, naj);
    if (!w) return false;
    gPdMeni[playerid] = w;
    gPdMeniOdabir[playerid] = 0;
    gPdMeniStrelica[playerid] = 0;
    PdMeniPrikazi(playerid);
    Savjet(playerid, T(playerid, "~y~~u~/~d~ ~w~odabir~n~~y~ENTER ~w~potvrdi~n~~y~ALT ~w~zatvori"), PD_MENI_MS);
    SetTimerEx("PdMeniIstek", PD_MENI_MS, false, "ii", playerid, ++gPdMeniToken[playerid]);
    return true;
}

PdMeniUpdate(playerid)
{
    if (!gPdMeni[playerid]) return;
    new KEY:k, ud, lr, smjer = 0;
    GetPlayerKeys(playerid, k, ud, lr);
    if (ud != gPdMeniStrelica[playerid]) smjer = ud < 0 ? PD_MENI_BROJ - 1 : ud > 0 ? 1 : 0;
    gPdMeniStrelica[playerid] = ud;
    if (!smjer || !MeniPanelOtvoren(playerid)) return;
    gPdMeniOdabir[playerid] = (gPdMeniOdabir[playerid] + smjer) % PD_MENI_BROJ;
    PdMeniPrikazi(playerid);
}

bool:PdMeniKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gPdMeni[playerid]) return false;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !PolicajacNaDuznosti(playerid) || !MeniPanelOtvoren(playerid))
    {
        PdMeniZatvori(playerid);
        return false;
    }
    if (PdTipka(newkeys, oldkeys, KEY_FIRE) || PdTipka(newkeys, oldkeys, KEY_NO))
    {
        PdMeniZatvori(playerid);
        return true;
    }
    if (!PdTipka(newkeys, oldkeys, KEY_SECONDARY_ATTACK)) return false;
    MeniBlokirajIzlaz(playerid);
    new w = gPdMeni[playerid], k = gPdMeniOdabir[playerid], Float:x, Float:y, Float:z;
    PdMeniZatvori(playerid);
    GetVehiclePos(w, x, y, z);
    if (!GetVehicleModel(w) || GetPlayerDistanceFromPoint(playerid, x, y, z) > PD_MENI_DOMET)
    {
        ObavijestGreska(playerid, T(playerid, "Vozilo vise nije ispred vas."));
        return true;
    }
    switch (k)
    {
        case PD_MENI_TABLICE: PdPozovi(playerid, PD_POZIV_TABLICE, w, PdPutnik(w));
        case PD_MENI_STOP: PdZaustavi(playerid, w);
        case PD_MENI_WANTED:
        {
            new vozac = GetVozac(w);
            if (vozac == INVALID_PLAYER_ID) ObavijestGreska(playerid, T(playerid, "U vozilu nema vozaca."));
            else PdPozovi(playerid, PD_POZIV_WANTED, w, vozac);
        }
    }
    return true;
}

static PdPozovi(playerid, tip, w, meta)
{
    if (gPdPoziv[playerid])
    {
        ObavijestGreska(playerid, T(playerid, "Dispecerka jos obraduje vas zahtjev."));
        return;
    }
    gPdPoziv[playerid] = tip;
    gPdPozivVozilo[playerid] = w;
    gPdPozivModel[playerid] = GetVehicleModel(w);
    gPdPozivMeta[playerid] = meta;
    gPdPozivRacun[playerid] = meta == INVALID_PLAYER_ID ? 0 : gAccountId[meta];
    VoziloTablica(w, gPdPozivTablica[playerid]);
    PdRadio(tip == PD_POZIV_TABLICE ? ("[Radio] %s: Dispecerka, 10-28, provjera tablica %s.") : ("[Radio] %s: Dispecerka, trazim potjernicu za vozaca vozila %s."), GetRPIme(playerid), gPdPozivTablica[playerid]);
    SetTimerEx("PdDispecer", PD_DISPECER_JAVI_MS, false, "iii", playerid, gPdPozivGen[playerid], 0);
}

forward PdDispecer(playerid, gen, faza);
public PdDispecer(playerid, gen, faza)
{
    if (gen != gPdPozivGen[playerid] || !gPdPoziv[playerid]) return;
    new tip = gPdPoziv[playerid], meta = gPdPozivMeta[playerid];
    if (!faza)
    {
        PdRadio(tip == PD_POZIV_TABLICE ? ("[Radio] Dispecerka: 10-4, %s, provjeravam.") : ("[Radio] Dispecerka: 10-4, %s, obradujem zahtjev."), GetRPIme(playerid));
        if (meta != INVALID_PLAYER_ID && IsPlayerConnected(meta)) PlayCrimeReportForPlayer(playerid, meta, tip == PD_POZIV_TABLICE ? PD_ZLOCIN_TABLICE : PD_ZLOCIN_WANTED);
        SetTimerEx("PdDispecer", PD_DISPECER_MS, false, "iii", playerid, gen, 1);
        return;
    }
    gPdPoziv[playerid] = PD_POZIV_NEMA;
    if (tip == PD_POZIV_TABLICE) PdTabliceOdgovor(playerid);
    else PdWantedOdgovor(playerid);
}

static PdTabliceOdgovor(playerid)
{
    new w = gPdPozivVozilo[playerid], model = gPdPozivModel[playerid], vlasnik[MAX_ORG_NAME];
    if (GetVehicleModel(w) != model) return PdRadio("[Radio] Dispecerka: Tablice %s ne postoje u bazi.", gPdPozivTablica[playerid]);
    if (VlasnikIme(w, vlasnik) || GetOrgIme(gOrgVehOrg[w], vlasnik)) PdRadio("[Radio] Dispecerka: Tablice %s, %s, vlasnik %s.", gPdPozivTablica[playerid], gImenaVozila[model - 400], vlasnik);
    else PdRadio("[Radio] Dispecerka: Tablice %s, %s, vozilo Grada Los Santosa.", gPdPozivTablica[playerid], gImenaVozila[model - 400]);
    PdRadio(VoziloRegistrirano(w) ? ("[Radio] Dispecerka: Vozilo je registrirano.") : ("[Radio] Dispecerka: Vozilo nije registrirano."));
    new racun = VoziloVlasnikRacun(w);
    if (!racun) return 1;
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT wanted FROM accounts WHERE id = %d", racun), wanted = DB_GetRowCount(res) ? DB_GetFieldInt(res, 0) : 0, razina[8];
    DB_FreeResultSet(res);
    if (!wanted) return PdRadio("[Radio] Dispecerka: Vlasnik nije trazen.");
    valstr(razina, wanted);
    return PdRadio("[Radio] Dispecerka: Oprez, vlasnik je trazen, razina %s.", razina);
}

static PdWantedOdgovor(playerid)
{
    new t = gPdPozivMeta[playerid], razina[8];
    if (t == INVALID_PLAYER_ID || !IsPlayerConnected(t) || !gUlogiran[t] || gAccountId[t] != gPdPozivRacun[playerid]) return PdRadio("[Radio] Dispecerka: Ne mogu potvrditi vozaca, zahtjev odbijen.");
    if (gWanted[t] >= PD_RADIO_WANTED)
    {
        valstr(razina, gWanted[t]);
        return PdRadio("[Radio] Dispecerka: %s je vec trazen, razina %s.", GetRPIme(t), razina);
    }
    SetWanted(t, PD_RADIO_WANTED);
    new zapis[80];
    format(zapis, sizeof zapis, "%d - Zahtjev preko radija (%s)", PD_RADIO_WANTED, gPdPozivTablica[playerid]);
    MdtZapis(gAccountId[t], ZAPIS_POTJERNICA, zapis, playerid);
    valstr(razina, PD_RADIO_WANTED);
    PdRadio("[Radio] Dispecerka: Potjernica izdana za %s, razina %s. Sve jedinice, pazite na vozilo %s.", GetRPIme(t), razina, gPdPozivTablica[playerid]);
    return SendClientMessage(t, COLOR_ERROR, T(t, "Policija vas trazi, razina %d."), PD_RADIO_WANTED);
}

CMD:arrest(playerid, params[])
{
    if (!DutyProvjera(playerid, ORG_LSPD)) return 1;
    if (!ZatvorKodNpca(playerid)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod zatvorskog policajca."));
    if (gZeStanje != ZE_NISTA) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Zatvorski policajac je zauzet."));
    new idx = 0, p1[32];
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /arrest [id/ime]"));
    new target = SluzbaTarget(playerid, p1);
    if (target == INVALID_PLAYER_ID) return 1;
    if (!gCuffed[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "%s nema lisice."), GetRPIme(target));
    if (!ZatvorKodNpca(target) || GetPlayerState(target) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Osumnjiceni mora biti pored zatvorskog policajca."));
    StopDrag(target);
    VratiOpremu(target, true);
    SpremiSvoOruzje(target);
    ResetPlayerWeapons(target);
    gOnDuty[target] = false;
    new zvjezdice = gWanted[target] > 0 ? gWanted[target] : 1, minuta = zvjezdice * ZATVOR_MIN_PO_ZVJEZDICI, globa = zvjezdice * ZATVOR_GLOBA_PO_ZVJEZDICI;
    if (minuta > ZATVOR_MAX_MIN) minuta = ZATVOR_MAX_MIN;
    if (globa > gNovac[target]) globa = gNovac[target];
    if (globa > 0) DajNovac(target, -globa);
    SetWanted(target, 0);
    gJailTime[target] = minuta * 60;
    gJailZvjezdice[target] = zvjezdice;
    SaveJail(target);
    new zapis[16];
    format(zapis, sizeof zapis, "%d min", minuta);
    MdtZapis(gAccountId[target], ZAPIS_UHICENJE, zapis, playerid);
    PdSefDodaj(gOrg[playerid], zvjezdice * UHICENJE_NAGRADA);
    SendClientMessage(playerid, COLOR_INFO, T(playerid, "U sef organizacije uplaceno je $%d za uhicenje."), zvjezdice * UHICENJE_NAGRADA);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s predaje %s zatvorskom policajcu.", GetRPIme(playerid), GetRPIme(target), 1);
    SendClientMessage(target, COLOR_ERROR, T(target, "Uhiceni ste na %d min."), minuta);
    if (globa > 0) SendClientMessage(target, COLOR_ERROR, T(target, "Platili ste globu od $%d."), globa);
    ZatvorEskortaPocni(target, playerid);
    return 1;
}

CMD:unjail(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    new idx = 0, p1[32];
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /unjail [id/ime]"));
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    if (!gJailTime[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "%s nije u zatvoru."), GetRPIme(target));
    OslobodiIzZatvora(target);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "%s je pusten iz zatvora."), GetRPIme(target));
    return 1;
}

CMD:heal(playerid, params[])
{
    if (gAdmin[playerid] >= ALVL_KICK) return AdminHeal(playerid, params);
    if (IsRanjen(playerid) || !DutyProvjera(playerid, ORG_VATROGASCI)) return 1;
    new target = INVALID_PLAYER_ID, Float:bd = PD_BLIZU, Float:x, Float:y, Float:z;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (i == playerid || !gUlogiran[i] || IsPlayerNPC(i) || GetPlayerVirtualWorld(i) != GetPlayerVirtualWorld(playerid)) continue;
        GetPlayerPos(i, x, y, z);
        new Float:d = GetPlayerDistanceFromPoint(playerid, x, y, z);
        if (d < bd || (d < PD_BLIZU && IsRanjen(i) && (target == INVALID_PLAYER_ID || !IsRanjen(target))))
        {
            bd = d;
            target = i;
        }
    }
    new npc = NpcNajbliziRanjen(playerid, PD_BLIZU);
    if (npc != INVALID_PLAYER_ID && (target == INVALID_PLAYER_ID || !IsRanjen(target)))
    {
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s pruza prvu pomoc ranjenom prolazniku.", GetRPIme(playerid), "", 1);
        HitnaNpcIzlijecen(npc, playerid);
        return 1;
    }
    if (target == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "U blizini nema nikoga kome treba pomoc."));
    if (IsRanjen(target))
    {
        RanjenPonudi(target, playerid);
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Ranjenik odlucuje o pomoci."));
    }
    SetPlayerHealth(target, 100.0);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s pruza prvu pomoc %s.", GetRPIme(playerid), GetRPIme(target), 1);
    return 1;
}

CMD:aparat(playerid, params[])
{
    if (!DutyProvjera(playerid, ORG_VATROGASCI)) return 1;
    GivePlayerWeapon(playerid, WEAPON_FIREEXTINGUISHER, 500);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s uzima aparat za gasenje.", GetRPIme(playerid), "", 1);
    return 1;
}

CMD:kazna(playerid, params[])
{
    if (!DutyProvjera(playerid, ORG_LSPD)) return 1;
    new idx = 0, p1[32], p2[16], razlog[64];
    if (!SljedeciParam(params, idx, p1) || !SljedeciParam(params, idx, p2) || !ProvjeriBroj(p2) || strlen(p2) > 9)
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /kazna [id/ime] [iznos] [razlog]"));
    RestParam(params, idx, razlog);
    RemoveBoje(razlog);
    if (!razlog[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /kazna [id/ime] [iznos] [razlog]"));
    new iznos = strval(p2);
    if (iznos < 1 || iznos > KAZNA_MAX) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Kazna mora biti izmedu $1 i $%d."), KAZNA_MAX);
    new target = SluzbaTarget(playerid, params);
    if (target == INVALID_PLAYER_ID) return 1;
    KaznaDodaj(target, playerid, iznos, razlog);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s ispisuje kaznu za %s.", GetRPIme(playerid), GetRPIme(target), 1);
    SendClientMessage(playerid, COLOR_INFO, T(playerid, "Izdali ste kaznu od $%d igracu %s."), iznos, GetRPIme(target));
    SendClientMessage(target, COLOR_ERROR, T(target, "Dobili ste kaznu od $%d: %s. Platite je u opstini."), iznos, razlog);
    return 1;
}

CMD:fine(playerid, params[]) return cmd_kazna(playerid, params);

static LocateStop(cop)
{
    if (!gLocate[cop]) return;
    gLocate[cop] = 0;
    gLocateGen[cop]++;
    RemovePlayerMapIcon(cop, LOCATE_IKONA);
}

forward LocateTick(cop, gen);
public LocateTick(cop, gen)
{
    if (gen != gLocateGen[cop] || !gLocate[cop]) return;
    new target = gLocate[cop] - 1;
    if (!gUlogiran[cop] || !gOnDuty[cop])
    {
        LocateStop(cop);
        return;
    }
    if (!IsPlayerConnected(target) || !gUlogiran[target] || gAccountId[target] != gLocateRacun[cop])
    {
        LocateStop(cop);
        SendClientMessage(cop, COLOR_ERROR, T(cop, "Signal je izgubljen, pracenje je prekinuto."));
        return;
    }
    new Float:x = gTrag[target][0], Float:y = gTrag[target][1], Float:z = gTrag[target][2];
    if (gTragVrijeme[target]) SetPlayerMapIcon(cop, LOCATE_IKONA, x, y, z, 0, 0xFF3030FF, MAPICON_GLOBAL);
    else RemovePlayerMapIcon(cop, LOCATE_IKONA);
    new bool:ls = x >= 44.6 && x <= 2997.1 && y >= -2893.0 && y <= -768.0;
    SetTimerEx("LocateTick", ls ? LOCATE_LS_MS : LOCATE_VAN_MS, false, "ii", cop, gen);
}

PolicijaLociraj(playerid, target)
{
    LocateStop(playerid);
    gLocate[playerid] = target + 1;
    gLocateRacun[playerid] = gAccountId[target];
    SendClientMessage(playerid, COLOR_INFO, T(playerid, "Pratite %s. Polozaj se osvjezava na karti (MDT za prekid)."), GetRPIme(target));
    if (!gTragVrijeme[target]) SendClientMessage(playerid, COLOR_INFO, T(playerid, "Trenutno nema podataka o lokaciji."));
    LocateTick(playerid, gLocateGen[playerid]);
}

PolicijaLocirajPrekini(playerid)
{
    if (!gLocate[playerid]) return;
    LocateStop(playerid);
    SendClientMessage(playerid, COLOR_INFO, T(playerid, "Pracenje je prekinuto."));
}

PolicijaTrag(target, &Float:x, &Float:y)
{
    x = gTrag[target][0];
    y = gTrag[target][1];
    return gTragVrijeme[target];
}

PolicijaLocira(playerid)
{
    return gLocate[playerid] ? gLocate[playerid] - 1 : INVALID_PLAYER_ID;
}

