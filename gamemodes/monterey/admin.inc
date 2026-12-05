#define ADMIN_OZNAKA_SLOTOVA  12
#define ADMIN_OZNAKA_DOMET    40.0
#define ADMIN_OZNAKA_ZARISTE  320.0
#define ADMIN_EKRAN_SIRINA    640.0
#define ADMIN_EKRAN_VISINA    480.0

enum { ADMIN_TD_RANK, ADMIN_TD_PREMIUM, ADMIN_TD_BROJ }

static const gAdminBojaRGBA[MAX_ADMIN_LEVEL + 1] = { 0xFFFFFFFF, 0x41D89CFF, 0xC084FCFF, 0xFFA34FFF, 0xC04468FF, 0xFF314DFF };
static const gAdminBoje[MAX_ADMIN_LEVEL + 1][] = { "FFFFFF", "41D89C", "C084FC", "FFA34F", "C04468", "FF314D" };
static PlayerText:gAdminOznakaTd[MAX_PLAYERS][ADMIN_OZNAKA_SLOTOVA][ADMIN_TD_BROJ];
static gAdminOznakaTarget[MAX_PLAYERS][ADMIN_OZNAKA_SLOTOVA];
static bool:gAdminOznakaPrikazana[MAX_PLAYERS][ADMIN_OZNAKA_SLOTOVA][ADMIN_TD_BROJ];
static bool:gAdminOznakaKoristena[MAX_PLAYERS][ADMIN_OZNAKA_SLOTOVA];
static Float:gAdminOznakaX[MAX_PLAYERS][ADMIN_OZNAKA_SLOTOVA][ADMIN_TD_BROJ], Float:gAdminOznakaY[MAX_PLAYERS][ADMIN_OZNAKA_SLOTOVA][ADMIN_TD_BROJ];
static bool:gAdminOznakaAktivna[MAX_PLAYERS];
static gAdminOznakaSvijet[MAX_PLAYERS], gAdminOznakaInt[MAX_PLAYERS], gAdminOznakaRank[MAX_PLAYERS], bool:gAdminOznakaPremium[MAX_PLAYERS];
static gAdminOznakaLista[MAX_PLAYERS];

InitAdmin()
{

    DB_FreeResultSet(DB_ExecuteQuery(gDB,
        "CREATE TABLE IF NOT EXISTS admin_ranks (\
            level INTEGER PRIMARY KEY,\
            name TEXT NOT NULL\
        )"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB,
        "INSERT OR IGNORE INTO admin_ranks (level, name) VALUES \
            (1, 'Pomocnik'), (2, 'Moderator'), (3, 'Administrator'), (4, 'Glavni Administrator'), (5, 'Vlasnik')"));
    DB_FreeResultSet(DB_ExecuteQuery(gDB,
        "CREATE TABLE IF NOT EXISTS bans (\
            id INTEGER PRIMARY KEY AUTOINCREMENT,\
            name TEXT NOT NULL COLLATE NOCASE,\
            ip TEXT NOT NULL,\
            admin TEXT NOT NULL,\
            reason TEXT NOT NULL,\
            created INTEGER NOT NULL,\
            expires INTEGER NOT NULL\
        )"));
    LoadRankove();
    SetTimer("AdminOznakeTick", 100, true);
}

static AdminOznakaSakrij(viewer, slot, bool:oslobodi)
{
    for (new linija = 0; linija < ADMIN_TD_BROJ; linija++)
    {
        if (gAdminOznakaPrikazana[viewer][slot][linija] && IsPlayerConnected(viewer))
            PlayerTextDrawHide(viewer, gAdminOznakaTd[viewer][slot][linija]);
        gAdminOznakaPrikazana[viewer][slot][linija] = false;
        if (oslobodi) gAdminOznakaX[viewer][slot][linija] = -10000.0;
    }
    if (oslobodi) gAdminOznakaTarget[viewer][slot] = INVALID_PLAYER_ID;
}

AdminOznakaUkloni(playerid)
{
    for (new viewer = 0; viewer < MAX_PLAYERS; viewer++)
        for (new slot = 0; slot < ADMIN_OZNAKA_SLOTOVA; slot++)
            if (gAdminOznakaTarget[viewer][slot] == playerid)
                AdminOznakaSakrij(viewer, slot, true);
}

AdminOznakaDisconnect(playerid)
{
    AdminOznakaUkloni(playerid);
    gAdminOznakaAktivna[playerid] = false;
    for (new slot = 0; slot < ADMIN_OZNAKA_SLOTOVA; slot++)
    {
        for (new linija = 0; linija < ADMIN_TD_BROJ; linija++)
        {
            if (gAdminOznakaTd[playerid][slot][linija] != PlayerText:INVALID_TEXT_DRAW)
                PlayerTextDrawDestroy(playerid, gAdminOznakaTd[playerid][slot][linija]);
            gAdminOznakaTd[playerid][slot][linija] = PlayerText:INVALID_TEXT_DRAW;
            gAdminOznakaPrikazana[playerid][slot][linija] = false;
            gAdminOznakaX[playerid][slot][linija] = -10000.0;
        }
        gAdminOznakaTarget[playerid][slot] = INVALID_PLAYER_ID;
    }
}

static PlayerText:AdminOznakaTekst(viewer, slot, linija)
{
    if (gAdminOznakaTd[viewer][slot][linija] != PlayerText:INVALID_TEXT_DRAW)
        return gAdminOznakaTd[viewer][slot][linija];
    new PlayerText:td = CreatePlayerTextDraw(viewer, 320.0, 224.0, "_");
    if (td == PlayerText:INVALID_TEXT_DRAW)
    {
        printf("[Admin] Nije moguce stvoriti oznaku za prikaz igraca %d.", viewer);
        return td;
    }
    gAdminOznakaTd[viewer][slot][linija] = td;
    PlayerTextDrawFont(viewer, td, TEXT_DRAW_FONT_1);
    PlayerTextDrawLetterSize(viewer, td, 0.18, 0.8);
    PlayerTextDrawAlignment(viewer, td, TEXT_DRAW_ALIGN_CENTER);
    PlayerTextDrawSetOutline(viewer, td, 1);
    PlayerTextDrawSetShadow(viewer, td, 0);
    PlayerTextDrawBackgroundColour(viewer, td, 0x00000000);
    PlayerTextDrawSetProportional(viewer, td, true);
    return td;
}

static AdminOznakaLinija(viewer, slot, linija, bool:vidljiva, Float:x, Float:y)
{
    new PlayerText:td = gAdminOznakaTd[viewer][slot][linija];
    if (!vidljiva)
    {
        if (gAdminOznakaPrikazana[viewer][slot][linija])
        {
            PlayerTextDrawHide(viewer, td);
            gAdminOznakaPrikazana[viewer][slot][linija] = false;
        }
        return;
    }
    if (td == PlayerText:INVALID_TEXT_DRAW) return;
    if (floatabs(gAdminOznakaX[viewer][slot][linija] - x) > 0.4 || floatabs(gAdminOznakaY[viewer][slot][linija] - y) > 0.4)
    {
        PlayerTextDrawSetPos(viewer, td, x, y);
        gAdminOznakaX[viewer][slot][linija] = x;
        gAdminOznakaY[viewer][slot][linija] = y;
    }
    if (!gAdminOznakaPrikazana[viewer][slot][linija])
    {
        PlayerTextDrawShow(viewer, td);
        gAdminOznakaPrikazana[viewer][slot][linija] = true;
    }
}

static AdminOznakaSlot(viewer, target)
{
    for (new slot = 0; slot < ADMIN_OZNAKA_SLOTOVA; slot++)
        if (gAdminOznakaTarget[viewer][slot] == target) return slot;
    for (new slot = 0; slot < ADMIN_OZNAKA_SLOTOVA; slot++)
        if (!gAdminOznakaKoristena[viewer][slot]) return slot;
    return -1;
}

static AdminOznakaPostavi(viewer, slot, target)
{
    AdminOznakaSakrij(viewer, slot, false);
    gAdminOznakaTarget[viewer][slot] = target;
    for (new linija = 0; linija < ADMIN_TD_BROJ; linija++) gAdminOznakaX[viewer][slot][linija] = -10000.0;
    if (gAdmin[target])
    {
        new PlayerText:td = AdminOznakaTekst(viewer, slot, ADMIN_TD_RANK), tekst[64];
        if (td != PlayerText:INVALID_TEXT_DRAW)
        {
            format(tekst, sizeof tekst, "(( %s ))", gRankName[gAdmin[target]]);
            PlayerTextDrawSetString(viewer, td, "%s", tekst);
            PlayerTextDrawColour(viewer, td, gAdminBojaRGBA[gAdmin[target]]);
        }
    }
    if (gPremium[target])
    {
        new PlayerText:td = AdminOznakaTekst(viewer, slot, ADMIN_TD_PREMIUM);
        if (td != PlayerText:INVALID_TEXT_DRAW)
        {
            PlayerTextDrawSetString(viewer, td, "(( PREMIUM ))");
            PlayerTextDrawColour(viewer, td, 0xFFFFFFFF);
        }
    }
}

