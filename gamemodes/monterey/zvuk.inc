#define ZVUK_STREAM_URL     "http://188.34.198.119:8100/s/"
#define ZVUK_LOGO_MS        1500

static gZvukLogoToken[MAX_PLAYERS];

InitZvuk()
{
    Zvuk_Adresa(ZVUK_STREAM_URL);
}

ZvukConnect(playerid)
{
    if (IsPlayerNPC(playerid)) return;
    SetTimerEx("ZvukLogoKasnije", ZVUK_LOGO_MS, false, "ii", playerid, ++gZvukLogoToken[playerid]);
}

ZvukDisconnect(playerid)
{
    gZvukLogoToken[playerid]++;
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
