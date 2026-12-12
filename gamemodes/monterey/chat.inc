#define CHAT_RANGE          20.0
#define CHAT_RANGE_SAPTANJE    4.0
#define CHAT_RANGE_VIKANJE     40.0
#define CHAT_FADE_STEPS     4
#define MAX_OPIS            128
#define CHAT_SPLIT          110

#define COLOR_CHAT          0xFFFFFFFF
#define COLOR_ME            0xC2A2DAFF

enum { CHAT_GOVOR, CHAT_SAPTANJE, CHAT_VIKANJE, CHAT_ME, CHAT_DO, CHAT_TRY_DA, CHAT_TRY_NE, CHAT_OOC, CHAT_ORG, CHAT_RADIO, CHAT_ADMIN, CHAT_TIKET }

GetRPIme(playerid)
{
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof name);
    for (new i = 0; name[i]; i++) if (name[i] == '_') name[i] = ' ';
    return name;
}

#define IKONA_MAX           88
#define IKONA_PAUZA_MS      1000

static Float:gIkona[IKONA_MAX][3], gIkonaTip[IKONA_MAX], bool:gIkonaGlobalno[MAX_PLAYERS], gIkonaUpdate[MAX_PLAYERS];

static IkonaPostavi(playerid, k)
{
    if (gIkonaTip[k]) SetPlayerMapIcon(playerid, k, gIkona[k][0], gIkona[k][1], gIkona[k][2], gIkonaTip[k], 0, gIkonaGlobalno[playerid] ? MAPICON_GLOBAL : MAPICON_LOCAL);
    else RemovePlayerMapIcon(playerid, k);
}

static IkonaSvima(k)
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (IsPlayerConnected(i) && !IsPlayerNPC(i)) IkonaPostavi(i, k);
}

MapaIkona(Float:x, Float:y, Float:z, tip)
{
    for (new k = 0; k < IKONA_MAX; k++)
    {
        if (gIkonaTip[k]) continue;
        gIkona[k][0] = x;
        gIkona[k][1] = y;
        gIkona[k][2] = z;
        gIkonaTip[k] = tip;
        IkonaSvima(k);
        return k + 1;
    }
    return 0;
}

MapaIkonaMakni(id)
{
    if (id < 1 || id > IKONA_MAX) return;
    gIkonaTip[id - 1] = 0;
    IkonaSvima(id - 1);
}

IkoneIgracu(playerid)
{
    gIkonaGlobalno[playerid] = false;
    gIkonaUpdate[playerid] = GetTickCount();
    for (new k = 0; k < IKONA_MAX; k++) if (gIkonaTip[k]) IkonaPostavi(playerid, k);
}

IkoneUpdate(playerid)
{
    gIkonaUpdate[playerid] = GetTickCount();
    if (!gIkonaGlobalno[playerid]) return;
    gIkonaGlobalno[playerid] = false;
    for (new k = 0; k < IKONA_MAX; k++) if (gIkonaTip[k]) IkonaPostavi(playerid, k);
}

IkoneTick()
{
    new sad = GetTickCount();
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || IsPlayerNPC(i) || gIkonaGlobalno[i] || sad - gIkonaUpdate[i] < IKONA_PAUZA_MS) continue;
        gIkonaGlobalno[i] = true;
        for (new k = 0; k < IKONA_MAX; k++) if (gIkonaTip[k]) IkonaPostavi(i, k);
    }
}

TdCisti(tekst[])
{
    for (new i = 0; tekst[i]; i++) if (tekst[i] == '~') tekst[i] = '-';
}

IgracRacuna(racun)
{
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (gUlogiran[i] && gAccountId[i] == racun) return i;
    return INVALID_PLAYER_ID;
}

RemoveBoje(text[])
{
    for (new i = 0; text[i]; i++) if (text[i] == '{' || text[i] == '}') text[i] = '|';
}

ZatamniBoju(color, step)
{
    new pct = 100 - step * 5;
    new r = ((color >>> 24) & 0xFF) * pct / 100;
    new g = ((color >>> 16) & 0xFF) * pct / 100;
    new b = ((color >>> 8) & 0xFF) * pct / 100;
    return (r << 24) | (g << 16) | (b << 8) | (color & 0xFF);
}

Govor(p, const tekst[], const a[] = "", const b[] = "")
{
    PosaljiBlizu(p, CHAT_RANGE, COLOR_CHAT, tekst, a, b, 1);
}

BrojSpecifikatora(const fmt[])
{
    new n = 0;
    for (new i = 0; fmt[i]; i++)
    {
        if (fmt[i] != '%') continue;
        if (fmt[i + 1] == '%') i++;
        else n++;
    }
    return n;
}

