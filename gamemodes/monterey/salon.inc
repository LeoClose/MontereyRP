#define SALON_MAX           8
#define SALON_PONUDA        24
#define SALON_DOMET         2.0
#define SALON_SKIN          147
#define SALON_SVIJET        7000
#define SALON_INT           1
#define SALON_TD            5
#define VLASNISTVO_MAX      5
#define VLASNIK_STETA_MIN   300.0
#define VLASNIK_OBNOVA_MS   20000

enum { STD_LIJEVO, STD_DESNO, STD_INFO, STD_KUPI, STD_IZLAZ }
enum E_SALON { bool:slIma, slDb, Float:slX, Float:slY, Float:slZ, Float:slA, Float:slSx, Float:slSy, Float:slSz, Float:slSa,
    slBroj, slModel[SALON_PONUDA], slCijena[SALON_PONUDA], slAktor, slTekst }

static gSalon[SALON_MAX][E_SALON];
static gApSalon[MAX_PLAYERS];
static gUSalonu[MAX_PLAYERS] = { -1, ... }, gSalonIdx[MAX_PLAYERS], gSalonVozilo[MAX_PLAYERS] = { INVALID_VEHICLE_ID, ... }, PlayerText:gSalonTd[MAX_PLAYERS][SALON_TD];
static gVlasnik[MAX_VEHICLES], gVlasnikDb[MAX_VEHICLES], gVlasnikCijena[MAX_VEHICLES], Float:gVlasnikPark[MAX_VEHICLES][4];
static gVlasnikPapuca[MAX_VEHICLES];
static Float:gVlasnikZdravlje[MAX_VEHICLES], gVlasnikOstecenja[MAX_VEHICLES][4], bool:gVlasnikObnova[MAX_VEHICLES], gVlasnikGaraza[MAX_VEHICLES];

static const Float:gSalonAuto[4] = { 617.538, -1.990, 1001.2, 180.0 };
static const Float:gSalonKamera[3] = { 620.9, -7.6, 1002.4 };

static const gSalonPocetna[][2] = {
    { 410, 12000 }, { 404, 14000 }, { 492, 16000 }, { 547, 18000 }, { 540, 20000 }, { 550, 22000 },
    { 445, 24000 }, { 516, 27000 }, { 426, 32000 }, { 400, 38000 }, { 562, 45000 }, { 560, 48000 }
};

InitSalon()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS dealerships (id INTEGER PRIMARY KEY AUTOINCREMENT, x REAL NOT NULL, y REAL NOT NULL, z REAL NOT NULL, a REAL NOT NULL, sx REAL NOT NULL, sy REAL NOT NULL, sz REAL NOT NULL, sa REAL NOT NULL)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS dealership_cars (dealer INTEGER NOT NULL, model INTEGER NOT NULL, price INTEGER NOT NULL, PRIMARY KEY (dealer, model))"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS player_vehicles (id INTEGER PRIMARY KEY AUTOINCREMENT, owner INTEGER NOT NULL, model INTEGER NOT NULL, c1 INTEGER NOT NULL, c2 INTEGER NOT NULL, x REAL NOT NULL, y REAL NOT NULL, z REAL NOT NULL, a REAL NOT NULL, price INTEGER NOT NULL DEFAULT 0, spot INTEGER NOT NULL DEFAULT 0, health REAL NOT NULL DEFAULT 1000, panels INTEGER NOT NULL DEFAULT 0, doors INTEGER NOT NULL DEFAULT 0, lights INTEGER NOT NULL DEFAULT 0, tires INTEGER NOT NULL DEFAULT 0, garage INTEGER NOT NULL DEFAULT 0)"));

    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id, x, y, z, a, sx, sy, sz, sa FROM dealerships ORDER BY id LIMIT %d", SALON_MAX);
    for (new s = 0, n = DB_GetRowCount(res); s < n; s++)
    {
        gSalon[s][slDb] = DB_GetFieldInt(res, 0);
        gSalon[s][slX] = DB_GetFieldFloat(res, 1);
        gSalon[s][slY] = DB_GetFieldFloat(res, 2);
        gSalon[s][slZ] = DB_GetFieldFloat(res, 3);
        gSalon[s][slA] = DB_GetFieldFloat(res, 4);
        gSalon[s][slSx] = DB_GetFieldFloat(res, 5);
        gSalon[s][slSy] = DB_GetFieldFloat(res, 6);
        gSalon[s][slSz] = DB_GetFieldFloat(res, 7);
        gSalon[s][slSa] = DB_GetFieldFloat(res, 8);
        SalonStvori(s);
        DB_SelectNextRow(res);
    }
    DB_FreeResultSet(res);

    res = DB_ExecuteQuery(gDB, "SELECT 1 FROM pragma_table_info('player_vehicles') WHERE name = 'impound'");
    new bool:imaZapljenu = DB_GetRowCount(res) > 0;
    DB_FreeResultSet(res);
    if (!imaZapljenu) DB_FreeResultSet(DB_ExecuteQuery(gDB, "ALTER TABLE player_vehicles ADD COLUMN impound INTEGER NOT NULL DEFAULT 0"));
    res = DB_ExecuteQuery(gDB, "SELECT id, owner, model, c1, c2, x, y, z, a, price, health, panels, doors, lights, tires, garage, impound FROM player_vehicles");
    if (DB_GetRowCount(res)) do
    {
        new v = VlasnickoStvori(DB_GetFieldInt(res, 0), DB_GetFieldInt(res, 1), DB_GetFieldInt(res, 2), DB_GetFieldInt(res, 3), DB_GetFieldInt(res, 4),
            DB_GetFieldFloat(res, 5), DB_GetFieldFloat(res, 6), DB_GetFieldFloat(res, 7), DB_GetFieldFloat(res, 8), DB_GetFieldInt(res, 9));
        if (v == INVALID_VEHICLE_ID) continue;
        gVlasnikZdravlje[v] = DB_GetFieldFloat(res, 10);
        for (new i = 0; i < 4; i++) gVlasnikOstecenja[v][i] = DB_GetFieldInt(res, 11 + i);
        gVlasnikGaraza[v] = DB_GetFieldInt(res, 15);
        gVlasnikPapuca[v] = DB_GetFieldInt(res, 16);
        if (gVlasnikPapuca[v] < 0 || gVlasnikPapuca[v] > 4) VlasnikPostaviPapucu(v, 0);
        VlasnikSmjesti(v);
        if (gVlasnikPapuca[v]) PapucaUcitana(v);
        VlasnikStetaVrati(v);
    } while (DB_SelectNextRow(res));
    DB_FreeResultSet(res);
}