static bool:AdminOznakaProjekcija(target, Float:cx, Float:cy, Float:cz, Float:fx, Float:fy, Float:fz, &Float:screenX, &Float:screenY)
{
    new Float:tx, Float:ty, Float:tz, Float:dx, Float:dy, Float:dz;
    GetPlayerPos(target, tx, ty, tz);
    tz += 1.05;
    dx = tx - cx, dy = ty - cy, dz = tz - cz;
    if (VectorSize(dx, dy, dz) > ADMIN_OZNAKA_DOMET) return false;
    new Float:depth = dx * fx + dy * fy + dz * fz;
    if (depth <= 0.5) return false;

    new Float:rx = fy, Float:ry = -fx, Float:rz = 0.0;
    new Float:rightLength = floatsqroot(rx * rx + ry * ry);
    if (rightLength < 0.001) rx = 1.0, ry = 0.0;
    else rx /= rightLength, ry /= rightLength;
    new Float:ux = ry * fz, Float:uy = -rx * fz, Float:uz = rx * fy - ry * fx;
    new Float:upLength = floatsqroot(ux * ux + uy * uy + uz * uz);
    if (upLength < 0.001) return false;
    ux /= upLength, uy /= upLength, uz /= upLength;

    screenX = ADMIN_EKRAN_SIRINA / 2.0 + (dx * rx + dy * ry + dz * rz) / depth * ADMIN_OZNAKA_ZARISTE;
    screenY = ADMIN_EKRAN_VISINA / 2.0 - (dx * ux + dy * uy + dz * uz) / depth * ADMIN_OZNAKA_ZARISTE;
    if (screenX < 8.0 || screenX > ADMIN_EKRAN_SIRINA - 8.0 || screenY < 12.0 || screenY > ADMIN_EKRAN_VISINA - 12.0) return false;

    new Float:hx, Float:hy, Float:hz;
    if (Kolizija_Zraka(cx, cy, cz, tx, ty, tz, hx, hy, hz) && VectorSize(hx - tx, hy - ty, hz - tz) > 0.5) return false;
    return true;
}

forward AdminOznakeTick();
public AdminOznakeTick()
{
    new zadnji = gIgracZadnji, brojOznaka = 0;
    for (new target = 0; target <= zadnji; target++)
    {
        new razina = gAdmin[target];
        if (!IsPlayerConnected(target) || !gUlogiran[target] || (!razina && !gPremium[target]) || TuningOznakaSkrivena(target) || razina < 0 || razina > MAX_ADMIN_LEVEL)
        {
            if (gAdminOznakaAktivna[target]) AdminOznakaUkloni(target);
            gAdminOznakaAktivna[target] = false;
            continue;
        }
        new svijet = GetPlayerVirtualWorld(target), unutra = GetPlayerInterior(target);
        if (gAdminOznakaAktivna[target] &&
            (gAdminOznakaSvijet[target] != svijet || gAdminOznakaInt[target] != unutra ||
             gAdminOznakaRank[target] != razina || gAdminOznakaPremium[target] != gPremium[target]))
            AdminOznakaUkloni(target);
        gAdminOznakaAktivna[target] = true;
        gAdminOznakaSvijet[target] = svijet;
        gAdminOznakaInt[target] = unutra;
        gAdminOznakaRank[target] = razina;
        gAdminOznakaPremium[target] = gPremium[target];
        gAdminOznakaLista[brojOznaka++] = target;
    }

    for (new viewer = 0; viewer <= zadnji; viewer++)
    {
        if (!IsPlayerConnected(viewer) || IsPlayerNPC(viewer) || !gUlogiran[viewer]) continue;
        for (new slot = 0; slot < ADMIN_OZNAKA_SLOTOVA; slot++) gAdminOznakaKoristena[viewer][slot] = false;
        new Float:cx, Float:cy, Float:cz, Float:fx, Float:fy, Float:fz;
        if (!GetPlayerCameraPos(viewer, cx, cy, cz) || !GetPlayerCameraFrontVector(viewer, fx, fy, fz))
        {
            for (new slot = 0; slot < ADMIN_OZNAKA_SLOTOVA; slot++) AdminOznakaSakrij(viewer, slot, true);
            continue;
        }
        new Float:forwardLength = VectorSize(fx, fy, fz);
        if (forwardLength < 0.001)
        {
            for (new slot = 0; slot < ADMIN_OZNAKA_SLOTOVA; slot++) AdminOznakaSakrij(viewer, slot, true);
            continue;
        }
        fx /= forwardLength, fy /= forwardLength, fz /= forwardLength;
        for (new n = 0; n < brojOznaka; n++)
        {
            new target = gAdminOznakaLista[n];
            if (target == viewer || !IsPlayerStreamedIn(target, viewer) ||
                GetPlayerVirtualWorld(target) != GetPlayerVirtualWorld(viewer) ||
                GetPlayerInterior(target) != GetPlayerInterior(viewer)) continue;
            new Float:x, Float:y;
            if (!AdminOznakaProjekcija(target, cx, cy, cz, fx, fy, fz, x, y)) continue;
            new slot = AdminOznakaSlot(viewer, target);
            if (slot == -1) continue;
            if (gAdminOznakaTarget[viewer][slot] != target) AdminOznakaPostavi(viewer, slot, target);
            gAdminOznakaKoristena[viewer][slot] = true;
            if (gAdmin[target])
                AdminOznakaLinija(viewer, slot, ADMIN_TD_RANK, true, x, y - (gPremium[target] ? 20.0 : 10.0));
            else
                AdminOznakaLinija(viewer, slot, ADMIN_TD_RANK, false, 0.0, 0.0);
            if (gPremium[target])
                AdminOznakaLinija(viewer, slot, ADMIN_TD_PREMIUM, true, x, y - 10.0);
            else
                AdminOznakaLinija(viewer, slot, ADMIN_TD_PREMIUM, false, 0.0, 0.0);
        }
        for (new slot = 0; slot < ADMIN_OZNAKA_SLOTOVA; slot++)
            if (!gAdminOznakaKoristena[viewer][slot]) AdminOznakaSakrij(viewer, slot, true);
    }
    return 1;
}

LoadRankove()
{
    for (new i = 1; i <= MAX_ADMIN_LEVEL; i++) format(gRankName[i], MAX_RANK_NAME, "Admin %d", i);
    gRankName[0] = "Igrac";
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT level, name FROM admin_ranks WHERE level BETWEEN 1 AND %d", MAX_ADMIN_LEVEL);
    for (new i = DB_GetRowCount(res); i > 0; i--)
    {
        DB_GetFieldString(res, 1, gRankName[DB_GetFieldInt(res, 0)], MAX_RANK_NAME);
        DB_SelectNextRow(res);
    }
    DB_FreeResultSet(res);
}

LoadAdmina(playerid)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT admin, premium FROM accounts WHERE id = %d", gAccountId[playerid]);
    gAdmin[playerid] = DB_GetRowCount(res) ? DB_GetFieldInt(res, 0) : 0;
    gPremium[playerid] = DB_GetRowCount(res) && DB_GetFieldInt(res, 1);
    DB_FreeResultSet(res);
    AntiCheatAdmin(playerid);
    if (gAdmin[playerid] > 0)
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Prijavljeni ste kao %s (razina %d)."), gRankName[gAdmin[playerid]], gAdmin[playerid]);
}

AdminPrijava(playerid)
{
    if (gAdmin[playerid] < 1) return;

    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof name);
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i) || !gUlogiran[i] || gAdmin[i] < 1) continue;
        SendClientMessage(i, COLOR_ADMIN, T(i, "Igrac: %s se prijavio na server | Pozicija: Admin"), name);
    }
}

PostaviAdmina(const name[], level)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id FROM accounts WHERE name = '%q'", name);
    if (res == DBResult:0)
    {
        printf("[Admin] Provjera admin racuna nije uspjela.");
        return -1;
    }
    new found = DB_GetRowCount(res);
    DB_FreeResultSet(res);
    if (!found) return 0;
    res = DB_ExecuteQuery(gDB, "UPDATE accounts SET admin = %d WHERE name = '%q'", level, name);
    if (res == DBResult:0)
    {
        printf("[Admin] Spremanje admin razine nije uspjelo.");
        return -1;
    }
    DB_FreeResultSet(res);

    new pid = FindPlayerByName(name);
    if (pid != INVALID_PLAYER_ID && gUlogiran[pid])
    {
        gAdmin[pid] = level;
        AntiCheatAdmin(pid);
        if (level > 0) SendClientMessage(pid, COLOR_ADMIN, T(pid, "Vasa admin razina je sada %d (%s)."), level, gRankName[level]);
        else SendClientMessage(pid, COLOR_ADMIN, T(pid, "Vise niste admin."));
    }
    return 1;
}

bool:PostaviPremium(const name[], bool:ima)
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id FROM accounts WHERE name = '%q'", name);
    new found = DB_GetRowCount(res);
    DB_FreeResultSet(res);
    if (!found) return false;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET premium = %d WHERE name = '%q'", ima, name));

    new pid = FindPlayerByName(name);
    if (pid != INVALID_PLAYER_ID && gUlogiran[pid])
    {
        gPremium[pid] = ima;
        SendClientMessage(pid, COLOR_ADMIN, ima ? T(pid, "Dobili ste PREMIUM status.") : T(pid, "Vise nemate PREMIUM status."));
    }
    return true;
}

bool:PostaviNazivRanka(level, const name[])
{
    if (level < 1 || level > MAX_ADMIN_LEVEL || !name[0] || strlen(name) >= MAX_RANK_NAME) return false;
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT OR REPLACE INTO admin_ranks (level, name) VALUES (%d, '%q')", level, name));
    LoadRankove();
    for (new i = 0, zadnji = gIgracZadnji; i <= zadnji; i++) if (gAdmin[i] == level) AdminOznakaUkloni(i);
    return true;
}

bool:ProvjeriBan(playerid)
{
    new name[MAX_PLAYER_NAME + 1], ip[16];
    GetPlayerName(playerid, name, sizeof name);
    GetPlayerIp(playerid, ip, sizeof ip);
    new DBResult:res = DB_ExecuteQuery(gDB,
        "SELECT admin, reason, expires FROM bans WHERE (name = '%q' OR ip = '%q') AND (expires = 0 OR expires > %d) LIMIT 1",
        name, ip, gettime());
    if (!DB_GetRowCount(res))
    {
        DB_FreeResultSet(res);
        return false;
    }
    new admin[MAX_PLAYER_NAME + 1], reason[96];
    DB_GetFieldString(res, 0, admin, sizeof admin);
    DB_GetFieldString(res, 1, reason, sizeof reason);
    new expires = DB_GetFieldInt(res, 2);
    DB_FreeResultSet(res);

    SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Banani ste sa servera. Admin: %s, razlog: %s"), admin, reason);
    if (expires) SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ban istice za %d h."), (expires - gettime()) / 3600 + 1);
    else SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ban je trajan."));
    KickTimer(playerid);
    return true;
}

