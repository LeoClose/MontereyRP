#define KAPIJA_MAX          128
#define KAPIJA_DOMET        8.0
#define KAPIJA_OTVORENA_MS  8000
#define KAPIJA_SEKUNDI      2.5
#define VRATA_SEKUNDI       0.6
#define VRATA_DOMET         2.0
#define VRATA_NPC_MS        6000

enum { KT_KLIZI = 1, KT_RAMPA, KT_RAMPA_X, KT_OKRET, KT_DIZI, KT_KLIZI_Y, KT_VRATA, KT_VRATA_KLIZI }
#define KAPIJA_VIDLJIVO     150.0

static const Float:gKapijaZadano[][7] = {
    { 19870.0, 651.850463, -1435.208618, 14.981561, 4.0, 90.0, 383.0 },
    { 19870.0, 690.340209, -1424.059326, 15.601571, 4.0, 90.0, 383.0 },
    { 2909.0, 652.443664, -1498.992797, 15.074559, 6.0, 8.0, 383.0 },
    { 2909.0, 652.443664, -1451.868286, 15.074559, 6.0, 8.0, 383.0 },
    { 2909.0, 649.381713, -1547.155639, 15.074559, 6.0, 8.0, 383.0 },
    { 2957.0, 651.901794, -1479.993408, 15.382402, 5.0, 3.0, 383.0 },
    { 2957.0, 651.901794, -1527.144653, 15.382402, 5.0, 3.0, 383.0 },
    { 19870.0, 771.219787, -1374.905761, 14.263403, 4.0, 90.0, 7.0 },
    { 19870.0, 780.529235, -1329.864868, 14.263403, 4.0, 90.0, 7.0 },
    { 2957.0, 941.489074, -943.515502, 40.671039, 5.0, 3.0, 0.0 },
    { 968.0, 1836.565673, -1393.025390, 13.312517, 2.0, 80.0, 0.0 },
    { 968.0, 2052.606689, -1329.985595, 23.844387, 2.0, -85.0, 7.0 },
    { 968.0, 2012.625488, -1329.985595, 23.614383, 2.0, -85.0, 7.0 },
    { 2909.0, 263.928192, -1333.341064, 53.517715, 6.0, 8.0, 0.0 },
    { 3089.0, 1407.189000, -29.443000, 1001.210000, 7.0, 0.0, -3.0 },
    { 3089.0, 1396.844000, -27.036000, 1001.210000, 7.0, 0.0, -3.0 },
    { 3089.0, 1406.314000, -18.906000, 1001.210000, 7.0, 0.0, -3.0 },
    { 3089.0, 1416.804000, -15.017000, 1001.226000, 7.0, 0.0, -3.0 },
    { 3089.0, 1386.801000, -29.424000, 1001.145000, 7.0, 0.0, -3.0 },
    { 3089.0, 1414.400000, -45.357000, 1001.212768, 7.0, 0.0, -3.0 },
    { 19303.0, 1393.388427, -22.066000, 1001.165771, 8.0, 1.4, -3.0 },
    { 19303.0, 1393.388427, -15.676000, 1001.165771, 8.0, 1.4, -3.0 },
    { 19303.0, 1393.388427, -9.296000, 1001.165771, 8.0, 1.4, -3.0 },
    { 968.0, 1610.886840, -1722.244262, 13.286889, 2.0, 80.0, -5.0 },
    { 968.0, 1612.746948, -1664.382690, 13.286889, 2.0, 80.0, -5.0 },
    { 3089.0, 393.228973, 97.960189, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 396.929199, 97.960189, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 394.069183, 101.170181, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 391.139343, 101.170181, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 404.969451, 101.170181, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 406.769165, 101.170181, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 409.669219, 101.170181, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 390.494201, 98.045204, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 390.494201, 101.015083, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 376.854370, 106.585258, 984.794372, 7.0, 0.0, -3.0 },
    { 3089.0, 376.854370, 109.555137, 984.794372, 7.0, 0.0, -3.0 },
    { 19302.0, 142.954727, -206.163726, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 142.954727, -202.973785, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 146.444747, -196.843200, -68.173156, 8.0, 1.6, -3.0 },
    { 19302.0, 142.954727, -199.863998, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 160.407485, -211.532333, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 157.217544, -211.532333, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 154.107757, -211.532333, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 150.777603, -211.532333, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 147.587661, -211.532333, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 144.477874, -211.532333, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 144.582626, -220.910079, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 147.772567, -220.910079, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 150.882354, -220.910079, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 154.212509, -220.910079, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 157.402450, -220.910079, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 160.512237, -220.910079, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -196.346969, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -199.536911, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -202.646697, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -205.976852, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -209.166793, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -212.276580, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -215.527175, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -218.717117, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -221.826904, -68.193168, 8.0, 1.6, -3.0 },
    { 19302.0, 135.677658, -225.157058, -68.193168, 8.0, 1.6, -3.0 },
    { 3089.0, 159.722091, -194.737136, -68.293151, 7.0, 0.0, -3.0 },
    { 3089.0, 161.240142, -204.366882, -68.293151, 7.0, 0.0, -3.0 },
    { 3089.0, 138.328735, -194.761428, -68.303146, 7.0, 0.0, -3.0 }
};
enum E_KAPIJA { kpDb, kpOrg, kpModel, kpTip, Float:kpVrijednost, kpObjekt, Float:kpX, Float:kpY, Float:kpZ, Float:kpRx, Float:kpRy, Float:kpRz, bool:kpOtvorena, kpToken }
static gKapija[KAPIJA_MAX][E_KAPIJA], gKapijaBroj;