static SalonPonuda(s)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT model, price FROM dealership_cars WHERE dealer = %d ORDER BY price LIMIT %d", gSalon[s][slDb], SALON_PONUDA);
    gSalon[s][slBroj] = DB_GetRowCount(res);
    for (new i = 0; i < gSalon[s][slBroj]; i++)
    {
        gSalon[s][slModel][i] = DB_GetFieldInt(res, 0);
        gSalon[s][slCijena][i] = DB_GetFieldInt(res, 1);
        DB_SelectNextRow(res);
    }
    DB_FreeResultSet(res);
}

static SalonStvori(s)
{
    gSalon[s][slIma] = true;
    gSalon[s][slAktor] = CreateActor(SALON_SKIN, gSalon[s][slX], gSalon[s][slY], gSalon[s][slZ], gSalon[s][slA]);
    SetActorInvulnerable(gSalon[s][slAktor], true);
    gSalon[s][slTekst] = OznakaStvori("Salon automobila", COLOR_ORG, gSalon[s][slX], gSalon[s][slY], gSalon[s][slZ] + 1.2, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0);
    InterakcijaOznaka(gSalon[s][slTekst], 3.0);
    SalonPonuda(s);
}

VlasnickoStvori(db, owner, model, c1, c2, Float:x, Float:y, Float:z, Float:a, cijena)
{
    new v = CreateVehicle(model, x, y, z, a, c1, c2, -1);
    if (v == INVALID_VEHICLE_ID) return v;
    gVlasnik[v] = owner;
    gVlasnikDb[v] = db;
    gVlasnikCijena[v] = cijena;
    gVlasnikPark[v][0] = x;
    gVlasnikPark[v][1] = y;
    gVlasnikPark[v][2] = z;
    gVlasnikPark[v][3] = a;
    gVlasnikZdravlje[v] = 1000.0;
    for (new i = 0; i < 4; i++) gVlasnikOstecenja[v][i] = 0;
    gVlasnikGaraza[v] = 0;
    gVlasnikPapuca[v] = 0;
    TuningPrimijeni(v);
    if (JePrikolica(model)) NamjestajPrikolica(db, v);
    return v;
}

VlasnikVozila(v)
{
    return v > 0 && v < MAX_VEHICLES ? gVlasnik[v] : 0;
}

VlasnikMakni(v)
{
    if (v > 0 && v < MAX_VEHICLES)
    {
        if (gVlasnikPapuca[v]) PapucaVoziloMaknuto(v);
        gVlasnik[v] = gVlasnikDb[v] = gVlasnikCijena[v] = 0;
        gVlasnikPapuca[v] = 0;
    }
}

static VlasnikSmjesti(v)
{
    GarazaSmjesti(v, gVlasnikGaraza[v]);
}

VlasnikPapuca(v)
{
    return v > 0 && v < MAX_VEHICLES && gVlasnik[v] ? gVlasnikPapuca[v] : 0;
}

VlasnikPostaviPapucu(v, kotac)
{
    gVlasnikPapuca[v] = kotac;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE player_vehicles SET impound = %d WHERE id = %d", kotac, gVlasnikDb[v]));
}

VlasnikPapucaPlacena(v)
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE player_vehicles SET impound = -1 WHERE id = %d", gVlasnikDb[v]));
}

VlasnickoSpawn(v)
{
    if (!gVlasnik[v]) return;
    SetVehiclePos(v, gVlasnikPark[v][0], gVlasnikPark[v][1], gVlasnikPark[v][2]);
    SetVehicleZAngle(v, gVlasnikPark[v][3]);
    VlasnikSmjesti(v);
    if (gVlasnik[v] == VLASNIK_PIJACA) VoziloZakljucaj(v, true);
    TuningPrimijeni(v);
    VlasnikStetaVrati(v);
}