Odbanaj(const name[])
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT COUNT(*) FROM bans WHERE name = '%q'", name);
    new n = DB_GetFieldInt(res, 0);
    DB_FreeResultSet(res);
    if (n) DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM bans WHERE name = '%q'", name));
    return n;
}

AdminConnect(playerid)
{
    gAdmin[playerid] = 0;
    gPremium[playerid] = false;
    gAdminVeh[playerid] = INVALID_VEHICLE_ID;
    gAdminOznakaAktivna[playerid] = false;
    for (new slot = 0; slot < ADMIN_OZNAKA_SLOTOVA; slot++)
    {
        gAdminOznakaTarget[playerid][slot] = INVALID_PLAYER_ID;
        gAdminOznakaKoristena[playerid][slot] = false;
        for (new linija = 0; linija < ADMIN_TD_BROJ; linija++)
        {
            gAdminOznakaTd[playerid][slot][linija] = PlayerText:INVALID_TEXT_DRAW;
            gAdminOznakaPrikazana[playerid][slot][linija] = false;
            gAdminOznakaX[playerid][slot][linija] = -10000.0;
        }
    }
}

AdminDisconnect(playerid)
{
    if (gAdmin[playerid] > 0)
    {
        new name[MAX_PLAYER_NAME + 1];
        GetPlayerName(playerid, name, sizeof name);
        for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
        {
            if (!IsPlayerConnected(i) || !gUlogiran[i] || gAdmin[i] < 1) continue;
            SendClientMessage(i, COLOR_ADMIN, T(i, "Igrac: %s se izlogovao sa servera | Pozicija: Admin"), name);
        }
    }

    gAdmin[playerid] = 0;
    if (gAdminVeh[playerid] != INVALID_VEHICLE_ID) DestroyVehicle(gAdminVeh[playerid]);
    gAdminVeh[playerid] = INVALID_VEHICLE_ID;
}

RestParam(const src[], idx, dest[], size = sizeof (dest))
{
    while (src[idx] == ' ') idx++;
    new end = idx;
    while (src[end] >= ' ' && src[end] < 127) end++;
    strmid(dest, src, idx, end, size);
}

FindPlayerByName(const name[])
{
    new other[MAX_PLAYER_NAME + 1];
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i)) continue;
        GetPlayerName(i, other, sizeof other);
        if (!strcmp(other, name, true)) return i;
    }
    return INVALID_PLAYER_ID;
}

FindPlayer(const s[])
{
    if (ProvjeriBroj(s))
    {
        new id = strval(s);
        return (id < MAX_PLAYERS && IsPlayerConnected(id)) ? id : INVALID_PLAYER_ID;
    }
    new other[MAX_PLAYER_NAME + 1], found = INVALID_PLAYER_ID;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++)
    {
        if (!IsPlayerConnected(i)) continue;
        GetPlayerName(i, other, sizeof other);
        if (strfind(other, s, true) != -1)
        {
            if (found != INVALID_PLAYER_ID) return INVALID_PLAYER_ID;
            found = i;
        }
    }
    return found;
}

bool:MozeKazniti(playerid, target)
{
    if (target == playerid)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete to napraviti sami sebi."));
        return false;
    }
    if (gAdmin[target] >= gAdmin[playerid] && gAdmin[playerid] < MAX_ADMIN_LEVEL)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete kazniti admina iste ili vise razine."));
        return false;
    }
    return true;
}

CMD:a(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, 1)) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /a [poruka]"));
    RemoveBoje(params);
    new msg[200], name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof name);
    format(msg, sizeof msg, "[A] %s %s: %s", gRankName[gAdmin[playerid]], name, params);
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (IsPlayerConnected(i) && gAdmin[i] > 0) SendLong(i, COLOR_ADMIN, msg);
    return 1;
}

CMD:pm(playerid, params[])
{
    new idx = 0, p1[32];
    if (!ProvjeriOvlasti(playerid, 1)) return 1;
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /pm [id/ime] [poruka]"));
    while (params[idx] == ' ') idx++;
    if (!params[idx]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /pm [id/ime] [poruka]"));
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    RemoveBoje(params);
    new msg[200], an[MAX_PLAYER_NAME + 1], tn[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, an, sizeof an);
    GetPlayerName(target, tn, sizeof tn);
    format(msg, sizeof msg, T(target, "(( PM od admina %s: %s ))"), an, params[idx]);
    SendLong(target, COLOR_ADMIN, msg);
    format(msg, sizeof msg, T(playerid, "(( PM za %s: %s ))"), tn, params[idx]);
    SendLong(playerid, COLOR_ADMIN, msg);
    return 1;
}

AdminPrebaci(playerid, interijer, svijet, Float:x, Float:y, Float:z)
{
    new v = GetPlayerVehicleID(playerid);
    if (!v || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
    {
        PrebaciIgraca(playerid, interijer, svijet, x, y, z);
        return 1;
    }
    new putnici[MAX_PLAYERS], sjedala[MAX_PLAYERS], b = 0;
    for (new i = 0, iZadnji = gIgracZadnji; i <= iZadnji; i++) if (IsPlayerInVehicle(i, v)) putnici[b] = i, sjedala[b++] = GetPlayerVehicleSeat(i);
    SetVehiclePos(v, x, y, z);
    LinkVehicleToInterior(v, interijer);
    SetVehicleVirtualWorld(v, svijet);
    for (new i = 0; i < b; i++)
    {
        SetPlayerInterior(putnici[i], interijer);
        SetPlayerVirtualWorld(putnici[i], svijet);
        Streamer_UpdateEx(putnici[i], x, y, z, svijet, interijer);
        PutPlayerInVehicle(putnici[i], v, sjedala[i]);
    }
    return 1;
}

CMD:gethere(playerid, params[])
{
    new idx = 0, p1[32], Float:x, Float:y, Float:z;
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /gethere [id/ime]"));
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    GetPlayerPos(playerid, x, y, z);
    AdminPrebaci(target, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid), x + 1.5, y, z + 0.5);
    SendClientMessage(target, COLOR_ADMIN, T(target, "Admin vas je teleportirao do sebe."));
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Teleportirali ste igraca %s do sebe."), GetRPIme(target));
}

CMD:spawn(playerid, params[])
{
    new idx = 0, p1[32];
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /spawn [id/ime]"));
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    if (IsPlayerInAnyVehicle(target)) RemovePlayerFromVehicle(target);
    PrebaciIgraca(target, 0, 0, SPAWN_X, SPAWN_Y, SPAWN_Z, SPAWN_A);
    SettingsSpawn(target);
    SendClientMessage(target, COLOR_ADMIN, T(target, "Admin vas je vratio na spawn."));
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Igrac %s je vracen na spawn."), GetRPIme(target));
}

CMD:goto(playerid, params[])
{
    new idx = 0, p1[32], Float:x, Float:y, Float:z;
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /goto [id/ime]"));
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    GetPlayerPos(target, x, y, z);
    AdminPrebaci(playerid, GetPlayerInterior(target), GetPlayerVirtualWorld(target), x + 1.5, y, z + 0.5);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Teleportirani ste do igraca %s."), GetRPIme(target));
    return 1;
}

static Float:gAdminOznaka[MAX_PLAYERS][3], bool:gAdminImaOznaku[MAX_PLAYERS];

AdminOznakaKarte(playerid, Float:x, Float:y, Float:z)
{
    gAdminOznaka[playerid][0] = x;
    gAdminOznaka[playerid][1] = y;
    gAdminOznaka[playerid][2] = z;
    gAdminImaOznaku[playerid] = true;
}

CMD:gotomark(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    if (!gAdminImaOznaku[playerid]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Prvo postavite oznaku na karti (ESC > Karta, desni klik)."));
    new Float:x = gAdminOznaka[playerid][0], Float:y = gAdminOznaka[playerid][1], Float:z = gAdminOznaka[playerid][2], Float:hx, Float:hy, Float:hz;
    if (Kolizija_Zraka(x, y, 1000.0, x, y, -100.0, hx, hy, hz)) z = hz;
    AdminPrebaci(playerid, 0, 0, x, y, z + 1.0);
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Teleportirani ste do oznake na karti."));
}

#define KAZINO_MAPA_INT     2

static bool:AdminBrojParam(const params[], max, &vrijednost)
{
    new idx = 0, broj[8];
    if (!SljedeciParam(params, idx, broj) || strlen(broj) > 3 || !ProvjeriBroj(broj)) return false;
    while (params[idx] == ' ') idx++;
    if (params[idx]) return false;
    vrijednost = strval(broj);
    return vrijednost <= max;
}

CMD:time(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_MANAGE)) return 1;
    new sat;
    if (!params[0])
    {
        VrijemeRucno(-1);
        return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Vrijeme je vraceno na automatsko (Zagreb)."));
    }
    if (!AdminBrojParam(params, 23, sat))
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /time [sat 0-23] (bez broja = automatsko)"));
    VrijemeRucno(sat);
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Vrijeme na serveru postavljeno je na %02d:00."), sat);
}

CMD:weather(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_MANAGE)) return 1;
    new vrijeme;
    if (!AdminBrojParam(params, 22, vrijeme))
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /weather [ID 0-22]"));
    SetWeather(vrijeme);
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Vrijeme na serveru postavljeno je na ID %d."), vrijeme);
}

CMD:jetpack(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, 1)) return 1;
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti pjeske."));
    if (GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_USEJETPACK)
    {
        if (!SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nije moguce promijeniti jetpack."));
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Jetpack je iskljucen."));
    }
    if (IsRanjen(playerid) || ImaLisice(playerid)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Ne mozete koristiti jetpack dok ste ranjeni ili imate lisice."));
    if (!SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USEJETPACK)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nije moguce promijeniti jetpack."));
    return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Jetpack je ukljucen."));
}

CMD:afix(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, 1)) return 1;
    new v = GetPlayerVehicleID(playerid);
    if (!v) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Morate biti u vozilu."));
    if (!RepairVehicle(v)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo nije moguce popraviti."));
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Vozilo je popravljeno."));
}

