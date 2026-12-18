#define GEPEK_MJESTA        6
#define DASH_MS             100
#define VLASNIK_PIJACA      (-1)
#define GEPEK_DOMET         2.5
#define GEPEK_PRETRES_MS    5000

enum { GEPEK_OK, GEPEK_NEMA, GEPEK_PUN }

static gGepek[MAX_VEHICLES][BROJ_ITEMA];
static gGepekV[MAX_PLAYERS], gGepekItem[MAX_PLAYERS], gGepekRed[MAX_PLAYERS][BROJ_ITEMA], gGepekBroj[MAX_PLAYERS], bool:gGepekPut[MAX_PLAYERS];

static bool:gGepekSam[MAX_PLAYERS], gGepekPlayer[MAX_VEHICLES], gInGepek[MAX_PLAYERS], gGepekGleda[MAX_VEHICLES], bool:gGepekDrzi[MAX_VEHICLES], gGepekAkcija[MAX_PLAYERS];
static gGepekKamObj[MAX_PLAYERS][2];

static GepekKameraMakni(playerid)
{
    for (new k = 0; k < 2; k++)
    {
        if (gGepekKamObj[playerid][k]) Objekt_Unisti(gGepekKamObj[playerid][k]);
        gGepekKamObj[playerid][k] = 0;
    }
}

static GepekKameraStvori(playerid, v)
{
    GepekKameraMakni(playerid);
    new Float:sx, Float:sy, Float:sz, Float:x, Float:y, Float:z, Float:straga;
    GetVehicleModelInfo(GetVehicleModel(v), VEHICLE_MODEL_INFO_SIZE, sx, sy, sz);
    GetVehiclePos(v, x, y, z);
    straga = -sy * 0.5;
    gGepekKamObj[playerid][0] = Objekt_Stvori(1098, x, y, z, 0.0, 0.0, 0.0, GetVehicleVirtualWorld(v), -1, playerid, 300.0);
    Objekt_NaVozilo(gGepekKamObj[playerid][0], v, 0.15, straga + 0.55, -sz * 0.12, 90.0, 0.0, 0.0);
    gGepekKamObj[playerid][1] = Objekt_Stvori(19300, x, y, z, 0.0, 0.0, 0.0, GetVehicleVirtualWorld(v), -1, playerid, 300.0);
    Objekt_NaVozilo(gGepekKamObj[playerid][1], v, 0.0, straga + 1.05, sz * 0.18, -6.0, 0.0, 180.0);
    Objekt_Ucitaj(playerid, x, y, z, GetVehicleVirtualWorld(v), -1);
    SetTimerEx("GepekKameraPrikaci", 400, false, "ii", playerid, v);
}

forward GepekKameraPrikaci(playerid, v);
public GepekKameraPrikaci(playerid, v)
{
    if (gInGepek[playerid] != v || !gGepekKamObj[playerid][1]) return;
    Objekt_Kamera(playerid, gGepekKamObj[playerid][1]);
}
static bool:gGepekLeaving[MAX_PLAYERS], gGepekSvijet[MAX_PLAYERS][2], Float:gGepekIzlaz[MAX_PLAYERS][3], Float:gGepekZdravlje[MAX_PLAYERS][2];

InitGepek()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS vehicle_trunks (\
        veh INTEGER NOT NULL, item INTEGER NOT NULL, amount INTEGER NOT NULL, PRIMARY KEY (veh, item))"));
    GepekCheck();
    for (new i = 0; i < gVozilaCount; i++)
    {
        new v = gVozila[i];
        if (!gOrgVehDb[v]) continue;
        new DBResult:res = DB_ExecuteQuery(gDB, "SELECT item, amount FROM vehicle_trunks WHERE veh = %d", gOrgVehDb[v]);
        if (DB_GetRowCount(res)) do
        {
            new item = DB_GetFieldInt(res, 0);
            gGepek[v][item] = DB_GetFieldInt(res, 1);
        } while (DB_SelectNextRow(res));
        DB_FreeResultSet(res);
    }
}

ClearGepek(v)
{
    KickFromGepek(v);
    gGepekGleda[v] = 0;
    for (new i = 0; i < BROJ_ITEMA; i++) gGepek[v][i] = 0;
}

static SaveGepek(v, item)
{
    if (!gOrgVehDb[v]) return;
    if (gGepek[v][item]) DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT OR REPLACE INTO vehicle_trunks (veh, item, amount) VALUES (%d, %d, %d)", gOrgVehDb[v], item, gGepek[v][item]));
    else DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM vehicle_trunks WHERE veh = %d AND item = %d", gOrgVehDb[v], item));
}

static GepekMjesta(v)
{
    new n = 0;
    for (new i = 0; i < BROJ_ITEMA; i++) if (gGepek[v][i]) n++;
    return n;
}

static PutInGepek(playerid, v, item, n)
{
    if (n <= 0 || n > gInv[playerid][item]) return GEPEK_NEMA;
    if ((!gGepek[v][item] && GepekMjesta(v) >= GEPEK_MJESTA) || gGepek[v][item] + n > gItems[item][ITEM_MAX]) return GEPEK_PUN;
    GiveItem(playerid, item, -n);
    gGepek[v][item] += n;
    SaveGepek(v, item);
    return GEPEK_OK;
}

static TakeFromGepek(playerid, v, item, n)
{
    if (n <= 0 || n > gGepek[v][item]) return GEPEK_NEMA;
    if (!GiveItem(playerid, item, n)) return GEPEK_PUN;
    gGepek[v][item] -= n;
    SaveGepek(v, item);
    return GEPEK_OK;
}

GepekPrebaci(playerid, v, item, n, bool:stavi)
{
    new rez = stavi ? PutInGepek(playerid, v, item, n) : TakeFromGepek(playerid, v, item, n);
    if (rez == GEPEK_OK && item == ITEM_KUTIJA) StandKutijaGepek(playerid, v, stavi);
    else if (rez == GEPEK_OK && LabSanduk(item)) LabSandukGepek(playerid, stavi);
    return rez;
}

GepekImaItem(v, item)
{
    return gGepek[v][item];
}

GepekMakniItem(v, item)
{
    if (!gGepek[v][item]) return;
    gGepek[v][item] = 0;
    SaveGepek(v, item);
}

static GepekCheck()
{
    new t = MAX_PLAYERS - 1, v = MAX_VEHICLES - 1;
    assert(GiveItem(t, ITEM_KOKAIN, 5));
    assert(PutInGepek(t, v, ITEM_KOKAIN, 3) == GEPEK_OK && gInv[t][ITEM_KOKAIN] == 2 && gGepek[v][ITEM_KOKAIN] == 3);
    assert(PutInGepek(t, v, ITEM_KOKAIN, 3) == GEPEK_NEMA && TakeFromGepek(t, v, ITEM_KOKAIN, 4) == GEPEK_NEMA);
    for (new i = 0; i < GEPEK_MJESTA; i++) gGepek[v][i] = 1;
    assert(GiveItem(t, ITEM_MUN_PUSKA, 1) && PutInGepek(t, v, ITEM_MUN_PUSKA, 1) == GEPEK_PUN);
    assert(GiveItem(t, ITEM_MUN_PUSKA, -1));
    ClearGepek(v);
    assert(GiveItem(t, ITEM_KOKAIN, -2) && gInv[t][ITEM_KOKAIN] == 0);
}

static bool:Leti(model)
{
    switch (model)
    {
        case 417, 425, 447, 460, 469, 476, 487, 488, 497, 511, 512, 513, 519, 520, 548, 553, 563, 577, 592, 593: return true;
    }
    return false;
}

static bool:HasGepek(v)
{
    new model = GetVehicleModel(v);
    if (BezKrova(model) || Leti(model)) return false;
    if (RepoVozilo(v)) return false;
    switch (model)
    {
        case 430, 446, 452, 453, 454, 472, 473, 484, 493, 595, 611: return false;
    }
    return true;
}

static bool:ImaGepek(v)
{
    return HasGepek(v) && GetVehicleModel(v) != 408;
}

static gGepekZona[MAX_VEHICLES];

GepekZonaDodaj(v)
{
    if (!ImaGepek(v) || JePrikolica(GetVehicleModel(v))) return;
    new Float:sx, Float:sy, Float:sz;
    GetVehicleModelInfo(GetVehicleModel(v), VEHICLE_MODEL_INFO_SIZE, sx, sy, sz);
    gGepekZona[v] = InterakcijaZona(0.0, 0.0, 0.0, 1.1, 0, 0, SAVJET_GEPEK);
    Zona_NaVozilo(gGepekZona[v], v, 0.0, -sy / 2.0 - 1.0, 0.0);
}

GepekZonaMakni(v)
{
    if (Zona_Postoji(gGepekZona[v])) Zona_Unisti(gGepekZona[v]);
    gGepekZona[v] = 0;
}

GepekAlt(playerid)
{
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || !gUlogiran[playerid]) return 0;
    new v = GepekVozilo(playerid, -1.0);
    if (!v || !ImaGepek(v)) return 0;
    if (StandGepekAlt(playerid, v)) return 1;
    if (LabGepekAlt(playerid, v)) return 1;
    new prazno[1];
    cmd_trunk(playerid, prazno);
    return 1;
}

static bool:BlizuKraja(playerid, v, Float:smjer)
{
    new Float:x, Float:y, Float:z, Float:a, Float:sx, Float:sy, Float:sz;
    if (GetVehicleVirtualWorld(v) != GetPlayerVirtualWorld(playerid) || !GetVehiclePos(v, x, y, z)) return false;
    GetVehicleZAngle(v, a);
    GetVehicleModelInfo(GetVehicleModel(v), VEHICLE_MODEL_INFO_SIZE, sx, sy, sz);
    new Float:px, Float:py, Float:pz;
    GetPlayerPos(playerid, px, py, pz);
    if (floatabs(pz - z) > 2.0) return false;
    px -= x; py -= y;
    new Float:naprijed = (px * -floatsin(a, degrees) + py * floatcos(a, degrees)) * smjer - sy / 2.0;
    new Float:bocno = px * floatcos(a, degrees) + py * floatsin(a, degrees);
    return naprijed >= -0.6 && naprijed <= GEPEK_DOMET - 0.5 && floatabs(bocno) <= sx / 2.0;
}

static GepekVozilo(playerid, Float:smjer)
{
    if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER) return GetPlayerVehicleID(playerid);
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return 0;
    for (new i = 0; i < gVozilaCount; i++) if (BlizuKraja(playerid, gVozila[i], smjer)) return gVozila[i];
    return 0;
}

static bool:GepekOtvoren(v)
{
    new e, l, a, d, bn, bt, o;
    GetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    return bt == 1;
}

static bool:CanUseGepek(playerid, v)
{
    if (!ImaGepek(v))
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema prtljaznik."));
        return false;
    }
    if (GepekOtvoren(v) || ImaKljuc(playerid, v)) return true;
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate kljuceve ovog vozila."));
    return false;
}

static bool:GepekZauzet(playerid, v)
{
    new g = gGepekGleda[v] - 1;
    return g >= 0 && g != playerid && gUlogiran[g] && gGepekV[g] == v && GetPlayerState(g) == PLAYER_STATE_ONFOOT && BlizuKraja(g, v, -1.0);
}

static GepekPusti(playerid)
{
    new v = gGepekV[playerid];
    if (gGepekGleda[v] == playerid + 1) gGepekGleda[v] = 0;
}

static bool:Poklopac(v, bool:hauba)
{
    new e, l, a, d, bn, bt, o;
    GetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    if (hauba) bn = bn == 1 ? 0 : 1;
    else bt = bt == 1 ? 0 : 1;
    SetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    return (hauba ? bn : bt) == 1;
}