VlasnikGarazaDb(v)
{
    return v > 0 && v < MAX_VEHICLES && gVlasnik[v] ? gVlasnikGaraza[v] : 0;
}

VlasnikGaraza(v, garaza, Float:x, Float:y, Float:z, Float:a)
{
    gVlasnikGaraza[v] = garaza;
    gVlasnikPark[v][0] = x;
    gVlasnikPark[v][1] = y;
    gVlasnikPark[v][2] = z;
    gVlasnikPark[v][3] = a;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE player_vehicles SET x = %f, y = %f, z = %f, a = %f, garage = %d WHERE id = %d", x, y, z, a, garaza, gVlasnikDb[v]));
}

VlasnikNaParking(v)
{
    SetVehiclePos(v, gVlasnikPark[v][0], gVlasnikPark[v][1], gVlasnikPark[v][2]);
    SetVehicleZAngle(v, gVlasnikPark[v][3]);
    VlasnikSmjesti(v);
}

bool:VlasnikNaParkingu(v)
{
    new Float:x, Float:y, Float:z;
    GetVehiclePos(v, x, y, z);
    return GetVehicleVirtualWorld(v) == GarazaSvijet(gVlasnikGaraza[v]) && VectorSize(x - gVlasnikPark[v][0], y - gVlasnikPark[v][1], z - gVlasnikPark[v][2]) <= 10.0;
}

VlasnikParkingZona(v, zona[], size = sizeof (zona))
{
    new Float:x = gVlasnikPark[v][0], Float:y = gVlasnikPark[v][1];
    GarazaIzvana(gVlasnikGaraza[v], x, y);
    format(zona, size, "%s", CestaZona(x, y));
}

VlasnikParking(v, &Float:x, &Float:y, &Float:z, &Float:a)
{
    x = gVlasnikPark[v][0];
    y = gVlasnikPark[v][1];
    z = gVlasnikPark[v][2];
    a = gVlasnikPark[v][3];
}

static VlasnikStetaVrati(v)
{
    SetVehicleHealth(v, gVlasnikZdravlje[v] < VLASNIK_STETA_MIN ? VLASNIK_STETA_MIN : gVlasnikZdravlje[v]);
    UpdateVehicleDamageStatus(v, VEHICLE_PANEL_STATUS:gVlasnikOstecenja[v][0], VEHICLE_DOOR_STATUS:gVlasnikOstecenja[v][1], VEHICLE_LIGHT_STATUS:gVlasnikOstecenja[v][2], VEHICLE_TIRE_STATUS:gVlasnikOstecenja[v][3]);
}

VlasnikStetaSpremi(v)
{
    new Float:h, VEHICLE_PANEL_STATUS:pan, VEHICLE_DOOR_STATUS:vrata, VEHICLE_LIGHT_STATUS:svj, VEHICLE_TIRE_STATUS:gume;
    if (!gVlasnik[v] || !GetVehicleHealth(v, h)) return;
    GetVehicleDamageStatus(v, pan, vrata, svj, gume);
    if (h == gVlasnikZdravlje[v] && _:pan == gVlasnikOstecenja[v][0] && _:vrata == gVlasnikOstecenja[v][1] && _:svj == gVlasnikOstecenja[v][2] && _:gume == gVlasnikOstecenja[v][3]) return;
    gVlasnikZdravlje[v] = h;
    gVlasnikOstecenja[v][0] = _:pan;
    gVlasnikOstecenja[v][1] = _:vrata;
    gVlasnikOstecenja[v][2] = _:svj;
    gVlasnikOstecenja[v][3] = _:gume;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE player_vehicles SET health = %f, panels = %d, doors = %d, lights = %d, tires = %d WHERE id = %d", h, _:pan, _:vrata, _:svj, _:gume, gVlasnikDb[v]));
}

VlasnikStetaSpremiSve()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "BEGIN"));
    for (new i = 0; i < gVozilaCount; i++) VlasnikStetaSpremi(gVozila[i]);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "COMMIT"));
}

static VlasnikSms(v, const tekst[])
{
    MobitelMehanicarSms(gVlasnik[v], tekst, gImenaVozila[GetVehicleModel(v) - 400]);
}

VlasnikUnisten(v)
{
    if (!gVlasnik[v] || gVlasnikObnova[v]) return;
    gVlasnikObnova[v] = true;
    VlasnikStetaPopravljeno(v);
    VlasnikSms(v, "Vase vozilo %s je unisteno. Popravljamo ga i za 2 minute ga dovozimo na vas parking.");
    SetTimerEx("VlasnikObnovi", VLASNIK_OBNOVA_MS, false, "ii", v, gVlasnikDb[v]);
}

forward VlasnikObnovi(v, db);
public VlasnikObnovi(v, db)
{
    gVlasnikObnova[v] = false;
    if (!GetVehicleModel(v) || !gVlasnik[v] || gVlasnikDb[v] != db) return;
    SetVehicleToRespawn(v);
    VlasnikSms(v, "Vase vozilo %s je popravljeno i dostavljeno na parking.");
}