CMD:admini(playerid, params[])
{
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT name, admin FROM accounts WHERE admin > 0 ORDER BY admin ASC, name ASC LIMIT 50");
    if (res == DBResult:0) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
    new list[4096], red[160], name[MAX_PLAYER_NAME + 1];
    for (new i = DB_GetRowCount(res); i > 0; i--)
    {
        DB_GetFieldString(res, 0, name, sizeof name);
        new razina = DB_GetFieldInt(res, 1), igrac = FindPlayerByName(name), bool:online = igrac != INVALID_PLAYER_ID && gUlogiran[igrac];
        if (razina > MAX_ADMIN_LEVEL) razina = MAX_ADMIN_LEVEL;
        for (new k = 0; name[k]; k++) if (name[k] == '_') name[k] = ' ';
        format(red, sizeof red, "{FFFFFF}%s | {%s}%s {FFFFFF}| {%s}%s\n", name, gAdminBoje[razina], gRankName[razina], online ? "33CC33" : "FF3B3B", T(playerid, online ? ("Online") : ("Offline")));
        strcat(list, red, sizeof list);
        DB_SelectNextRow(res);
    }
    DB_FreeResultSet(res);
    if (!list[0]) strcopy(list, T(playerid, "Nema admina."), sizeof list);
    return PrikaziDialog(playerid, DLG_NONE, DIALOG_STYLE_MSGBOX, T(playerid, "Spisak admina"), list, T(playerid, "Zatvori"));
}

AdminKick(playerid, const params[])
{
    new idx = 0, p1[32], rest[96];
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [id/ime] [razlog]"));
    RestParam(params, idx, rest);
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    if (!MozeKazniti(playerid, target)) return 1;
    if (!rest[0]) rest = "bez razloga";

    new an[MAX_PLAYER_NAME + 1], tn[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, an, sizeof an);
    GetPlayerName(target, tn, sizeof tn);
    PosaljiSvima(COLOR_ADMIN, "AdmCmd: %s je izbacio igraca %s. Razlog: %s", an, tn, rest);
    KickTimer(target);
    return 1;
}

AdminBan(playerid, const params[])
{
    new idx = 0, p1[32], p2[32], rest[96];
    if (!ProvjeriOvlasti(playerid, ALVL_BAN)) return 1;
    if (!SljedeciParam(params, idx, p1) || !SljedeciParam(params, idx, p2) || !ProvjeriBroj(p2))
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [id/ime] [dani, 0 = trajno] [razlog]"));
    RestParam(params, idx, rest);
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    if (!MozeKazniti(playerid, target)) return 1;
    if (!rest[0]) rest = "bez razloga";

    new days = strval(p2);
    if (days > 3650) days = 0;
    new an[MAX_PLAYER_NAME + 1], tn[MAX_PLAYER_NAME + 1], ip[16];
    GetPlayerName(playerid, an, sizeof an);
    GetPlayerName(target, tn, sizeof tn);
    GetPlayerIp(target, ip, sizeof ip);
    DB_FreeResultSet(DB_ExecuteQuery(gDB,
        "INSERT INTO bans (name, ip, admin, reason, created, expires) VALUES ('%q', '%q', '%q', '%q', %d, %d)",
        tn, ip, an, rest, gettime(), days ? gettime() + days * 86400 : 0));

    if (days) { new dani[12]; valstr(dani, days); PosaljiSvima(COLOR_ADMIN, "AdmCmd: %s je banao igraca %s na %s dana. Razlog: %s", an, tn, dani, rest); }
    else PosaljiSvima(COLOR_ADMIN, "AdmCmd: %s je trajno banao igraca %s. Razlog: %s", an, tn, rest);
    KickTimer(target);
    return 1;
}

AdminOdban(playerid, const params[])
{
    new idx = 0, p1[32];
    if (!ProvjeriOvlasti(playerid, ALVL_BAN)) return 1;
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [ime]"));
    if (!Odbanaj(p1)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac %s nema aktivan ban."), p1);
    new an[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, an, sizeof an);
    PosaljiSvima(COLOR_ADMIN, "AdmCmd: %s je odbanao igraca %s.", an, p1);
    return 1;
}

new const gImenaVozila[][] =
{
    "Landstalker",
    "Bravura",
    "Buffalo",
    "Linerunner",
    "Perennial",
    "Sentinel",
    "Dumper",
    "Firetruck",
    "Trashmaster",
    "Stretch",
    "Manana",
    "Infernus",
    "Voodoo",
    "Pony",
    "Mule",
    "Cheetah",
    "Ambulance",
    "Leviathan",
    "Moonbeam",
    "Esperanto",
    "Taxi",
    "Washington",
    "Bobcat",
    "Mr Whoopee",
    "BF Injection",
    "Hunter",
    "Premier",
    "Enforcer",
    "Securicar",
    "Banshee",
    "Predator",
    "Bus",
    "Rhino",
    "Barracks",
    "Hotknife",
    "Trailer 1",
    "Previon",
    "Coach",
    "Cabbie",
    "Stallion",
    "Rumpo",
    "RC Bandit",
    "Romero",
    "Packer",
    "Monster",
    "Admiral",
    "Squalo",
    "Seasparrow",
    "Pizzaboy",
    "Tram",
    "Trailer 2",
    "Turismo",
    "Speeder",
    "Reefer",
    "Tropic",
    "Flatbed",
    "Yankee",
    "Caddy",
    "Solair",
    "Berkley's RC Van",
    "Skimmer",
    "PCJ-600",
    "Faggio",
    "Freeway",
    "RC Baron",
    "RC Raider",
    "Glendale",
    "Oceanic",
    "Sanchez",
    "Sparrow",
    "Patriot",
    "Quad",
    "Coastguard",
    "Dinghy",
    "Hermes",
    "Sabre",
    "Rustler",
    "ZR-350",
    "Walton",
    "Regina",
    "Comet",
    "BMX",
    "Burrito",
    "Camper",
    "Marquis",
    "Baggage",
    "Dozer",
    "Maverick",
    "News Chopper",
    "Rancher",
    "FBI Rancher",
    "Virgo",
    "Greenwood",
    "Jetmax",
    "Hotring",
    "Sandking",
    "Blista Compact",
    "Police Maverick",
    "Boxville",
    "Benson",
    "Mesa",
    "RC Goblin",
    "Hotring Racer A",
    "Hotring Racer B",
    "Bloodring Banger",
    "Rancher Lure",
    "Super GT",
    "Elegant",
    "Journey",
    "Bike",
    "Mountain Bike",
    "Beagle",
    "Cropduster",
    "Stunt",
    "Tanker",
    "Roadtrain",
    "Nebula",
    "Majestic",
    "Buccaneer",
    "Shamal",
    "Hydra",
    "FCR-900",
    "NRG-500",
    "HPV1000",
    "Cement Truck",
    "Tow Truck",
    "Fortune",
    "Cadrona",
    "FBI Truck",
    "Willard",
    "Forklift",
    "Tractor",
    "Combine",
    "Feltzer",
    "Remington",
    "Slamvan",
    "Blade",
    "Freight",
    "Streak",
    "Vortex",
    "Vincent",
    "Bullet",
    "Clover",
    "Sadler",
    "Firetruck LA",
    "Hustler",
    "Intruder",
    "Primo",
    "Cargobob",
    "Tampa",
    "Sunrise",
    "Merit",
    "Utility",
    "Nevada",
    "Yosemite",
    "Windsor",
    "Monster A",
    "Monster B",
    "Uranus",
    "Jester",
    "Sultan",
    "Stratum",
    "Elegy",
    "Raindance",
    "RC Tiger",
    "Flash",
    "Tahoma",
    "Savanna",
    "Bandito",
    "Freight Flat",
    "Streak Carriage",
    "Kart",
    "Mower",
    "Duneride",
    "Sweeper",
    "Broadway",
    "Tornado",
    "AT-400",
    "DFT-30",
    "Huntley",
    "Stafford",
    "BF-400",
    "Newsvan",
    "Tug",
    "Trailer 3",
    "Emperor",
    "Wayfarer",
    "Euros",
    "Hotdog",
    "Club",
    "Freight Box",
    "Trailer 4",
    "Andromada",
    "Dodo",
    "RC Cam",
    "Launch",
    "Police Car LSPD",
    "Police Car SFPD",
    "Police Car LVPD",
    "Police Ranger",
    "Picador",
    "SWAT",
    "Alpha",
    "Phoenix",
    "Glendale Shit",
    "Sadler Shit",
    "Luggage Trailer A",
    "Kamp prikolica",
    "Stair Trailer",
    "Boxville Black",
    "Farm Plow",
    "Kamp prikolica"
};

AdminVozilo(playerid, const params[])
{
    new idx = 0, p1[32], p2[32], p3[32];
    if (!ProvjeriOvlasti(playerid, ALVL_VEH)) return 1;
    if (!SljedeciParam(params, idx, p1) || !ProvjeriBroj(p1))
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [model 400-611] [boja1] [boja2]"));
    new model = strval(p1);
    if (model < 400 || model > 611) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Model mora biti izmedu 400 i 611."));
    new c1 = SljedeciParam(params, idx, p2) ? strval(p2) : -1;
    new c2 = SljedeciParam(params, idx, p3) ? strval(p3) : -1;
    return AdminStvoriVozilo(playerid, model, c1, c2);
}

static AdminStvoriVozilo(playerid, model, c1, c2)
{
    if (gAdminVeh[playerid] != INVALID_VEHICLE_ID) DestroyVehicle(gAdminVeh[playerid]);
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    if (JePrikolica(model))
    {
        x += 5.0 * floatsin(-a, degrees);
        y += 5.0 * floatcos(-a, degrees);
    }
    new veh = CreateVehicle(model, x, y, z + 1.0, a, c1, c2, -1);
    if (veh == INVALID_VEHICLE_ID)
    {
        gAdminVeh[playerid] = INVALID_VEHICLE_ID;
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo se ne moze stvoriti."));
    }
    gAdminVeh[playerid] = veh;
    SetVehicleVirtualWorld(veh, GetPlayerVirtualWorld(playerid));
    LinkVehicleToInterior(veh, GetPlayerInterior(playerid));
    if (!JePrikolica(model)) PutPlayerInVehicle(playerid, veh, 0);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Vozilo %d stvoreno. Brise se u admin panelu (Vozila)."), model);
    return 1;
}

ModelVozila(const ime[])
{
    new djelomicno = 0;
    for (new i = 0; i < sizeof gImenaVozila; i++)
    {
        if (!strcmp(gImenaVozila[i], ime, true)) return 400 + i;
        if (!djelomicno && strfind(gImenaVozila[i], ime, true) != -1) djelomicno = 400 + i;
    }
    return djelomicno;
}

CMD:veh(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_VEH)) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /veh [ime vozila]"));
    new model = ModelVozila(params);
    if (!model) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vozilo nije pronadeno."));
    return AdminStvoriVozilo(playerid, model, -1, -1);
}