ObjektBlizu(Float:x, Float:y, Float:z, Float:r, model = -1)
{
    new objekti[128], n = Objekt_UBlizini(x, y, z, objekti, sizeof objekti, r), naj = 0, Float:nd = r, Float:ox, Float:oy, Float:oz;
    for (new i = 0; i < n; i++)
    {
        if (model != -1 && Objekt_Model(objekti[i]) != model) continue;
        Objekt_Poz(objekti[i], ox, oy, oz);
        new Float:d = VectorSize(ox - x, oy - y, oz - z);
        if (d >= nd) continue;
        nd = d;
        naj = objekti[i];
    }
    return naj;
}

ObjektPomakni(o, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, Float:sekundi)
{
    new kolizija = Objekt_Dodatak(o);
    if (kolizija)
    {
        Kolizija_Makni(kolizija);
        Objekt_PostaviDodatak(o, Kolizija_Dodaj(Objekt_Model(o), x, y, z, rx, ry, rz));
    }
    new Float:cx, Float:cy, Float:cz;
    Objekt_Poz(o, cx, cy, cz);
    new Float:d = VectorSize(x - cx, y - cy, z - cz);
    if (d < 0.001)
    {
        z += cz > z ? -0.01 : 0.01;
        d = 0.01;
    }
    Objekt_Pomakni(o, x, y, z, d / sekundi, rx, ry, rz);
}

static KapijeZadane()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS gate_defaults (version INTEGER NOT NULL)"));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT MAX(version) FROM gate_defaults"), verzija = DB_GetRowCount(res) ? DB_GetFieldInt(res, 0) : 0;
    DB_FreeResultSet(res);
    if (verzija >= 15) return;
    for (new k = 0; k < sizeof gKapijaZadano; k++)
    {
        new model = floatround(gKapijaZadano[k][0]), org = floatround(gKapijaZadano[k][6]), Float:x = gKapijaZadano[k][1], Float:y = gKapijaZadano[k][2], Float:z = gKapijaZadano[k][3];
        res = DB_ExecuteQuery(gDB, "SELECT org FROM gates WHERE model = %d AND abs(x - %f) < 0.5 AND abs(y - %f) < 0.5 AND abs(z - %f) < 0.5 AND org != 0 ORDER BY id DESC LIMIT 1", model, x, y, z);
        if (DB_GetRowCount(res)) org = DB_GetFieldInt(res, 0);
        DB_FreeResultSet(res);
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM gates WHERE model = %d AND abs(x - %f) < 0.5 AND abs(y - %f) < 0.5 AND abs(z - %f) < 0.5", model, x, y, z));
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO gates (org, model, x, y, z, tip, vrijednost) VALUES (%d, %d, %f, %f, %f, %d, %f)", org, model, x, y, z, floatround(gKapijaZadano[k][4]), gKapijaZadano[k][5]));
    }
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO gate_defaults (version) VALUES (15)"));
}