VlasnikStetaPopravljeno(v)
{
    if (!gVlasnik[v]) return;
    gVlasnikZdravlje[v] = 1000.0;
    for (new i = 0; i < 4; i++) gVlasnikOstecenja[v][i] = 0;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE player_vehicles SET health = 1000, panels = 0, doors = 0, lights = 0, tires = 0 WHERE id = %d", gVlasnikDb[v]));
}

static SalonCijenaModela(model)
{
    new najniza = 0;
    for (new s = 0; s < SALON_MAX; s++)
    {
        if (!gSalon[s][slIma]) continue;
        for (new i = 0; i < gSalon[s][slBroj]; i++)
            if (gSalon[s][slModel][i] == model && (!najniza || gSalon[s][slCijena][i] < najniza)) najniza = gSalon[s][slCijena][i];
    }
    return najniza;
}

SalonNasumicnoVozilo(&cijena, const bool:dozvoljen[])
{
    new n = 0;
    for (new s = 0; s < SALON_MAX; s++)
    {
        if (!gSalon[s][slIma]) continue;
        for (new i = 0; i < gSalon[s][slBroj]; i++) if (dozvoljen[gSalon[s][slModel][i] - 400]) n++;
    }
    if (!n) return 0;
    new r = random(n);
    for (new s = 0; s < SALON_MAX; s++)
    {
        if (!gSalon[s][slIma]) continue;
        for (new i = 0; i < gSalon[s][slBroj]; i++)
        {
            if (!dozvoljen[gSalon[s][slModel][i] - 400] || r--) continue;
            cijena = gSalon[s][slCijena][i];
            return gSalon[s][slModel][i];
        }
    }
    return 0;
}

VlasnikCijena(v)
{
    if (!VlasnikVozila(v)) return 0;
    return gVlasnikCijena[v] ? gVlasnikCijena[v] : SalonCijenaModela(GetVehicleModel(v));
}

VlasnikParkiraj(v, Float:x, Float:y, Float:z, Float:a)
{
    VlasnikGaraza(v, 0, x, y, z, a);
}

VlasnikPoDb(db)
{
    for (new i = 0; i < gVozilaCount; i++) if (gVlasnikDb[gVozila[i]] == db && gVlasnik[gVozila[i]]) return gVozila[i];
    return 0;
}

VlasnikOtpad(v)
{
    if (!VlasnikVozila(v)) return;
    TuningMakni(v);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM player_vehicles WHERE id = %d", gVlasnikDb[v]));
    DestroyVehicle(v);
}

VlasnikIme(v, ime[], size = sizeof (ime))
{
    if (!VlasnikVozila(v)) return false;
    if (gVlasnik[v] == VLASNIK_PIJACA)
    {
        ime[0] = EOS;
        strcat(ime, "Auto pijaca", size);
        return true;
    }
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT name FROM accounts WHERE id = %d", gVlasnik[v]);
    new ima = DB_GetRowCount(res) > 0;
    if (ima) DB_GetFieldString(res, 0, ime, size);
    DB_FreeResultSet(res);
    for (new i = 0; ime[i]; i++) if (ime[i] == '_') ime[i] = ' ';
    return ima;
}

VlasnistvaIgraca(playerid, vozila[], max = sizeof (vozila))
{
    new n = 0;
    for (new i = 0; i < gVozilaCount && n < max; i++) if (gVlasnik[gVozila[i]] && gVlasnik[gVozila[i]] == gAccountId[playerid]) vozila[n++] = gVozila[i];
    return n;
}

bool:VlasnikPrenesi(v, racun)
{
    if (!gVlasnik[v] || !racun) return false;
    gVlasnik[v] = racun;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE player_vehicles SET owner = %d WHERE id = %d", racun, gVlasnikDb[v]));
    return true;
}

VlasnikDb(v)
{
    return v > 0 && v < MAX_VEHICLES ? gVlasnikDb[v] : 0;
}

BrojVlasnistava(racun)
{
    new n = 0;
    for (new i = 0; i < gVozilaCount; i++) if (gVlasnik[gVozila[i]] == racun) n++;
    return n;
}