CMD:prikolica(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_VEH)) return 1;
    return AdminStvoriVozilo(playerid, PRIKOLICA_VELIKA, -1, -1);
}

CMD:dozvola(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    new idx = 0, p1[32], p2[16];
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /dozvola [id/ime] [vozacka/oruzje]"));
    new bool:oruzje = SljedeciParam(params, idx, p2) && !strcmp(p2, "oruzje", true);
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    if (oruzje) DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET oruzje_dozvola = 1 - oruzje_dozvola WHERE id = %d", gAccountId[target]));
    else DB_FreeResultSet(DB_ExecuteQuery(gDB, "UPDATE accounts SET vozacka = 1 - vozacka WHERE id = %d", gAccountId[target]));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT vozacka, oruzje_dozvola FROM accounts WHERE id = %d", gAccountId[target]), bool:ima = DB_GetRowCount(res) && DB_GetFieldInt(res, oruzje ? 1 : 0);
    DB_FreeResultSet(res);
    if (oruzje && ima)
    {
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "%s sada ima dozvolu za oruzje."), GetRPIme(target));
        SendClientMessage(target, COLOR_INFO, T(target, "Dobili ste dozvolu za oruzje."));
    }
    else if (oruzje)
    {
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "%s vise nema dozvolu za oruzje."), GetRPIme(target));
        SendClientMessage(target, COLOR_INFO, T(target, "Oduzeta vam je dozvola za oruzje."));
    }
    else if (ima)
    {
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "%s sada ima vozacku dozvolu."), GetRPIme(target));
        SendClientMessage(target, COLOR_INFO, T(target, "Dobili ste vozacku dozvolu."));
    }
    else
    {
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "%s vise nema vozacku dozvolu."), GetRPIme(target));
        SendClientMessage(target, COLOR_INFO, T(target, "Oduzeta vam je vozacka dozvola."));
    }
    return 1;
}

AdminHeal(playerid, const params[])
{
    new target = params[0] ? FindPlayer(params) : playerid;
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden ili nije prijavljen."));
    RanjenAdmin(target);
    SetHP(target, 100.0);
    SendClientMessage(target, COLOR_ADMIN, T(target, "Admin vas je izlijecio."));
    if (target != playerid) SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Izlijecili ste igraca %s."), GetRPIme(target));
    return 1;
}

CMD:kill(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    new target = params[0] ? FindPlayer(params) : playerid;
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden ili nije prijavljen."));
    RanjenAdmin(target);
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM player_lastpos WHERE account = %d", gAccountId[target]));
    SetSpawnInfo(target, NO_TEAM, DEFAULT_SKIN, SPAWN_X, SPAWN_Y, SPAWN_Z, SPAWN_A);
    SpawnPlayer(target);
    SetTimerEx("AdminKillGotov", 100, false, "i", target);
    if (target == playerid)
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Ubili ste sebe."));
    else
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Ubili ste igraca %s."), GetRPIme(target));
    return 1;
}

forward AdminKillGotov(playerid);
public AdminKillGotov(playerid)
{
    if (!IsPlayerConnected(playerid) || !gUlogiran[playerid]) return 1;
    SetHP(playerid, 100.0);
    SetArmor(playerid, 0.0);
    return 1;
}

CMD:wound(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    if (!params[0]) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /wound [id/ime]"));
    new target = FindPlayer(params);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden ili nije prijavljen."));
    if (IsRanjen(target)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac je ranjen."));
    RanjenOdmah(target);
    return 1;
}

AdminObrisiVozilo(playerid)
{
    if (!ProvjeriOvlasti(playerid, ALVL_VEH)) return 1;
    if (gAdminVeh[playerid] == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Nemate stvoreno vozilo."));
    DestroyVehicle(gAdminVeh[playerid]);
    gAdminVeh[playerid] = INVALID_VEHICLE_ID;
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Vozilo obrisano."));
    return 1;
}

AdminPostaviRazinu(playerid, const params[])
{
    new idx = 0, p1[32], p2[32];
    if (!ProvjeriOvlasti(playerid, ALVL_MANAGE)) return 1;
    if (!SljedeciParam(params, idx, p1) || !SljedeciParam(params, idx, p2) || !ProvjeriBroj(p2))
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [id/ime] [razina 0-%d]\nZa offline igraca unesite puno ime."), MAX_ADMIN_LEVEL);
    new level = strval(p2), target = INVALID_PLAYER_ID, rezultat, tn[MAX_PLAYER_NAME + 1];
    if (level > MAX_ADMIN_LEVEL) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Razina mora biti 0-%d."), MAX_ADMIN_LEVEL);
    if (!ProvjeriBroj(p1))
    {
        if (strlen(p1) > MAX_PLAYER_NAME) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
        strcopy(tn, p1, sizeof tn);
        rezultat = PostaviAdmina(tn, level);
    }
    if (!rezultat)
    {
        target = FindPlayer(p1);
        if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden ili nije prijavljen."));
        GetPlayerName(target, tn, sizeof tn);
        rezultat = PostaviAdmina(tn, level);
    }
    if (rezultat < 0) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Podaci nisu dostupni. Pokusajte ponovno."));
    if (!rezultat) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "%s sada ima razinu %d (%s)."), tn, level, gRankName[level]);
    return 1;
}

AdminPremium(playerid, const params[])
{
    new idx = 0, p1[32], p2[32];
    if (!ProvjeriOvlasti(playerid, ALVL_MONEY)) return 1;
    if (!SljedeciParam(params, idx, p1) || !SljedeciParam(params, idx, p2) || !ProvjeriBroj(p2) || strval(p2) > 1)
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [id/ime] [1 = daj, 0 = makni]"));
    new name[MAX_PLAYER_NAME + 1], target = FindPlayer(p1), bool:ima = strval(p2) == 1;
    if (target != INVALID_PLAYER_ID) GetPlayerName(target, name, sizeof name);
    else strcat(name, p1);
    if (!PostaviPremium(name, ima)) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    SendClientMessage(playerid, COLOR_ADMIN, ima ? T(playerid, "%s sada ima PREMIUM.") : T(playerid, "%s vise nema PREMIUM."), name);
    return 1;
}

AdminNazivRanka(playerid, const params[])
{
    new idx = 0, p1[32], rest[96];
    if (!ProvjeriOvlasti(playerid, ALVL_MANAGE)) return 1;
    if (!SljedeciParam(params, idx, p1) || !ProvjeriBroj(p1))
        return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Unesite: [razina 1-%d] [naziv]"), MAX_ADMIN_LEVEL);
    RestParam(params, idx, rest);
    if (!PostaviNazivRanka(strval(p1), rest))
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Razina mora biti 1-%d, naziv 1-%d znakova."), MAX_ADMIN_LEVEL, MAX_RANK_NAME - 1);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Razina %d se sada zove: %s"), strval(p1), rest);
    return 1;
}

public OnRconCommand(cmd[])
{
    new idx = 0, word[32], p1[MAX_PLAYER_NAME + 1], p2[32], rest[MAX_RANK_NAME];
    SljedeciParam(cmd, idx, word);

    if (!strcmp(word, "setadmin", true))
    {
        if (!SljedeciParam(cmd, idx, p1) || !SljedeciParam(cmd, idx, p2) || !ProvjeriBroj(p2) || strval(p2) > MAX_ADMIN_LEVEL)
        {
            printf("Koristenje: setadmin <ime> <razina 0-%d>", MAX_ADMIN_LEVEL);
            return 1;
        }
        new level = strval(p2);
        new rezultat = PostaviAdmina(p1, level);
        if (rezultat < 0) printf("Promjena admin razine nije uspjela.");
        else if (rezultat) printf("%s sada ima admin razinu %d (%s).", p1, level, gRankName[level]);
        else printf("Racun %s ne postoji.", p1);
        return 1;
    }
    if (!strcmp(word, "nazivranka", true))
    {
        if (!SljedeciParam(cmd, idx, p2) || !ProvjeriBroj(p2))
        {
            printf("Koristenje: nazivranka <razina 1-%d> <naziv>", MAX_ADMIN_LEVEL);
            return 1;
        }
        RestParam(cmd, idx, rest);
        if (PostaviNazivRanka(strval(p2), rest)) printf("Razina %d se sada zove: %s", strval(p2), rest);
        else printf("Razina mora biti 1-%d, naziv 1-%d znakova.", MAX_ADMIN_LEVEL, MAX_RANK_NAME - 1);
        return 1;
    }
    if (!strcmp(word, "rankovi", true))
    {
        for (new i = 1; i <= MAX_ADMIN_LEVEL; i++) printf("%d - %s", i, gRankName[i]);
        return 1;
    }
    if (!strcmp(word, "unban", true))
    {
        if (!SljedeciParam(cmd, idx, p1)) print("Koristenje: unban <ime>");
        else if (Odbanaj(p1)) printf("%s je odbanan.", p1);
        else printf("%s nema aktivan ban.", p1);
        return 1;
    }
    return 0;
}