PosaljiBlizu(playerid, Float:range, color, const msg[], const a[] = "", const b[] = "", prevedi = 0, const treci[] = "", const cetvrti[] = "")
{
    new Float:x, Float:y, Float:z, vw = GetPlayerVirtualWorld(playerid), interior = GetPlayerInterior(playerid), tekst[160], n = BrojSpecifikatora(msg);
    GetPlayerPos(playerid, x, y, z);
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || !gUlogiran[i]) continue;
        if (GetPlayerVirtualWorld(i) != vw || GetPlayerInterior(i) != interior) continue;
        new Float:d = GetPlayerDistanceFromPoint(i, x, y, z);
        if (d > range || !ChatPrima(i)) continue;
        if (!prevedi) strcopy(tekst, msg);
        else switch (n)
        {
            case 0: strcopy(tekst, T(i, msg));
            case 1: format(tekst, sizeof tekst, T(i, msg), a);
            case 2: format(tekst, sizeof tekst, T(i, msg), a, prevedi == 2 ? T(i, b) : b);
            case 3: format(tekst, sizeof tekst, T(i, msg), a, prevedi == 2 ? T(i, b) : b, treci);
            default: format(tekst, sizeof tekst, T(i, msg), a, prevedi == 2 ? T(i, b) : b, treci, cetvrti);
        }
        SendLong(i, ZatamniBoju(color, floatround(d / range * CHAT_FADE_STEPS, floatround_floor)), tekst);
    }
}

SendLong(playerid, color, const tekst[])
{
    if (strlen(tekst) <= CHAT_SPLIT)
    {
        ChatPoruka(playerid, color, tekst);
        return;
    }
    new part[CHAT_SPLIT + 16], boja[9];
    strmid(part, tekst, 0, CHAT_SPLIT);
    for (new p = CHAT_SPLIT - 8; p >= 0; p--)
    {
        if (part[p] != '{' || part[p + 7] != '}') continue;
        strmid(boja, part, p, p + 8);
        break;
    }
    strcat(part, " ...");
    ChatPoruka(playerid, color, part);
    format(part, sizeof part, "%s... %s", boja, tekst[CHAT_SPLIT]);
    ChatPoruka(playerid, color, part);
}

public OnPlayerText(playerid, text[])
{
    AfkAktivan(playerid);
    if (!gUlogiran[playerid]) return 0;
    if (KaznaBlokira(playerid)) return 0;
    RemoveBoje(text);
    new i = 0;
    while (text[i] == ' ') i++;
    if (!text[i]) return 0;
    if (PcText(playerid, text) || MdtText(playerid, text) || PosaoIgraChat(playerid, text) || UtrkaChat(playerid, text) || MobitelText(playerid, text) || UpitChat(playerid, text) || PrijevozKonvojTekst(playerid, text)) return 0;
    SendChat(playerid, text, CHAT_GOVOR);
    return 0;
}

CMD:w(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /w [poruka]"));
    RemoveBoje(params);
    SendChat(playerid, params, CHAT_SAPTANJE);
    return 1;
}

CMD:s(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /s [poruka]"));
    RemoveBoje(params);
    SendChat(playerid, params, CHAT_VIKANJE);
    return 1;
}

CMD:shout(playerid, params[]) return cmd_s(playerid, params);

CMD:ooc(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /ooc [poruka]"));
    RemoveBoje(params);
    SendChat(playerid, params, CHAT_OOC);
    return 1;
}

static BezPrijevoda(playerid, params[], const upute[], vrsta)
{
    if (!gUlogiran[playerid]) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, upute));
    RemoveBoje(params);
    ShowChat(playerid, params, vrsta);
    return 1;
}

CMD:t(playerid, params[]) return BezPrijevoda(playerid, params, "Koristenje: /t [poruka]", CHAT_GOVOR);
CMD:wt(playerid, params[]) return BezPrijevoda(playerid, params, "Koristenje: /wt [poruka]", CHAT_SAPTANJE);
CMD:st(playerid, params[]) return BezPrijevoda(playerid, params, "Koristenje: /st [poruka]", CHAT_VIKANJE);

CMD:me(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /me [radnja]"));
    RemoveBoje(params);
    SendChat(playerid, params, CHAT_ME);
    return 1;
}

CMD:try(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (!params[0]) return ObavijestInfo(playerid, T(playerid, "Pomoc"), T(playerid, "Koristenje: /try [radnja]"));
    RemoveBoje(params);
    SendChat(playerid, params, random(2) ? CHAT_TRY_DA : CHAT_TRY_NE);
    return 1;
}

