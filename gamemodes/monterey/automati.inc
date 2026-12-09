#define AUTOMAT_DOMET       1.5
#define AUTOMAT_CIJENA      3
#define AUTOMAT_HP          5.0
#define AUTOMAT_KORISTI_MS  2500
#define AUTOMAT_PIJE_MS     2500
#define AUTOMAT_LIMENKA     2601

static const Float:gAutomat[][6] = {
    { 955.0, -14.7031, 1175.3594, 18.9531, 0.0, 180.0 },
    { 955.0, -253.7422, 2597.9531, 62.2422, 0.0, 90.0 },
    { 955.0, -253.7422, 2599.7578, 62.2422, 0.0, 90.0 },
    { 955.0, -76.0312, 1227.9922, 19.125, 0.0, 90.0 },
    { 955.0, -862.8281, 1536.6094, 21.9844, 0.0, 180.0 },
    { 955.0, -1455.1172, 2591.6641, 55.2344, 0.0, 180.0 },
    { 955.0, 2271.7266, -76.4609, 25.9609, 0.0, 0.0 },
    { 955.0, 201.0156, -107.6172, 0.8984, 0.0, 270.0 },
    { 955.0, 662.4297, -552.1641, 15.7109, 0.0, 180.0 },
    { 955.0, 1277.8359, 372.5156, 18.9531, 0.0, 64.75 },
    { 955.0, -1350.1172, 492.2891, 10.5859, 0.0, 90.0 },
    { 955.0, -1350.1172, 493.8594, 10.5859, 0.0, 90.0 },
    { 955.0, -2118.9688, -423.6484, 34.7266, 0.0, 255.0 },
    { 955.0, -2118.6172, -422.4141, 34.7266, 0.0, 255.0 },
    { 955.0, -2097.2734, -398.3359, 34.7266, 0.0, 180.0 },
    { 955.0, -2092.0859, -490.0547, 34.7266, 0.0, 0.0 },
    { 955.0, -2063.2734, -490.0547, 34.7266, 0.0, 0.0 },
    { 955.0, -2005.6484, -490.0547, 34.7266, 0.0, 0.0 },
    { 955.0, -2034.4609, -490.0547, 34.7266, 0.0, 0.0 },
    { 955.0, -2068.5625, -398.3359, 34.7266, 0.0, 180.0 },
    { 955.0, -2039.8516, -398.3359, 34.7266, 0.0, 180.0 },
    { 955.0, -2011.1406, -398.3359, 34.7266, 0.0, 180.0 },
    { 955.0, -2229.1875, 286.4141, 34.7031, 0.0, 180.0 },
    { 955.0, -1980.7891, 142.6641, 27.0703, 0.0, 270.0 },
    { 1209.0, -2420.2188, 984.5781, 44.2969, 0.0, 90.0 },
    { 1209.0, -2420.1797, 985.9453, 44.2969, 0.0, 90.0 },
    { 955.0, 2319.9922, 2532.8516, 10.2188, 0.0, 0.0 },
    { 955.0, 1520.1484, 1055.2656, 10.0, 0.0, 270.0 },
    { 955.0, 1659.4609, 1722.8594, 10.2188, 0.0, 0.0 },
    { 955.0, 2647.6953, 1129.6641, 10.2188, 0.0, 0.0 },
    { 955.0, 2503.1406, 1243.6953, 10.2188, 0.0, 180.0 },
    { 955.0, 2845.7266, 1295.0469, 10.7891, 0.0, 0.0 },
    { 955.0, 1398.8438, 2222.6094, 10.4219, 0.0, 180.0 },
    { 955.0, 2085.7734, 2071.3594, 10.4531, 0.0, 90.0 },
    { 955.0, 1634.1094, -2237.5312, 12.8906, 0.0, 0.0 },
    { 955.0, 1729.7891, -1943.0469, 12.9453, 0.0, 0.0 },
    { 955.0, 2060.1172, -1897.6406, 12.9297, 0.0, 0.0 },
    { 955.0, 2480.8594, -1959.2734, 12.9609, 0.0, 180.0 },
    { 955.0, 2325.9766, -1645.1328, 14.2109, 0.0, 0.0 },
    { 955.0, 2352.1797, -1357.1562, 23.7734, 0.0, 90.0 },
    { 955.0, 1928.7344, -1772.4453, 12.9453, 0.0, 90.0 },
    { 955.0, 2153.2344, -1016.1484, 62.2344, 0.0, 128.03 },
    { 955.0, 1154.7266, -1460.8906, 15.1562, 0.0, 270.0 },
    { 1775.0, -19.0391, -57.8359, 1003.6328, 6.0, 180.0 },
    { 1775.0, -36.1484, -57.875, 1003.6328, 6.0, 180.0 },
    { 1775.0, -16.1172, -91.6406, 1003.6328, 18.0, 180.0 },
    { 1775.0, -17.5469, -91.7109, 1003.6328, 18.0, 180.0 },
    { 1775.0, -16.5313, -140.2969, 1003.6328, 16.0, 180.0 },
    { 1775.0, -15.1016, -140.2266, 1003.6328, 16.0, 180.0 },
    { 1775.0, -33.875, -186.7656, 1003.6328, 17.0, 180.0 },
    { 1775.0, -32.4453, -186.6953, 1003.6328, 17.0, 180.0 },
    { 1775.0, -35.7266, -140.2266, 1003.6328, 16.0, 180.0 },
    { 955.0, 1418.472167, -33.664844, 1000.276062, 6.0, 270.0 },
    { 955.0, 1418.472167, -32.214851, 1000.276062, 6.0, 270.0 }
};
static const gAutomatModeli[] = { 955, 956, 1775, 1776, 1209, 1302 };
static gAutomatDo[MAX_PLAYERS];