enum
{
    AP_KICK, AP_BAN, AP_UNBAN, AP_VEH, AP_SETADMIN, AP_RANKNAME, AP_MONEY, AP_ITEM, AP_PREMIUM, AP_BROJ,
    AP_TER_KREIRAJ, AP_TER_VLASNIK,
    AP_ORG_CREATE, AP_ORG_LEADER, AP_ORG_REMOVE, AP_ORG_SKIN_ADD, AP_ORG_SKIN_DEL, AP_ORG_VEH, AP_ORG_BOJA
}

static const gApItem[][] = {
    "Izbaci igraca", "Banaj igraca", "Odbanaj igraca", "Stvori vozilo", "Obrisi stvoreno vozilo",
    "Admini online", "Organizacije", "Daj novac", "Daj predmet", "Postavi admina", "Nazivi admin rankova", "Teritoriji", "Premium status", "Taksi stanice", "Kurve", "Vatrogasni kamioni", "Ambulante", "Pumpe goriva", "Trgovine", "Saloni automobila", "Opstina", "Auto pijaca", "Broj mobitela", "Mehanicarska vozila", "Oruzarnice", "Odjeca i frizeri", "Kuce", "Tuning garaze", "Garaze", "Trgovine namjestaja", "Kazino", "Banke", "Zlatare", "Internet kafici", "Bilijarski stolovi", "Kosarkaski kosevi", "Arkade", "Pikado", "Kuglane", "Anticheat", "Droga", "Kamp prikolice", "Standovi s hranom", "NPC gustoca", "Ribari", "Restorani", "Skladistari", "Repo posao", "Provale", "Prijevoz tereta", "Vrtlar", "Smetlar", "Jamcevina", "Respawn svih vozila"
};
static const gApLevel[sizeof gApItem] = { ALVL_KICK, ALVL_BAN, ALVL_BAN, ALVL_VEH, ALVL_VEH, 1, ALVL_ORG, ALVL_MONEY, ALVL_MONEY, ALVL_MANAGE, ALVL_MANAGE, ALVL_ORG, ALVL_MONEY, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_MONEY, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_MANAGE, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_MANAGE, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, ALVL_ORG, 0, ALVL_VEH };

static gApAction[MAX_PLAYERS];
static gApOrg[MAX_PLAYERS];
static gAdminRespawnTimer;

static AdminRespawnPoruka(const poruka[])
{
    for (new p = 0, zadnji = gIgracZadnji; p <= zadnji; p++)
        if (IsPlayerConnected(p) && !IsPlayerNPC(p)) SendClientMessage(p, COLOR_ADMIN, T(p, poruka));
}

static AdminRespawnPokreni(playerid)
{
    if (gAdminRespawnTimer) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Respawn vozila je vec pokrenut."));
    gAdminRespawnTimer = SetTimer("AdminRespawnVozila", 20000, false);
    if (!gAdminRespawnTimer)
    {
        print("[Admin] Pokretanje timera za respawn vozila nije uspjelo.");
        return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Respawn vozila nije uspio."));
    }
    AdminRespawnPoruka("Respawn vozila je pokrenut! Imate 20 sekundi da udete u vozilo i zadrzite ga.");
    return 1;
}

forward AdminRespawnVozila();
public AdminRespawnVozila()
{
    gAdminRespawnTimer = 0;
    if (RespawnPraznihVozila()) AdminRespawnPoruka("Respawn vozila je zavrsen, ali neka vozila nisu vracena.");
    else AdminRespawnPoruka("Respawn vozila je zavrsen.");
    return 1;
}

CMD:kick(playerid, params[])
{
    if (!gAdmin[playerid]) return 0;
    AdminKick(playerid, params);
    return 1;
}

CMD:ban(playerid, params[])
{
    if (!gAdmin[playerid]) return 0;
    AdminBan(playerid, params);
    return 1;
}

CMD:unban(playerid, params[])
{
    if (!gAdmin[playerid]) return 0;
    AdminOdban(playerid, params);
    return 1;
}

CMD:dajnovac(playerid, params[])
{
    if (!gAdmin[playerid]) return 0;
    AdminDajNovac(playerid, params);
    return 1;
}

CMD:dajpredmet(playerid, params[])
{
    if (!gAdmin[playerid]) return 0;
    AdminGiveItem(playerid, params);
    return 1;
}

CMD:agun(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, 1)) return 1;
    new idx = 0, p1[32], p2[8], p3[16];
    if (!SljedeciParam(params, idx, p1) || !SljedeciParam(params, idx, p2) || strlen(p2) > 2 || !ProvjeriBroj(p2)
        || !SljedeciParam(params, idx, p3) || !ProvjeriBroj(p3) || strlen(p3) > 9)
    {
        SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /agun [id/ime] [id oruzja] [municija]"));
        SendClientMessage(playerid, COLOR_INFO, T(playerid, "Podrzana oruzja:"));
        for (new i = 0; i < BROJ_ITEMA; i++)
            if (gItems[i][ITEM_WEAPON]) SendClientMessage(playerid, COLOR_INFO, "%d - %s", gItems[i][ITEM_WEAPON], T(playerid, gItems[i][ITEM_NAME]));
        return 1;
    }
    new target = FindPlayer(p1), weaponid = strval(p2), municija = strval(p3);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden ili nije prijavljen."));
    switch (AdminGunDaj(target, weaponid, municija))
    {
        case AGUN_NEPOZNATO_ORUZJE: return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "To oruzje nije podrzano ovom komandom."));
        case AGUN_NEISPRAVNA_MUNICIJA: return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Neispravna kolicina municije za ovo oruzje."));
        case AGUN_PUN_INVENTAR: return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac vec nosi najvise tog oruzja."));
    }
    new item = -1;
    for (new i = 0; i < BROJ_ITEMA; i++) if (gItems[i][ITEM_WEAPON] == weaponid) { item = i; break; }
    printf("[MRP] agun: %s -> %s weapon %d +%d municije", GetRPIme(playerid), GetRPIme(target), weaponid, municija);
    SendClientMessage(target, COLOR_INFO, T(target, "Admin vam je dao %s (ID %d, municija %d)."), T(target, gItems[item][ITEM_NAME]), weaponid, municija);
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Igrac %s je dobio %s (ID %d, municija %d)."), GetRPIme(target), T(playerid, gItems[item][ITEM_NAME]), weaponid, municija);
    return 1;
}

CMD:premium(playerid, params[])
{
    if (!gAdmin[playerid]) return 0;
    AdminPremium(playerid, params);
    return 1;
}

CMD:postavibroj(playerid, params[])
{
    if (!gAdmin[playerid]) return 0;
    MobitelPostaviBroj(playerid, params);
    return 1;
}

CMD:apanel(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, 1)) return 1;
    return ShowAdminPanel(playerid);
}

static const gApKat[][] = { "Igraci", "Administracija", "Vozila", "Auto i garaze", "Organizacije", "Nekretnine", "Trgovine i usluge", "Igre i zabava" };
static const gApKatStavke[sizeof gApKat][20] = {
    { 0, 1, 2, 7, 8, 12, 22, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 5, 9, 10, 39, 43, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 3, 4, 53, 13, 15, 16, 23, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 17, 19, 21, 27, 28, 41, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 6, 11, 14, 40, 52, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 26, 20, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }, { 18, 24, 25, 29, 31, 32, 33, 42, 44, 45, 46, 47, 48, 49, 50, 51, -1, -1, -1, -1 }, { 30, 34, 35, 36, 37, 38, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }
};
static gApKatOdabrana[MAX_PLAYERS];

ShowAdminPanel(playerid)
{
    new list[256], row[48], title[64], len = 0;
    for (new k = 0; k < sizeof gApKat; k++)
    {
        new najniza = MAX_ADMIN_LEVEL;
        for (new j = 0; j < sizeof gApKatStavke[]; j++) if (gApKatStavke[k][j] != -1 && gApLevel[gApKatStavke[k][j]] < najniza) najniza = gApLevel[gApKatStavke[k][j]];
        format(row, sizeof row, T(playerid, "%s%s"), gAdmin[playerid] >= najniza ? ("") : ("{777777}"), T(playerid, gApKat[k]));
        DodajStupac(list, len, row);
    }
    format(title, sizeof title, T(playerid, "Admin panel - %s (%d)"), gRankName[gAdmin[playerid]], gAdmin[playerid]);
    return PrikaziDialog(playerid, DLG_APANEL_KAT, DIALOG_STYLE_LIST, title, list, T(playerid, "Odaberi"), T(playerid, "Zatvori"));
}