static ShowGepek(playerid)
{
    new v = gGepekV[playerid], list[640], row[64], title[96], count = 0;
    gGepekGleda[v] = playerid + 1;
    format(list, sizeof list, "%s\t%s\n{8AB4F8}%s\t\n{8AB4F8}%s\t\n", T(playerid, "Predmet"), T(playerid, "Kolicina"), T(playerid, "Stavi predmet"), T(playerid, gGepekDrzi[v] ? ("Zatvori prtljaznik") : ("Ostavi otvoren")));
    new len = strlen(list), vuce = GetDragged(playerid);
    gGepekAkcija[playerid] = gGepekPlayer[v] ? INVALID_PLAYER_ID - 1 : vuce != INVALID_PLAYER_ID ? vuce : playerid;
    if (gGepekAkcija[playerid] == playerid) format(row, sizeof row, "{8AB4F8}%s\t", T(playerid, "Udji u prtljaznik"));
    else if (gGepekAkcija[playerid] == vuce) format(row, sizeof row, T(playerid, "{8AB4F8}Stavi %s u prtljaznik\t"), GetRPIme(vuce));
    if (!gGepekPlayer[v]) DodajStupac(list, len, row);
    for (new i = 0; i < BROJ_ITEMA; i++)
    {
        if (!gGepek[v][i]) continue;
        format(row, sizeof row, "%s\t%d %s", T(playerid, gItems[i][ITEM_NAME]), gGepek[v][i], T(playerid, gItems[i][ITEM_UNIT]));
        if (DodajStupac(list, len, row)) gGepekRed[playerid][count++] = i;
    }
    gGepekBroj[playerid] = count;
    if (gGepekPlayer[v])
    {
        format(row, sizeof row, "{FF6347}%s\t%s", GetRPIme(gGepekPlayer[v] - 1), T(playerid, "Osoba"));
        DodajStupac(list, len, row);
    }
    format(title, sizeof title, T(playerid, "Prtljaznik (%d/%d)"), count, GEPEK_MJESTA);
    return PrikaziDialog(playerid, DLG_GEPEK, DIALOG_STYLE_TABLIST_HEADERS, title, list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
}

static bool:IsGepekOpen(playerid)
{
    new v = gGepekV[playerid];
    if (GetVehicleModel(v) && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && BlizuKraja(playerid, v, -1.0) && GepekOtvoren(v)) return true;
    GepekPusti(playerid);
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod otvorenog prtljaznika."));
    return false;
}

static GepekKolicina(playerid, item, bool:stavlja)
{
    gGepekItem[playerid] = item;
    gGepekPut[playerid] = stavlja;
    return PrikaziDialog(playerid, DLG_GEPEK_KOLICINA, DIALOG_STYLE_INPUT, T(playerid, gItems[item][ITEM_NAME]), T(playerid, "Unesite kolicinu:"), T(playerid, "U redu"), T(playerid, "Natrag"));
}

DLG:gepek(playerid, response, listitem)
{
    if (!response)
    {
        new v = gGepekV[playerid];
        GepekPusti(playerid);
        if (GetVehicleModel(v) && !gGepekDrzi[v] && GepekOtvoren(v))
        {
            Poklopac(v, false);
            PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s zatvara prtljaznik.", GetRPIme(playerid), "", 1);
        }
        return 1;
    }
    if (!IsGepekOpen(playerid)) return 1;
    if (listitem == 1 && !gGepekDrzi[gGepekV[playerid]])
    {
        gGepekDrzi[gGepekV[playerid]] = true;
        return ShowGepek(playerid);
    }
    if (listitem == 1)
    {
        gGepekDrzi[gGepekV[playerid]] = false;
        GepekPusti(playerid);
        Poklopac(gGepekV[playerid], false);
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s zatvara prtljaznik.", GetRPIme(playerid), "", 1);
        return 1;
    }
    if (listitem == 0)
    {
        new list[512], row[64], len = 0, count = 0;
        for (new i = 0; i < BROJ_ITEMA; i++)
        {
            if (!gInv[playerid][i]) continue;
            format(row, sizeof row, "%s (%d %s)", T(playerid, gItems[i][ITEM_NAME]), gInv[playerid][i], T(playerid, gItems[i][ITEM_UNIT]));
            if (DodajStupac(list, len, row)) gGepekRed[playerid][count++] = i;
        }
        gGepekBroj[playerid] = count;
        if (!count)
        {
            SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate tog predmeta."));
            return ShowGepek(playerid);
        }
        return PrikaziDialog(playerid, DLG_GEPEK_STAVI, DIALOG_STYLE_LIST, T(playerid, "Stavi predmet"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
    }
    listitem -= 2;
    if (gGepekAkcija[playerid] != INVALID_PLAYER_ID - 1)
    {
        if (listitem == 0)
        {
            new v = gGepekV[playerid], t = gGepekAkcija[playerid];
            GepekPusti(playerid);
            if (gGepekPlayer[v]) return ObavijestGreska(playerid, T(playerid, "U prtljazniku je vec netko."));
            if (t != playerid && GetDragged(playerid) != t) return ShowGepek(playerid);
            return GepekUbaci(playerid, t, v);
        }
        listitem--;
    }
    if (listitem < 0 || listitem >= gGepekBroj[playerid]) return ShowGepek(playerid);
    return GepekKolicina(playerid, gGepekRed[playerid][listitem], false);
}

DLG:gepek_stavi(playerid, response, listitem)
{
    if (!IsGepekOpen(playerid)) return 1;
    if (!response || listitem < 0 || listitem >= gGepekBroj[playerid]) return ShowGepek(playerid);
    return GepekKolicina(playerid, gGepekRed[playerid][listitem], true);
}

DLG:gepek_kolicina(playerid, response, const inputtext[])
{
    if (!IsGepekOpen(playerid)) return 1;
    if (!response) return ShowGepek(playerid);
    if (!ProvjeriBroj(inputtext) || strlen(inputtext) > 9)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Neispravna kolicina."));
        return ShowGepek(playerid);
    }
    new v = gGepekV[playerid], item = gGepekItem[playerid], n = strval(inputtext);
    new rez = GepekPrebaci(playerid, v, item, n, gGepekPut[playerid]);
    if (rez == GEPEK_NEMA) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate toliko."));
    else if (rez == GEPEK_PUN) SendClientMessage(playerid, COLOR_ERROR, gGepekPut[playerid] ? T(playerid, "Prtljaznik je pun.") : T(playerid, "Ne mozete nositi toliko."));
    else PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, gGepekPut[playerid] ? ("* %s nesto stavlja u prtljaznik.") : ("* %s nesto uzima iz prtljaznika."), GetRPIme(playerid), "", 1);
    return ShowGepek(playerid);
}

static GepekIza(v, &Float:x, &Float:y, &Float:z)
{
    new Float:a, Float:sx, Float:sy, Float:sz;
    GetVehiclePos(v, x, y, z);
    GetVehicleZAngle(v, a);
    GetVehicleModelInfo(GetVehicleModel(v), VEHICLE_MODEL_INFO_SIZE, sx, sy, sz);
    x += (sy / 2.0 + 1.0) * floatsin(a, degrees);
    y -= (sy / 2.0 + 1.0) * floatcos(a, degrees);
    z += 0.3;
}

static SplitGepek(playerid)
{
    new v = gInGepek[playerid];
    gInGepek[playerid] = 0;
    gGepekSam[playerid] = false;
    gGepekPlayer[v] = 0;
}

GepekAltIzlaz(playerid, KEY:newkeys, KEY:oldkeys)
{
    new v = gInGepek[playerid];
    if (!v || !gGepekSam[playerid] || !(newkeys & KEY_WALK) || (oldkeys & KEY_WALK)) return 0;
    OpenGepek(v);
    KickFromGepek(v);
    return 1;
}

KickFromGepek(v)
{
    new t = gGepekPlayer[v] - 1;
    if (t < 0) return;
    SplitGepek(t);
    GepekKameraMakni(t);
    GepekIza(v, gGepekIzlaz[t][0], gGepekIzlaz[t][1], gGepekIzlaz[t][2]);
    gGepekSvijet[t][0] = GetVehicleInterior(v);
    gGepekSvijet[t][1] = GetVehicleVirtualWorld(v);
    gGepekLeaving[t] = true;
    TogglePlayerSpectating(t, false);
}

bool:GepekSpawn(playerid)
{
    if (!gGepekLeaving[playerid]) return false;
    gGepekLeaving[playerid] = false;
    SetPlayerInterior(playerid, gGepekSvijet[playerid][0]);
    SetPlayerVirtualWorld(playerid, gGepekSvijet[playerid][1]);
    SetPlayerPos(playerid, gGepekIzlaz[playerid][0], gGepekIzlaz[playerid][1], gGepekIzlaz[playerid][2]);
    SetPlayerHealth(playerid, gGepekZdravlje[playerid][0]);
    SetPlayerArmour(playerid, gGepekZdravlje[playerid][1]);
    VratiLisice(playerid);
    BlackScreen(playerid, false);
    SetCameraBehindPlayer(playerid);
    return true;
}

GepekDisconnect(playerid)
{
    GepekKameraMakni(playerid);
    if (gInGepek[playerid]) SplitGepek(playerid);
    gGepekLeaving[playerid] = false;
    GepekPusti(playerid);
    gGepekV[playerid] = 0;
}

static OpenGepek(v)
{
    new e, l, a, d, bn, bt, o;
    GetVehicleParamsEx(v, e, l, a, d, bn, bt, o);
    if (bt == 1) return false;
    Poklopac(v, false);
    return true;
}

CMD:frisktrunk(playerid, params[])
{
    if (!PDNaDuznosti(playerid)) return 1;
    new v = GetPlayerState(playerid) == PLAYER_STATE_ONFOOT ? GepekVozilo(playerid, -1.0) : 0;
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod vozila."));
    if (!ImaGepek(v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema prtljaznik."));
    new otvorio = OpenGepek(v);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s pretresa prtljaznik.", GetRPIme(playerid), "", 1);
    ApplyAnimation(playerid, "POLICE", "plc_drgbst_01", 4.1, true, false, false, false, 0);
    SetTimerEx("GepekPretresEnd", GEPEK_PRETRES_MS, false, "iiii", playerid, gAccountId[playerid], v, otvorio);
    return 1;
}

forward GepekPretresEnd(playerid, racun, v, otvorio);
public GepekPretresEnd(playerid, racun, v, otvorio)
{
    if (!GetVehicleModel(v)) return;
    if (otvorio) Poklopac(v, false);
    if (!gUlogiran[playerid] || gAccountId[playerid] != racun) return;
    ClearAnimations(playerid);
    if (!BlizuKraja(playerid, v, -1.0)) return;
    new tekst[256], row[96], vlasnik = VoziloVlasnikRacun(v), bool:dozvola = vlasnik <= 0 || DozvolaRacun(vlasnik);
    if (gGepekPlayer[v])
    {
        new osoba[80];
        format(osoba, sizeof osoba, T(playerid, "Osoba u prtljazniku: %s"), GetRPIme(gGepekPlayer[v] - 1));
        format(row, sizeof row, "~r~%s~w~", osoba);
        FriskRed(tekst, sizeof tekst, row);
    }
    for (new i = 0; i < BROJ_ITEMA; i++)
    {
        if (!gGepek[v][i]) continue;
        new bool:los = PredmetIlegalan(i, dozvola);
        format(row, sizeof row, "%s%s - %d %s%s", los ? ("~r~") : (""), T(playerid, gItems[i][ITEM_NAME]), gGepek[v][i], T(playerid, gItems[i][ITEM_UNIT]), los ? ("~w~") : (""));
        FriskRed(tekst, sizeof tekst, row);
    }
    if (!tekst[0]) ObavijestInfo(playerid, T(playerid, "Pretres prtljaznika"), T(playerid, "Nista nije pronadeno."));
    else IgraObavijest(playerid, T(playerid, "Pretres prtljaznika"), 0x27AE60E6, tekst, 10000);
}

static GepekUbaci(playerid, t, v)
{
    OpenGepek(v);
    if (t != playerid) StopDrag(t);
    SpremiSvoOruzje(t);
    GetPlayerHealth(t, gGepekZdravlje[t][0]);
    GetPlayerArmour(t, gGepekZdravlje[t][1]);
    gGepekPlayer[v] = t + 1;
    gInGepek[t] = v;
    gGepekSam[t] = t == playerid;
    if (t == playerid) PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s ulazi u prtljaznik.", GetRPIme(playerid), "", 1);
    else PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s stavlja %s u prtljaznik.", GetRPIme(playerid), GetRPIme(t), 1);
    BlackScreen(t, !GepekOtvoren(v));
    TogglePlayerSpectating(t, true);
    GepekKameraStvori(t, v);
    return 1;
}

CMD:trunkout(playerid, params[])
{
    if (!gUlogiran[playerid] || ImaLisice(playerid)) return 1;
    new v = GetPlayerState(playerid) == PLAYER_STATE_ONFOOT ? GepekVozilo(playerid, -1.0) : 0;
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod vozila."));
    if (!CanUseGepek(playerid, v)) return 1;
    if (!gGepekPlayer[v]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "U prtljazniku nema nikoga."));
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s vadi %s iz prtljaznika.", GetRPIme(playerid), GetRPIme(gGepekPlayer[v] - 1), 1);
    OpenGepek(v);
    KickFromGepek(v);
    return 1;
}

CMD:trunk(playerid, params[])
{
    if (IsRanjen(playerid)) return 1;
    if (!gUlogiran[playerid]) return 1;
    new v = GepekVozilo(playerid, -1.0);
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod vozila."));
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
    {
        if (!ImaGepek(v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema prtljaznik."));
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, Poklopac(v, false) ? ("* %s otvara prtljaznik.") : ("* %s zatvara prtljaznik."), GetRPIme(playerid), "", 1);
        return 1;
    }
    if (!CanUseGepek(playerid, v)) return 1;
    if (GepekZauzet(playerid, v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Netko vec pretrazuje prtljaznik."));
    if (!GepekOtvoren(v))
    {
        gGepekDrzi[v] = false;
        Poklopac(v, false);
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s otvara prtljaznik.", GetRPIme(playerid), "", 1);
    }
    gGepekV[playerid] = v;
    return ShowGepek(playerid);
}

CMD:hood(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate voziti."));
    new v = GetPlayerVehicleID(playerid);
    if (!HasGepek(v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema haubu."));
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, Poklopac(v, true) ? ("* %s otvara haubu.") : ("* %s zatvara haubu."), GetRPIme(playerid), "", 1);
    return 1;
}

#define MARICA_MODEL        427
#define HITNA_MODEL         416
#define MARICA_SJEDALO      2
#define MARICA_SVIJET       5000
#define MARICA_INT          4
#define HITNA_INT           1
#define PRIKOLICA_INT       2
#define PRIKOLICA_KUKA      8.0
#define PRIKOLICA_OBJEKT    3174
#define PRIKOLICA_OBJEKT_VELIKA 3175
#define PRIKOLICA_OBJ_Y     -1.0
#define PRIKOLICA_OBJ_Y_VELIKA -2.5
#define PRIKOLICA_OBJ_Z     -0.8
#define PRIKOLICA_DOMET     2.5
#define PRIKOLICA_STRANA    -1.0
#define PRIKOLICA_VRATA     2.2
#define PRIKOLICA_OBJ_Z_VELIKA -1.55

static gPrikolicaObj[MAX_VEHICLES];
static gPrikolicaZona[MAX_VEHICLES];
static gMaricaU[MAX_PLAYERS], Float:gMaricaIzlaz[MAX_PLAYERS][3];

InitMarica()
{
    Objekt_Stvori(19321, 225.77921, 1778.15930, 300.00000, 0.00000, 0.00000, 0.00000, -1, 3);
    Objekt_Stvori(19321, 225.77921, 1771.00867, 300.00000, 0.00000, 0.00000, 0.00000, -1, 3);

    CreateVehicle(MARICA_MODEL, -1712.4635, 13.0354, 3.7423, 0.0000, -1, -1, 100);
    CreateVehicle(HITNA_MODEL, -1708.0593, 11.0412, 3.7423, 0.0000, -1, -1, 100);
    CreateVehicle(MARICA_MODEL, -1703.7712, 9.2236, 3.7423, 0.0000, -1, -1, 100);
}

static bool:PrikolicaVrata(v, &Float:x, &Float:y, &Float:z)
{
    new Float:a;
    if (!GetVehiclePos(v, x, y, z)) return false;
    GetVehicleZAngle(v, a);
    new Float:oy = GetVehicleModel(v) == PRIKOLICA_VELIKA ? PRIKOLICA_OBJ_Y_VELIKA : PRIKOLICA_OBJ_Y;
    x += floatcos(a, degrees) * PRIKOLICA_STRANA * PRIKOLICA_VRATA - floatsin(a, degrees) * oy;
    y += floatsin(a, degrees) * PRIKOLICA_STRANA * PRIKOLICA_VRATA + floatcos(a, degrees) * oy;
    return true;
}

static bool:MaricaBehind(v, &Float:x, &Float:y, &Float:z)
{
    if (JePrikolica(GetVehicleModel(v))) return PrikolicaVrata(v, x, y, z);
    new Float:a, Float:sirina, Float:duzina, Float:visina;
    if (!GetVehiclePos(v, x, y, z)) return false;
    GetVehicleZAngle(v, a);
    GetVehicleModelInfo(GetVehicleModel(v), VEHICLE_MODEL_INFO_SIZE, sirina, duzina, visina);
    x += (duzina / 2.0 + 1.0) * floatsin(-a + 180.0, degrees);
    y += (duzina / 2.0 + 1.0) * floatcos(-a + 180.0, degrees);
    return true;
}

UMarici(playerid)
{
    return gMaricaU[playerid] != 0;
}

MaricaReset(playerid)
{
    if (!gMaricaU[playerid]) return;
    gMaricaU[playerid] = 0;
    VrijemeIgrac(playerid);
}

static MaricaExit(playerid)
{
    new Float:x, Float:y, Float:z;
    if (MaricaBehind(gMaricaU[playerid], x, y, z)) z += 0.3;
    else
    {
        x = gMaricaIzlaz[playerid][0];
        y = gMaricaIzlaz[playerid][1];
        z = gMaricaIzlaz[playerid][2];
    }
    PrebaciIgraca(playerid, 0, 0, x, y, z);
    new Float:a;
    GetVehicleZAngle(gMaricaU[playerid], a);
    SetPlayerFacingAngle(playerid, JePrikolica(GetVehicleModel(gMaricaU[playerid])) ? a - 90.0 * PRIKOLICA_STRANA : a + 180.0);
    MaricaReset(playerid);
}

static UdjiUMaricu(playerid, v)
{
    new model = GetVehicleModel(v), unutra = MARICA_INT, svijet = MARICA_SVIJET + v, Float:x = 1462.27, Float:y = 1182.16, Float:z = -6.18;
    if (model == HITNA_MODEL)
    {
        unutra = HITNA_INT;
        x = 1435.64;
        y = 1229.4;
        z = -0.2;
    }
    else if (JePrikolica(model))
    {
        unutra = PRIKOLICA_INT;
        x = 0.3440;
        y = -0.5140;
        z = 1000.5490;
    }
    GetPlayerPos(playerid, gMaricaIzlaz[playerid][0], gMaricaIzlaz[playerid][1], gMaricaIzlaz[playerid][2]);
    gMaricaU[playerid] = v;
    PrebaciIgraca(playerid, unutra, svijet, x, y, z, 180.0);
    SetPlayerTime(playerid, 0, 0);
    SetCameraBehindPlayer(playerid);
    Objekt_Ucitaj(playerid, x, y, z, svijet, unutra);
    if (unutra == PRIKOLICA_INT) Savjet(playerid, T(playerid, "~y~F~w~ - vrata"), 4000);
    else SendClientMessage(playerid, COLOR_INFO, T(playerid, "Stisni Enter da izadjes iz vozila."));
}

PrikolicaUdji(playerid, v)
{
    UdjiUMaricu(playerid, v);
}

PrikolicaIzadji(playerid)
{
    MaricaExit(playerid);
}

MaricaEnter(playerid, PLAYER_STATE:newstate)
{
    if (newstate != PLAYER_STATE_PASSENGER || !gUlogiran[playerid] || GetPlayerVehicleSeat(playerid) < MARICA_SJEDALO) return;
    new v = GetPlayerVehicleID(playerid), model = GetVehicleModel(v);
    if (model == MARICA_MODEL || model == HITNA_MODEL) UdjiUMaricu(playerid, v);
}

forward bool:PrikolicaZakljucana(v);

JePrikolica(model)
{
    return model == PRIKOLICA_MODEL || model == PRIKOLICA_VELIKA;
}

PrikolicaUnutra(playerid)
{
    new v = gMaricaU[playerid];
    return v && JePrikolica(GetVehicleModel(v)) && GetPlayerVirtualWorld(playerid) == MARICA_SVIJET + v ? v : 0;
}

PrikolicaSvijet(v)
{
    return MARICA_SVIJET + v;
}

bool:PrikolicaPrazna(v)
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gMaricaU[i] == v && GetPlayerVirtualWorld(i) == MARICA_SVIJET + v) return false;
    return true;
}

PrikolicaKodVrata(playerid)
{
    if (GetPlayerVirtualWorld(playerid) || GetPlayerInterior(playerid)) return 0;
    new Float:vx, Float:vy, Float:vz;
    for (new i = 0; i < gVozilaCount; i++)
    {
        new v = gVozila[i];
        if (!JePrikolica(GetVehicleModel(v)) || GetVehicleVirtualWorld(v) || !PrikolicaVrata(v, vx, vy, vz) || !IsPlayerInRangeOfPoint(playerid, PRIKOLICA_DOMET, vx, vy, vz)) continue;
        return v;
    }
    return 0;
}

PrikolicaDodaj(v)
{
    if (!JePrikolica(GetVehicleModel(v))) return;
    gPrikolicaObj[v] = Objekt_Stvori(GetVehicleModel(v) == PRIKOLICA_VELIKA ? PRIKOLICA_OBJEKT_VELIKA : PRIKOLICA_OBJEKT, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    Objekt_NaVozilo(gPrikolicaObj[v], v, 0.0, GetVehicleModel(v) == PRIKOLICA_VELIKA ? PRIKOLICA_OBJ_Y_VELIKA : PRIKOLICA_OBJ_Y, GetVehicleModel(v) == PRIKOLICA_VELIKA ? PRIKOLICA_OBJ_Z_VELIKA : PRIKOLICA_OBJ_Z, 0.0, 0.0, 0.0);
    new Float:oy = GetVehicleModel(v) == PRIKOLICA_VELIKA ? PRIKOLICA_OBJ_Y_VELIKA : PRIKOLICA_OBJ_Y;

    gPrikolicaZona[v] = InterakcijaZona(
        0.0, 0.0, 0.0,
        PRIKOLICA_DOMET,
        0, 0, SAVJET_ULAZ
    );

    Zona_NaVozilo(
        gPrikolicaZona[v],
        v,
        PRIKOLICA_STRANA * PRIKOLICA_VRATA,
        oy,
        0.0
    );
}

PrikolicaOtkaci(c)
{
    new t = GetVehicleTrailer(c);
    if (t && JePrikolica(GetVehicleModel(t))) DetachTrailerFromVehicle(c);
}

PrikolicaMakni(v)
{
    PrikolicaOtkaci(v);
    if (!JePrikolica(GetVehicleModel(v))) return;
    Objekt_Unisti(gPrikolicaObj[v]);
    if (VlasnikDb(v)) NamjestajKucaIsprazni(-VlasnikDb(v));
    if (Zona_Postoji(gPrikolicaZona[v])) Zona_Unisti(gPrikolicaZona[v]);
    gPrikolicaZona[v] = 0;
}

PrikolicaUlaz(playerid)
{
    if (ImaLisice(playerid)) return 0;
    new v = PrikolicaKodVrata(playerid);
    if (!v) return 0;
    KampVrata(playerid, v, false);
    return 1;
}

static PrikolicaVuca(playerid, bool:javi)
{
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return javi && SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate voziti."));
    new v = GetPlayerVehicleID(playerid), t = GetVehicleTrailer(v);
    if (t && JePrikolica(GetVehicleModel(t)))
    {
        DetachTrailerFromVehicle(v);
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s otkacuje prikolicu.", GetRPIme(playerid), "", 1);
        return 1;
    }
    if (!HasGepek(v)) return javi && SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo ne moze vuci prikolicu."));
    new Float:x, Float:y, Float:z;
    GepekIza(v, x, y, z);
    for (new i = 0; i < gVozilaCount; i++)
    {
        t = gVozila[i];
        if (!JePrikolica(GetVehicleModel(t)) || GetVehicleVirtualWorld(t) || GetVehicleDistanceFromPoint(t, x, y, z) > PRIKOLICA_KUKA) continue;
        new Float:a, Float:vx, Float:vy, Float:vz, Float:cx, Float:cy, Float:cz, Float:tx, Float:ty, Float:tz;
        GetVehiclePos(v, vx, vy, vz);
        GetVehicleZAngle(v, a);
        GetVehicleModelInfo(GetVehicleModel(v), VEHICLE_MODEL_INFO_SIZE, cx, cy, cz);
        GetVehicleModelInfo(GetVehicleModel(t), VEHICLE_MODEL_INFO_SIZE, tx, ty, tz);
        new Float:l = cy / 2.0 + ty / 2.0 + 0.3;
        SetVehicleVelocity(v, 0.0, 0.0, 0.0);
        SetVehicleVelocity(t, 0.0, 0.0, 0.0);
        SetVehiclePos(t, vx + l * floatsin(a, degrees), vy - l * floatcos(a, degrees), vz + 0.2);
        SetVehicleZAngle(t, a);
        SetTimerEx("PrikolicaKvaci", 200, false, "ii", t, v);
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s kaci prikolicu.", GetRPIme(playerid), "", 1);
        return 1;
    }
    return javi && SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nema slobodne prikolice iza vozila."));
}

forward PrikolicaKvaci(t, v);
public PrikolicaKvaci(t, v)
{
    if (!JePrikolica(GetVehicleModel(t)) || !GetVehicleModel(v) || GetVehicleTrailer(v) || GetVehicleDistanceFromPoint(t, 0.0, 0.0, 0.0) == 0.0) return;
    new Float:x, Float:y, Float:z;
    GetVehiclePos(v, x, y, z);
    if (GetVehicleDistanceFromPoint(t, x, y, z) > PRIKOLICA_KUKA + 4.0) return;
    AttachTrailerToVehicle(t, v);
}

PrikolicaAlt(playerid, KEY:newkeys, KEY:oldkeys)
{
    if ((newkeys & KEY_FIRE) && !(oldkeys & KEY_FIRE) && gUlogiran[playerid]) PrikolicaVuca(playerid, false);
}

CMD:zakaci(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    return PrikolicaVuca(playerid, true);
}

MaricaKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gUlogiran[playerid] || !gMaricaU[playerid]) return;
    if (GetPlayerVirtualWorld(playerid) != MARICA_SVIJET + gMaricaU[playerid]) MaricaReset(playerid);
    else if ((newkeys & KEY_SECONDARY_ATTACK) && !(oldkeys & KEY_SECONDARY_ATTACK))
    {
        new Float:vx, Float:vy, Float:vz;
        if (JePrikolica(GetVehicleModel(gMaricaU[playerid])))
        {
            if (IsPlayerInRangeOfPoint(playerid, PRIKOLICA_DOMET, 0.3440, -0.5140, 1000.5490)) KampVrata(playerid, gMaricaU[playerid], true);
            return;
        }
        GetVehicleVelocity(gMaricaU[playerid], vx, vy, vz);
        if (ImaLisice(playerid) && VectorSize(vx, vy, vz) > 0.02) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo se krece."));
        else MaricaExit(playerid);
    }
}

#define HELI_LSPD           7
#define HELI_NEWS           6
#define HELI_DOMET          200.0
#define HELI_ZAPIS_MS       60000
#define HELI_VIJEST_MS      30000
#define HELI_BROJ           (HELI_LSPD + HELI_NEWS)
#define HELI_MODEL_LSPD     497
#define HELI_MODEL_NEWS     488
#define HELI_SKIN_LSPD      280
#define HELI_SKIN_NEWS      170
#define HELI_START_MS       3000
#define HELI_RAZMAK_MS      200
#define HELI_RESPAWN_MS     60000
#define HELI_PRATI_MS       45000

static const Float:gHeliStart[HELI_BROJ][4] = {
    { 400.0, -1800.0, 65.0, 38.55 },
    { 1072.44, -1048.86, 162.64, 290.35 },
    { 2144.03, -1199.7, 110.29, 267.86 },
    { 2683.07, -1775.47, 81.69, 121.71 },
    { 2421.4, -2285.23, 89.02, 64.8 },
    { 1325.43, -2107.44, 77.29, 79.28 },
    { 720.0, -1400.0, 115.0, 325.84 },
    { 1410.0, -830.0, 190.0, 87.31 },
    { 681.44, -1911.75, 62.91, 291.34 },
    { 2769.27, -1621.44, 82.22, 229.99 },
    { 1450.0, -2300.0, 85.0, 143.6 },
    { 2240.36, -2685.81, 94.19, 276.8 },
    { 2583.38, -2197.27, 92.83, 87.96 }
};

static gHeliNpc[HELI_BROJ], gHeliVozilo[HELI_BROJ], gHeliZapis[MAX_PLAYERS], gHeliVijest, gHeliPrati[HELI_BROJ], gHeliPratiDo[HELI_BROJ], bool:gHeliVraca[HELI_BROJ];

InitHeli()
{
    for (new i = 0; i < HELI_BROJ; i++) SetTimerEx("HeliStvori", HELI_START_MS + i * HELI_RAZMAK_MS, false, "i", i);
    SetTimer("HeliPratnja", 1000, true);
}

forward HeliStvori(i);
public HeliStvori(i)
{
    new v = CreateVehicle(i < HELI_LSPD ? HELI_MODEL_LSPD : HELI_MODEL_NEWS, gHeliStart[i][0], gHeliStart[i][1], gHeliStart[i][2], gHeliStart[i][3], -1, -1, -1);
    if (v == INVALID_VEHICLE_ID) return;
    new lik = Lik_Stvori(i < HELI_LSPD ? HELI_SKIN_LSPD : HELI_SKIN_NEWS, gHeliStart[i][0], gHeliStart[i][1], gHeliStart[i][2], gHeliStart[i][3]);
    if (lik == INVALID_LIK)
    {
        DestroyVehicle(v);
        return;
    }
    gHeliNpc[i] = lik;
    gHeliVozilo[i] = v;
    Lik_Neranjiv(lik, true);
    SetVehicleParamsEx(v, 1, 1, 0, 0, 0, 0, 0);
    Lik_UVozilo(lik, v, 0);
    SetTimerEx("HeliLeti", 1000, false, "i", i);
}

forward HeliLeti(i);
public HeliLeti(i)
{
    if (!gHeliVozilo[i]) return;
    new ime[16];
    format(ime, sizeof ime, i < HELI_LSPD ? ("heli_lspd_%d") : ("heli_news_%d"), i < HELI_LSPD ? i + 1 : i - HELI_LSPD + 1);
    gHeliPrati[i] = 0;
    gHeliVraca[i] = false;
    Lik_LetiRutom(gHeliNpc[i], ime);
}

static HeliPrati(i, playerid)
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    if (!gHeliPrati[i]) gHeliPratiDo[i] = GetTickCount() + HELI_PRATI_MS;
    gHeliPrati[i] = playerid + 1;
    gHeliVraca[i] = false;
    Lik_LetiOko(gHeliNpc[i], x, y, z + 45.0, 35.0, 22.0);
}

static HeliVrati(i)
{
    gHeliPrati[i] = 0;
    gHeliVraca[i] = true;
    Lik_Leti(gHeliNpc[i], gHeliStart[i][0], gHeliStart[i][1], gHeliStart[i][2], 30.0);
}

forward HeliPratnja();
public HeliPratnja()
{
    for (new i = 0; i < HELI_BROJ; i++)
    {
        if (!gHeliVozilo[i] || !gHeliPrati[i]) continue;
        new p = gHeliPrati[i] - 1;
        if (!IsPlayerConnected(p) || !gUlogiran[p] || GetPlayerInterior(p) || GetPlayerVirtualWorld(p) || GetTickCount() - gHeliPratiDo[i] >= 0) HeliVrati(i);
        else HeliPrati(i, p);
    }
}

HeliStigao(lik)
{
    for (new i = 0; i < HELI_BROJ; i++)
    {
        if (!gHeliVozilo[i] || gHeliNpc[i] != lik || !gHeliVraca[i]) continue;
        HeliLeti(i);
        return 1;
    }
    return 0;
}

HeliSnimkaKraj(lik)
{
    for (new i = 0; i < HELI_BROJ; i++)
    {
        if (!gHeliVozilo[i] || gHeliNpc[i] != lik) continue;
        HeliLeti(i);
        return 1;
    }
    return 0;
}

static bool:HeliVidi(playerid, &bool:vijest, bool:prati = false)
{
    if (!gUlogiran[playerid] || GetPlayerInterior(playerid) || GetPlayerVirtualWorld(playerid) || PolicajacNaDuznosti(playerid)) return false;
    new Float:x, Float:y, Float:z, Float:hx, Float:hy, Float:hz, bool:vidi = false;
    GetPlayerPos(playerid, x, y, z);
    for (new i = 0; i < HELI_BROJ; i++)
    {
        if (!gHeliVozilo[i]) continue;
        Lik_Pozicija(gHeliNpc[i], hx, hy, hz);
        if (VectorSize(hx - x, hy - y, hz - z) > HELI_DOMET || Kolizija_Zraka(hx, hy, hz - 2.0, x, y, z + 0.5)) continue;
        vidi = true;
        if (i >= HELI_LSPD) vijest = true;
        if (!prati) continue;
        HeliPrati(i, playerid);
        gHeliPratiDo[i] = GetTickCount() + HELI_PRATI_MS;
    }
    return vidi;
}

HeliVidiIgraca(playerid)
{
    new bool:vijest;
    return HeliVidi(playerid, vijest) ? 1 : 0;
}

static HeliPrijava(playerid)
{
    new sad = GetTickCount();
    if (sad - gHeliZapis[playerid] < HELI_ZAPIS_MS) return;
    gHeliZapis[playerid] = sad;
    if (Prekrsaj(playerid)) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Helikopter vas je uocio. Razina potjernice: %d."), GetPlayerWantedLevel(playerid));
}

HeliPucnjava(playerid, BULLET_HIT_TYPE:hittype)
{
    new bool:vijest = false;
    if (hittype != BULLET_HIT_TYPE_PLAYER || !HeliVidi(playerid, vijest, true)) return;
    HeliPrijava(playerid);
    new sad = GetTickCount();
    if (vijest && sad - gHeliVijest >= HELI_VIJEST_MS)
    {
        new Float:x, Float:y, Float:z;
        GetPlayerPos(playerid, x, y, z);
        gHeliVijest = sad;
        PosaljiSvima(COLOR_ADMIN, "LS News: Prijavljena pucnjava u podrucju %s.", CestaZona(x, y));
    }
}

static HeliKradja(playerid)
{
    new bool:vijest = false;
    if (HeliVidi(playerid, vijest, true)) HeliPrijava(playerid);
}

VoziloSmjer(v, &Float:x, &Float:y, &Float:z, &Float:fx, &Float:fy)
{
    new Float:a;
    GetVehiclePos(v, x, y, z);
    GetVehicleZAngle(v, a);
    fx = -floatsin(a, degrees);
    fy = floatcos(a, degrees);
}

SlobodnoParkiranje(&Float:x, &Float:y, Float:z, Float:a, Float:bok, Float:red)
{
    new Float:fx = -floatsin(a, degrees), Float:fy = floatcos(a, degrees), Float:vx, Float:vy, Float:vz;
    for (new k = 0; k < 25; k++)
    {
        new Float:s = float((k % 5 + 1) / 2) * ((k % 5) % 2 ? 1.0 : -1.0) * bok, Float:r = float(k / 5) * red;
        new Float:cx = x + fy * s - fx * r, Float:cy = y - fx * s - fy * r, bool:slobodno = true;
        for (new v = 1; v < MAX_VEHICLES && slobodno; v++)
        {
            if (!GetVehicleModel(v)) continue;
            GetVehiclePos(v, vx, vy, vz);
            if (floatabs(vz - z) < 5.0 && VectorSize(vx - cx, vy - cy, 0.0) < bok * 0.9) slobodno = false;
        }
        if (!slobodno) continue;
        x = cx;
        y = cy;
        return 1;
    }
    return 0;
}

HeliMrtav(v)
{
    for (new i = 0; i < HELI_BROJ; i++)
    {
        if (gHeliVozilo[i] != v) continue;
        Lik_Ukloni(gHeliNpc[i]);
        DestroyVehicle(v);
        gHeliVozilo[i] = 0;
        SetTimerEx("HeliStvori", HELI_RESPAWN_MS, false, "i", i);
        return 1;
    }
    return 0;
}

static const gVoziloBrzina[212] = {
    160, 160, 200, 120, 150, 165, 110, 170, 110, 180, 160, 240, 160, 160, 140, 230, 155, 200,
    150, 160, 180, 180, 165, 145, 170, 200, 200, 170, 170, 200, 190, 130, 80, 180, 200, 120,
    160, 160, 160, 160, 160, 75, 150, 150, 110, 165, 190, 200, 190, 150, 120, 240, 190, 190,
    190, 140, 160, 160, 165, 160, 200, 190, 190, 190, 75, 75, 160, 160, 190, 200, 170, 160,
    190, 190, 160, 160, 200, 200, 150, 165, 200, 120, 150, 120, 190, 160, 100, 200, 200, 170,
    170, 160, 160, 190, 220, 170, 200, 200, 140, 140, 160, 75, 220, 220, 160, 170, 230, 165,
    140, 120, 140, 200, 200, 200, 120, 120, 165, 165, 160, 200, 200, 190, 190, 190, 110, 160,
    160, 160, 170, 160, 60, 70, 140, 200, 160, 160, 160, 110, 110, 150, 160, 230, 160, 165,
    170, 160, 160, 160, 200, 160, 160, 165, 160, 200, 170, 180, 110, 110, 200, 200, 200, 200,
    200, 200, 75, 200, 160, 160, 170, 110, 110, 90, 60, 110, 60, 160, 160, 200, 110, 160,
    165, 190, 160, 170, 120, 165, 190, 200, 140, 200, 110, 120, 200, 200, 60, 190, 200, 200,
    200, 160, 165, 110, 200, 200, 160, 165, 160, 160, 160, 140, 160, 160
};

#define VOZILO_TANK             100.0
#define VOZILO_REZERVA          10.0
#define VOZILO_POTROSNJA        0.014
#define VOZILO_POTROSNJA_BRZINA 0.07
#define VOZILO_POTROSNJA_DIZEL  0.75
#define VOZILO_KVAR_ZDRAVLJE    450.0
#define VOZILO_KVAR_POSTO       8
#define VOZILO_KVAR_PALJENJE    50
#define VOZILO_SUDAR_PAD        0.55
#define VOZILO_SUDAR_MIN        15.0
#define VOZILO_SUDAR_STETA      150.0
#define VOZILO_SUDAR_POJAS      0.4
#define KRADJA_FAZA             4
#define KRADJA_FAZA_ORG         6
#define KRADJA_GRESAKA          3
#define KRADJA_TIPKI            5
#define KRADJA_TRAKA_MS         50
#define KRADJA_BOJA             0xC62828FF
#define VOZILO_ALARM_MS         15000
#define VOZILO_BRZINA_PUTA      1.3
#define VOZILO_BRZINA_VISE      20.0
#define VOZILO_MOTOR_MS         200
#define VOZILO_MOTOR_OD         0.85
#define VOZILO_DOMET            4.0
#define BENZIN_CIJENA           1
#define DIZEL_CIJENA            1
#define PUMPA_MAX               48
#define PUMPA_DOMET             2.0
#define VOZILO_KRIVO_LITARA     5.0
#define VOZILO_KRIVO_S          180
#define PUMPA_PICKUP            1650

enum { VP_MOTOR, VP_SVJETLA, VP_ALARM, VP_VRATA, VP_HAUBA, VP_PRTLJAZNIK }
enum { PUMPA_NEMA, PUMPA_KRIVA, PUMPA_OK }
enum E_PUMPA { bool:pmIma, pmDb, pmDizel, pmTrgovina, Float:pmX, Float:pmY, Float:pmZ, pmPickup, pmTekst }

static gPumpa[PUMPA_MAX][E_PUMPA];
static gApPumpaDb[MAX_PLAYERS];

static Float:gKrivoGorivo[MAX_VEHICLES], gKrivoVoznja[MAX_VEHICLES];
static Float:gGorivo[MAX_VEHICLES],Float:gVoziloZadnja[MAX_VEHICLES], gVoziloUkradeno[MAX_VEHICLES], gVoziloKradjac[MAX_VEHICLES], gVoziloMotorMs[MAX_VEHICLES];
enum { KI_NEMA, KI_BRAVA, KI_ZICE }
enum { KF_TIPKE, KF_TRAKA }
static const KEY:gKradjaTipkaPjesice[] = { KEY_YES, KEY_NO, KEY_CTRL_BACK };
static const KEY:gKradjaTipkaVozilo[] = { KEY_YES, KEY_NO, KEY_SUBMISSION };
static const gKradjaTipkaPjesiceIme[][] = { "Y", "N", "H" };
static const gKradjaTipkaVoziloIme[][] = { "Y", "N", "2" };
static gKradjaIgra[MAX_PLAYERS], gKradjaFaza[MAX_PLAYERS], gKradjaBrojFaza[MAX_PLAYERS], gKradjaKorak[MAX_PLAYERS], gKradjaGreske[MAX_PLAYERS], gKradjaTimer[MAX_PLAYERS], gKradjaTipke[MAX_PLAYERS][KRADJA_TIPKI], Float:gKradjaTraka[MAX_PLAYERS], Float:gKradjaSmjer[MAX_PLAYERS], Float:gKradjaZel[MAX_PLAYERS];
static gPojas[MAX_PLAYERS], gKradja[MAX_PLAYERS], Float:gVoziloKm[MAX_VEHICLES], gVoziloKmStanje[MAX_VEHICLES];
enum { KM_NEUCITANO, KM_CISTO, KM_PROMIJENJENO }
static const gVoziloMjenjaci[212] = {
    5, 5, 5, 5, 5, 5, 4, 5, 4, 5, 3, 5, 5, 5, 5, 5, 5, 1, 5, 5, 5, 5, 5, 5, 4, 1, 5, 5, 5, 5,
    5, 4, 4, 5, 5, 5, 4, 5, 4, 4, 5, 1, 5, 5, 5, 5, 5, 1, 3, 5, 5, 5, 5, 5, 5, 5, 5, 3, 4, 5,
    1, 5, 3, 4, 1, 1, 5, 5, 5, 1, 5, 4, 5, 5, 5, 4, 1, 5, 4, 4, 5, 5, 5, 5, 5, 3, 5, 1, 1, 5,
    5, 4, 4, 5, 5, 5, 5, 1, 5, 5, 5, 1, 5, 5, 5, 5, 5, 5, 5, 5, 4, 1, 1, 1, 5, 5, 5, 5, 4, 1,
    1, 5, 5, 5, 4, 5, 4, 4, 5, 4, 3, 4, 5, 5, 5, 5, 4, 4, 4, 5, 4, 5, 4, 5, 5, 5, 5, 4, 1, 4,
    5, 5, 5, 1, 5, 5, 5, 5, 5, 5, 5, 5, 5, 1, 1, 5, 5, 4, 4, 4, 4, 4, 3, 5, 3, 4, 4, 1, 5, 5,
    5, 5, 5, 4, 5, 5, 5, 5, 5, 5, 4, 5, 1, 1, 1, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 3, 3, 3, 5,
    3, 3
};
static gGorivoNacin[MAX_PLAYERS], gGorivoItem[MAX_PLAYERS];
enum { GORIVO_PUMPA = 1, GORIVO_PUNI, GORIVO_TOCI }

static Float:VoziloSteta(Float:pad, pojas)
{
    new Float:steta = VOZILO_SUDAR_MIN + (pad - VOZILO_SUDAR_PAD) * VOZILO_SUDAR_STETA;
    return pojas ? steta * VOZILO_SUDAR_POJAS : steta;
}

InitVozilo()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS vehicle_km (kljuc TEXT PRIMARY KEY, metara REAL NOT NULL)"));
    assert(JeDizel(431) && !JeDizel(411) && gVoziloBrzina[411 - 400] == 240);
    assert(VoziloSteta(1.0, 1) < VoziloSteta(1.0, 0));
    for (new m = 400; m <= 611; m++) Ac_BrzinaModela(m, Leti(m) ? 0 : gVoziloBrzina[m - 400]);
    ManualVehicleEngineAndLights();
    SetTimer("VoziloDash", DASH_MS, true);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS gas_pumps (id INTEGER PRIMARY KEY AUTOINCREMENT, x REAL NOT NULL, y REAL NOT NULL, z REAL NOT NULL, dizel INTEGER NOT NULL)"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS gas_pump_shops (pump INTEGER PRIMARY KEY, shop INTEGER NOT NULL)"));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT p.id, p.x, p.y, p.z, p.dizel, IFNULL(s.shop, 0) FROM gas_pumps p LEFT JOIN gas_pump_shops s ON s.pump = p.id ORDER BY p.id LIMIT %d", PUMPA_MAX);
    for (new p = 0, n = DB_GetRowCount(res); p < n; p++)
    {
        gPumpa[p][pmDb] = DB_GetFieldInt(res, 0);
        PumpaStvori(p, DB_GetFieldInt(res, 4), DB_GetFieldFloat(res, 1), DB_GetFieldFloat(res, 2), DB_GetFieldFloat(res, 3), DB_GetFieldInt(res, 5));
        DB_SelectNextRow(res);
    }
    DB_FreeResultSet(res);
}

