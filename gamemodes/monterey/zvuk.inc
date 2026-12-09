#define ZVUK_STREAM_URL     "http://188.34.198.119:8100/s/%s"
#define ZVUK_CTL            "127.0.0.1:8100/ctl"
#define ZVUK_TICK_MS        200
#define ZVUK_PAKET          1800
#define ZVUK_OSVJEZI_MS     3000

static gZvukToken[MAX_PLAYERS][17], gZvukSpec[MAX_PLAYERS][64], gZvukPoslano[MAX_PLAYERS], bool:gZvukSpawnan[MAX_PLAYERS];
static gZvukRed[ZVUK_PAKET + 160], gZvukRedLen, gZvukInstanca[24], gZvukLogoToken[MAX_PLAYERS];
#define ZVUK_LOGO_MS        1500
#define ZVUK_PING_TIKOVA    25
#define ZVUK_PING_RAZLIKA   20
static gZvukPing[MAX_PLAYERS], gZvukPingTik;

InitZvuk()
{
    ZvukNaredba("Z");
    SetTimer("ZvukTick", ZVUK_TICK_MS, true);
}

ZvukPosalji()
{
    if (!gZvukRedLen) return;
    HTTP(0, HTTP_POST, ZVUK_CTL, gZvukRed, "ZvukOdgovor");
    gZvukRed[0] = EOS;
    gZvukRedLen = 0;
}

static ZvukNaredba(const red[])
{
    new n = strlen(red);
    if (gZvukRedLen + n + 1 > ZVUK_PAKET) ZvukPosalji();
    strcat(gZvukRed, red);
    strcat(gZvukRed, "\n");
    gZvukRedLen += n + 1;
}

forward ZvukOdgovor(index, response_code, const data[]);
public ZvukOdgovor(index, response_code, const data[])
{
    if (response_code != 200 || strcmp(data, "OK ", false, 3)) return;
    if (!gZvukInstanca[0])
    {
        strcat(gZvukInstanca, data[3], sizeof gZvukInstanca);
        return;
    }
    if (!strcmp(data[3], gZvukInstanca)) return;
    gZvukInstanca[0] = EOS;
    strcat(gZvukInstanca, data[3], sizeof gZvukInstanca);
    RadioPosaljiStanice();
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || IsPlayerNPC(i)) continue;
        new bool:spawnan = gZvukSpawnan[i];
        ZvukConnect(i, false);
        if (spawnan) ZvukSpawn(i);
    }
}

forward ZvukTick();
public ZvukTick()
{
    if (++gZvukPingTik >= ZVUK_PING_TIKOVA)
    {
        gZvukPingTik = 0;
        new red[24];
        for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
        {
            if (!IsPlayerConnected(i) || IsPlayerNPC(i)) continue;
            new ping = GetPlayerPing(i);
            if (ping < 0 || (ping > gZvukPing[i] - ZVUK_PING_RAZLIKA && ping < gZvukPing[i] + ZVUK_PING_RAZLIKA)) continue;
            gZvukPing[i] = ping;
            format(red, sizeof red, "P %d %d", i, ping);
            ZvukNaredba(red);
        }
    }
    ZvukPosalji();
}

ZvukStanicaUrl(s, const url[])
{
    new red[300];
    format(red, sizeof red, "U %d %s", s, url);
    ZvukNaredba(red);
}

ZvukConnect(playerid, bool:logo = true)
{
    if (IsPlayerNPC(playerid)) return;
    static const hex[] = "0123456789abcdef";
    for (new i = 0; i < 16; i++) gZvukToken[playerid][i] = hex[random(16)];
    gZvukToken[playerid][16] = EOS;
    gZvukSpec[playerid][0] = EOS;
    gZvukPoslano[playerid] = 0;
    gZvukSpawnan[playerid] = false;
    gZvukPing[playerid] = -1000;
    new red[48], url[96];
    format(red, sizeof red, "R %d %s", playerid, gZvukToken[playerid]);
    ZvukNaredba(red);
    ZvukPosalji();
    format(url, sizeof url, ZVUK_STREAM_URL, gZvukToken[playerid]);
    PlayAudioStreamForPlayer(playerid, url);
    if (logo) SetTimerEx("ZvukLogoKasnije", ZVUK_LOGO_MS, false, "ii", playerid, ++gZvukLogoToken[playerid]);
}

