public OnLikStigao(lik)
{
    if (PlaninaStigao(lik)) return 1;
    if (FirmaStigao(lik)) return 1;
    if (RestoranStigao(lik)) return 1;
    if (SkladisteStigao(lik)) return 1;
    if (PrijevozStigao(lik)) return 1;
    if (KupacStigao(lik)) return 1;
    if (SlucajNpcStigao(lik)) return 1;
    if (KurvaPomak(lik)) return 1;
    if (TaksiLikStigao(lik)) return 1;
    if (BankaLikStigao(lik)) return 1;
    if (HeliStigao(lik)) return 1;
    if (PreletStigao(lik)) return 1;
    return 1;
}

public OnLikPogoden(lik, playerid, Float:steta, oruzje, dio)
{
    if (!gUlogiran[playerid] || IsShootingBlocked(playerid)) return 0;
    new r = KupacPogoden(lik, playerid, steta, WEAPON:oruzje);
    if (r != -1) return r;
    r = DilerPogodak(playerid, lik);
    if (r != -1) return r;
    return CivilPogoden(lik, playerid);
}

public OnLikPogodio(lik, playerid, Float:steta, oruzje, dio)
{
    StetaOdLika(playerid, WEAPON:oruzje, dio);
    return 1;
}

public OnLikSmiren(lik)
{
    KupacSmiren(lik);
    return 1;
}

forward OnNpcPrijava(playerid, vrsta, Float:x, Float:y, Float:z);
public OnNpcPrijava(playerid, vrsta, Float:x, Float:y, Float:z)
{
    static const opis[][] = { "", "Dojava: gradjanin prijavljuje pucnjavu, %s.", "Dojava: gradjanin prijavljuje da je vozilo udarilo pjesaka, %s.", "Dojava: gradjanin prijavljuje ubojstvo, %s." };
    #pragma unused z
    if (vrsta < 1 || vrsta >= sizeof opis || !IsPlayerConnected(playerid) || PolicajacNaDuznosti(playerid)) return 1;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || IsPlayerNPC(i) || !PolicajacNaDuznosti(i)) continue;
        SendClientMessage(i, COLOR_ERROR, T(i, opis[vrsta]), CestaZona(x, y));
    }
    return 1;
}

public OnLikRanjen(lik, napadac)
{
    #pragma unused napadac
    if (!KupacRanjen(lik)) CivilRanjen(lik);
    return 1;
}

public OnLikSnimkaKraj(lik)
{
    if (!HeliSnimkaKraj(lik) && !AvionPlaybackEnd(lik)) VlakPlaybackEnd(lik);
    return 1;
}

public OnLikPutnik(lik, playerid)
{
    #pragma unused playerid
    return TaksiJeLik(lik);
}

public OnLikIzbacen(lik, playerid)
{
    return 0;
}

public OnLikUmro(lik, ubojica, oruzje)
{
    if (KupacSmrt(lik, ubojica)) return 1;
    if (DilerUmro(lik)) return 1;
    CivilUmro(lik, ubojica);
    return 1;
}