PumpaLokacija(i, &Float:x, &Float:y, &Float:z)
{
    if (i >= PUMPA_MAX) return -1;
    if (!gPumpa[i][pmIma]) return 0;
    x = gPumpa[i][pmX];
    y = gPumpa[i][pmY];
    z = gPumpa[i][pmZ];
    return 1;
}

static PumpaStvori(p, dizel, Float:x, Float:y, Float:z, trgovina)
{
    gPumpa[p][pmIma] = true;
    gPumpa[p][pmDizel] = dizel;
    gPumpa[p][pmTrgovina] = trgovina;
    gPumpa[p][pmX] = x;
    gPumpa[p][pmY] = y;
    gPumpa[p][pmZ] = z;
    gPumpa[p][pmPickup] = Pickup_Stvori(PUMPA_PICKUP, 1, x, y, z, 0, 0);
    gPumpa[p][pmTekst] = OznakaStvori(dizel ? ("Dizel\n/tankaj") : ("Benzin\n/tankaj"), COLOR_ORG, x, y, z + 0.5, 15.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0);
}

static PumpaTrgovina(playerid)
{
    for (new p = 0; p < PUMPA_MAX; p++)
        if (gPumpa[p][pmIma] && gPumpa[p][pmTrgovina] && IsPlayerInRangeOfPoint(playerid, PUMPA_DOMET, gPumpa[p][pmX], gPumpa[p][pmY], gPumpa[p][pmZ])) return gPumpa[p][pmTrgovina];
    return 0;
}