InitKapije()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS gates (id INTEGER PRIMARY KEY AUTOINCREMENT, org INTEGER NOT NULL, model INTEGER NOT NULL, x REAL NOT NULL, y REAL NOT NULL, z REAL NOT NULL, tip INTEGER NOT NULL, vrijednost REAL NOT NULL)"));
    KapijeZadane();
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id, org, model, x, y, z, tip, vrijednost FROM gates ORDER BY id LIMIT %d", KAPIJA_MAX);
    if (DB_GetRowCount(res)) do
    {
        new k = gKapijaBroj, o = ObjektBlizu(DB_GetFieldFloat(res, 3), DB_GetFieldFloat(res, 4), DB_GetFieldFloat(res, 5), 0.5, DB_GetFieldInt(res, 2));
        if (!o) continue;
        gKapija[k][kpDb] = DB_GetFieldInt(res, 0);
        gKapija[k][kpOrg] = DB_GetFieldInt(res, 1);
        gKapija[k][kpModel] = DB_GetFieldInt(res, 2);
        gKapija[k][kpTip] = DB_GetFieldInt(res, 6);
        gKapija[k][kpVrijednost] = DB_GetFieldFloat(res, 7);
        KapijaPostavi(k, o);
        gKapijaBroj++;
    }
    while (gKapijaBroj < KAPIJA_MAX && DB_SelectNextRow(res));
    DB_FreeResultSet(res);
}

static KapijaPostavi(k, o)
{
    Objekt_PostaviDomet(o, KAPIJA_VIDLJIVO);
    Objekt_PostaviPrioritet(o, 1);
    gKapija[k][kpObjekt] = o;
    gKapija[k][kpOtvorena] = false;
    Objekt_Poz(o, gKapija[k][kpX], gKapija[k][kpY], gKapija[k][kpZ]);
    Objekt_Rot(o, gKapija[k][kpRx], gKapija[k][kpRy], gKapija[k][kpRz]);
}

static bool:KapijaVrata(k)
{
    return gKapija[k][kpTip] == KT_VRATA || gKapija[k][kpTip] == KT_VRATA_KLIZI;
}

static bool:KapijaDostupna(k, playerid)
{
    new org = gKapija[k][kpOrg];
    if (org < 0 ? GetOrgTip(gOrg[playerid]) != -org : org != gOrg[playerid]) return false;
    return IsPlayerInRangeOfPoint(playerid, KapijaVrata(k) ? VRATA_DOMET : KAPIJA_DOMET, gKapija[k][kpX], gKapija[k][kpY], gKapija[k][kpZ]);
}

static KapijaPomakni(k, bool:otvori)
{
    new Float:x = gKapija[k][kpX], Float:y = gKapija[k][kpY], Float:z = gKapija[k][kpZ], Float:rx = gKapija[k][kpRx], Float:ry = gKapija[k][kpRy], Float:rz = gKapija[k][kpRz], Float:v = gKapija[k][kpVrijednost];
    gKapija[k][kpOtvorena] = otvori;
    if (otvori) switch (gKapija[k][kpTip])
    {
        case KT_KLIZI, KT_VRATA_KLIZI:
        {
            x += floatcos(rz, degrees) * v;
            y += floatsin(rz, degrees) * v;
        }
        case KT_RAMPA: ry += v;
        case KT_RAMPA_X: rx += v;
        case KT_OKRET: rz += v;
        case KT_DIZI: z += v;
        case KT_KLIZI_Y:
        {
            x -= floatsin(rz, degrees) * v;
            y += floatcos(rz, degrees) * v;
        }
    }
    ObjektPomakni(gKapija[k][kpObjekt], x, y, z, rx, ry, rz, KapijaVrata(k) ? VRATA_SEKUNDI : KAPIJA_SEKUNDI);
}

