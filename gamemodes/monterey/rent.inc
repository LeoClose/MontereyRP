#define RENT_MAX_VOZILA 15
#define RENT_DOMET 5.0

static const Float:gRentPoz[][3] = {
    { 517.12244, -1451.57507, 15.58277 },
    { 1860.44067, -1367.06799, 14.20088 },
    { 1495.52625, -1152.41956, 24.70350 }
};
static const gRentModel[] = { 462, 405, 436, 401, 445 };
static const gRentMinute[] = { 5, 10, 15, 30, 60 };
static const gRentCijena[] = { 150, 300, 450, 900, 1800 };
enum E_RENT { rVozilo, rIstjece, rRacun }
static gRent[sizeof gRentPoz][RENT_MAX_VOZILA][E_RENT];
static gRentOdabir[MAX_PLAYERS], gRentKucica[MAX_PLAYERS];

static bool:RentBlizu(playerid, k)
{
    return gUlogiran[playerid] && k >= 0 && k < sizeof gRentPoz
        && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && !IsRanjen(playerid) && !ImaLisice(playerid)
        && !GetPlayerInterior(playerid) && !GetPlayerVirtualWorld(playerid)
        && IsPlayerInRangeOfPoint(playerid, RENT_DOMET, gRentPoz[k][0], gRentPoz[k][1], gRentPoz[k][2]);
}

static RentSlobodan(k)
{
    for (new i = 0; i < RENT_MAX_VOZILA; i++) if (!gRent[k][i][rIstjece]) return i;
    return -1;
}

static bool:RentNadji(racun, &kucica, &mjesto)
{
    for (new k = 0; k < sizeof gRentPoz; k++)
        for (new i = 0; i < RENT_MAX_VOZILA; i++)
            if (gRent[k][i][rIstjece] && gRent[k][i][rRacun] == racun)
            {
                kucica = k;
                mjesto = i;
                return true;
            }
    return false;
}

RentVoziloUnisteno(v)
{
    for (new k = 0; k < sizeof gRentPoz; k++)
        for (new i = 0; i < RENT_MAX_VOZILA; i++)
            if (gRent[k][i][rIstjece] && gRent[k][i][rVozilo] == v)
            {
                gRent[k][i][rVozilo] = INVALID_VEHICLE_ID;
                gRent[k][i][rIstjece] = 0;
                gRent[k][i][rRacun] = 0;
                return 1;
            }
    return 0;
}

static bool:RentZavrsi(k, i)
{
    new v = gRent[k][i][rVozilo];
    if (v != INVALID_VEHICLE_ID && !DestroyVehicle(v))
    {
        gRent[k][i][rVozilo] = v;
        printf("[Rent] Unistavanje vozila %d nije uspjelo.", v);
        return false;
    }
    gRent[k][i][rIstjece] = 0;
    gRent[k][i][rVozilo] = INVALID_VEHICLE_ID;
    gRent[k][i][rRacun] = 0;
    return true;
}

RentTick()
{
    new sad = gettime();
    for (new k = 0; k < sizeof gRentPoz; k++)
        for (new i = 0; i < RENT_MAX_VOZILA; i++)
        {
            if (!gRent[k][i][rIstjece] || sad < gRent[k][i][rIstjece]) continue;
            new racun = gRent[k][i][rRacun];
            if (!RentZavrsi(k, i)) continue;
            for (new p = 0, zadnji = gIgracZadnji; p <= zadnji; p++)
                if (IsPlayerConnected(p) && gUlogiran[p] && gAccountId[p] == racun)
                    SendClientMessage(p, COLOR_INFO, T(p, "Istekao je najam vozila."));
        }
}

static RentProvjeri()
{
    for (new i = 0; i < RENT_MAX_VOZILA; i++)
    {
        gRent[0][i][rIstjece] = gettime() + 300;
        gRent[0][i][rVozilo] = INVALID_VEHICLE_ID;
    }
    new k, mjesto;
    gRent[0][0][rRacun] = 123;
    assert(RentNadji(123, k, mjesto) && k == 0 && mjesto == 0);
    assert(!RentNadji(456, k, mjesto));
    assert(RentSlobodan(0) == -1 && RentSlobodan(1) == 0);
    gRent[0][0][rVozilo] = 123;
    new unisteno = RentVoziloUnisteno(123);
    assert(unisteno && RentSlobodan(0) == 0);
    new zavrseno = RentZavrsi(0, 0);
    assert(zavrseno && !RentNadji(123, k, mjesto) && RentSlobodan(0) == 0);
    gRent[0][0][rIstjece] = gettime() - 1;
    RentTick();
    assert(RentSlobodan(0) == 0 && RentSlobodan(1) == 0);
    for (new i = 0; i < RENT_MAX_VOZILA; i++) gRent[0][i][rIstjece] = 0;
}

InitRent()
{
    for (new k = 0; k < sizeof gRentPoz; k++)
        if (!_:CreateDynamic3DTextLabel("/rent", 0x8AB4F8FF, gRentPoz[k][0], gRentPoz[k][1], gRentPoz[k][2] + 2.0, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0))
            return print("[Rent] Stvaranje oznake nije uspjelo."), 0;
    RentProvjeri();
    return 1;
}