PumpeOdspoji(trgovina)
{
    for (new p = 0; p < PUMPA_MAX; p++) if (gPumpa[p][pmTrgovina] == trgovina) gPumpa[p][pmTrgovina] = 0;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM gas_pump_shops WHERE shop = %d", trgovina));
}

static PumpaBlizu(playerid, dizel)
{
    new rez = PUMPA_NEMA;
    for (new p = 0; p < PUMPA_MAX; p++)
    {
        if (!gPumpa[p][pmIma] || !IsPlayerInRangeOfPoint(playerid, PUMPA_DOMET, gPumpa[p][pmX], gPumpa[p][pmY], gPumpa[p][pmZ])) continue;
        if (gPumpa[p][pmDizel] == dizel) return PUMPA_OK;
        rez = PUMPA_KRIVA;
    }
    return rez;
}

ShowPumpe(playerid)
{
    new list[2048], row[96], len = 0;
    DodajStupac(list, len, T(playerid, "{8AB4F8}+ Nova pumpa za benzin na mojoj poziciji"));
    DodajStupac(list, len, T(playerid, "{8AB4F8}+ Nova pumpa za dizel na mojoj poziciji"));
    for (new p = 0; p < PUMPA_MAX; p++)
    {
        if (!gPumpa[p][pmIma]) continue;
        format(row, sizeof row, "[%d] %s - %s", gPumpa[p][pmDb], CestaZona(gPumpa[p][pmX], gPumpa[p][pmY]), gPumpa[p][pmDizel] ? T(playerid, "Dizel") : T(playerid, "Benzin"));
        if (gPumpa[p][pmTrgovina])
        {
            new veza[24];
            format(veza, sizeof veza, " (24/7 #%d)", gPumpa[p][pmTrgovina]);
            strcat(row, veza);
        }
        DodajStupac(list, len, row);
    }
    return PrikaziDialog(playerid, DLG_APANEL_PUMPA, DIALOG_STYLE_LIST, T(playerid, "Pumpe goriva"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

PumpaNova(playerid, dizel, trgovina = 0)
{
    new Float:x, Float:y, Float:z, p = 0;
    GetPlayerPos(playerid, x, y, z);
    while (p < PUMPA_MAX && gPumpa[p][pmIma]) p++;
    if (p == PUMPA_MAX || GetPlayerInterior(playerid) || GetPlayerVirtualWorld(playerid)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Pumpa se ovdje ne moze postaviti."));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO gas_pumps (x, y, z, dizel) VALUES (%f, %f, %f, %d)", x, y, z, dizel));
    gPumpa[p][pmDb] = ZadnjiId();
    if (trgovina) DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT OR REPLACE INTO gas_pump_shops (pump, shop) VALUES (%d, %d)", gPumpa[p][pmDb], trgovina));
    PumpaStvori(p, dizel, x, y, z, trgovina);
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Pumpa dodana: %s."), CestaZona(x, y));
}

DLG:apanel_pumpa(playerid, response, listitem)
{
    if (!response) return ShowKategoriju(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    if (listitem < 2)
    {
        PumpaNova(playerid, listitem);
        return ShowPumpe(playerid);
    }
    new n = listitem - 1;
    for (new p = 0; p < PUMPA_MAX; p++)
    {
        if (!gPumpa[p][pmIma] || --n) continue;
        new body[96];
        gApPumpaDb[playerid] = gPumpa[p][pmDb];
        format(body, sizeof body, T(playerid, "Obrisati pumpu: %s?"), CestaZona(gPumpa[p][pmX], gPumpa[p][pmY]));
        return PrikaziDialog(playerid, DLG_APANEL_PUMPA_BRISI, DIALOG_STYLE_MSGBOX, T(playerid, "Pumpe goriva"), body, T(playerid, "Obrisi"), T(playerid, "Natrag"));
    }
    return ShowPumpe(playerid);
}

DLG:apanel_pumpa_brisi(playerid, response)
{
    if (!response) return ShowPumpe(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    new p = 0;
    while (p < PUMPA_MAX && (!gPumpa[p][pmIma] || gPumpa[p][pmDb] != gApPumpaDb[playerid])) p++;
    if (p == PUMPA_MAX) return ShowPumpe(playerid);
    Pickup_Unisti(gPumpa[p][pmPickup]);
    OznakaUnisti(gPumpa[p][pmTekst]);
    gPumpa[p][pmIma] = false;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM gas_pumps WHERE id = %d", gApPumpaDb[playerid]));
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM gas_pump_shops WHERE pump = %d", gApPumpaDb[playerid]));
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Pumpa obrisana."));
    return ShowPumpe(playerid);
}

BezKrova(model)
{
    switch (model)
    {
        case 448, 461, 462, 463, 468, 471, 481, 509, 510, 521, 522, 523, 581, 586: return 1;
    }
    return 0;
}

OtvorenoVozilo(model)
{
    if (BezKrova(model)) return 1;
    switch (model)
    {
        case 424, 434, 439, 457, 480, 485, 486, 531, 533, 536, 539, 555, 568, 571, 572, 583: return 1;
    }
    return 0;
}

BezMotora(model)
{
    return model == 481 || model == 509 || model == 510;
}

static bool:JeBrod(model)
{
    switch (model)
    {
        case 430, 446, 452, 453, 454, 472, 473, 484, 493, 595: return true;
    }
    return false;
}

static JeDizel(model)
{
    switch (model)
    {
        case 400, 403, 406, 407, 408, 413, 414, 416, 418, 422, 423, 427, 428, 431, 432, 433, 435, 437, 443, 450, 455, 456, 459, 478, 486, 498, 499, 500, 508, 514, 515, 516, 524, 525, 526, 529, 532, 533, 538, 540, 544, 545, 554, 570, 571, 573, 578, 579, 583, 585, 587, 589, 594, 600, 601, 602, 609, 610: return 1;
    }
    return 0;
}

MekoMotor(playerid, bool:ugasi)
{
    new v = GetPlayerVehicleID(playerid);
    if (ugasi)
    {
        if (!v || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return;
        if (gMekoMotor[playerid] == -1) gMekoMotor[playerid] = VoziloGet(v, VP_MOTOR);
        VoziloSet(v, VP_MOTOR, 0);
        SetVehicleVelocity(v, 0.0, 0.0, 0.0);
        return;
    }
    if (gMekoMotor[playerid] > 0 && v && GetPlayerState(playerid) == PLAYER_STATE_DRIVER) VoziloSet(v, VP_MOTOR, gMekoMotor[playerid]);
    gMekoMotor[playerid] = -1;
}

MekoVozilo(playerid)
{
    new v = GetPlayerVehicleID(playerid), Float:vx, Float:vy, Float:vz;
    GetVehicleVelocity(v, vx, vy, vz);
    if (VectorSize(vx, vy, 0.0) > 0.01) SetVehicleVelocity(v, 0.0, 0.0, vz);
    if (gMekoMotor[playerid] == -1 || VoziloGet(v, VP_MOTOR)) MekoMotor(playerid, true);
}

VoziloGet(v, param)
{
    new p[7];
    GetVehicleParamsEx(v, p[0], p[1], p[2], p[3], p[4], p[5], p[6]);
    return p[param];
}

VoziloSet(v, param, stanje)
{
    new p[7];
    GetVehicleParamsEx(v, p[0], p[1], p[2], p[3], p[4], p[5], p[6]);
    p[param] = param == VP_MOTOR && BezMotora(GetVehicleModel(v)) ? 1 : stanje;
    SetVehicleParamsEx(v, p[0], p[1], p[2], p[3], p[4], p[5], p[6]);
}

VoziloZakljucaj(v, bool:zakljucano)
{
    VoziloSet(v, VP_VRATA, zakljucano ? 1 : 0);
}

Float:VoziloTank(v)
{
    return VOZILO_TANK * (1.0 + 0.5 * float(TuningRezervoar(v)));
}

VoziloNapuni(v)
{
    gGorivo[v] = VoziloTank(v);
    gKrivoGorivo[v] = 0.0;
    gKrivoVoznja[v] = 0;
}

static VoziloReset(v)
{
    gGorivo[v] = VoziloTank(v);
    gVoziloZadnja[v] = 0.0;
    gVoziloUkradeno[v] = 0;
    gKrivoGorivo[v] = 0.0;
    gKrivoVoznja[v] = 0;
    SetVehicleParamsEx(v, BezMotora(GetVehicleModel(v)), 0, 0, 0, 0, 0, 0);
}

VoziloTablica(v, tablica[], size = sizeof (tablica))
{
    format(tablica, size, "LS-%04d", v);
}

VoziloDodaj(v)
{
    new tablica[12];
    VoziloTablica(v, tablica);
    SetVehicleNumberPlate(v, tablica);
    gVoziloKmStanje[v] = KM_NEUCITANO;
    VoziloReset(v);
}

static VoziloKmKljuc(v, kljuc[], len = sizeof (kljuc))
{
    if (gOrgVehDb[v]) return format(kljuc, len, "o%d", gOrgVehDb[v]);
    if (VlasnikDb(v)) return format(kljuc, len, "p%d", VlasnikDb(v));
    new Float:x, Float:y, Float:z, Float:a;
    GetVehicleSpawnInfo(v, x, y, z, a);
    return format(kljuc, len, "s%d_%d_%d", GetVehicleModel(v), floatround(x), floatround(y));
}

static VoziloKmUcitaj(v)
{
    if (gVoziloKmStanje[v] != KM_NEUCITANO) return;
    new kljuc[32];
    VoziloKmKljuc(v, kljuc);
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT metara FROM vehicle_km WHERE kljuc = '%q'", kljuc);
    if (DB_GetRowCount(res)) gVoziloKm[v] = DB_GetFieldFloat(res, 0);
    else gVoziloKm[v] = VlasnikDb(v) ? 0.0 : float(15000 + random(185000)) * 1000.0;
    DB_FreeResultSet(res);
    gVoziloKmStanje[v] = KM_CISTO;
}

VoziloKmSpremi(v)
{
    if (v <= 0 || v >= MAX_VEHICLES || gVoziloKmStanje[v] != KM_PROMIJENJENO) return;
    new kljuc[32];
    VoziloKmKljuc(v, kljuc);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT OR REPLACE INTO vehicle_km (kljuc, metara) VALUES ('%q', %f)", kljuc, gVoziloKm[v]));
    gVoziloKmStanje[v] = KM_CISTO;
}

VoziloKmSpremiSve()
{
    for (new i = 0; i < gVozilaCount; i++) VoziloKmSpremi(gVozila[i]);
}

public OnVehicleSpawn(vehicleid)
{
    VoziloReset(vehicleid);
    RadioVoziloNovo(vehicleid);
    VlasnickoSpawn(vehicleid);
    StandKombiSpawn(vehicleid);
    MapaKamionDepoSpawn(vehicleid);
    return 1;
}

static gZadnjiVozac[MAX_VEHICLES] = { INVALID_PLAYER_ID, ... }, gZadnjiVozacSerijal[MAX_VEHICLES];

VoziloVozacZapamti(playerid, v)
{
    if (v <= 0 || v >= MAX_VEHICLES) return;
    gZadnjiVozac[v] = playerid;
    gZadnjiVozacSerijal[v] = gConnSerial[playerid];
}

static bool:VoziloVozacBlizu(v)
{
    new p = gZadnjiVozac[v], Float:x, Float:y, Float:z;
    if (p == INVALID_PLAYER_ID || !IsPlayerConnected(p) || gConnSerial[p] != gZadnjiVozacSerijal[v]) return false;
    GetVehiclePos(v, x, y, z);
    return IsPlayerInRangeOfPoint(p, 100.0, x, y, z);
}

RespawnPraznihVozila()
{
    new bool:zauzeto[MAX_VEHICLES], broj = 0, greske = 0;
    for (new p = 0, zadnji = gIgracZadnji; p <= zadnji; p++)
    {
        if (!IsPlayerConnected(p)) continue;
        new v = GetPlayerVehicleID(p);
        if (v > 0 && v < MAX_VEHICLES) zauzeto[v] = true;
        v = gInGepek[p];
        if (v > 0 && v < MAX_VEHICLES) zauzeto[v] = true;
    }
    for (new n = 0; n < gVozilaCount; n++)
    {
        new v = gVozila[n];
        if (zauzeto[v] || CivilVozilo(v) || AvionVozilo(v) || VoziloVozacBlizu(v)) continue;
        VlasnikStetaSpremi(v);
        if (SetVehicleToRespawn(v)) broj++;
        else greske++;
    }
    return greske;
}

public OnVehicleDeath(vehicleid, killerid)
{
    if (HeliMrtav(vehicleid) || AvionMrtav(vehicleid)) return 1;
    new s = TaksiPoVozilu(vehicleid);
    KickFromGepek(vehicleid);
    if (s != -1) TaksiPrekini(s);
    PrikolicaOtkaci(vehicleid);
    SlucajEksplozija(vehicleid);
    VlasnikUnisten(vehicleid);
    if (RentVoziloUnisteno(vehicleid)) DestroyVehicle(vehicleid);
    return 1;
}

ImaPojas(playerid)
{
    return gPojas[playerid];
}

VoziloStateChange(playerid, PLAYER_STATE:newstate)
{
    if (newstate == PLAYER_STATE_DRIVER) gVoziloZadnja[GetPlayerVehicleID(playerid)] = 0.0;
    else if (newstate != PLAYER_STATE_PASSENGER) gPojas[playerid] = 0;
}

// anti speed hack
VoziloNajvecaBrzina(v)
{
    new model = GetVehicleModel(v);
    return model < 400 || model > 611 ? 0 : gVoziloBrzina[model - 400] * (100 + 8 * TuningMotor(v)) / 100;
}

VoziloAcPrebrzo(playerid)
{
    new v = GetPlayerVehicleID(playerid);
    if (!v || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !AcUkljuceno(6)) return false;
    VlasnikStetaSpremi(v);
    SetVehicleToRespawn(v);
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo je vraceno: islo je brze nego sto moze."));
    return true;
}

VoziloUpdate(playerid)
{
    if (!gUlogiran[playerid] || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return;
    new v = GetPlayerVehicleID(playerid), Float:vx, Float:vy, Float:vz;
    GetVehicleVelocity(v, vx, vy, vz);
    new razina = TuningMotor(v), model = GetVehicleModel(v);
    TuningVozac(v);
    TuningTrubaSync(playerid);
    if (razina && model >= 400 && model <= 611 && GetTickCount() - gVoziloMotorMs[v] >= VOZILO_MOTOR_MS)
    {
        new KEY:tipke, gore, strana, Float:a, Float:ravno = VectorSize(vx, vy, 0.0), Float:kmh = ravno * 180.0;
        GetPlayerKeys(playerid, tipke, gore, strana);
        GetVehicleZAngle(v, a);
        new Float:naprijed = -vx * floatsin(a, degrees) + vy * floatcos(a, degrees);
        if ((tipke & KEY_SPRINT) && !(tipke & (KEY_JUMP | KEY_HANDBRAKE)) && kmh > float(gVoziloBrzina[model - 400]) * VOZILO_MOTOR_OD && naprijed > 0.95 * ravno && floatabs(vz) < 0.15
            && kmh < float(gVoziloBrzina[model - 400]) * (1.0 + 0.08 * float(razina)))
        {
            gVoziloMotorMs[v] = GetTickCount();
            new Float:pojacanje = 1.0 + 0.008 * float(razina);
            SetVehicleVelocity(v, vx * pojacanje, vy * pojacanje, vz);
        }
    }
    new Float:brzina = VectorSize(vx, vy, vz), Float:pad = gVoziloZadnja[v] - brzina;
    gVoziloZadnja[v] = brzina;
    if (pad < VOZILO_SUDAR_PAD) return;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i] || !IsPlayerInVehicle(i, v) || IsRanjen(i)) continue;
        new Float:zivot;
        GetPlayerHealth(i, zivot);
        new Float:stariZivot = zivot;
        new Float:udarac = VoziloSteta(pad, gPojas[i]);
        zivot -= udarac;
        StetaTresi(i, udarac);
        if (zivot <= RANJEN_PRAG)
        {
            RanjenOdmah(i);
            if (IsRanjen(i)) StetaInfo(i, INVALID_PLAYER_ID, StetaIzgubljeno(stariZivot, zivot), 0.0);
        }
        else
        {
            SetPlayerHealth(i, zivot);
            StetaInfo(i, INVALID_PLAYER_ID, StetaIzgubljeno(stariZivot, zivot), 0.0);
        }
    }
}

static VoziloPotrosnja(playerid, v)
{
    new model = GetVehicleModel(v);
    if (BezMotora(model) || VoziloGet(v, VP_MOTOR) != 1) return;
    new Float:vx, Float:vy, Float:vz, Float:zdravlje, Float:staro = gGorivo[v];
    GetVehicleVelocity(v, vx, vy, vz);
    gGorivo[v] -= (VOZILO_POTROSNJA + VectorSize(vx, vy, vz) * VOZILO_POTROSNJA_BRZINA) * (JeDizel(model) ? VOZILO_POTROSNJA_DIZEL : 1.0);
    if (gGorivo[v] <= 0.0)
    {
        gGorivo[v] = gKrivoGorivo[v] = 0.0;
        VoziloSet(v, VP_MOTOR, 0);
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilu je nestalo goriva."));
        return;
    }
    gKrivoGorivo[v] *= gGorivo[v] / staro;
    if (staro > VOZILO_REZERVA && gGorivo[v] <= VOZILO_REZERVA) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Malo goriva u spremniku."));
    if (gKrivoGorivo[v] >= VOZILO_KRIVO_LITARA && ++gKrivoVoznja[v] >= VOZILO_KRIVO_S)
    {
        VoziloSet(v, VP_MOTOR, 0);
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Motor ne radi zbog krivog goriva."));
        return;
    }
    GetVehicleHealth(v, zdravlje);
    if (zdravlje >= VOZILO_KVAR_ZDRAVLJE || random(100) >= VOZILO_KVAR_POSTO) return;
    VoziloSet(v, VP_MOTOR, 0);
    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Motor se ugasio zbog kvara."));
}

forward VoziloAlarmStani(v);
public VoziloAlarmStani(v)
{
    if (!GetVehicleModel(v) || VoziloGet(v, VP_ALARM) != 1) return;
    VoziloSet(v, VP_ALARM, 0);
}

VoziloAlarmUlaz(v)
{
    if (GetVehicleModel(v) && VoziloGet(v, VP_ALARM) == 1 && VoziloGet(v, VP_VRATA) != 1) VoziloSet(v, VP_ALARM, 0);
}

static KradjaVrsta(playerid)
{
    return gKradjaFaza[playerid] % 2 == 0 ? KF_TIPKE : KF_TRAKA;
}

static KradjaTipki(playerid)
{
    new n = 3 + gKradjaFaza[playerid] / 2;
    return n > KRADJA_TIPKI ? KRADJA_TIPKI : n;
}

static Float:KradjaZeleno(playerid)
{
    new Float:z = 22.0 - float(gKradjaFaza[playerid]) * 2.0;
    return z < 10.0 ? 10.0 : z;
}

static KradjaPanel(playerid)
{
    new naslov[96], tekst[256], red[96];
    strcat(naslov, gKradjaIgra[playerid] == KI_BRAVA ? T(playerid, "Obijanje brave") : T(playerid, "Spajanje zica"));
    format(red, sizeof red, " - %s", T(playerid, "Korak %d/%d"));
    format(red, sizeof red, red, gKradjaFaza[playerid] + 1, gKradjaBrojFaza[playerid]);
    strcat(naslov, red);
    if (KradjaVrsta(playerid) == KF_TRAKA) strcat(tekst, T(playerid, "Pritisnite ~y~SPACE~w~ kad je oznaka u zelenom."));
    else
    {
        new bool:pjesice = gKradjaIgra[playerid] == KI_BRAVA;
        strcat(tekst, T(playerid, "Pritisnite redom:"));
        for (new i = 0, n = KradjaTipki(playerid); i < n; i++)
        {
            format(red, sizeof red, " %s%s", i < gKradjaKorak[playerid] ? ("~g~") : ("~y~"), pjesice ? gKradjaTipkaPjesiceIme[gKradjaTipke[playerid][i]] : gKradjaTipkaVoziloIme[gKradjaTipke[playerid][i]]);
            strcat(tekst, red);
        }
    }
    format(red, sizeof red, T(playerid, "Greske: %d/%d"), gKradjaGreske[playerid], KRADJA_GRESAKA);
    strcat(tekst, KradjaVrsta(playerid) == KF_TRAKA ? ("  ") : ("~n~"));
    strcat(tekst, red);
    IgraPanel(playerid, naslov, 60.0, KRADJA_BOJA);
    if (KradjaVrsta(playerid) != KF_TRAKA)
    {
        IgraTekst(playerid, tekst);
        return;
    }
    IgraTraka(playerid, gKradjaZel[playerid], gKradjaZel[playerid] + KradjaZeleno(playerid), 0x3A3A3AFF, 0x27AE60FF, 0x3A3A3AFF, tekst);
    IgraOznakaPomakni(playerid, gKradjaTraka[playerid]);
}

static KradjaBarSkrij(playerid)
{
    if (gKradjaTimer[playerid]) KillTimer(gKradjaTimer[playerid]);
    gKradjaTimer[playerid] = 0;
}

static KradjaFazaPocni(playerid)
{
    gKradjaKorak[playerid] = 0;
    if (KradjaVrsta(playerid) == KF_TRAKA)
    {
        gKradjaTraka[playerid] = 0.0;
        gKradjaSmjer[playerid] = 2.8 + float(gKradjaFaza[playerid]) * 0.5;
        gKradjaZel[playerid] = float(10 + random(70));
        if (!gKradjaTimer[playerid]) gKradjaTimer[playerid] = SetTimerEx("KradjaTrakaKorak", KRADJA_TRAKA_MS, true, "i", playerid);
    }
    else
    {
        KradjaBarSkrij(playerid);
        for (new i = 0; i < KRADJA_TIPKI; i++) gKradjaTipke[playerid][i] = random(sizeof gKradjaTipkaPjesice);
    }
    KradjaPanel(playerid);
}

static KradjaIgraPocni(playerid, igra)
{
    gKradjaIgra[playerid] = igra;
    gKradjaFaza[playerid] = 0;
    gKradjaBrojFaza[playerid] = gOrgVehOrg[gKradja[playerid]] ? KRADJA_FAZA_ORG : KRADJA_FAZA;
    gKradjaGreske[playerid] = 0;
    KradjaFazaPocni(playerid);
}

forward KradjaTrakaKorak(playerid);
public KradjaTrakaKorak(playerid)
{
    if (!gKradjaIgra[playerid] || KradjaVrsta(playerid) != KF_TRAKA) return;
    gKradjaTraka[playerid] += gKradjaSmjer[playerid];
    if (gKradjaTraka[playerid] >= 100.0 || gKradjaTraka[playerid] <= 0.0) gKradjaSmjer[playerid] = -gKradjaSmjer[playerid];
    IgraOznakaPomakni(playerid, gKradjaTraka[playerid]);
}

static KradjaIgraZatvori(playerid)
{
    KradjaBarSkrij(playerid);
    if (gKradjaIgra[playerid]) IgraTdMakni(playerid);
    gKradjaIgra[playerid] = KI_NEMA;
}

static KradjaKraj(playerid, uspjeh)
{
    new v = gKradja[playerid], igra = gKradjaIgra[playerid];
    KradjaIgraZatvori(playerid);
    gKradja[playerid] = 0;
    gVoziloKradjac[v] = 0;
    VoziloSet(v, VP_SVJETLA, 0);
    if (GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) ClearAnimations(playerid);
    if (!uspjeh) return;
    gVoziloUkradeno[v] = 1;
    VoziloSet(v, VP_ALARM, 0);
    VoziloSet(v, VP_VRATA, 0);
    SendClientMessage(playerid, COLOR_INFO, igra == KI_ZICE ? T(playerid, "Spojili ste zice. Mozete upaliti motor.") : T(playerid, "Uspjesno ste obili vozilo."));
}

static KradjaGreska(playerid)
{
    new v = gKradja[playerid];
    if (gKradjaIgra[playerid] == KI_BRAVA)
    {
        VoziloSet(v, VP_ALARM, 1);
        SetTimerEx("VoziloAlarmStani", VOZILO_ALARM_MS, false, "i", v);
    }
    if (++gKradjaGreske[playerid] >= KRADJA_GRESAKA)
    {
        new igra = gKradjaIgra[playerid];
        KradjaKraj(playerid, 0);
        SendClientMessage(playerid, COLOR_ERROR, igra == KI_BRAVA ? T(playerid, "Kalauz je pukao.") : T(playerid, "Spojili ste krive zice."));
        return;
    }
    if (gKradjaIgra[playerid] == KI_ZICE && KradjaVrsta(playerid) == KF_TIPKE) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Kriva zica! Udarila vas je struja."));
    KradjaFazaPocni(playerid);
}

static KradjaDalje(playerid)
{
    if (++gKradjaFaza[playerid] >= gKradjaBrojFaza[playerid]) KradjaKraj(playerid, 1);
    else KradjaFazaPocni(playerid);
}

KradjaKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gKradja[playerid] || !gKradjaIgra[playerid]) return 0;
    new bool:pjesice = gKradjaIgra[playerid] == KI_BRAVA;
    if (KradjaVrsta(playerid) == KF_TRAKA)
    {
        new KEY:razmak = pjesice ? KEY_SPRINT : KEY_HANDBRAKE;
        if (!(newkeys & razmak) || (oldkeys & razmak)) return 0;
        if (gKradjaTraka[playerid] >= gKradjaZel[playerid] && gKradjaTraka[playerid] <= gKradjaZel[playerid] + KradjaZeleno(playerid)) KradjaDalje(playerid);
        else KradjaGreska(playerid);
        return 1;
    }
    new pritisnuta = -1;
    for (new i = 0; i < sizeof gKradjaTipkaPjesice; i++)
    {
        new KEY:k = pjesice ? gKradjaTipkaPjesice[i] : gKradjaTipkaVozilo[i];
        if ((newkeys & k) && !(oldkeys & k)) pritisnuta = i;
    }
    if (pritisnuta == -1) return 0;
    if (pritisnuta != gKradjaTipke[playerid][gKradjaKorak[playerid]])
    {
        KradjaGreska(playerid);
        return 1;
    }
    if (++gKradjaKorak[playerid] >= KradjaTipki(playerid)) KradjaDalje(playerid);
    else KradjaPanel(playerid);
    return 1;
}

static KradjaKorak(playerid)
{
    new v = gKradja[playerid], Float:x, Float:y, Float:z, PLAYER_STATE:stanje = GetPlayerState(playerid);
    GetVehiclePos(v, x, y, z);
    if (!GetVehicleModel(v) || (stanje != PLAYER_STATE_ONFOOT && (stanje != PLAYER_STATE_DRIVER || GetPlayerVehicleID(playerid) != v)) || IsRanjen(playerid) || ImaLisice(playerid) || !IsPlayerInRangeOfPoint(playerid, VOZILO_DOMET, x, y, z))
    {
        KradjaKraj(playerid, 0);
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Kradja je prekinuta."));
        return;
    }
    VoziloSet(v, VP_SVJETLA, VoziloGet(v, VP_SVJETLA) == 1 ? 0 : 1);
    HeliKradja(playerid);
}

#define DASH_TX             272.0
#define DASH_SX             368.0
#define DASH_GY             419.0
#define DASH_EKRAN          0x16202BFF
#define DASH_R              31.0
#define DASH_ASP            1.07
#define DASH_CRTICA         9
#define DASH_KAZ            4
#define DASH_KUT_KORAK      2
#define DASH_TD             (DT_LAMPICE + sizeof gDashDio)
#define DASH_BOJA_SLABO     0x2A3644CC
#define DASH_BOJA_LABEL     0x8AA0B6FF
#define DASH_BOJA_ZELENO    0x4CD964FF
#define DASH_BOJA_ZUTO      0xF5A623FF
#define DASH_BOJA_CRVENO    0xE5484DFF
#define DASH_BOJA_PLAVO     0x5BC0EBFF
#define DASH_BOJA_POZADINA  0x0A0F14E6
#define DASH_BOJA_PRSTEN    0x9AA7B4FF
#define DASH_BOJA_LICE      0x0B1118FF
#define DASH_BOJA_CRTICA    0xD8DEE6FF
#define DASH_BOJA_KAZALJKA  0xFF4433FF

enum { DT_POZADINA, DT_RUB, DT_T_PRSTEN, DT_T_LICE, DT_S_PRSTEN, DT_S_LICE,
    DT_T_CRTICA, DT_S_CRTICA = DT_T_CRTICA + DASH_CRTICA, DT_T_BROJ = DT_S_CRTICA + DASH_CRTICA, DT_S_BROJ = DT_T_BROJ + DASH_CRTICA,
    DT_T_KAZ = DT_S_BROJ + DASH_CRTICA, DT_S_KAZ = DT_T_KAZ + DASH_KAZ, DT_T_GLAVA = DT_S_KAZ + DASH_KAZ, DT_S_GLAVA, DT_T_OZNAKA, DT_S_OZNAKA,
    DT_SAT_POZ, DT_SAT, DT_KM_POZ, DT_KM, DT_LAMPICE }
enum { DS_GORIVO_BOJA, DS_LAMPICE, DS_T_KUT, DS_S_KUT, DS_KM, DS_SAT, DS_SKALA, DS_BROJ }
static const gDashDio[][5] = {
    { 0, 1, 0, 5, 1 }, { 0, 1, 1, 1, 3 }, { 0, 5, 1, 1, 3 }, { 0, 1, 4, 5, 5 }, { 0, 0, 9, 7, 1 }, { 0, 6, 5, 1, 1 }, { 0, 7, 2, 1, 4 }, { 0, 7, 1, 2, 1 },
    { 1, 2, 3, 6, 5 }, { 1, 3, 1, 4, 1 }, { 1, 4, 2, 2, 1 }, { 1, 0, 4, 2, 3 }, { 1, 8, 4, 1, 3 }, { 1, 9, 3, 1, 5 },
    { 2, 6, 1, 2, 8 }, { 2, 8, 2, 1, 6 }, { 2, 9, 3, 1, 4 }, { 2, 1, 2, 4, 1 }, { 2, 1, 4, 4, 1 }, { 2, 1, 6, 4, 1 }, { 2, 1, 8, 4, 1 },
    { 3, 4, 0, 2, 2 }, { 3, 3, 3, 3, 4 }, { 3, 3, 7, 5, 2 }, { 3, 7, 9, 2, 1 }, { 3, 1, 2, 1, 7 },
    { 4, 3, 0, 4, 1 }, { 4, 2, 1, 1, 3 }, { 4, 7, 1, 1, 3 }, { 4, 1, 4, 8, 6 }
};
static PlayerText:gDash[MAX_PLAYERS][DASH_TD], gDashV[MAX_PLAYERS], gDashStanje[MAX_PLAYERS][DS_BROJ], bool:gDashIma[MAX_PLAYERS];

static PlayerText:DashTekst(playerid, Float:x, Float:y, const tekst[], boja, Float:sirina, Float:visina, TEXT_DRAW_ALIGN:poravnanje = TEXT_DRAW_ALIGN_CENTER, TEXT_DRAW_FONT:font = TEXT_DRAW_FONT_2, obrub = 0)
{
    new PlayerText:td = TdTekst(playerid, x, y, tekst, boja, sirina, visina, font, poravnanje, obrub);
    PlayerTextDrawBackgroundColour(playerid, td, 0x00000099);
    return td;
}

static PlayerText:DashKrug(playerid, Float:cx, Float:cy, Float:r, boja)
{
    return TdSlika(playerid, cx - r * DASH_ASP, cy - r, 2.0 * r * DASH_ASP, 2.0 * r, boja, "LD_POOL:ball");
}

static DashTocka(Float:cx, Float:cy, Float:r, Float:kut, &Float:x, &Float:y)
{
    x = cx + r * floatsin(kut, degrees) * DASH_ASP;
    y = cy - r * floatcos(kut, degrees);
}

static DashSakrij(playerid)
{
    if (!gDashV[playerid]) return;
    for (new t = 0; t < DASH_TD; t++) PlayerTextDrawDestroy(playerid, gDash[playerid][t]);
    gDashV[playerid] = 0;
    gDashIma[playerid] = false;
}

static DashSkala(v)
{
    new s = (VoziloNajvecaBrzina(v) * 11 / 10 + 39) / 40 * 40;
    return s < 80 ? 80 : s;
}

static DashBrojcanik(playerid, Float:cx, prsten, lice, crtica, broj, korak, crveno)
{
    new Float:x, Float:y, tekst[8];
    gDash[playerid][prsten] = DashKrug(playerid, cx, DASH_GY, DASH_R, DASH_BOJA_PRSTEN);
    gDash[playerid][lice] = DashKrug(playerid, cx, DASH_GY, DASH_R - 1.6, DASH_BOJA_LICE);
    for (new i = 0; i < DASH_CRTICA; i++)
    {
        new Float:kut = -120.0 + 30.0 * float(i);
        DashTocka(cx, DASH_GY, DASH_R - 4.0, kut, x, y);
        gDash[playerid][crtica + i] = TdSlika(playerid, x - 0.9, y - 0.9, 1.8, 1.8, i >= crveno ? DASH_BOJA_CRVENO : DASH_BOJA_CRTICA);
        DashTocka(cx, DASH_GY, DASH_R - 10.5, kut, x, y);
        valstr(tekst, i * korak);
        gDash[playerid][broj + i] = DashTekst(playerid, x, y - 2.4, tekst, i >= crveno ? DASH_BOJA_CRVENO : DASH_BOJA_CRTICA, 0.11, 0.5);
    }
}

static DashKazaljka(playerid, Float:cx, kaz, kut)
{
    new Float:x, Float:y;
    for (new i = 0; i < DASH_KAZ; i++)
    {
        new PlayerText:td = gDash[playerid][kaz + i];
        DashTocka(cx, DASH_GY, 4.0 + 6.0 * float(i), float(kut), x, y);
        PlayerTextDrawSetPos(playerid, td, x - 1.0, y - 1.0);
        PlayerTextDrawShow(playerid, td);
    }
}

static DashPokazi(playerid, v)
{
    new skala = DashSkala(v);
    if (gDashIma[playerid])
    {
        gDashV[playerid] = v;
        for (new k = 0; k < DS_BROJ; k++) gDashStanje[playerid][k] = -1;
        gDashStanje[playerid][DS_SKALA] = skala;
        new tekst[8];
        for (new i = 0; i < DASH_CRTICA; i++)
        {
            valstr(tekst, i * (skala / 8));
            TdTekstAko(playerid, gDash[playerid][DT_S_BROJ + i], tekst);
        }
        for (new t = 0; t < DASH_TD; t++)
        {
            if (t >= DT_T_KAZ && t < DT_T_GLAVA) continue;
            PlayerTextDrawShow(playerid, gDash[playerid][t]);
        }
        return;
    }
    gDashIma[playerid] = true;
    gDashV[playerid] = v;
    for (new k = 0; k < DS_BROJ; k++) gDashStanje[playerid][k] = -1;
    gDashStanje[playerid][DS_SKALA] = skala;
    gDash[playerid][DT_POZADINA] = TdSlika(playerid, DASH_TX, DASH_GY - 20.0, DASH_SX - DASH_TX, 448.0 - DASH_GY + 20.0, DASH_BOJA_POZADINA);
    gDash[playerid][DT_RUB] = TdSlika(playerid, DASH_TX, DASH_GY - 20.0, DASH_SX - DASH_TX, 1.0, DASH_BOJA_PRSTEN);
    DashBrojcanik(playerid, DASH_TX, DT_T_PRSTEN, DT_T_LICE, DT_T_CRTICA, DT_T_BROJ, 1, 7);
    DashBrojcanik(playerid, DASH_SX, DT_S_PRSTEN, DT_S_LICE, DT_S_CRTICA, DT_S_BROJ, skala / 8, DASH_CRTICA);
    for (new i = 0; i < DASH_KAZ; i++)
    {
        gDash[playerid][DT_T_KAZ + i] = TdSlika(playerid, DASH_TX, DASH_GY, 2.0, 2.0, DASH_BOJA_KAZALJKA);
        gDash[playerid][DT_S_KAZ + i] = TdSlika(playerid, DASH_SX, DASH_GY, 2.0, 2.0, DASH_BOJA_KAZALJKA);
    }
    gDash[playerid][DT_T_GLAVA] = DashKrug(playerid, DASH_TX, DASH_GY, 3.0, DASH_BOJA_PRSTEN);
    gDash[playerid][DT_S_GLAVA] = DashKrug(playerid, DASH_SX, DASH_GY, 3.0, DASH_BOJA_PRSTEN);
    gDash[playerid][DT_T_OZNAKA] = DashTekst(playerid, DASH_TX, DASH_GY - 12.0, "x1000 rpm", DASH_BOJA_LABEL, 0.1, 0.45);
    gDash[playerid][DT_S_OZNAKA] = DashTekst(playerid, DASH_SX, DASH_GY - 12.0, "km/h", DASH_BOJA_LABEL, 0.1, 0.45);
    gDash[playerid][DT_SAT_POZ] = TdSlika(playerid, DASH_TX - 11.0, DASH_GY + 12.5, 22.0, 7.0, DASH_EKRAN);
    gDash[playerid][DT_SAT] = DashTekst(playerid, DASH_TX, DASH_GY + 13.3, "_", 0xFFFFFFFF, 0.13, 0.6);
    gDash[playerid][DT_KM_POZ] = TdSlika(playerid, DASH_SX - 15.0, DASH_GY + 12.5, 30.0, 7.0, DASH_EKRAN);
    gDash[playerid][DT_KM] = DashTekst(playerid, DASH_SX, DASH_GY + 13.3, "_", 0xFFFFFFFF, 0.12, 0.6);
    for (new d = 0; d < sizeof gDashDio; d++)
    {
        new l = gDashDio[d][0], Float:x = l == 4 ? 315.0 : 308.5 + 13.0 * float(l % 2), Float:y = DASH_GY - 12.0 + 12.0 * float(l / 2);
        gDash[playerid][DT_LAMPICE + d] = TdSlika(playerid, x + float(gDashDio[d][1]), y + float(gDashDio[d][2]), float(gDashDio[d][3]), float(gDashDio[d][4]), DASH_BOJA_SLABO);
    }
    for (new t = 0; t < DASH_TD; t++)
    {
        if (t >= DT_T_KAZ && t < DT_T_GLAVA) continue;
        PlayerTextDrawShow(playerid, gDash[playerid][t]);
    }
}

static DashIkona(playerid, ikona, boja)
{
    for (new d = 0; d < sizeof gDashDio; d++)
    {
        if (gDashDio[d][0] != ikona) continue;
        PlayerTextDrawColour(playerid, gDash[playerid][DT_LAMPICE + d], boja);
        PlayerTextDrawShow(playerid, gDash[playerid][DT_LAMPICE + d]);
    }
}

static DashBoja(boja)
{
    switch (boja)
    {
        case DASH_BOJA_ZELENO: return 1;
        case DASH_BOJA_PLAVO: return 2;
        case DASH_BOJA_ZUTO: return 3;
        case DASH_BOJA_CRVENO: return 4;
    }
    return 0;
}

static bool:DashPromjena(playerid, k, vrijednost)
{
    if (gDashStanje[playerid][k] == vrijednost) return false;
    gDashStanje[playerid][k] = vrijednost;
    return true;
}

static DashMjenjaca(v)
{
    new model = GetVehicleModel(v);
    return model < 400 || model > 611 || gVoziloMjenjaci[model - 400] < 1 ? 1 : gVoziloMjenjaci[model - 400];
}

static DashKorak(v)
{
    new korak = VoziloNajvecaBrzina(v) / DashMjenjaca(v);
    return korak > 0 ? korak : 40;
}

static DashMjenjac(v, kmh, bool:motor)
{
    if (!motor) return 'P';
    if (!kmh) return 'N';
    new Float:vx, Float:vy, Float:vz, Float:a;
    GetVehicleVelocity(v, vx, vy, vz);
    GetVehicleZAngle(v, a);
    if (-floatsin(a, degrees) * vx + floatcos(a, degrees) * vy < -0.01) return 'R';
    new m = kmh / DashKorak(v) + 1, n = DashMjenjaca(v);
    return '0' + (m > n ? n : m);
}

static DashOkretaji(v, kmh, mjenjac)
{
    if (mjenjac == 'P') return 0;
    if (mjenjac == 'N' || mjenjac == 'R') return mjenjac == 'N' ? 12 : 30;
    new korak = DashKorak(v), r = 20 + (mjenjac - '0' < DashMjenjaca(v) ? 23 : 80) * (kmh - (mjenjac - '1') * korak) / korak;
    return r > 100 ? 100 : r < 12 ? 12 : r;
}

static DashGlatko(trenutni, cilj)
{
    cilj = cilj / DASH_KUT_KORAK * DASH_KUT_KORAK;
    if (trenutni == -1 || (cilj - trenutni <= DASH_KUT_KORAK && trenutni - cilj <= DASH_KUT_KORAK)) return cilj;
    return (trenutni + (cilj - trenutni) / 2) / DASH_KUT_KORAK * DASH_KUT_KORAK;
}

static DashOsvjezi(playerid, v)
{
    new Float:vx, Float:vy, Float:vz, Float:zdravlje, bool:motor = VoziloGet(v, VP_MOTOR) == 1;
    GetVehicleVelocity(v, vx, vy, vz);
    new kmh = floatround(VectorSize(vx, vy, 0.0) * 180.0), mjenjac = DashMjenjac(v, kmh, motor), skala = gDashStanje[playerid][DS_SKALA];
    new kut = -120 + 240 * (kmh > skala ? skala : kmh) / skala;
    if (DashPromjena(playerid, DS_S_KUT, DashGlatko(gDashStanje[playerid][DS_S_KUT], kut))) DashKazaljka(playerid, DASH_SX, DT_S_KAZ, gDashStanje[playerid][DS_S_KUT]);
    kut = -120 + 240 * DashOkretaji(v, kmh, mjenjac) * 7 / 800;
    if (DashPromjena(playerid, DS_T_KUT, DashGlatko(gDashStanje[playerid][DS_T_KUT], kut))) DashKazaljka(playerid, DASH_TX, DT_T_KAZ, gDashStanje[playerid][DS_T_KUT]);
    new boja = gGorivo[v] <= VOZILO_REZERVA ? DASH_BOJA_CRVENO : gGorivo[v] <= VoziloTank(v) * 0.5 ? DASH_BOJA_ZUTO : DASH_BOJA_SLABO;
    if (DashPromjena(playerid, DS_GORIVO_BOJA, boja)) DashIkona(playerid, 0, boja);
    GetVehicleHealth(v, zdravlje);
    VoziloKmUcitaj(v);
    if (DashPromjena(playerid, DS_KM, floatround(gVoziloKm[v] / 1000.0, floatround_floor)))
    {
        { new tdTekst[256]; format(tdTekst, sizeof tdTekst, "%06d km", gDashStanje[playerid][DS_KM]); TdTekstAko(playerid, gDash[playerid][DT_KM], tdTekst); }
    }
    new g, m, d, sat, minuta;
    VrijemeLokalno(g, m, d, sat, minuta);
    if (DashPromjena(playerid, DS_SAT, sat * 60 + minuta))
    {
        { new tdTekst[256]; format(tdTekst, sizeof tdTekst, "%02d:%02d", sat, minuta); TdTekstAko(playerid, gDash[playerid][DT_SAT], tdTekst); }
    }
    new boje[4], lamp = 0;
    if (zdravlje < VOZILO_KVAR_ZDRAVLJE) boje[0] = DASH_BOJA_CRVENO;
    else if (zdravlje < 650.0) boje[0] = DASH_BOJA_ZUTO;
    else boje[0] = DASH_BOJA_SLABO;
    boje[1] = VoziloGet(v, VP_SVJETLA) == 1 ? DASH_BOJA_PLAVO : DASH_BOJA_SLABO;
    boje[2] = gPojas[playerid] ? DASH_BOJA_SLABO : DASH_BOJA_CRVENO;
    boje[3] = VoziloGet(v, VP_VRATA) == 1 ? DASH_BOJA_ZUTO : DASH_BOJA_SLABO;
    for (new l = 0; l < 4; l++) lamp = lamp * 5 + DashBoja(boje[l]);
    if (!DashPromjena(playerid, DS_LAMPICE, lamp)) return;
    for (new l = 0; l < 4; l++) DashIkona(playerid, 1 + l, boje[l]);
}

forward VoziloDash();
public VoziloDash()
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i]) continue;
        new PLAYER_STATE:s = GetPlayerState(i), v = GetPlayerVehicleID(i);
        if (s != PLAYER_STATE_DRIVER || !v || BezMotora(GetVehicleModel(v)) || JeBrod(GetVehicleModel(v)))
        {
            DashSakrij(i);
            continue;
        }
        if (v != gDashV[i]) DashPokazi(i, v);
        new Float:vx, Float:vy, Float:vz, Float:m;
        GetVehicleVelocity(v, vx, vy, vz);
        m = VectorSize(vx, vy, 0.0) * 50.0 * float(DASH_MS) / 1000.0;
        if (m > 0.05)
        {
            VoziloKmUcitaj(v);
            gVoziloKm[v] += m;
            gVoziloKmStanje[v] = KM_PROMIJENJENO;
        }
        DashOsvjezi(i, v);
    }
}