CMD:parkiraj(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    new v = GetPlayerVehicleID(playerid);
    if (!v || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate voziti."));
    if (gVlasnik[v] != gAccountId[playerid] || !gVlasnik[v]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo nije vase vozilo."));
    if (GarazaParkiraj(playerid, v)) return 1;
    if (GetPlayerInterior(playerid) || GetPlayerVirtualWorld(playerid)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo se parkira samo izvana."));
    new Float:x, Float:y, Float:z, Float:a;
    GetVehiclePos(v, x, y, z);
    GetVehicleZAngle(v, a);
    if (PijacaZona(x, y, z)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Na auto pijaci se ne moze parkirati."));
    if (Lik_NaCesti(x, y, z)) return ObavijestGreska(playerid, T(playerid, "Ne mozete parkirati na cesti. Parkirajte uz rubnik, na plocnik ili parkiraliste."));
    VlasnikParkiraj(v, x, y, z, a);
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Vozilo je parkirano ovdje."));
}

CMD:park(playerid, params[]) return cmd_parkiraj(playerid, params);

// Katalog

SalonUlaz(playerid)
{
    if (!gUlogiran[playerid] || gUSalonu[playerid] != -1 || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || IsRanjen(playerid) || ImaLisice(playerid)) return 0;
    if (GetPlayerInterior(playerid) || GetPlayerVirtualWorld(playerid)) return 0;
    for (new s = 0; s < SALON_MAX; s++)
    {
        if (!gSalon[s][slIma] || !IsPlayerInRangeOfPoint(playerid, SALON_DOMET, gSalon[s][slX], gSalon[s][slY], gSalon[s][slZ])) continue;
        if (!gSalon[s][slBroj])
        {
            AktorKaze(playerid, gSalon[s][slAktor], "Prodavac", "Nazalost, trenutno nemamo vozila u ponudi.");
            return 1;
        }
        AktorKaze(playerid, gSalon[s][slAktor], "Prodavac", "Dobrodosli! Pogledajte nasu ponudu.");
        SalonOtvori(playerid, s);
        return 1;
    }
    return 0;
}

KupovinaGumbi(playerid, PlayerText:td[], Float:infoY = 330.0, Float:infoW = 130.0)
{
    td[0] = SalonGumb(playerid, 230.0, 340.0, "<", 0x333333CC, 30.0);
    td[1] = SalonGumb(playerid, 410.0, 340.0, ">", 0x333333CC, 30.0);
    td[2] = SalonGumb(playerid, 320.0, infoY, "_", 0x00000088, infoW, false);
    td[3] = SalonGumb(playerid, 280.0, 412.0, T(playerid, "KUPI"), 0x2E7D32CC, 70.0);
    td[4] = SalonGumb(playerid, 360.0, 412.0, T(playerid, "IZADI"), 0x1E5AA8CC, 70.0);
    TogglePlayerControllable(playerid, false);
    SelectTextDraw(playerid, 0xD4A017FF);
}

KupovinaZatvori(playerid, const PlayerText:td[])
{
    for (new i = 0; i < 5; i++) PlayerTextDrawDestroy(playerid, td[i]);
    CancelSelectTextDraw(playerid);
    TogglePlayerControllable(playerid, true);
    SetCameraBehindPlayer(playerid);
}

PlayerText:SalonGumb(playerid, Float:x, Float:y, const tekst[], boja, Float:sirina, bool:gumb = true, Float:slovo = 0.4, Float:visina = 1.6, Float:kutija = 16.0)
{
    new PlayerText:td = CreatePlayerTextDraw(playerid, x, y, tekst);
    PlayerTextDrawAlignment(playerid, td, TEXT_DRAW_ALIGN_CENTER);
    PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_2);
    PlayerTextDrawLetterSize(playerid, td, slovo, visina);
    PlayerTextDrawColour(playerid, td, 0xFFFFFFFF);
    PlayerTextDrawSetOutline(playerid, td, 1);
    PlayerTextDrawUseBox(playerid, td, true);
    PlayerTextDrawBoxColour(playerid, td, boja);
    PlayerTextDrawTextSize(playerid, td, kutija, sirina);
    PlayerTextDrawSetSelectable(playerid, td, gumb);
    PlayerTextDrawShow(playerid, td);
    return td;
}

static SalonOtvori(playerid, s)
{
    gUSalonu[playerid] = s;
    gSalonIdx[playerid] = 0;
    PrebaciIgraca(playerid, SALON_INT, SALON_SVIJET + playerid, gSalonKamera[0], gSalonKamera[1], gSalonAuto[2]);
    SetTimerEx("SalonKamera", PRENOS_FADE_MS + 100, false, "ii", playerid, gAccountId[playerid]);
    gSalonTd[playerid][STD_LIJEVO] = SalonGumb(playerid, 230.0, 340.0, "<", 0x333333CC, 30.0);
    gSalonTd[playerid][STD_DESNO] = SalonGumb(playerid, 410.0, 340.0, ">", 0x333333CC, 30.0);
    gSalonTd[playerid][STD_INFO] = SalonGumb(playerid, 320.0, 330.0, "_", 0x00000088, 130.0, false);
    gSalonTd[playerid][STD_KUPI] = SalonGumb(playerid, 280.0, 412.0, T(playerid, "KUPI"), 0x2E7D32CC, 70.0);
    gSalonTd[playerid][STD_IZLAZ] = SalonGumb(playerid, 360.0, 412.0, T(playerid, "IZLAZ"), 0x8B1A1ACC, 70.0);
    SalonPrikazi(playerid);
    SelectTextDraw(playerid, 0xFFCC00FF);
}

forward SalonKamera(playerid, racun);
public SalonKamera(playerid, racun)
{
    if (!IsPlayerConnected(playerid) || gAccountId[playerid] != racun || gUSalonu[playerid] == -1) return;
    TogglePlayerControllable(playerid, false);
    SetPlayerCameraPos(playerid, gSalonKamera[0], gSalonKamera[1], gSalonKamera[2]);
    SetPlayerCameraLookAt(playerid, gSalonAuto[0], gSalonAuto[1], gSalonAuto[2]);
}

static SalonPrikazi(playerid)
{
    new s = gUSalonu[playerid], i = gSalonIdx[playerid], model = gSalon[s][slModel][i];
    if (gSalonVozilo[playerid] != INVALID_VEHICLE_ID) DestroyVehicle(gSalonVozilo[playerid]);
    gSalonVozilo[playerid] = CreateVehicle(model, gSalonAuto[0], gSalonAuto[1], gSalonAuto[2], gSalonAuto[3], 1, 1, -1);
    if (gSalonVozilo[playerid] != INVALID_VEHICLE_ID)
    {
        LinkVehicleToInterior(gSalonVozilo[playerid], SALON_INT);
        SetVehicleVirtualWorld(gSalonVozilo[playerid], SALON_SVIJET + playerid);
    }
    { new tdTekst[256]; format(tdTekst, sizeof tdTekst, "%s~n~~g~$%d~n~~w~%d/%d", gImenaVozila[model - 400], gSalon[s][slCijena][i], i + 1, gSalon[s][slBroj]); TdTekstAko(playerid, gSalonTd[playerid][STD_INFO], tdTekst); }
}

static SalonZatvori(playerid, bool:vani = true)
{
    new s = gUSalonu[playerid];
    if (s == -1) return;
    gUSalonu[playerid] = -1;
    if (gSalonVozilo[playerid] != INVALID_VEHICLE_ID) DestroyVehicle(gSalonVozilo[playerid]);
    gSalonVozilo[playerid] = INVALID_VEHICLE_ID;
    for (new i = 0; i < SALON_TD; i++) PlayerTextDrawDestroy(playerid, gSalonTd[playerid][i]);
    CancelSelectTextDraw(playerid);
    if (!vani) return;
    TogglePlayerControllable(playerid, true);
    PrebaciIgraca(playerid, 0, 0, gSalon[s][slX] - 1.5 * floatsin(gSalon[s][slA], degrees), gSalon[s][slY] + 1.5 * floatcos(gSalon[s][slA], degrees), gSalon[s][slZ], gSalon[s][slA] + 180.0);
}

SalonDisconnect(playerid)
{
    SalonZatvori(playerid, false);
}

static SalonKupi(playerid)
{
    new s = gUSalonu[playerid];
    if (s == -1) return 1;
    new i = gSalonIdx[playerid], model = gSalon[s][slModel][i], cijena = gSalon[s][slCijena][i];
    if (BrojVlasnistava(gAccountId[playerid]) >= VLASNISTVO_MAX) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Mozete imati najvise %d vozila."), VLASNISTVO_MAX);
    if (gNovac[playerid] < cijena) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno novca."));
    new c1 = random(128), c2 = random(128), Float:x = gSalon[s][slSx], Float:y = gSalon[s][slSy], Float:z = gSalon[s][slSz], Float:a = gSalon[s][slSa];
    if (!SlobodnoParkiranje(x, y, z, a, 3.5, 6.5)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo trenutno nije moguce isporuciti."));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO player_vehicles (owner, model, c1, c2, x, y, z, a, price) VALUES (%d, %d, %d, %d, %f, %f, %f, %f, %d)",
        gAccountId[playerid], model, c1, c2, x, y, z, a, cijena));
    new db = ZadnjiId();
    if (VlasnickoStvori(db, gAccountId[playerid], model, c1, c2, x, y, z, a, cijena) == INVALID_VEHICLE_ID)
    {
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM player_vehicles WHERE id = %d", db));
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo trenutno nije moguce isporuciti."));
    }
    DajNovac(playerid, -cijena);
    SalonZatvori(playerid);
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Kupili ste %s za $%d. Vozilo vas ceka ispred salona (/parkiraj za novo mjesto)."), gImenaVozila[model - 400], cijena);
}

DLG:salon_kupi(playerid, response)
{
    if (response) SalonKupi(playerid);
    return 1;
}

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    AfkAktivan(playerid);
    if (HqIzborKlik(playerid, playertextid) || SreckaKlik(playerid, playertextid) || AtcKlik(playerid, playertextid) || OruzarnicaKlik(playerid, playertextid) || TrgovinaKlik(playerid, playertextid) || RestoranKlik(playerid, playertextid) || StandKlik(playerid, playertextid) || NamjestajKlik(playerid, playertextid) || OdjecaKlik(playerid, playertextid) || MdtKlik(playerid, playertextid) || TuningKlik(playerid, playertextid) || PrijevozKlik(playerid, playertextid) || KazinoKlik(playerid, playertextid) || ArkadaKlik(playerid, playertextid) || PokerKlik(playerid, playertextid) || PcKlik(playerid, playertextid) || SahUiKlik(playerid, playertextid) || PcIgraKlik(playerid, playertextid)) return 1;
    new s = gUSalonu[playerid];
    if (s == -1) return 0;
    if (playertextid == gSalonTd[playerid][STD_LIJEVO] || playertextid == gSalonTd[playerid][STD_DESNO])
    {
        gSalonIdx[playerid] = (gSalonIdx[playerid] + (playertextid == gSalonTd[playerid][STD_DESNO] ? 1 : gSalon[s][slBroj] - 1)) % gSalon[s][slBroj];
        SalonPrikazi(playerid);
    }
    else if (playertextid == gSalonTd[playerid][STD_KUPI])
    {
        new i = gSalonIdx[playerid], body[128];
        format(body, sizeof body, T(playerid, "Kupiti %s za $%d?"), gImenaVozila[gSalon[s][slModel][i] - 400], gSalon[s][slCijena][i]);
        PrikaziDialog(playerid, DLG_SALON_KUPI, DIALOG_STYLE_MSGBOX, T(playerid, "Salon automobila"), body, T(playerid, "Kupi"), T(playerid, "Natrag"));
    }
    else if (playertextid == gSalonTd[playerid][STD_IZLAZ]) SalonZatvori(playerid);
    return 1;
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    AfkAktivan(playerid);
    if (clickedid == INVALID_TEXT_DRAW)
    {
        HqIzborEsc(playerid);
        OruzarnicaZatvori(playerid);
        TrgovinaZatvori(playerid);
        RestoranShopZatvori(playerid);
        StandShopZatvori(playerid);
        SreckaKraj(playerid);
        NamjestajZatvori(playerid);
        OdjecaZatvori(playerid);
        MdtZatvori(playerid);
        TuningMisIskljuci(playerid);
        PrijevozMeniEsc(playerid);
        AtcEsc(playerid);
        KazinoZatvori(playerid);
        PcZatvori(playerid);
        SahUiEsc(playerid);
        PcIgraEsc(playerid);
        ArkadaEsc(playerid, true);
        PokerEsc(playerid);
    }
    if (clickedid == INVALID_TEXT_DRAW && gUSalonu[playerid] != -1) SalonZatvori(playerid);
    return 0;
}

// Admin panel

ShowSaloni(playerid)
{
    new list[1024], row[96], len = 0;
    DodajStupac(list, len, T(playerid, "{8AB4F8}+ Novi salon na mojoj poziciji"));
    for (new s = 0; s < SALON_MAX; s++)
    {
        if (!gSalon[s][slIma]) continue;
        format(row, sizeof row, T(playerid, "[%d] %s - %d vozila u ponudi"), gSalon[s][slDb], CestaZona(gSalon[s][slX], gSalon[s][slY]), gSalon[s][slBroj]);
        DodajStupac(list, len, row);
    }
    return PrikaziDialog(playerid, DLG_APANEL_SALON, DIALOG_STYLE_LIST, T(playerid, "Saloni automobila"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

static ShowSalonMeni(playerid)
{
    return PrikaziDialog(playerid, DLG_APANEL_SALON_MENI, DIALOG_STYLE_LIST, T(playerid, "Saloni automobila"),
        T(playerid, "Postavi mjesto preuzimanja vozila ovdje\nDodaj vozilo u ponudu\nUkloni vozilo iz ponude\nObrisi salon"), T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

static SalonNovi(playerid)
{
    new s = 0;
    while (s < SALON_MAX && gSalon[s][slIma]) s++;
    if (s == SALON_MAX || GetPlayerInterior(playerid) || GetPlayerVirtualWorld(playerid)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Salon se postavlja samo izvana."));
    GetPlayerPos(playerid, gSalon[s][slX], gSalon[s][slY], gSalon[s][slZ]);
    GetPlayerFacingAngle(playerid, gSalon[s][slA]);
    gSalon[s][slSx] = gSalon[s][slX];
    gSalon[s][slSy] = gSalon[s][slY];
    gSalon[s][slSz] = gSalon[s][slZ];
    gSalon[s][slSa] = gSalon[s][slA];
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO dealerships (x, y, z, a, sx, sy, sz, sa) VALUES (%f, %f, %f, %f, %f, %f, %f, %f)",
        gSalon[s][slX], gSalon[s][slY], gSalon[s][slZ], gSalon[s][slA], gSalon[s][slX], gSalon[s][slY], gSalon[s][slZ], gSalon[s][slA]));
    gSalon[s][slDb] = ZadnjiId();
    for (new i = 0; i < sizeof gSalonPocetna; i++)
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO dealership_cars (dealer, model, price) VALUES (%d, %d, %d)", gSalon[s][slDb], gSalonPocetna[i][0], gSalonPocetna[i][1]));
    SalonStvori(s);
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Salon dodan: %s. Postavite mjesto preuzimanja vozila."), CestaZona(gSalon[s][slX], gSalon[s][slY]));
}

static SalonObrisi(s)
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gUSalonu[i] == s) SalonZatvori(i);
    DestroyActor(gSalon[s][slAktor]);
    OznakaUnisti(gSalon[s][slTekst]);
    gSalon[s][slIma] = false;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM dealership_cars WHERE dealer = %d", gSalon[s][slDb]));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM dealerships WHERE id = %d", gSalon[s][slDb]));
}

static SalonPonudaPopis(playerid)
{
    new s = gApSalon[playerid], list[1024], row[64], len = 0;
    format(list, sizeof list, "%s\t%s\n", T(playerid, "Vozilo"), T(playerid, "Cijena"));
    len = strlen(list);
    for (new i = 0; i < gSalon[s][slBroj]; i++)
    {
        format(row, sizeof row, "%s\t$%d", gImenaVozila[gSalon[s][slModel][i] - 400], gSalon[s][slCijena][i]);
        DodajStupac(list, len, row);
    }
    return PrikaziDialog(playerid, DLG_APANEL_SALON_UKLONI, DIALOG_STYLE_TABLIST_HEADERS, T(playerid, "Ukloni vozilo iz ponude"), list, T(playerid, "Ukloni"), T(playerid, "Natrag"));
}

DLG:apanel_salon(playerid, response, listitem)
{
    if (!response) return ShowKategoriju(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    if (listitem == 0)
    {
        SalonNovi(playerid);
        return ShowSaloni(playerid);
    }
    new n = listitem;
    for (new s = 0; s < SALON_MAX; s++)
    {
        if (!gSalon[s][slIma] || --n) continue;
        gApSalon[playerid] = s;
        return ShowSalonMeni(playerid);
    }
    return ShowSaloni(playerid);
}

DLG:apanel_salon_meni(playerid, response, listitem)
{
    new s = gApSalon[playerid];
    if (!response || !gSalon[s][slIma]) return ShowSaloni(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    switch (listitem)
    {
        case 0:
        {
            if (GetPlayerInterior(playerid) || GetPlayerVirtualWorld(playerid)) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Salon se postavlja samo izvana."));
            else
            {
                PozicijaIgraca(playerid, gSalon[s][slSx], gSalon[s][slSy], gSalon[s][slSz], gSalon[s][slSa]);
                DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE dealerships SET sx = %f, sy = %f, sz = %f, sa = %f WHERE id = %d", gSalon[s][slSx], gSalon[s][slSy], gSalon[s][slSz], gSalon[s][slSa], gSalon[s][slDb]));
                SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Mjesto preuzimanja vozila je postavljeno."));
            }
        }
        case 1: return PrikaziDialog(playerid, DLG_APANEL_SALON_DODAJ, DIALOG_STYLE_INPUT, T(playerid, "Dodaj vozilo u ponudu"),
            T(playerid, "Unesite: [ime ili model vozila] [cijena]\nPostojece vozilo dobiva novu cijenu."), T(playerid, "Dodaj"), T(playerid, "Natrag"));
        case 2: return SalonPonudaPopis(playerid);
        case 3:
        {
            SalonObrisi(s);
            SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Salon obrisan."));
            return ShowSaloni(playerid);
        }
    }
    return ShowSalonMeni(playerid);
}

DLG:apanel_salon_dodaj(playerid, response, const inputtext[])
{
    new s = gApSalon[playerid];
    if (!response || !gSalon[s][slIma]) return ShowSalonMeni(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    new unos[64], razmak = -1;
    RestParam(inputtext, 0, unos);
    for (new i = strlen(unos) - 1; i >= 0 && unos[i] == ' '; i--) unos[i] = EOS;
    for (new i = 0; unos[i]; i++) if (unos[i] == ' ') razmak = i;
    if (razmak < 1 || !ProvjeriBroj(unos[razmak + 1]) || strlen(unos[razmak + 1]) > 9)
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Unesite: [ime ili model vozila] [cijena]")), ShowSalonMeni(playerid);
    new cijena = strval(unos[razmak + 1]);
    unos[razmak] = EOS;
    new model = ProvjeriBroj(unos) ? strval(unos) : ModelVozila(unos);
    if (model < 400 || model > 611) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo nije pronadeno.")), ShowSalonMeni(playerid);
    if (cijena < 1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Cijena mora biti veca od 0.")), ShowSalonMeni(playerid);
    new bool:ima = false;
    for (new i = 0; i < gSalon[s][slBroj]; i++) if (gSalon[s][slModel][i] == model) ima = true;
    if (!ima && gSalon[s][slBroj] >= SALON_PONUDA) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ponuda je puna (najvise %d vozila)."), SALON_PONUDA), ShowSalonMeni(playerid);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT OR REPLACE INTO dealership_cars (dealer, model, price) VALUES (%d, %d, %d)", gSalon[s][slDb], model, cijena));
    SalonPonuda(s);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "%s je u ponudi za $%d."), gImenaVozila[model - 400], cijena);
    return ShowSalonMeni(playerid);
}

DLG:apanel_salon_ukloni(playerid, response, listitem)
{
    new s = gApSalon[playerid];
    if (!response || !gSalon[s][slIma]) return ShowSalonMeni(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    if (listitem < 0 || listitem >= gSalon[s][slBroj]) return SalonPonudaPopis(playerid);
    new model = gSalon[s][slModel][listitem];
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gUSalonu[i] == s) SalonZatvori(i);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM dealership_cars WHERE dealer = %d AND model = %d", gSalon[s][slDb], model));
    SalonPonuda(s);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "%s je uklonjen iz ponude."), gImenaVozila[model - 400]);
    return SalonPonudaPopis(playerid);
}

SalonLokacija(i, &Float:x, &Float:y, &Float:z, &Float:a)
{
    if (i >= SALON_MAX) return -1;
    if (!gSalon[i][slIma]) return 0;
    x = gSalon[i][slX];
    y = gSalon[i][slY];
    z = gSalon[i][slZ];
    a = gSalon[i][slA];
    return 1;
}