ShowKategoriju(playerid)
{
    new k = gApKatOdabrana[playerid], list[512], row[48], len = 0;
    for (new j = 0; j < sizeof gApKatStavke[]; j++)
    {
        new i = gApKatStavke[k][j];
        if (i == -1) break;
        format(row, sizeof row, T(playerid, "%s%s"), gAdmin[playerid] >= gApLevel[i] ? ("") : ("{777777}"), T(playerid, gApItem[i]));
        DodajStupac(list, len, row);
    }
    return PrikaziDialog(playerid, DLG_APANEL, DIALOG_STYLE_LIST, T(playerid, gApKat[k]), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

DLG:apanel_kat(playerid, response, listitem)
{
    if (!response || listitem < 0 || listitem >= sizeof gApKat) return 1;
    gApKatOdabrana[playerid] = listitem;
    if (gApKatStavke[listitem][1] == -1) return OtvoriStavku(playerid, gApKatStavke[listitem][0]);
    return ShowKategoriju(playerid);
}

ShowPopisOrg(playerid)
{
    static list[4096];
    new name[MAX_ORG_NAME], row[96];
    list[0] = EOS;
    strcat(list, T(playerid, "{8AB4F8}+ Nova organizacija\n{8AB4F8}Obrisi org vozilo u kojem sjedim\n"));
    new len = strlen(list);
    new DBResult:res = DB_ExecuteQuery(gDB,
        "SELECT o.id, o.name, o.type, (SELECT COUNT(*) FROM accounts a WHERE a.org = o.id) FROM orgs o ORDER BY o.id");
    if (DB_GetRowCount(res)) do
    {
        DB_GetFieldString(res, 1, name);
        format(row, sizeof row, T(playerid, "[%d] %s - %s, %d clanova"), DB_GetFieldInt(res, 0), name,
            T(playerid, gOrgTypeName[clamp(DB_GetFieldInt(res, 2), 0, sizeof gOrgTypeName - 1)]), DB_GetFieldInt(res, 3));
    } while (DodajStupac(list, len, row) && DB_SelectNextRow(res));
    DB_FreeResultSet(res);
    return PrikaziDialog(playerid, DLG_APANEL_ORGOVI, DIALOG_STYLE_LIST, T(playerid, "Admin panel - Organizacije"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

ShowIzbornikOrg(playerid)
{
    new name[MAX_ORG_NAME], title[64];
    if (!GetOrgIme(gApOrg[playerid], name)) return ShowPopisOrg(playerid);
    format(title, sizeof title, T(playerid, "Organizacija: %s"), name);
    return PrikaziDialog(playerid, DLG_APANEL_ORG, DIALOG_STYLE_LIST, title,
        T(playerid, "Postavi lidera\nMakni clana\nDodaj skin\nUkloni skin\nParkiraj vozilo ovdje\nObrisi organizaciju\nPostavi HQ ovdje\nPromijeni boju"), T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

ShowUnos(playerid, action, const prompt[])
{
    gApAction[playerid] = action;
    return PrikaziDialog(playerid, DLG_APANEL_UNOS, DIALOG_STYLE_INPUT, T(playerid, "Admin panel"), prompt, T(playerid, "Potvrdi"), T(playerid, "Natrag"));
}

static Akcija(playerid, action, const input[])
{
    new p[160];
    switch (action)
    {
        case AP_KICK:         { format(p, sizeof p, "%s", input); AdminKick(playerid, p); }
        case AP_BAN:          { format(p, sizeof p, "%s", input); AdminBan(playerid, p); }
        case AP_UNBAN:        { format(p, sizeof p, "%s", input); AdminOdban(playerid, p); }
        case AP_VEH:          { format(p, sizeof p, "%s", input); AdminVozilo(playerid, p); }
        case AP_SETADMIN:     { format(p, sizeof p, "%s", input); AdminPostaviRazinu(playerid, p); }
        case AP_RANKNAME:     { format(p, sizeof p, "%s", input); AdminNazivRanka(playerid, p); }
        case AP_MONEY:        { format(p, sizeof p, "%s", input); AdminDajNovac(playerid, p); }
        case AP_ITEM:         { format(p, sizeof p, "%s", input); AdminGiveItem(playerid, p); }
        case AP_PREMIUM:      { format(p, sizeof p, "%s", input); AdminPremium(playerid, p); }
        case AP_BROJ:         { format(p, sizeof p, "%s", input); MobitelPostaviBroj(playerid, p); }
        case AP_TER_KREIRAJ:  { format(p, sizeof p, "%s", input); CreateTer(playerid, p); }
        case AP_TER_VLASNIK:  { format(p, sizeof p, "%d %s", TerOdabraniDb(playerid), input); TerVlasnik(playerid, p); }
        case AP_ORG_CREATE:   { format(p, sizeof p, "%d %s", gApOrg[playerid], input); KreirajOrg(playerid, p); }
        case AP_ORG_LEADER:   { format(p, sizeof p, "%d %s", gApOrg[playerid], input); OrgPostaviLidera(playerid, p); }
        case AP_ORG_REMOVE:   { format(p, sizeof p, "%s", input); OrgMakni(playerid, p); }
        case AP_ORG_SKIN_ADD: { format(p, sizeof p, "%d dodaj %s", gApOrg[playerid], input); OrgSkin(playerid, p); }
        case AP_ORG_SKIN_DEL: { format(p, sizeof p, "%d ukloni %s", gApOrg[playerid], input); OrgSkin(playerid, p); }
        case AP_ORG_VEH:      { format(p, sizeof p, "%d %s", gApOrg[playerid], input); OrgVozilo(playerid, p); }
        case AP_ORG_BOJA:     { format(p, sizeof p, "%s", input); OrgPostaviBoju(playerid, gApOrg[playerid], p); }
    }
}

DLG:apanel(playerid, response, listitem)
{
    if (!response) return ShowAdminPanel(playerid);
    if (listitem < 0 || listitem >= sizeof gApKatStavke[] || gApKatStavke[gApKatOdabrana[playerid]][listitem] == -1) return 1;
    return OtvoriStavku(playerid, gApKatStavke[gApKatOdabrana[playerid]][listitem]);
}

static OtvoriStavku(playerid, stavka)
{
    new empty[1];
    if (!ProvjeriOvlasti(playerid, gApLevel[stavka])) return ShowAdminPanel(playerid);
    switch (stavka)
    {
        case 0: return ShowUnos(playerid, AP_KICK, T(playerid, "Unesite: [id/ime] [razlog]"));
        case 1: return ShowUnos(playerid, AP_BAN, T(playerid, "Unesite: [id/ime] [dani, 0 = trajno] [razlog]"));
        case 2: return ShowUnos(playerid, AP_UNBAN, T(playerid, "Unesite tocno ime igraca:"));
        case 3: return ShowUnos(playerid, AP_VEH, T(playerid, "Unesite: [model 400-611] [boja1] [boja2]"));
        case 4: AdminObrisiVozilo(playerid);
        case 5: cmd_admini(playerid, empty);
        case 6: return ShowPopisOrg(playerid);
        case 11: return ShowPopisTer(playerid);
        case 13: return ShowTaksiStanice(playerid);
        case 14: return ShowKurve(playerid);
        case 15: return ShowKamione(playerid, ORG_VATROGASCI);
        case 16: return ShowKamione(playerid, ORG_MEDICINSKA);
        case 17: return ShowPumpe(playerid);
        case 18: return ShowTrgovine(playerid);
        case 19: return ShowSaloni(playerid);
        case 20: return ShowOpstinaAdmin(playerid);
        case 21: return ShowPijacaAdmin(playerid);
        case 23: return ShowMehanicare(playerid);
        case 24: return ShowOruzarnice(playerid);
        case 25: return ShowOdjece(playerid);
        case 26: return ShowKuceAdmin(playerid);
        case 27: return ShowTuningAdmin(playerid);
        case 28: return ShowGarazeAdmin(playerid);
        case 29: return ShowNamjestaje(playerid);
        case 30: return ShowKazino(playerid);
        case 31: return ShowBanke(playerid);
        case 32: return ShowZlatare(playerid);
        case 33: return ShowKafici(playerid);
        case 34: return ShowBilijari(playerid);
        case 35: return ShowKosevi(playerid);
        case 36: return ShowArkade(playerid);
        case 37: return ShowPikado(playerid);
        case 38: return ShowKuglane(playerid);
        case 39: return ShowAntiCheat(playerid);
        case 40: return ShowDrogaAdmin(playerid);
        case 41: return ShowKampove(playerid);
        case 42: return ShowStandoveAdmin(playerid);
        case 43: return ShowNpcGustoca(playerid);
        case 44: return ShowRibarAdmin(playerid);
        case 45: return ShowRestoranAdmin(playerid);
        case 46: return ShowSkladisteAdmin(playerid);
        case 47: return ShowRepoAdmin(playerid);
        case 48: return ShowProvalaAdmin(playerid);
        case 49: return ShowPrijevozAdmin(playerid);
        case 50: return ShowVrtlarAdmin(playerid);
        case 51: return ShowSmetlarAdmin(playerid);
        case 52: return ShowJamcevinaAdmin(playerid);
        case 53: return AdminRespawnPokreni(playerid);
        case 22: return ShowUnos(playerid, AP_BROJ, T(playerid, "Unesite: [id/ime] [novi broj, 7 znamenki]"));
        case 12: return ShowUnos(playerid, AP_PREMIUM, T(playerid, "Unesite: [id/ime] [1 = daj, 0 = makni]"));
        case 7: return ShowUnos(playerid, AP_MONEY, T(playerid, "Unesite: [id/ime] [iznos, negativan oduzima]"));
        case 8:
        {
            new body[1024] = "Predmeti:\n", row[64];
            new len = strlen(body);
            for (new i = 0; i < BROJ_ITEMA; i++)
            {
                if (!PredmetZaAdmina(i)) continue;
                format(row, sizeof row, T(playerid, "  %d - %s (najvise %d %s)"), i, T(playerid, gItems[i][ITEM_NAME]), gItems[i][ITEM_MAX], T(playerid, gItems[i][ITEM_UNIT]));
                DodajStupac(body, len, row);
            }
            strcat(body, "\nUnesite: [id/ime] [predmet] [kolicina, negativna oduzima]");
            return ShowUnos(playerid, AP_ITEM, body);
        }
        case 9:
        {
            new body[TEKST_LEN];
            format(body, sizeof body, T(playerid, "Unesite: [id/ime] [razina 0-%d]\nZa offline igraca unesite puno ime."), MAX_ADMIN_LEVEL);
            return ShowUnos(playerid, AP_SETADMIN, body);
        }
        case 10:
        {
            new body[512] = "Trenutni nazivi:\n", row[48];
            new len = strlen(body);
            for (new i = 1; i <= MAX_ADMIN_LEVEL; i++)
            {
                format(row, sizeof row, T(playerid, "  %d - %s"), i, gRankName[i]);
                DodajStupac(body, len, row);
            }
            strcat(body, "\nUnesite: [razina] [novi naziv]");
            return ShowUnos(playerid, AP_RANKNAME, body);
        }
    }
    return ShowKategoriju(playerid);
}

DLG:apanel_orgovi(playerid, response, listitem)
{
    if (!response) return ShowAdminPanel(playerid);
    if (listitem == 0)
        return PrikaziDialog(playerid, DLG_APANEL_TIP_ORG, DIALOG_STYLE_LIST, T(playerid, "Tip nove organizacije"), T(playerid, "Banda\nMafija\nLegalna\nLSPD\nVatrogasci i hitna pomoc\nTaksi sluzba\nMehanicari"), T(playerid, "Dalje"), T(playerid, "Natrag"));
    if (listitem == 1)
    {
        OrgUkloniVozilo(playerid);
        return ShowPopisOrg(playerid);
    }
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT id FROM orgs ORDER BY id LIMIT 1 OFFSET %d", listitem - AP_ORG_LIST_FIXED);
    gApOrg[playerid] = DB_GetRowCount(res) ? DB_GetFieldInt(res, 0) : 0;
    DB_FreeResultSet(res);
    return ShowIzbornikOrg(playerid);
}

DLG:apanel_tip_org(playerid, response, listitem)
{
    if (!response) return ShowPopisOrg(playerid);
    gApOrg[playerid] = listitem >= ORG_MEDICINSKA ? listitem + 1 : listitem;
    return ShowUnos(playerid, AP_ORG_CREATE, T(playerid, "Unesite ime nove organizacije:"));
}

DLG:apanel_org(playerid, response, listitem)
{
    if (!response) return ShowPopisOrg(playerid);
    switch (listitem)
    {
        case 0: return ShowUnos(playerid, AP_ORG_LEADER, T(playerid, "Unesite id/ime novog lidera (mora biti online):"));
        case 1: return ShowUnos(playerid, AP_ORG_REMOVE, T(playerid, "Unesite id/ime clana (offline: tocno ime):"));
        case 2: return ShowUnos(playerid, AP_ORG_SKIN_ADD, T(playerid, "Unesite ID skina (0-311) koji dodajete:"));
        case 3: return ShowUnos(playerid, AP_ORG_SKIN_DEL, T(playerid, "Unesite ID skina (0-311) koji uklanjate:"));
        case 4: return ShowUnos(playerid, AP_ORG_VEH, T(playerid, "Vozilo se parkira na vasem mjestu.\nUnesite: [model 400-611] [boja1] [boja2]"));
        case 6: return ShowHqIzbor(playerid, gApOrg[playerid]);
        case 7: return ShowUnos(playerid, AP_ORG_BOJA, T(playerid, "Unesite boju u hex obliku, npr. FF0000:"));
        case 5:
        {
            new name[MAX_ORG_NAME], body[160];
            if (!GetOrgIme(gApOrg[playerid], name)) return ShowPopisOrg(playerid);
            format(body, sizeof body, T(playerid, "Obrisati organizaciju '%s'?\nSvi clanovi, skinovi i vozila bit ce uklonjeni."), name);
            return PrikaziDialog(playerid, DLG_APANEL_BRISANJE_ORG, DIALOG_STYLE_MSGBOX, T(playerid, "Brisanje organizacije"), body, T(playerid, "Obrisi"), T(playerid, "Natrag"));
        }
    }
    return ShowIzbornikOrg(playerid);
}

DLG:apanel_brisanje_org(playerid, response)
{
    new p[16];
    if (!response) return ShowIzbornikOrg(playerid);
    format(p, sizeof p, "%d", gApOrg[playerid]);
    ObrisiOrg(playerid, p);
    return ShowPopisOrg(playerid);
}

DLG:apanel_unos(playerid, response, const inputtext[])
{
    new action = gApAction[playerid];
    gOrgNova = 0;
    if (response && inputtext[0]) Akcija(playerid, action, inputtext);
    if (action == AP_TER_KREIRAJ) return ShowPopisTer(playerid);
    if (action == AP_TER_VLASNIK) return ShowTerMeni(playerid);
    if (action == AP_ORG_CREATE)
    {
        if (!gOrgNova) return ShowPopisOrg(playerid);
        gApOrg[playerid] = gOrgNova;
        return ShowHqIzbor(playerid, gOrgNova);
    }
    if (action >= AP_ORG_CREATE) return ShowIzbornikOrg(playerid);
    if (response && action == AP_VEH) return 1;
    return ShowKategoriju(playerid);
}

CMD:freeze(playerid, params[])
{
    new idx = 0, p1[32];
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /freeze [id/ime]"));
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    gAdminZamrznut[target] = true;
    TogglePlayerControllable(target, false);
    ObavijestInfo(target, T(target, "Admin"), T(target, "Admin vas je zamrznuo."));
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Zamrznuli ste igraca %s."), GetRPIme(target));
}

CMD:unfreeze(playerid, params[])
{
    new idx = 0, p1[32];
    if (!ProvjeriOvlasti(playerid, ALVL_KICK)) return 1;
    if (!SljedeciParam(params, idx, p1)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /unfreeze [id/ime]"));
    new target = FindPlayer(p1);
    if (target == INVALID_PLAYER_ID || !gUlogiran[target]) return SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Igrac nije pronaden."));
    gAdminZamrznut[target] = false;
    TogglePlayerControllable(target, true);
    ObavijestInfo(target, T(target, "Admin"), T(target, "Admin vas je odmrznuo."));
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Odmrznuli ste igraca %s."), GetRPIme(target));
}

#define NPC_ZADANO 100

static gNpcPromet = NPC_ZADANO, gNpcPjesaci = NPC_ZADANO, gNpcUredi[MAX_PLAYERS];

InitNpcGustoca()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "CREATE TABLE IF NOT EXISTS npc_settings (k TEXT PRIMARY KEY, v INTEGER NOT NULL)"));
    new DBResult:res = DB_ExecuteQuery(gDB, "SELECT k, v FROM npc_settings");
    for (new r = 0, n = DB_GetRowCount(res); r < n; r++, DB_SelectNextRow(res))
    {
        new k[16];
        DB_GetFieldString(res, 0, k, sizeof k);
        if (!strcmp(k, "promet")) gNpcPromet = DB_GetFieldInt(res, 1);
        else if (!strcmp(k, "pjesaci")) gNpcPjesaci = DB_GetFieldInt(res, 1);
    }
    DB_FreeResultSet(res);
    Lik_Gustoca(gNpcPromet, gNpcPjesaci);
}

static NpcGustocaSpremi()
{
    DB_FreeResultSet(DB_ExecuteQuery(gDB, "INSERT OR REPLACE INTO npc_settings (k, v) VALUES ('promet', %d), ('pjesaci', %d)", gNpcPromet, gNpcPjesaci));
    Lik_Gustoca(gNpcPromet, gNpcPjesaci);
}

ShowNpcGustoca(playerid)
{
    new list[256];
    format(list, sizeof list, T(playerid, "Vozila (promet): %d%%\nPjesaci: %d%%\n{8AB4F8}Vrati zadano (100%%)"), gNpcPromet, gNpcPjesaci);
    return PrikaziDialog(playerid, DLG_NPC_GUSTOCA, DIALOG_STYLE_LIST, T(playerid, "NPC gustoca"), list, T(playerid, "Odaberi"), T(playerid, "Natrag"));
}

DLG:npc_gustoca(playerid, response, listitem)
{
    if (!response) return ShowKategoriju(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_MANAGE)) return 1;
    if (listitem == 2)
    {
        gNpcPromet = gNpcPjesaci = NPC_ZADANO;
        NpcGustocaSpremi();
        SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "NPC gustoca vracena na zadano."));
        return ShowNpcGustoca(playerid);
    }
    if (listitem < 0 || listitem > 1) return 1;
    gNpcUredi[playerid] = listitem;
    return PrikaziDialog(playerid, DLG_NPC_GUSTOCA_UNOS, DIALOG_STYLE_INPUT, T(playerid, "NPC gustoca"), T(playerid, "Unesite postotak (10 - 300, zadano je 100):"), T(playerid, "Spremi"), T(playerid, "Natrag"));
}

DLG:npc_gustoca_unos(playerid, response, const inputtext[])
{
    if (!response) return ShowNpcGustoca(playerid);
    if (!ProvjeriOvlasti(playerid, ALVL_MANAGE)) return 1;
    new v = strval(inputtext);
    if (!ProvjeriBroj(inputtext) || v < 10 || v > 300)
    {
        SendClientMessage(playerid, COLOR_ERROR, T(playerid, "Vrijednost mora biti izmedu %d i %d."), 10, 300);
        return ShowNpcGustoca(playerid);
    }
    if (gNpcUredi[playerid] == 0) gNpcPromet = v;
    else gNpcPjesaci = v;
    NpcGustocaSpremi();
    SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Postavka spremljena."));
    return ShowNpcGustoca(playerid);
}

CMD:obrisivozilo(playerid, params[])
{
    if (!ProvjeriOvlasti(playerid, ALVL_VEH)) return 1;
    new idx = 0, p1[12], v = 0;
    if (SljedeciParam(params, idx, p1) && ProvjeriBroj(p1)) v = strval(p1);
    else if (IsPlayerInAnyVehicle(playerid)) v = GetPlayerVehicleID(playerid);
    else
    {
        new Float:x, Float:y, Float:z, Float:naj = 6.0;
        GetPlayerPos(playerid, x, y, z);
        for (new n = 0; n < gVozilaCount; n++)
        {
            new Float:d = GetVehicleDistanceFromPoint(gVozila[n], x, y, z);
            if (d < naj) { naj = d; v = gVozila[n]; }
        }
    }
    if (v <= 0 || v >= MAX_VEHICLES || !IsValidVehicle(v)) return SendClientMessage(playerid, COLOR_INFO, T(playerid, "Koristenje: /obrisivozilo [id vozila] (ili sjedite u vozilu / stanite do njega)"));
    if (VlasnikVozila(v))
    {
        VlasnikOtpad(v);
        return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Privatno vozilo %d obrisano."), v);
    }
    if (gOrgVehOrg[v])
    {
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM vehicle_trunks WHERE veh = %d", gOrgVehDb[v]));
        DB_FreeResultSet(DB_ExecuteQuery(gDB, "DELETE FROM org_vehicles WHERE id = %d", gOrgVehDb[v]));
        gOrgVehOrg[v] = 0;
        DestroyVehicle(v);
        return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Vozilo organizacije %d obrisano."), v);
    }
    DestroyVehicle(v);
    return SendClientMessage(playerid, COLOR_ADMIN, T(playerid, "Vozilo %d obrisano."), v);
}