VoziloTick()
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i]) continue;
        if (gKradja[i]) KradjaKorak(i);
        if (gInGepek[i]) BlackScreen(i, !GepekOtvoren(gInGepek[i]));
        if (GetPlayerState(i) == PLAYER_STATE_DRIVER) VoziloPotrosnja(i, GetPlayerVehicleID(i));
    }
}

VoziloDisconnect(playerid)
{
    gDashV[playerid] = 0;
    gDashIma[playerid] = false;
    if (gKradja[playerid]) KradjaKraj(playerid, 0);
    gPojas[playerid] = 0;
}

static VoziloBlizu(playerid)
{
    new Float:x, Float:y, Float:z;
    for (new i = 0; i < gVozilaCount; i++)
    {
        new v = gVozila[i];
        if (GetVehicleVirtualWorld(v) != GetPlayerVirtualWorld(playerid)) continue;
        GetVehiclePos(v, x, y, z);
        if (IsPlayerInRangeOfPoint(playerid, VOZILO_DOMET, x, y, z)) return v;
    }
    return 0;
}

static bool:MozeKljuc(v)
{
    new model = GetVehicleModel(v);
    return VlasnikVozila(v) != VLASNIK_PIJACA && !BezKrova(model) && model != MARICA_MODEL && model != HITNA_MODEL && (!JePrikolica(model) || VlasnikVozila(v)) && TaksiPoVozilu(v) == -1 && !JeKamion(v);
}

