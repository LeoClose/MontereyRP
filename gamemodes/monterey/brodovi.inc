#define BRODOVI_DIJELOVA    10
#define BRODOVI_DALEKO      3500.0
#define BRODOVI_SKOK        25.0

static gBrodoviObj[BRODOVI_BROJ][BRODOVI_DIJELOVA], gBrodoviK[BRODOVI_BROJ], gBrodoviEpoha;
static bool:gBrodoviPlovi[BRODOVI_BROJ], bool:gBrodoviParno[BRODOVI_BROJ], Float:gBrodoviPoz[BRODOVI_BROJ][3], bool:gBrodoviIma;

static Float:BrodoviSad(b)
{
    return float((GetTickCount() - gBrodoviEpoha) % gBrodoviCiklus[b]) / 1000.0;
}

static Float:BrodoviKut(Float:a, Float:b)
{
    new Float:d = b - a;
    while (d > 180.0) d -= 360.0;
    while (d < -180.0) d += 360.0;
    return d;
}

static BrodoviDioPoz(b, d, Float:px, Float:py, Float:ph, bool:parno, &Float:x, &Float:y, &Float:z, &Float:rz)
{
    new i = gBrodoviTipOd[gBrodoviFlota[b]] + d, Float:c = floatcos(ph, degrees), Float:s = floatsin(ph, degrees);
    x = px + gBrodoviDio[i][1] * c - gBrodoviDio[i][2] * s;
    y = py + gBrodoviDio[i][1] * s + gBrodoviDio[i][2] * c;
    z = gBrodoviDio[i][3] + (parno ? 0.05 : 0.0);
    rz = ph + gBrodoviDio[i][4];
}

static BrodoviTrazi(b, Float:t, &Float:x, &Float:y, &Float:h)
{
    new od = gBrodoviOd[b], n = gBrodoviBroj[b], k = gBrodoviK[b];
    if (k < 1 || k >= n || gBrodoviPoza[od + k - 1][3] > t) k = 1;
    while (k < n - 1 && gBrodoviPoza[od + k][3] <= t) k++;
    gBrodoviK[b] = k;
    new i = od + k, Float:t0 = gBrodoviPoza[i - 1][3], Float:t1 = gBrodoviPoza[i][3], Float:f = t1 > t0 ? (t - t0) / (t1 - t0) : 1.0;
    if (f < 0.0) f = 0.0;
    if (f > 1.0) f = 1.0;
    x = gBrodoviPoza[i - 1][0] + (gBrodoviPoza[i][0] - gBrodoviPoza[i - 1][0]) * f;
    y = gBrodoviPoza[i - 1][1] + (gBrodoviPoza[i][1] - gBrodoviPoza[i - 1][1]) * f;
    h = gBrodoviPoza[i - 1][2] + BrodoviKut(gBrodoviPoza[i - 1][2], gBrodoviPoza[i][2]) * f;
}

static BrodoviPostavi(b, Float:px, Float:py, Float:ph)
{
    new Float:x, Float:y, Float:z, Float:rz;
    for (new d = 0; d < gBrodoviTipBroj[gBrodoviFlota[b]]; d++)
    {
        BrodoviDioPoz(b, d, px, py, ph, gBrodoviParno[b], x, y, z, rz);
        Objekt_Zaustavi(gBrodoviObj[b][d]);
        Objekt_PostaviPoz(gBrodoviObj[b][d], x, y, z);
        Objekt_PostaviRot(gBrodoviObj[b][d], 0.0, 0.0, rz);
    }
    gBrodoviPoz[b][0] = px;
    gBrodoviPoz[b][1] = py;
    gBrodoviPoz[b][2] = ph;
}