static VrataOtvori(k, Float:px, Float:py)
{
    new Float:rz = gKapija[k][kpRz], Float:dx = floatcos(rz, degrees), Float:dy = floatsin(rz, degrees), Float:h = gKapija[k][kpVrijednost];
    new Float:sx = gKapija[k][kpX] + dx * h, Float:sy = gKapija[k][kpY] + dy * h;
    new Float:kut = (px - sx) * -dy + (py - sy) * dx > 0.0 ? -90.0 : 90.0, Float:c = floatcos(kut, degrees), Float:sn = floatsin(kut, degrees);
    gKapija[k][kpOtvorena] = true;
    ObjektPomakni(gKapija[k][kpObjekt], sx - (dx * c - dy * sn) * h, sy - (dx * sn + dy * c) * h, gKapija[k][kpZ], gKapija[k][kpRx], gKapija[k][kpRy], rz + kut, VRATA_SEKUNDI);
}

KapijaNaMjestu(Float:x, Float:y, Float:z)
{
    for (new k = 0; k < gKapijaBroj; k++) if (VectorSize(x - gKapija[k][kpX], y - gKapija[k][kpY], z - gKapija[k][kpZ]) < 0.5) return k;
    return -1;
}

KapijaOtvori(k, bool:otvori)
{
    if (k != -1 && gKapija[k][kpOtvorena] != otvori) KapijaPomakni(k, otvori);
}

KapijeOtvoriBlizu(Float:x, Float:y, Float:z, Float:r)
{
    for (new k = 0; k < gKapijaBroj; k++)
    {
        if (gKapija[k][kpTip] != KT_VRATA || gKapija[k][kpOtvorena] || VectorSize(x - gKapija[k][kpX], y - gKapija[k][kpY], z - gKapija[k][kpZ]) > r) continue;
        VrataOtvori(k, x, y);
        SetTimerEx("KapijaZatvori", VRATA_NPC_MS, false, "ii", k, ++gKapija[k][kpToken]);
    }
}

forward KapijaZatvori(k, token);
public KapijaZatvori(k, token)
{
    if (token == gKapija[k][kpToken] && gKapija[k][kpOtvorena]) KapijaPomakni(k, false);
}

KapijaKey(playerid, KEY:newkeys, KEY:oldkeys)
{
    if (!gUlogiran[playerid] || !gOrg[playerid]) return 0;
    new PLAYER_STATE:st = GetPlayerState(playerid), KEY:tipka = st == PLAYER_STATE_ONFOOT ? KEY_WALK : KEY_FIRE;
    if ((st != PLAYER_STATE_ONFOOT && st != PLAYER_STATE_DRIVER) || !(newkeys & tipka) || (oldkeys & tipka)) return 0;
    for (new k = 0; k < gKapijaBroj; k++)
    {
        if (!KapijaDostupna(k, playerid)) continue;
        if (gKapija[k][kpTip] == KT_VRATA && !gKapija[k][kpOtvorena])
        {
            new Float:px, Float:py, Float:pz;
            GetPlayerPos(playerid, px, py, pz);
            VrataOtvori(k, px, py);
            return 1;
        }
        if (KapijaVrata(k))
        {
            KapijaPomakni(k, !gKapija[k][kpOtvorena]);
            return 1;
        }
        new bool:otvori = !gKapija[k][kpOtvorena];
        for (new j = k; j < gKapijaBroj; j++)
        {
            if (j != k && (KapijaVrata(j) || gKapija[j][kpOtvorena] == otvori || !KapijaDostupna(j, playerid))) continue;
            KapijaPomakni(j, otvori);
            if (otvori) SetTimerEx("KapijaZatvori", KAPIJA_OTVORENA_MS, false, "ii", j, ++gKapija[j][kpToken]);
        }
        return 1;
    }
    return 0;
}

static gKapijaSavjet[MAX_PLAYERS] = { -1, ... };

KapijaSavjet(playerid)
{
    new naj = -1;
    if (gOrg[playerid])
        for (new k = 0; k < gKapijaBroj && naj == -1; k++)
            if (KapijaDostupna(k, playerid)) naj = k;
    if (naj != -1 && naj != gKapijaSavjet[playerid]) Savjet(playerid, KapijaVrata(naj) ? T(playerid, "~y~ALT~w~ - vrata") : T(playerid, "~y~ALT~w~ - kapija"), 4000);
    gKapijaSavjet[playerid] = naj;
}