ImaKljuc(playerid, v)
{
    new kombi = StandKombiVlasnik(v);
    if (kombi != -1) return kombi == gAccountId[playerid] || gVoziloUkradeno[v];
    new vlasnik = VlasnikVozila(v);
    if (vlasnik == VLASNIK_PIJACA) return gAdmin[playerid] >= ALVL_ORG;
    if (vlasnik) return vlasnik == gAccountId[playerid] || gVoziloUkradeno[v];
    return !gOrgVehOrg[v] || gOrgVehOrg[v] == gOrg[playerid] || gVoziloUkradeno[v];
}

VoziloVozac(playerid)
{
    new v = GetPlayerVehicleID(playerid);
    if (!gUlogiran[playerid]) return;
    if (ImaKljuc(playerid, v))
    {
        if (!BezMotora(GetVehicleModel(v)) && VoziloGet(v, VP_MOTOR) != 1) Savjet(playerid, T(playerid, "~y~2~w~ - upali motor~n~~y~ALT~w~ - opcije~n~~y~NUM2/NUM8~w~ - radio stanica"), 4000);
        else Savjet(playerid, T(playerid, "~y~ALT~w~ - opcije~n~~y~NUM2/NUM8~w~ - radio stanica"), 4000);
        return;
    }
    if (MozeKljuc(v) && VoziloGet(v, VP_MOTOR) == 1) return;
    if (!MozeKljuc(v))
    {
        RemovePlayerFromVehicle(playerid);
        SendClientMessage(playerid, COLOR_ERROR, VlasnikVozila(v) == VLASNIK_PIJACA ? T(playerid, "Ovo vozilo je na prodaji na auto pijaci.") : T(playerid, "Ovo vozilo pripada organizaciji."));
        return;
    }
    VoziloSet(v, VP_MOTOR, 0);
    SendClientMessage(playerid, COLOR_POMOC, T(playerid, "Nemate kljuceve. Spojite zice naredbom /ukradi."));
}