forward ZvukLogoKasnije(playerid, token);
public ZvukLogoKasnije(playerid, token)
{
    if (IsPlayerConnected(playerid) && token == gZvukLogoToken[playerid]) ZvukLogo(playerid);
}

static ZvukLogo(playerid)
{
    static const uzorak[5][] = { "X.....X", "XX...XX", "X.X.X.X", "X..X..X", "X.....X" };
    for (new i = 0; i < 20; i++) ChatPoruka(playerid, 0xFFFFFFFF, " ");
    new red[160];
    for (new r = 0; r < sizeof uzorak; r++)
    {
        red[0] = EOS;
        strcat(red, "    ");
        new upaljeno = -1;
        for (new c = 0; uzorak[r][c]; c++)
        {
            new bool:x = uzorak[r][c] == 'X';
            if (x != (upaljeno == 1))
            {
                strcat(red, x ? ("{1E5AA8}") : ("{1B2430}"));
                upaljeno = x ? 1 : 0;
            }
            strcat(red, "##");
        }
        if (r == 2) strcat(red, "     {1E5AA8}MONTEREY {FFFFFF}ROLEPLAY");
        ChatPoruka(playerid, 0xFFFFFFFF, red);
    }
    ChatPoruka(playerid, 0xFFFFFFFF, " ");
}

ZvukDisconnect(playerid)
{
    gZvukLogoToken[playerid]++;
    if (IsPlayerNPC(playerid)) return;
    new red[16];
    format(red, sizeof red, "X %d", playerid);
    ZvukNaredba(red);
}

ZvukSpawn(playerid)
{
    if (IsPlayerNPC(playerid) || gZvukSpawnan[playerid]) return;
    gZvukSpawnan[playerid] = true;
    new red[16];
    format(red, sizeof red, "L %d", playerid);
    ZvukNaredba(red);
}

ZvukStanice(playerid, const stanice[], const jacine[], n)
{
    if (IsPlayerNPC(playerid)) return;
    new spec[64], dio[16];
    for (new k = 0; k < n; k++)
    {
        if (jacine[k] <= 0) continue;
        format(dio, sizeof dio, "%s%d:%.2f", spec[0] ? (",") : (""), stanice[k], float(jacine[k]) / 20.0);
        strcat(spec, dio);
    }
    if (!spec[0]) strcat(spec, "-");
    new sad = GetTickCount();
    if (!strcmp(spec, gZvukSpec[playerid]) && sad - gZvukPoslano[playerid] < ZVUK_OSVJEZI_MS) return;
    gZvukSpec[playerid][0] = EOS;
    strcat(gZvukSpec[playerid], spec, sizeof gZvukSpec[]);
    gZvukPoslano[playerid] = sad;
    new red[80];
    format(red, sizeof red, "S %d %s", playerid, spec);
    ZvukNaredba(red);
}

ZvukTocka(Float:x, Float:y, Float:z, vw, unutra, const klip[], Float:domet, Float:jacina = 1.0)
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i] || IsPlayerNPC(i) || GetPlayerVirtualWorld(i) != vw || GetPlayerInterior(i) != unutra) continue;
        new Float:d = GetPlayerDistanceFromPoint(i, x, y, z);
        if (d <= domet) ZvukKlip(i, klip, jacina * (1.0 - 0.85 * d / domet));
    }
    ZvukPosalji();
}

ZvukBlizu(playerid, const klip[], Float:domet, Float:jacina = 1.0)
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    ZvukTocka(x, y, z, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), klip, domet, jacina);
}

ZvukIgraTocka(Float:x, Float:y, Float:z, vw, unutra, zvuk, Float:domet)
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i] || IsPlayerNPC(i) || GetPlayerVirtualWorld(i) != vw || GetPlayerInterior(i) != unutra || !IsPlayerInRangeOfPoint(i, domet, x, y, z)) continue;
        PlayerPlaySound(i, zvuk, x, y, z);
    }
}

ZvukIgraBlizu(playerid, zvuk, Float:domet)
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    ZvukIgraTocka(x, y, z, GetPlayerVirtualWorld(playerid), GetPlayerInterior(playerid), zvuk, domet);
}

ZvukKlip(playerid, const ime[], Float:jacina)
{
    if (IsPlayerNPC(playerid) || jacina <= 0.0) return;
    new red[48];
    format(red, sizeof red, "C %d %s %.2f", playerid, ime, jacina > 1.0 ? 1.0 : jacina);
    ZvukNaredba(red);
}