KapijeTick()
{
    for (new k = 0; k < gKapijaBroj; k++)
    {
        if (gKapija[k][kpOrg] != -ORG_VATROGASCI || (gKapija[k][kpTip] != KT_RAMPA && gKapija[k][kpTip] != KT_RAMPA_X)) continue;
        if (!SluzbaVoziloBlizu(gKapija[k][kpX], gKapija[k][kpY], gKapija[k][kpZ], 16.0)) continue;
        if (!gKapija[k][kpOtvorena]) KapijaPomakni(k, true);
        SetTimerEx("KapijaZatvori", KAPIJA_OTVORENA_MS, false, "ii", k, ++gKapija[k][kpToken]);
    }
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gUlogiran[i]) KapijaSavjet(i);
}

CMD:kapija(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    new idx = 0, p1[12], p2[12], p3[16];
    if (!SljedeciParam(params, idx, p1) || !SljedeciParam(params, idx, p2) || !SljedeciParam(params, idx, p3) || !ProvjeriBroj(p1) || !ProvjeriBroj(p2) || strval(p2) < KT_KLIZI || strval(p2) > KT_VRATA_KLIZI)
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /kapija [id organizacije] [1 klizi, 2 rampa, 3 rampa X, 4 okretna, 5 dize se, 6 klizi uzduz, 7 vrata, 8 klizna vrata] [metara ili stupnjeva]"));
    if (gKapijaBroj >= KAPIJA_MAX) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Dosegnut je maksimalan broj kapija."));
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    new o = ObjektBlizu(x - floatsin(a, degrees) * 2.0, y + floatcos(a, degrees) * 2.0, z, 6.0);
    if (!o) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ispred vas nema objekta."));
    new k = gKapijaBroj++;
    gKapija[k][kpOrg] = strval(p1);
    gKapija[k][kpModel] = Objekt_Model(o);
    gKapija[k][kpTip] = strval(p2);
    gKapija[k][kpVrijednost] = floatstr(p3);
    KapijaPostavi(k, o);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT INTO gates (org, model, x, y, z, tip, vrijednost) VALUES (%d, %d, %f, %f, %f, %d, %f)", gKapija[k][kpOrg], gKapija[k][kpModel], gKapija[k][kpX], gKapija[k][kpY], gKapija[k][kpZ], gKapija[k][kpTip], gKapija[k][kpVrijednost]));
    gKapija[k][kpDb] = ZadnjiId();
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Kapija postavljena: objekt %d, organizacija %d."), gKapija[k][kpModel], gKapija[k][kpOrg]);
}

CMD:kapijaorg(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    new idx = 0, p1[12];
    if (!SljedeciParam(params, idx, p1) || !ProvjeriBroj(p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /kapijaorg [id organizacije]"));
    for (new k = 0; k < gKapijaBroj; k++)
    {
        if (!IsPlayerInRangeOfPoint(playerid, KAPIJA_DOMET, gKapija[k][kpX], gKapija[k][kpY], gKapija[k][kpZ])) continue;
        gKapija[k][kpOrg] = strval(p1);
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE gates SET org = %d WHERE id = %d", gKapija[k][kpOrg], gKapija[k][kpDb]));
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Kapija postavljena: objekt %d, organizacija %d."), gKapija[k][kpModel], gKapija[k][kpOrg]);
    }
    return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nema kapije u blizini."));
}

CMD:kapijabrisi(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_ORG)) return 1;
    for (new k = 0; k < gKapijaBroj; k++)
    {
        if (!IsPlayerInRangeOfPoint(playerid, KAPIJA_DOMET, gKapija[k][kpX], gKapija[k][kpY], gKapija[k][kpZ])) continue;
        if (gKapija[k][kpOtvorena]) KapijaPomakni(k, false);
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM gates WHERE id = %d", gKapija[k][kpDb]));
        gKapija[k] = gKapija[--gKapijaBroj];
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Kapija uklonjena."));
    }
    return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nema kapije u blizini."));
}
