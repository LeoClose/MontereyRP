#define BRODOVI_BROJ        10
#define BRODOVI_DIJELOVA    10
#define BRODOVI_PRISTAN_S   20
#define BRODOVI_DALEKO      1500.0

static const gBrodoviFlota[BRODOVI_BROJ] = { 0, 0, 1, 1, 1, 2, 2, 3, 3, 3 };
static gBrodoviObj[BRODOVI_BROJ][BRODOVI_DIJELOVA], gBrodoviLukaSad[BRODOVI_BROJ], gBrodoviCilj[BRODOVI_BROJ], gBrodoviRuta[BRODOVI_BROJ], gBrodoviKorak[BRODOVI_BROJ], gBrodoviKreni[BRODOVI_BROJ];
static bool:gBrodoviPlovi[BRODOVI_BROJ], bool:gBrodoviParno[BRODOVI_BROJ], Float:gBrodoviPoz[BRODOVI_BROJ][3], bool:gBrodoviZauzeto[BRODOVI_LUKA], bool:gBrodoviIma;

static BrodoviDioPoz(b, d, const Float:poza[], bool:parno, &Float:x, &Float:y, &Float:z, &Float:rz)
{
    new i = gBrodoviTipOd[gBrodoviFlota[b]] + d, Float:c = floatcos(poza[2], degrees), Float:s = floatsin(poza[2], degrees);
    x = poza[0] + gBrodoviDio[i][1] * c - gBrodoviDio[i][2] * s;
    y = poza[1] + gBrodoviDio[i][1] * s + gBrodoviDio[i][2] * c;
    z = gBrodoviDio[i][3] + (parno ? 0.05 : 0.0);
    rz = poza[2] + gBrodoviDio[i][4];
}

static BrodoviNamjesti(b)
{
    new Float:x, Float:y, Float:z, Float:rz;
    for (new d = 0; d < gBrodoviTipBroj[gBrodoviFlota[b]]; d++)
    {
        BrodoviDioPoz(b, d, gBrodoviPoz[b], gBrodoviParno[b], x, y, z, rz);
        Objekt_PostaviRot(gBrodoviObj[b][d], 0.0, 0.0, rz);
    }
}

BrodoviStvori()
{
    new redom[BRODOVI_LUKA], sad = gettime();
    for (new l = 0; l < BRODOVI_LUKA; l++) redom[l] = l;
    for (new l = BRODOVI_LUKA - 1; l > 0; l--)
    {
        new k = random(l + 1), t = redom[l];
        redom[l] = redom[k];
        redom[k] = t;
    }
    for (new b = 0; b < BRODOVI_BROJ && b < BRODOVI_LUKA; b++)
    {
        new l = redom[b], Float:x, Float:y, Float:z, Float:rz;
        gBrodoviLukaSad[b] = l;
        gBrodoviZauzeto[l] = true;
        gBrodoviPoz[b][0] = gBrodoviLuka[l][0];
        gBrodoviPoz[b][1] = gBrodoviLuka[l][1];
        gBrodoviPoz[b][2] = gBrodoviLuka[l][2];
        gBrodoviParno[b] = false;
        gBrodoviPlovi[b] = false;
        gBrodoviKreni[b] = sad + 5 + random(90);
        for (new d = 0; d < gBrodoviTipBroj[gBrodoviFlota[b]]; d++)
        {
            BrodoviDioPoz(b, d, gBrodoviPoz[b], false, x, y, z, rz);
            gBrodoviObj[b][d] = Objekt_Stvori(floatround(gBrodoviDio[gBrodoviTipOd[gBrodoviFlota[b]] + d][0]), x, y, z, 0.0, 0.0, rz, 0, 0, -1, BRODOVI_DALEKO, 1);
        }
    }
    gBrodoviIma = true;
}

static BrodoviKorak(b)
{
    new r = gBrodoviRuta[b];
    if (gBrodoviKorak[b] >= gBrodoviRutaBroj[r])
    {
        gBrodoviPlovi[b] = false;
        gBrodoviLukaSad[b] = gBrodoviCilj[b];
        gBrodoviPoz[b][2] = gBrodoviLuka[gBrodoviCilj[b]][2];
        BrodoviNamjesti(b);
        gBrodoviKreni[b] = gettime() + BRODOVI_PRISTAN_S + random(10);
        return;
    }
    new i = gBrodoviRutaOd[r] + gBrodoviKorak[b]++, Float:stara[3], Float:nova[3], Float:trajanje = gBrodoviPoza[i][3];
    stara = gBrodoviPoz[b];
    nova[0] = gBrodoviPoza[i][0];
    nova[1] = gBrodoviPoza[i][1];
    nova[2] = gBrodoviPoza[i][2];
    if (trajanje < 0.25) trajanje = 0.25;
    new bool:parno = !gBrodoviParno[b];
    for (new d = 0; d < gBrodoviTipBroj[gBrodoviFlota[b]]; d++)
    {
        new Float:x0, Float:y0, Float:z0, Float:x, Float:y, Float:z, Float:rz;
        BrodoviDioPoz(b, d, stara, gBrodoviParno[b], x0, y0, z0, rz);
        BrodoviDioPoz(b, d, nova, parno, x, y, z, rz);
        new Float:put = VectorSize(x - x0, y - y0, z - z0);
        Objekt_Pomakni(gBrodoviObj[b][d], x, y, z, put / trajanje, 0.0, 0.0, rz);
    }
    gBrodoviParno[b] = parno;
    gBrodoviPoz[b] = nova;
}

static BrodoviKreni(b)
{
    new sad = gBrodoviLukaSad[b], suma = 0;
    for (new l = 0; l < BRODOVI_LUKA; l++) if (l != sad && !gBrodoviZauzeto[l]) suma += gBrodoviLukaTezina[l];
    if (!suma)
    {
        gBrodoviKreni[b] = gettime() + 10;
        return;
    }
    new r = random(suma), cilj = -1;
    for (new l = 0; l < BRODOVI_LUKA; l++)
    {
        if (l == sad || gBrodoviZauzeto[l]) continue;
        r -= gBrodoviLukaTezina[l];
        if (r < 0)
        {
            cilj = l;
            break;
        }
    }
    gBrodoviZauzeto[sad] = false;
    gBrodoviZauzeto[cilj] = true;
    gBrodoviCilj[b] = cilj;
    gBrodoviRuta[b] = sad * BRODOVI_LUKA + cilj;
    gBrodoviKorak[b] = 0;
    gBrodoviPlovi[b] = true;
    gBrodoviPoz[b][2] = gBrodoviLuka[sad][2];
    BrodoviNamjesti(b);
    BrodoviKorak(b);
}

BrodoviTick()
{
    if (!gBrodoviIma) return;
    new sad = gettime();
    for (new b = 0; b < BRODOVI_BROJ; b++) if (!gBrodoviPlovi[b] && sad >= gBrodoviKreni[b]) BrodoviKreni(b);
}

bool:BrodoviPomaknut(objectid)
{
    if (!gBrodoviIma) return false;
    for (new b = 0; b < BRODOVI_BROJ; b++)
    {
        if (gBrodoviObj[b][0] != objectid) continue;
        if (gBrodoviPlovi[b]) BrodoviKorak(b);
        return true;
    }
    return false;
}