static bool:RentMjesto(playerid, &Float:x, &Float:y, &Float:z, &Float:a)
{
    new Float:px, Float:py, Float:pz, Float:hx, Float:hy, Float:hz;
    GetPlayerPos(playerid, px, py, pz);
    GetPlayerFacingAngle(playerid, a);
    for (new i = 0; i < 8; i++)
    {
        new Float:kut = a + float(i) * 45.0;
        x = px - 5.0 * floatsin(kut, degrees);
        y = py + 5.0 * floatcos(kut, degrees);
        if (Kolizija_Zraka(px, py, pz, x, y, pz)) continue;
        if (!Kolizija_Zraka(x, y, pz + 2.0, x, y, pz - 4.0, hx, hy, hz) || floatabs(hz - (pz - 1.0)) > 2.0) continue;
        z = hz + 0.9;
        new bool:slobodno = true;
        for (new n = 0; n < gVozilaCount; n++)
        {
            new v = gVozila[n], Float:vx, Float:vy, Float:vz;
            if (GetVehicleVirtualWorld(v)) continue;
            GetVehiclePos(v, vx, vy, vz);
            if (VectorSize(x - vx, y - vy, z - vz) < 4.0) { slobodno = false; break; }
        }
        if (!slobodno) continue;
        for (new p = 0, zadnji = gIgracZadnji; p <= zadnji; p++)
        {
            if (p == playerid || !IsPlayerConnected(p) || GetPlayerVirtualWorld(p) || GetPlayerInterior(p)) continue;
            if (IsPlayerInRangeOfPoint(p, 3.0, x, y, z)) { slobodno = false; break; }
        }
        if (slobodno) { a = kut; return true; }
    }
    return false;
}

bool:RentVoziloPristup(playerid, v)
{
    for (new k = 0; k < sizeof gRentPoz; k++)
        for (new i = 0; i < RENT_MAX_VOZILA; i++)
            if (gRent[k][i][rIstjece] && gRent[k][i][rVozilo] == v) return gUlogiran[playerid] && gRent[k][i][rRacun] == gAccountId[playerid];
    return true;
}

CMD:rent(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    RentTick();
    for (new k = 0; k < sizeof gRentPoz; k++)
    {
        if (!RentBlizu(playerid, k)) continue;
        new staraKucica, staroMjesto;
        if (RentNadji(gAccountId[playerid], staraKucica, staroMjesto))
            return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vec imate iznajmljeno vozilo. Koristite /unrent za prekid najma."));
        if (RentSlobodan(k) == -1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Sva vozila ove rent kucice su iznajmljena. Pricekajte slobodno mjesto."));
        gRentKucica[playerid] = k;
        new list[128], len = 0;
        for (new i = 0; i < sizeof gRentModel; i++) DodajStupac(list, len, gImenaVozila[gRentModel[i] - 400]);
        return PrikaziDialog(playerid, DLG_RENT_VOZILO, DIALOG_STYLE_LIST, T(playerid, "Rent vozila"), list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
    }
    return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjesice kod rent kucice."));
}

CMD:unrent(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    RentTick();
    new k, i;
    if (!RentNadji(gAccountId[playerid], k, i)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate iznajmljeno vozilo."));
    if (!RentZavrsi(k, i)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Prekid najma nije uspio. Pokusajte ponovno."));
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Prekinuli ste najam vozila. Novac se ne vraca."));
}

DLG:rent_vozilo(playerid, response, listitem)
{
    if (!response) return 1;
    if (!RentBlizu(playerid, gRentKucica[playerid])) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjesice kod rent kucice."));
    if (listitem < 0 || listitem >= sizeof gRentModel) return 1;
    gRentOdabir[playerid] = listitem;
    new list[128], len = 0, red[24];
    for (new i = 0; i < sizeof gRentMinute; i++)
    {
        format(red, sizeof red, "%d min - $%d", gRentMinute[i], gRentCijena[i]);
        DodajStupac(list, len, red);
    }
    return PrikaziDialog(playerid, DLG_RENT_VRIJEME, DIALOG_STYLE_LIST, T(playerid, "Trajanje najma"), list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
}

DLG:rent_vrijeme(playerid, response, listitem)
{
    if (!response) return 1;
    new k = gRentKucica[playerid], model = gRentOdabir[playerid];
    if (!RentBlizu(playerid, k)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjesice kod rent kucice."));
    if (listitem < 0 || listitem >= sizeof gRentMinute || model < 0 || model >= sizeof gRentModel) return 1;
    RentTick();
    new staraKucica, staroMjesto;
    if (RentNadji(gAccountId[playerid], staraKucica, staroMjesto))
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vec imate iznajmljeno vozilo. Koristite /unrent za prekid najma."));
    new mjesto = RentSlobodan(k);
    if (mjesto == -1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Sva vozila ove rent kucice su iznajmljena. Pricekajte slobodno mjesto."));
    if (gNovac[playerid] < gRentCijena[listitem]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno novca."));
    new Float:x, Float:y, Float:z, Float:a;
    if (!RentMjesto(playerid, x, y, z, a)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nema slobodnog mjesta za vozilo. Pokusajte ponovno."));
    new v = CreateVehicle(gRentModel[model], x, y, z, a, -1, -1, -1);
    if (v == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo trenutno nije dostupno."));
    if (!PutPlayerInVehicle(playerid, v, 0))
    {
        DestroyVehicle(v);
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo trenutno nije dostupno."));
    }
    if (!DajNovac(playerid, -gRentCijena[listitem]))
    {
        RemovePlayerFromVehicle(playerid);
        DestroyVehicle(v);
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno novca."));
    }
    gRent[k][mjesto][rVozilo] = v;
    gRent[k][mjesto][rIstjece] = gettime() + gRentMinute[listitem] * 60;
    gRent[k][mjesto][rRacun] = gAccountId[playerid];
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Iznajmili ste vozilo na %d minuta za $%d."), gRentMinute[listitem], gRentCijena[listitem]);
}