VoziloUgasi(v)
{
    VoziloSet(v, VP_MOTOR, 0);
}

static VoziloMotor(playerid)
{
    if (!gUlogiran[playerid] || IsRanjen(playerid) || TuningAktivan(playerid)) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate voziti."));
    new v = GetPlayerVehicleID(playerid), Float:zdravlje;
    if (BezMotora(GetVehicleModel(v))) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema motor."));
    if (VoziloGet(v, VP_MOTOR) == 1)
    {
        VoziloSet(v, VP_MOTOR, 0);
        PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s gasi motor.", GetRPIme(playerid), "", 1);
        return 1;
    }
    if (VlasnikPapuca(v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Na vozilu je papuca. Kaznu platite na policijskom salteru."));
    if (!ImaKljuc(playerid, v)) return SendClientMessage(playerid, COLOR_POMOC, T(playerid, "Nemate kljuceve. Spojite zice naredbom /ukradi."));
    if (gGorivo[v] <= 0.0) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nema goriva."));
    if (gKrivoVoznja[v] >= VOZILO_KRIVO_S) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Motor ne radi zbog krivog goriva."));
    GetVehicleHealth(v, zdravlje);
    if (zdravlje < VOZILO_KVAR_ZDRAVLJE && random(100) < VOZILO_KVAR_PALJENJE) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Motor se ne pali."));
    VoziloSet(v, VP_MOTOR, 1);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s pali motor.", GetRPIme(playerid), "", 1);
    GarazaMotor(playerid, v);
    return 1;
}

VoziloKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if ((newkeys & KEY_SUBMISSION) && !(oldkeys & KEY_SUBMISSION) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER) VoziloMotor(playerid);
    if ((newkeys & KEY_CROUCH) && !(oldkeys & KEY_CROUCH) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER) TuningTrubi(playerid);
}

forward bool:RadioDostupan(v);
enum { VM_MOTOR, VM_SVJETLA, VM_HAUBA, VM_PRTLJAZNIK, VM_ZAKLJUCAJ, VM_PARKIRAJ, VM_PROZOR, VM_POJAS, VM_PROMETNA, VM_RADIO }
static gVoziloMeni[MAX_PLAYERS][9], gVoziloMeniBroj[MAX_PLAYERS], gVoziloMeniV[MAX_PLAYERS];

static VoziloMojeBlizu(playerid)
{
    new najblize = 0, Float:naj = VOZILO_DOMET, Float:x, Float:y, Float:z;
    for (new i = 0; i < gVozilaCount; i++)
    {
        new v = gVozila[i];
        if (VlasnikVozila(v) != gAccountId[playerid] || GetVehicleVirtualWorld(v) != GetPlayerVirtualWorld(playerid)) continue;
        GetVehiclePos(v, x, y, z);
        new Float:d = GetPlayerDistanceFromPoint(playerid, x, y, z);
        if (d > naj) continue;
        naj = d;
        najblize = v;
    }
    return najblize;
}

static bool:VoziloMeniVrijedi(playerid, v)
{
    if (!GetVehicleModel(v)) return false;
    if (IsPlayerInAnyVehicle(playerid)) return GetPlayerVehicleID(playerid) == v;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || VlasnikVozila(v) != gAccountId[playerid]) return false;
    new Float:x, Float:y, Float:z;
    GetVehiclePos(v, x, y, z);
    return IsPlayerInRangeOfPoint(playerid, VOZILO_DOMET, x, y, z);
}

VoziloMeni(playerid)
{
    new v = GetPlayerVehicleID(playerid), bool:pjesice = false;
    if (!v && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
    {
        v = VoziloMojeBlizu(playerid);
        pjesice = true;
    }
    if (!v) return 0;
    new model = GetVehicleModel(v), bool:vozac = GetPlayerState(playerid) == PLAYER_STATE_DRIVER, n = 0, list[512], row[64], len = 0;
    gVoziloMeniV[playerid] = v;
    if (pjesice)
    {
        gVoziloMeni[playerid][n++] = VM_ZAKLJUCAJ;
        if (HasGepek(v))
        {
            gVoziloMeni[playerid][n++] = VM_HAUBA;
            if (ImaGepek(v)) gVoziloMeni[playerid][n++] = VM_PRTLJAZNIK;
        }
    }
    if (vozac && !BezMotora(model))
    {
        gVoziloMeni[playerid][n++] = VM_MOTOR;
        gVoziloMeni[playerid][n++] = VM_SVJETLA;
    }
    if (vozac && RadioDostupan(v)) gVoziloMeni[playerid][n++] = VM_RADIO;
    if (vozac && HasGepek(v))
    {
        gVoziloMeni[playerid][n++] = VM_HAUBA;
        if (ImaGepek(v)) gVoziloMeni[playerid][n++] = VM_PRTLJAZNIK;
    }
    if (vozac) gVoziloMeni[playerid][n++] = VM_ZAKLJUCAJ;
    if (vozac && VlasnikVozila(v) == gAccountId[playerid]) gVoziloMeni[playerid][n++] = VM_PARKIRAJ;
    if (!pjesice && !BezKrova(model))
    {
        gVoziloMeni[playerid][n++] = VM_PROZOR;
        gVoziloMeni[playerid][n++] = VM_POJAS;
    }
    gVoziloMeni[playerid][n++] = VM_PROMETNA;
    gVoziloMeniBroj[playerid] = n;
    for (new i = 0; i < n; i++)
    {
        switch (gVoziloMeni[playerid][i])
        {
            case VM_MOTOR: format(row, sizeof row, "%s", VoziloGet(v, VP_MOTOR) == 1 ? T(playerid, "Ugasi motor") : T(playerid, "Upali motor"));
            case VM_SVJETLA: format(row, sizeof row, "%s", VoziloGet(v, VP_SVJETLA) == 1 ? T(playerid, "Ugasi svjetla") : T(playerid, "Upali svjetla"));
            case VM_HAUBA: format(row, sizeof row, "%s", T(playerid, "Hauba"));
            case VM_PRTLJAZNIK: format(row, sizeof row, "%s", T(playerid, "Prtljaznik"));
            case VM_ZAKLJUCAJ: format(row, sizeof row, "%s", VoziloGet(v, VP_VRATA) == 1 ? T(playerid, "Otkljucaj") : T(playerid, "Zakljucaj"));
            case VM_PARKIRAJ: format(row, sizeof row, "%s", T(playerid, "Parkiraj ovdje"));
            case VM_PROZOR: format(row, sizeof row, "%s", T(playerid, "Prozor"));
            case VM_POJAS: format(row, sizeof row, "%s", gPojas[playerid] ? T(playerid, "Skini pojas") : T(playerid, "Stavi pojas"));
            case VM_PROMETNA: format(row, sizeof row, "%s", T(playerid, "Prometna dozvola"));
            case VM_RADIO: RadioRed(playerid, v, row, sizeof row);
        }
        DodajStupac(list, len, row);
    }
    PrikaziDialog(playerid, DLG_VOZILO_MENI, DIALOG_STYLE_LIST, gImenaVozila[model - 400], list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
    return 1;
}

DLG:vozilo_meni(playerid, response, listitem)
{
    new v = gVoziloMeniV[playerid];
    if (!response || listitem < 0 || listitem >= gVoziloMeniBroj[playerid] || !VoziloMeniVrijedi(playerid, v)) return 1;
    new prazno[1];
    if (!IsPlayerInAnyVehicle(playerid))
    {
        switch (gVoziloMeni[playerid][listitem])
        {
            case VM_ZAKLJUCAJ: VoziloKljuc(playerid, v);
            case VM_HAUBA: PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, Poklopac(v, true) ? ("* %s otvara haubu.") : ("* %s zatvara haubu."), GetRPIme(playerid), "", 1);
            case VM_PRTLJAZNIK:
            {
                if (GepekVozilo(playerid, -1.0) == v) return cmd_trunk(playerid, prazno);
                PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, Poklopac(v, false) ? ("* %s otvara prtljaznik.") : ("* %s zatvara prtljaznik."), GetRPIme(playerid), "", 1);
            }
            case VM_PROMETNA: return PokaziPrometnu(playerid, v);
        }
        return VoziloMeni(playerid);
    }
    switch (gVoziloMeni[playerid][listitem])
    {
        case VM_MOTOR: cmd_motor(playerid, prazno);
        case VM_SVJETLA: cmd_svjetla(playerid, prazno);
        case VM_HAUBA: cmd_hood(playerid, prazno);
        case VM_PRTLJAZNIK: cmd_trunk(playerid, prazno);
        case VM_ZAKLJUCAJ: cmd_zakljucaj(playerid, prazno);
        case VM_PARKIRAJ: cmd_parkiraj(playerid, prazno);
        case VM_PROZOR: cmd_prozor(playerid, prazno);
        case VM_POJAS: cmd_pojas(playerid, prazno);
        case VM_PROMETNA: return cmd_prometna(playerid, prazno);
        case VM_RADIO: return RadioMeni(playerid);
    }
    return VoziloMeni(playerid);
}