InitAutomati()
{
    for (new k = 0; k < sizeof gAutomatModeli; k++) Kolizija_Ukloni(gAutomatModeli[k], 0.0, 0.0, 0.0, 6000.0);
    for (new k = 0; k < sizeof gAutomat; k++)
    {
        new model = floatround(gAutomat[k][0]), unutra = floatround(gAutomat[k][4]);
        Kolizija_Dodaj(model, gAutomat[k][1], gAutomat[k][2], gAutomat[k][3], 0.0, 0.0, gAutomat[k][5]);
        new STREAMER_TAG_OBJECT:o = CreateDynamicObject(model, gAutomat[k][1], gAutomat[k][2], gAutomat[k][3], 0.0, 0.0, gAutomat[k][5], -1, unutra);
        if (model == 955) SetDynamicObjectMaterial(o, 0, k % 2 ? 3083 : 12847, k % 2 ? ("billbox") : ("sprunkworks"), k % 2 ? ("Sprunk_postersign1") : ("bigsprunkcan"), 0xFFFFFFFF);
        InterakcijaZona(gAutomat[k][1], gAutomat[k][2], gAutomat[k][3], AUTOMAT_DOMET, -1, unutra);
    }
}

AutomatConnect(playerid)
{
    gAutomatDo[playerid] = 0;
    for (new k = 0; k < sizeof gAutomatModeli; k++) RemoveBuildingForPlayer(playerid, gAutomatModeli[k], 0.0, 0.0, 0.0, 6000.0);
}

bool:AutomatAlt(playerid)
{
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || IsRanjen(playerid) || ImaLisice(playerid)) return false;
    new naj = -1, Float:nd = AUTOMAT_DOMET, unutra = GetPlayerInterior(playerid);
    for (new k = 0; k < sizeof gAutomat; k++)
    {
        if (floatround(gAutomat[k][4]) != unutra) continue;
        new Float:d = GetPlayerDistanceFromPoint(playerid, gAutomat[k][1], gAutomat[k][2], gAutomat[k][3]);
        if (d >= nd) continue;
        nd = d;
        naj = k;
    }
    if (naj == -1) return false;
    if (gAutomatDo[playerid] && GetTickCount() - gAutomatDo[playerid] < 0) return true;
    if (gNovac[playerid] < AUTOMAT_CIJENA)
    {
        new poruka[96];
        format(poruka, sizeof poruka, T(playerid, "Nemate dovoljno novca ($%d)."), AUTOMAT_CIJENA);
        ObavijestGreska(playerid, poruka);
        return true;
    }
    DajNovac(playerid, -AUTOMAT_CIJENA);
    gAutomatDo[playerid] = GetTickCount() + AUTOMAT_KORISTI_MS + AUTOMAT_PIJE_MS;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    SetPlayerFacingAngle(playerid, atan2(x - gAutomat[naj][1], gAutomat[naj][2] - y));
    ApplyAnimation(playerid, "VENDING", "VEND_Use", 4.1, false, false, false, false, 0, SYNC_ALL);
    ZvukTocka(gAutomat[naj][1], gAutomat[naj][2], gAutomat[naj][3], GetPlayerVirtualWorld(playerid), unutra, "sa_drinks", 15.0);
    SetTimerEx("AutomatPije", AUTOMAT_KORISTI_MS, false, "ii", playerid, gAccountId[playerid]);
    return true;
}

forward AutomatPije(playerid, racun);
public AutomatPije(playerid, racun)
{
    if (!IsPlayerConnected(playerid) || gAccountId[playerid] != racun || IsRanjen(playerid)) return;
    new Float:hp;
    GetPlayerHealth(playerid, hp);
    hp += AUTOMAT_HP;
    SetPlayerHealth(playerid, hp > 100.0 ? 100.0 : hp);
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return;
    SetPlayerAttachedObject(playerid, REST_HRANA_SLOT, AUTOMAT_LIMENKA, 5, 0.06, 0.03, -0.02, 0.0, 0.0, 0.0);
    ApplyAnimation(playerid, "VENDING", "VEND_Drink2_P", 4.1, false, false, false, false, 0, SYNC_ALL);
    SetTimerEx("AutomatGotov", AUTOMAT_PIJE_MS, false, "ii", playerid, racun);
}

forward AutomatGotov(playerid, racun);
public AutomatGotov(playerid, racun)
{
    if (IsPlayerConnected(playerid) && gAccountId[playerid] == racun) RemovePlayerAttachedObject(playerid, REST_HRANA_SLOT);
}