static BrodoviDalje(b)
{
    new Float:t = BrodoviSad(b), Float:x, Float:y, Float:h;
    BrodoviTrazi(b, t, x, y, h);
    if (VectorSize(x - gBrodoviPoz[b][0], y - gBrodoviPoz[b][1], 0.0) > BRODOVI_SKOK || floatabs(BrodoviKut(gBrodoviPoz[b][2], h)) > 10.0)
        BrodoviPostavi(b, x, y, gBrodoviPoz[b][2] + BrodoviKut(gBrodoviPoz[b][2], h));
    new i = gBrodoviOd[b] + gBrodoviK[b], Float:nx = gBrodoviPoza[i][0], Float:ny = gBrodoviPoza[i][1];
    new Float:nh = gBrodoviPoz[b][2] + BrodoviKut(gBrodoviPoz[b][2], gBrodoviPoza[i][2]), Float:trajanje = gBrodoviPoza[i][3] - t;
    if (VectorSize(nx - gBrodoviPoz[b][0], ny - gBrodoviPoz[b][1], 0.0) < 0.01 && floatabs(nh - gBrodoviPoz[b][2]) < 0.01)
    {
        gBrodoviPlovi[b] = false;
        if (floatabs(gBrodoviPoz[b][2]) > 720.0) BrodoviPostavi(b, gBrodoviPoz[b][0], gBrodoviPoz[b][1], gBrodoviPoza[i][2]);
        return;
    }
    if (trajanje < 0.05) trajanje = 0.05;
    new bool:parno = !gBrodoviParno[b];
    for (new d = 0; d < gBrodoviTipBroj[gBrodoviFlota[b]]; d++)
    {
        new Float:x0, Float:y0, Float:z0, Float:x1, Float:y1, Float:z1, Float:rz;
        BrodoviDioPoz(b, d, gBrodoviPoz[b][0], gBrodoviPoz[b][1], gBrodoviPoz[b][2], gBrodoviParno[b], x0, y0, z0, rz);
        BrodoviDioPoz(b, d, nx, ny, nh, parno, x1, y1, z1, rz);
        Objekt_Pomakni(gBrodoviObj[b][d], x1, y1, z1, VectorSize(x1 - x0, y1 - y0, z1 - z0) / trajanje, 0.0, 0.0, rz);
    }
    gBrodoviParno[b] = parno;
    gBrodoviPoz[b][0] = nx;
    gBrodoviPoz[b][1] = ny;
    gBrodoviPoz[b][2] = nh;
    gBrodoviPlovi[b] = true;
}

BrodoviStvori()
{
    gBrodoviEpoha = GetTickCount();
    for (new b = 0; b < BRODOVI_BROJ; b++)
    {
        new Float:t = BrodoviSad(b), Float:px, Float:py, Float:ph, Float:x, Float:y, Float:z, Float:rz;
        gBrodoviK[b] = 1;
        BrodoviTrazi(b, t, px, py, ph);
        gBrodoviPoz[b][0] = px;
        gBrodoviPoz[b][1] = py;
        gBrodoviPoz[b][2] = ph;
        gBrodoviParno[b] = false;
        gBrodoviPlovi[b] = false;
        for (new d = 0; d < gBrodoviTipBroj[gBrodoviFlota[b]]; d++)
        {
            BrodoviDioPoz(b, d, px, py, ph, false, x, y, z, rz);
            gBrodoviObj[b][d] = Objekt_Stvori(floatround(gBrodoviDio[gBrodoviTipOd[gBrodoviFlota[b]] + d][0]), x, y, z, 0.0, 0.0, rz, 0, 0, -1, BRODOVI_DALEKO, 1);
        }
    }
    gBrodoviIma = true;
    for (new b = 0; b < BRODOVI_BROJ; b++) BrodoviDalje(b);
}

BrodoviTick()
{
    if (!gBrodoviIma) return;
    for (new b = 0; b < BRODOVI_BROJ; b++) if (!gBrodoviPlovi[b]) BrodoviDalje(b);
}

bool:BrodoviPomaknut(objectid)
{
    if (!gBrodoviIma) return false;
    for (new b = 0; b < BRODOVI_BROJ; b++)
    {
        if (gBrodoviObj[b][0] != objectid) continue;
        gBrodoviPlovi[b] = false;
        BrodoviDalje(b);
        return true;
    }
    return false;
}