CMD:motor(playerid, params[])
{
    return VoziloMotor(playerid);
}

CMD:svjetla(playerid, params[])
{
    if (!gUlogiran[playerid] || IsRanjen(playerid)) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate voziti."));
    new v = GetPlayerVehicleID(playerid), novo = VoziloGet(v, VP_SVJETLA) == 1 ? 0 : 1;
    if (BezMotora(GetVehicleModel(v))) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema motor."));
    VoziloSet(v, VP_SVJETLA, novo);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, novo ? ("* %s pali svjetla.") : ("* %s gasi svjetla."), GetRPIme(playerid), "", 1);
    return 1;
}

CMD:zakljucaj(playerid, params[])
{
    if (!gUlogiran[playerid] || IsRanjen(playerid) || ImaLisice(playerid)) return 1;
    if (!IsPlayerInAnyVehicle(playerid) && (KucaZakljucaj(playerid) || GarazaZakljucaj(playerid) || StanZakljucaj(playerid))) return 1;
    new v = GetPlayerVehicleID(playerid);
    if (!v) v = VoziloBlizu(playerid);
    return VoziloKljuc(playerid, v);
}

static VoziloKljuc(playerid, v)
{
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod vozila."));
    if (!MozeKljuc(v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nije moguce zakljucati."));
    if (!ImaKljuc(playerid, v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate kljuceve ovog vozila."));
    new novo = VoziloGet(v, VP_VRATA) == 1 ? 0 : 1;
    VoziloSet(v, VP_VRATA, novo);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, novo ? ("* %s zakljucava vozilo.") : ("* %s otkljucava vozilo."), GetRPIme(playerid), "", 1);
    return 1;
}

CMD:ukradi(playerid, params[])
{
    if (!gUlogiran[playerid] || IsRanjen(playerid) || ImaLisice(playerid)) return 1;
    new PLAYER_STATE:stanje = GetPlayerState(playerid);
    if (stanje != PLAYER_STATE_ONFOOT && stanje != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate voziti."));
    if (gKradja[playerid]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vec obijate vozilo."));
    new v = stanje == PLAYER_STATE_DRIVER ? GetPlayerVehicleID(playerid) : VoziloBlizu(playerid);
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod vozila."));
    if (!MozeKljuc(v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nije moguce ukrasti."));
    if (ImaKljuc(playerid, v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo ne morate krasti."));
    new vozac = GetVehicleOccupant(v, 0);
    if (vozac != INVALID_PLAYER_ID && vozac != playerid) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "U vozilu netko sjedi."));
    if (gVoziloKradjac[v]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo vec netko obija."));
    gKradja[playerid] = v;
    gVoziloKradjac[v] = playerid + 1;
    KradjaIgraPocni(playerid, stanje == PLAYER_STATE_ONFOOT ? KI_BRAVA : KI_ZICE);
    if (stanje == PLAYER_STATE_ONFOOT) ApplyAnimation(playerid, "BOMBER", "BOM_Plant_Loop", 4.1, true, false, false, false, 0);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, stanje == PLAYER_STATE_ONFOOT ? ("* %s pokusava obiti vozilo.") : ("* %s spaja zice ispod volana."), GetRPIme(playerid), "", 1);
    return 1;
}

CMD:pojas(playerid, params[])
{
    if (!gUlogiran[playerid] || IsRanjen(playerid)) return 1;
    new v = GetPlayerVehicleID(playerid);
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste u vozilu."));
    if (BezKrova(GetVehicleModel(v))) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema pojas."));
    gPojas[playerid] = !gPojas[playerid];
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, gPojas[playerid] ? ("* %s stavlja pojas.") : ("* %s skida pojas."), GetRPIme(playerid), "", 1);
    return 1;
}

CMD:prozor(playerid, params[])
{
    if (!gUlogiran[playerid] || IsRanjen(playerid)) return 1;
    new v = GetPlayerVehicleID(playerid), s = GetPlayerVehicleSeat(playerid), p[4];
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste u vozilu."));
    if (BezKrova(GetVehicleModel(v)) || s < 0 || s >= sizeof p) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema prozore."));
    GetVehicleParamsCarWindows(v, p[0], p[1], p[2], p[3]);
    p[s] = p[s] == 0 ? 1 : 0;
    SetVehicleParamsCarWindows(v, p[0], p[1], p[2], p[3]);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, p[s] == 0 ? ("* %s spusta prozor.") : ("* %s podize prozor."), GetRPIme(playerid), "", 1);
    return 1;
}

static Spremnik(t, v)
{
    new ret[16], Float:pravo = gGorivo[v] - gKrivoGorivo[v], bool:dizel = JeDizel(GetVehicleModel(v)) != 0;
    if (gGorivo[v] < 0.5) strcat(ret, T(t, "Prazan"));
    else if (gKrivoGorivo[v] < 0.5) strcat(ret, dizel ? T(t, "Dizel") : T(t, "Benzin"));
    else if (pravo < 0.5) strcat(ret, dizel ? T(t, "Benzin") : T(t, "Dizel"));
    else strcat(ret, T(t, "Mjesavina"));
    return ret;
}

static PokaziPrometnu(t, v)
{
    new body[512], vlasnik[MAX_ORG_NAME], tablica[12], model = GetVehicleModel(v), Float:zdravlje;
    if (!VlasnikIme(v, vlasnik) && !GetOrgIme(gOrgVehOrg[v], vlasnik)) strcat(vlasnik, T(t, "Grad Los Santos"));
    VoziloTablica(v, tablica);
    GetVehicleHealth(v, zdravlje);
    format(body, sizeof body, T(t, "Vozilo: %s\nTablice: %s\nVlasnik: %s\nGodina: %d\nGorivo: %s\nSpremnik: %s (%d/%d L)\nNajveca brzina: %d km/h\nSjedala: %d\nStanje: %d%%"),
        gImenaVozila[model - 400], tablica, vlasnik, 1990 + v * 7 % 32, BezMotora(model) ? T(t, "Nema") : JeDizel(model) ? T(t, "Dizel") : T(t, "Benzin"),
        BezMotora(model) ? T(t, "Nema") : Spremnik(t, v), BezMotora(model) ? 0 : floatround(gGorivo[v]), floatround(VoziloTank(v)), gVoziloBrzina[model - 400], GetVehicleSeats(model), floatround(zdravlje / 10.0));
    return PrikaziDialog(t, DLG_NONE, DIALOG_STYLE_MSGBOX, T(t, "Prometna dozvola"), body, T(t, "Zatvori"));
}

CMD:prometna(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    new v = GetPlayerVehicleID(playerid), idx = 0, p1[32];
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste u vozilu."));
    if (!SljedeciParam(params, idx, p1)) return PokaziPrometnu(playerid, v);
    new target = ProvjetiBlizinuIgraca(playerid, p1);
    if (target == INVALID_PLAYER_ID) return 1;
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s pokazuje prometnu dozvolu %s.", GetRPIme(playerid), GetRPIme(target), 1);
    return PokaziPrometnu(target, v);
}

static PumpaTip(playerid)
{
    for (new p = 0; p < PUMPA_MAX; p++) if (gPumpa[p][pmIma] && IsPlayerInRangeOfPoint(playerid, PUMPA_DOMET, gPumpa[p][pmX], gPumpa[p][pmY], gPumpa[p][pmZ])) return gPumpa[p][pmDizel];
    return -1;
}

static GorivoPitaj(playerid, nacin, item, maks, const upozorenje[] = "")
{
    new body[192];
    gGorivoNacin[playerid] = nacin;
    gGorivoItem[playerid] = item;
    format(body, sizeof body, T(playerid, "%sUnesite kolicinu u litrama (najvise %d):"), upozorenje, maks);
    return PrikaziDialog(playerid, DLG_GORIVO, DIALOG_STYLE_INPUT, T(playerid, "Gorivo"), body, T(playerid, "Natoci"), T(playerid, "Odustani"));
}

static VoziloProstor(v)
{
    return floatround(VoziloTank(v) - gGorivo[v], floatround_floor);
}

VoziloPunSpremnik(v)
{
    return VoziloProstor(v) < 1;
}

static KanisterNapuni(playerid, litara)
{
    if (IsRanjen(playerid) || ImaLisice(playerid)) return 1;
    new dizel = PumpaTip(playerid);
    if (dizel == -1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod pumpe."));
    new item = dizel ? ITEM_KANISTER_DIZEL : ITEM_KANISTER_BENZIN, prostor = gItems[item][ITEM_MAX] - gInv[playerid][item];
    if (!gInv[playerid][item] && !gInv[playerid][ITEM_KANISTER]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate prazan kanister."));
    if (prostor < 1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Kanister je pun."));
    new cijena = dizel ? DIZEL_CIJENA : BENZIN_CIJENA, maks = min(prostor, gNovac[playerid] / cijena);
    if (maks < 1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno novca."));
    if (litara < 0) return GorivoPitaj(playerid, GORIVO_PUNI, item, maks);
    if (litara > maks) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Najvise mozete %d L."), maks);
    if (!gInv[playerid][item]) GiveItem(playerid, ITEM_KANISTER, -1);
    GiveItem(playerid, item, litara);
    DajNovac(playerid, -litara * cijena);
    FirmaGorivo(PumpaTrgovina(playerid), litara * cijena);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s puni kanister gorivom.", GetRPIme(playerid), "", 1);
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Natocili ste %d L za $%d."), litara, litara * cijena);
}

VoziloKanister(playerid, item, litara)
{
    if (IsRanjen(playerid) || ImaLisice(playerid)) return 1;
    if (!gInv[playerid][item]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate tog predmeta."));
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjeske."));
    new v = VoziloBlizu(playerid), model = GetVehicleModel(v);
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod vozila."));
    if (BezMotora(model)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema motor."));
    if (!ImaKljuc(playerid, v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate kljuceve ovog vozila."));
    new prostor = VoziloProstor(v);
    if (prostor < 1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Spremnik je pun."));
    new maks = min(gInv[playerid][item], prostor);
    if (litara < 0) return GorivoPitaj(playerid, GORIVO_TOCI, item, maks);
    if (litara > maks) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Najvise mozete %d L."), maks);
    if (litara == gInv[playerid][item] && !GiveItem(playerid, ITEM_KANISTER, 1)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete nositi toliko."));
    GiveItem(playerid, item, -litara);
    gGorivo[v] += float(litara);
    if ((item == ITEM_KANISTER_DIZEL) != (JeDizel(model) != 0)) gKrivoGorivo[v] += float(litara);
    ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, false, false, false, false, 0);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s toci gorivo iz kanistera.", GetRPIme(playerid), "", 1);
    return 1;
}

static VoziloTankaj(playerid, litara)
{
    if (!gUlogiran[playerid]) return 1;
    if (GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) return KanisterNapuni(playerid, litara);
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate voziti."));
    new v = GetPlayerVehicleID(playerid), model = GetVehicleModel(v), dizel = JeDizel(model);
    if (BezMotora(model)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema motor."));
    if (!ImaKljuc(playerid, v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate kljuceve ovog vozila."));
    new pumpa = PumpaBlizu(playerid, dizel);
    if (pumpa == PUMPA_NEMA) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod pumpe."));
    if (VoziloGet(v, VP_MOTOR) == 1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ugasite motor prije tankanja."));
    new prostor = VoziloProstor(v);
    if (prostor < 1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Spremnik je pun."));
    new cijena = (pumpa == PUMPA_OK) == (dizel != 0) ? DIZEL_CIJENA : BENZIN_CIJENA, maks = min(prostor, gNovac[playerid] / cijena);
    if (maks < 1) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate dovoljno novca."));
    if (litara < 0)
    {
        new upozorenje[128];
        if (pumpa == PUMPA_KRIVA) format(upozorenje, sizeof upozorenje, T(playerid, "{FF6347}Ova pumpa toci %s, a vozilo koristi %s.\n\n{FFFFFF}"), dizel ? T(playerid, "Benzin") : T(playerid, "Dizel"), dizel ? T(playerid, "Dizel") : T(playerid, "Benzin"));
        return GorivoPitaj(playerid, GORIVO_PUMPA, 0, maks, upozorenje);
    }
    if (litara > maks) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Najvise mozete %d L."), maks);
    DajNovac(playerid, -litara * cijena);
    FirmaGorivo(PumpaTrgovina(playerid), litara * cijena);
    gGorivo[v] += float(litara);
    if (pumpa == PUMPA_KRIVA) gKrivoGorivo[v] += float(litara);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s toci gorivo.", GetRPIme(playerid), "", 1);
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Natocili ste %d L za $%d."), litara, litara * cijena);
}

CMD:tankaj(playerid, params[])
{
    return VoziloTankaj(playerid, -1);
}

DLG:gorivo(playerid, response, const inputtext[])
{
    if (!response) return 1;
    if (!ProvjeriBroj(inputtext) || strlen(inputtext) > 4 || !strval(inputtext)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Neispravna kolicina."));
    new n = strval(inputtext);
    switch (gGorivoNacin[playerid])
    {
        case GORIVO_PUMPA: if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER) VoziloTankaj(playerid, n);
        case GORIVO_PUNI: KanisterNapuni(playerid, n);
        case GORIVO_TOCI: VoziloKanister(playerid, gGorivoItem[playerid], n);
    }
    return 1;
}

VoziloIsprazni(playerid)
{
    if (IsRanjen(playerid) || ImaLisice(playerid)) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjeske."));
    new v = VoziloBlizu(playerid);
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Niste kod vozila."));
    if (BezMotora(GetVehicleModel(v))) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ovo vozilo nema motor."));
    if (!ImaKljuc(playerid, v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate kljuceve ovog vozila."));
    if (gGorivo[v] <= 0.0) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Spremnik je prazan."));
    gGorivo[v] = 0.0;
    gKrivoGorivo[v] = 0.0;
    gKrivoVoznja[v] = 0;
    VoziloSet(v, VP_MOTOR, 0);
    ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 4.1, false, false, false, false, 0);
    PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, "* %s pretace gorivo iz vozila.", GetRPIme(playerid), "", 1);
    return 1;
}

CMD:engine(playerid, params[]) return cmd_motor(playerid, params);
CMD:lights(playerid, params[]) return cmd_svjetla(playerid, params);
CMD:lock(playerid, params[]) return cmd_zakljucaj(playerid, params);
CMD:steal(playerid, params[]) return cmd_ukradi(playerid, params);
CMD:belt(playerid, params[]) return cmd_pojas(playerid, params);
CMD:window(playerid, params[]) return cmd_prozor(playerid, params);
CMD:vinfo(playerid, params[]) return cmd_prometna(playerid, params);
CMD:refuel(playerid, params[]) return cmd_tankaj(playerid, params);

bool:PrikolicaZakljucana(v)
{
    return VoziloGet(v, VP_VRATA) == 1;
}

PrikolicaZakljucaj(v, bool:zakljucano)
{
    VoziloSet(v, VP_VRATA, zakljucano ? 1 : 0);
}