CMD:do(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /do [opis situacije]"));
    RemoveBoje(params);
    SendChat(playerid, params, CHAT_DO);
    return 1;
}

CMD:setme(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /setme [opis vaseg lika, do %d znakova]"), MAX_OPIS);
    if (strlen(params) > MAX_OPIS) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Opis moze imati najvise %d znakova."), MAX_OPIS);
    RemoveBoje(params);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET opis = '%q' WHERE id = %d", params, gAccountId[playerid]));
    SendClientMessage(playerid, COLOR_ME, T(playerid, "Opis spremljen: %s"), params);
    return 1;
}

CMD:showme(playerid, params[])
{
    if (!gUlogiran[playerid]) return 1;
    new target = playerid;
    if (params[0])
    {
        new idx = 0, p1[32];
        SljedeciParam(params, idx, p1);
        target = FindPlayer(p1);
        if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
        new Float:x, Float:y, Float:z;
        GetPlayerPos(target, x, y, z);
        if (GetPlayerDistanceFromPoint(playerid, x, y, z) > CHAT_RANGE || GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(target))
            return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije u vasoj blizini."));
    }

    new opis[MAX_OPIS + 1];
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT opis FROM accounts WHERE id = %d", gAccountId[target]);
    if (DB_GetRowCount(res)) DB_GetFieldString(res, 0, opis, sizeof opis);
    DB_FreeResultSet(res);

    if (!opis[0])
    {
        if (target == playerid) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Nemate opis. Postavite ga s /setme [opis]."));
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "%s nema postavljen opis."), GetRPIme(target));
    }
    SendClientMessage(playerid, COLOR_ME, T(playerid, "* Opis (%s): %s"), GetRPIme(target), opis);
    return 1;
}

#define BROJ_JEZIKA          6
#define JEZICI_SERVER       "127.0.0.1:7780/t?f=%s&t=%s"
#define PRIJEVOD_SLOTOVA    128
#define PRIJEVOD_MAX        24

new const gJezikCode[BROJ_JEZIKA][] = { "hr", "en", "ru", "es", "tr", "sr" };
new const gJezikName[BROJ_JEZIKA][] = { "Hrvatski", "English", "Russkiy", "Espanol", "Turkce", "Srpski" };
new const gJezikRedom[BROJ_JEZIKA] = { 0, 5, 1, 2, 3, 4 };

new gJezik[MAX_PLAYERS];
new gConnSerial[MAX_PLAYERS];
new gChatMaska = -1;
new bool:gChatSkupi;
new gChatTrebaju;
new gPrijevodTekst[PRIJEVOD_SLOTOVA][144];
new gPrijevodIgrac[PRIJEVOD_SLOTOVA];
new gPrijevodSerijal[PRIJEVOD_SLOTOVA];
new gPrijevodVrsta[PRIJEVOD_SLOTOVA];
new gPrijevodDodatak[PRIJEVOD_SLOTOVA];
new gPrijevodRbr[PRIJEVOD_SLOTOVA];
new gPrijevodCeka[PRIJEVOD_SLOTOVA];
new gPrijevodSlot;
new gPrijevodBrojac;
new gPrijevodUToku;

JezikMjesto(jezik)
{
    for (new k = 0; k < BROJ_JEZIKA; k++) if (gJezikRedom[k] == jezik) return k;
    return 0;
}

JezikGrupa(jezik) return (jezik == 0 || jezik == 5) ? 0x21 : 1 << jezik;

ChatPrima(i)
{
    if (gChatSkupi)
    {
        gChatTrebaju |= 1 << gJezik[i];
        return 0;
    }
    return (gChatMaska >>> gJezik[i]) & 1;
}

JezikConnect(playerid)
{
    gConnSerial[playerid]++;
    gJezik[playerid] = 0;
    OznakeIgrac(playerid);
}

bool:UcitajJezik(playerid)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT jezik FROM accounts WHERE id = %d", gAccountId[playerid]);
    new lang = DB_GetRowCount(res) ? DB_GetFieldInt(res, 0) : -1;
    DB_FreeResultSet(res);
    if (lang < 0 || lang >= BROJ_JEZIKA) return false;
    gJezik[playerid] = lang;
    OznakeIgrac(playerid);
    return true;
}

static SpremiJezik(playerid)
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET jezik = %d WHERE id = %d", gJezik[playerid], gAccountId[playerid]));
}

PokaziJezike(playerid)
{
    new list[160], len = 0;
    for (new k = 0; k < BROJ_JEZIKA; k++) DodajStupac(list, len, gJezikName[gJezikRedom[k]]);
    return PrikaziDialog(playerid, DLG_JEZIK, DIALOG_STYLE_LIST, T(playerid, "Vas materinji jezik"), list, T(playerid, "Odaberi"), T(playerid, "Izlaz"));
}

DLG:jezik(playerid, response, listitem)
{
    if (!response || listitem < 0 || listitem >= BROJ_JEZIKA) return KickTimer(playerid);
    gJezik[playerid] = gJezikRedom[listitem];
    OznakeIgrac(playerid);
    SpremiJezik(playerid);
    return ZavrsiLogin(playerid);
}

JezikPromijeni(playerid, jezik)
{
    if (jezik < 0 || jezik >= BROJ_JEZIKA || jezik == gJezik[playerid]) return;
    gJezik[playerid] = jezik;
    OznakeIgrac(playerid);
    SpremiJezik(playerid);
    SendClientMessage(playerid, COLOR_ME, T(playerid, "Jezik je promijenjen: %s."), gJezikName[jezik]);
}

static ChatDostavi(playerid, const text[], vrsta, dodatak)
{
    new msg[176];
    switch (vrsta)
    {
        case CHAT_ME:
        {
            format(msg, sizeof msg, "* %s %s", GetRPIme(playerid), text);
            PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, msg);
        }
        case CHAT_DO:
        {
            format(msg, sizeof msg, "* %s (( %s ))", text, GetRPIme(playerid));
            PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, msg);
        }
        case CHAT_TRY_DA, CHAT_TRY_NE:
        {
            format(msg, sizeof msg, vrsta == CHAT_TRY_DA ? ("[TRY] %s pokusava %s i uspijeva.") : ("[TRY] %s pokusava %s, ali ne uspijeva."), GetRPIme(playerid), text);
            PosaljiBlizu(playerid, CHAT_RANGE, COLOR_ME, msg);
        }
        case CHAT_OOC:
        {
            format(msg, sizeof msg, "(( OOC %s: %s ))", GetRPIme(playerid), text);
            PosaljiBlizu(playerid, CHAT_RANGE, COLOR_INFO, msg);
        }
        case CHAT_ORG: OrgChatDostavi(playerid, text);
        case CHAT_RADIO: OrgRadioDostavi(playerid, text);
        case CHAT_ADMIN: AdminChatDostavi(playerid, text);
        case CHAT_TIKET: TiketObavijestSvima(dodatak, text);
        default: ShowChat(playerid, text, vrsta);
    }
}

SendChat(playerid, const text[], vrsta, dodatak = 0)
{
    gChatSkupi = true;
    gChatTrebaju = 0;
    ChatDostavi(playerid, text, vrsta, dodatak);
    gChatSkupi = false;
    new treba = gChatTrebaju & ~JezikGrupa(gJezik[playerid]);
    if (treba)
    {
        new s = gPrijevodSlot, url[64];
        gPrijevodSlot = (s + 1) % PRIJEVOD_SLOTOVA;
        strcopy(gPrijevodTekst[s], text);
        gPrijevodIgrac[s] = playerid;
        gPrijevodSerijal[s] = gConnSerial[playerid];
        gPrijevodVrsta[s] = vrsta;
        gPrijevodDodatak[s] = dodatak;
        gPrijevodRbr[s] = gPrijevodBrojac = (gPrijevodBrojac + 1) & 0xFFFFF;
        for (new j = 0; j < BROJ_JEZIKA; j++)
        {
            if (!(treba & (1 << j))) continue;
            format(url, sizeof url, JEZICI_SERVER, gJezikCode[gJezik[playerid]], gJezikCode[j]);
            if (gPrijevodUToku < PRIJEVOD_MAX && HTTP((gPrijevodRbr[s] << 10) | (j << 7) | s, HTTP_POST, url, text, "Prijevod")) gPrijevodUToku++;
            else treba &= ~(1 << j);
        }
        gPrijevodCeka[s] = treba;
    }
    gChatMaska = ~treba;
    ChatDostavi(playerid, text, vrsta, dodatak);
    gChatMaska = -1;
}

AktorKaze(playerid, aktor, const ime[], const tekst[])
{
    ApplyActorAnimation(aktor, "PED", "IDLE_chat", 4.1, false, false, false, false, 2500);
    SendClientMessage(playerid, COLOR_CHAT, T(playerid, "%s kaze: %s"), T(playerid, ime), T(playerid, tekst));
}

static PosaljiVozilu(playerid, v, bool:unutra, Float:range, color, const msg[], const a[], const b[] = "")
{
    new Float:x, Float:y, Float:z, vw = GetPlayerVirtualWorld(playerid), tekst[160];
    GetPlayerPos(playerid, x, y, z);
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!gUlogiran[i] || GetPlayerVirtualWorld(i) != vw || (GetPlayerVehicleID(i) == v) != unutra) continue;
        if (!unutra && !IsPlayerInRangeOfPoint(i, range, x, y, z)) continue;
        if (!ChatPrima(i)) continue;
        format(tekst, sizeof tekst, T(i, msg), a, b);
        SendLong(i, color, tekst);
    }
}

static bool:VoziloZatvoreno(v)
{
    if (OtvorenoVozilo(GetVehicleModel(v))) return false;
    new p[4];
    GetVehicleParamsCarWindows(v, p[0], p[1], p[2], p[3]);
    return p[0] != 0 && p[1] != 0 && p[2] != 0 && p[3] != 0;
}

ShowChat(playerid, const text[], vrsta)
{
    new bool:mobitel = MobitelURazgovoru(playerid) != 0, v = GetPlayerVehicleID(playerid);
    if (v && vrsta != CHAT_VIKANJE && !OtvorenoVozilo(GetVehicleModel(v)) && (VoziloZatvoreno(v) || vrsta == CHAT_SAPTANJE))
    {
        if (vrsta == CHAT_SAPTANJE)
        {
            PosaljiVozilu(playerid, v, true, 0.0, COLOR_CHAT, mobitel ? ("%s sapuce (telefon): %s") : ("%s sapuce: %s"), GetRPIme(playerid), text);
            if (!VoziloZatvoreno(v)) PosaljiVozilu(playerid, v, false, CHAT_RANGE_SAPTANJE * 2.0, COLOR_ME, "* %s nesto sapuce u vozilu.", GetRPIme(playerid));
        }
        else PosaljiVozilu(playerid, v, true, 0.0, COLOR_CHAT, mobitel ? ("%s kaze (telefon): %s") : ("%s kaze: %s"), GetRPIme(playerid), text);
        MobitelGovor(playerid, text, vrsta);
        return;
    }
    switch (vrsta)
    {
        case CHAT_SAPTANJE: PosaljiBlizu(playerid, CHAT_RANGE_SAPTANJE, COLOR_CHAT, mobitel ? ("%s sapuce (telefon): %s") : ("%s sapuce: %s"), GetRPIme(playerid), text, 1);
        case CHAT_VIKANJE:  PosaljiBlizu(playerid, CHAT_RANGE_VIKANJE, COLOR_CHAT, mobitel ? ("%s vice (telefon): %s!") : ("%s vice: %s!"), GetRPIme(playerid), text, 1);
        default:         PosaljiBlizu(playerid, CHAT_RANGE, COLOR_CHAT, mobitel ? ("%s kaze (telefon): %s") : ("%s kaze: %s"), GetRPIme(playerid), text, 1);
    }
    MobitelGovor(playerid, text, vrsta);
}

forward Prijevod(index, response_code, const data[]);
public Prijevod(index, response_code, const data[])
{
    gPrijevodUToku--;
    new s = index & 0x7F, bit = 1 << ((index >>> 7) & 7), playerid = gPrijevodIgrac[s];
    if ((index >>> 10) != gPrijevodRbr[s] || !(gPrijevodCeka[s] & bit)) return 1;
    gPrijevodCeka[s] &= ~bit;
    if (!IsPlayerConnected(playerid) || !gUlogiran[playerid] || gPrijevodSerijal[s] != gConnSerial[playerid]) return 1;
    new text[144];
    if (response_code == 200 && data[0]) strcopy(text, data);
    else strcopy(text, gPrijevodTekst[s]);
    RemoveBoje(text);
    gChatMaska = bit;
    ChatDostavi(playerid, text, gPrijevodVrsta[s], gPrijevodDodatak[s]);
    gChatMaska = -1;
    return 1;
}

JezikDisconnect(playerid)
{
    if (!gUlogiran[playerid]) return;
    for (new s = 0; s < PRIJEVOD_SLOTOVA; s++)
    {
        if (!gPrijevodCeka[s] || gPrijevodIgrac[s] != playerid || gPrijevodSerijal[s] != gConnSerial[playerid]) continue;
        gChatMaska = gPrijevodCeka[s];
        gPrijevodCeka[s] = 0;
        ChatDostavi(playerid, gPrijevodTekst[s], gPrijevodVrsta[s], gPrijevodDodatak[s]);
    }
    gChatMaska = -1;
}
