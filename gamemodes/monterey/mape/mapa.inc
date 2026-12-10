new gMapaInt, gMapaSvijet = -1, bool:gMapaBezSitnih, bool:gMapaBezKolizije;

static const gMapaVeliki[] = { 8650, 8661, 14793, 18762, 18763, 18764, 18765, 18766, 18980, 18981, 19325, 19357, 19358, 19376, 19377, 19378, 19379, 19445, 19446, 19447, 19448, 19449, 19450, 19451, 19452, 19453, 19454, 19455, 19456, 19457, 19458, 19459, 19460, 19461, 19462, 19463, 19464, 19466, 19531, 19545, 19548, 19550 };

#define MAPA_DALEKO         1500.0
#define MAPA_VIDLJIVO       600

static const gMapaDaleko[] = { 620, 694, 716, 729, 732, 1260, 3509, 3636, 3661, 3783, 3997, 4005, 4028, 4182, 4199, 4565, 4590, 4681, 4810, 4811, 4812, 4813, 4823, 4851, 4852, 4875, 5474, 5859, 6035, 6038, 6039, 6057, 6058, 6113, 6127, 6199, 6203, 6966, 7245, 7315, 7533, 7534, 7586, 8408, 8409, 8578, 8640, 8652, 8661, 8673, 9070, 9132, 10975, 11008, 11095, 11504, 16335, 17533, 17549, 18268, 18850, 18980, 18981, 19129, 19536, 19913 };

static const gMapaSitni[] = { 3509, 8661, 8673 };

static const gMapaDomet[][3] = {
    { 694, 375, 1 }, { 3483, 274, 1 }, { 3486, 274, 1 }, { 3584, 276, 1 }, { 3603, 275, 1 }, { 4005, 284, 1 },
    { 4028, 291, 1 }, { 4101, 339, 1 }, { 4103, 336, 1 }, { 4176, 273, 1 }, { 4182, 322, 1 }, { 4565, 286, 1 },
    { 4590, 1606, 2 }, { 4681, 310, 1 }, { 4683, 306, 1 }, { 4810, 1664, 2 }, { 4811, 306, 1 }, { 4812, 322, 1 },
    { 4813, 321, 1 }, { 4823, 1641, 2 }, { 4851, 1665, 2 }, { 4852, 1682, 2 }, { 4853, 295, 1 }, { 4865, 1683, 2 },
    { 4866, 1668, 2 }, { 4867, 1640, 2 }, { 4869, 1637, 2 }, { 4875, 1701, 2 }, { 5002, 1630, 2 }, { 5003, 1660, 2 },
    { 5004, 1673, 2 }, { 5135, 303, 1 }, { 5137, 291, 1 }, { 5144, 311, 1 }, { 5173, 302, 1 }, { 5182, 281, 1 },
    { 5402, 344, 1 }, { 5403, 318, 1 }, { 5425, 299, 1 }, { 5458, 1082, 2 }, { 5459, 1068, 2 }, { 5461, 1055, 2 },
    { 5474, 1615, 2 }, { 5476, 1051, 2 }, { 5490, 340, 1 }, { 5494, 301, 1 }, { 5507, 281, 1 }, { 5628, 277, 1 },
    { 5631, 290, 1 }, { 5640, 1075, 2 }, { 5677, 1065, 2 }, { 5859, 314, 1 }, { 5875, 309, 1 }, { 6035, 324, 1 },
    { 6038, 308, 1 }, { 6039, 284, 1 }, { 6057, 274, 1 }, { 6058, 281, 1 }, { 6063, 301, 1 }, { 6113, 309, 1 },
    { 6127, 343, 1 }, { 6132, 324, 1 }, { 6138, 294, 1 }, { 6199, 286, 1 }, { 6203, 1600, 2 }, { 6322, 323, 1 },
    { 6329, 315, 1 }, { 6334, 317, 1 }, { 6428, 345, 1 }, { 6966, 309, 1 }, { 7245, 294, 1 }, { 7533, 284, 1 },
    { 7534, 284, 1 }, { 7662, 274, 1 }, { 8038, 347, 1 }, { 8661, 272, 1 }, { 10376, 286, 1 }, { 11008, 272, 1 },
    { 11095, 289, 1 }, { 11556, 388, 1 }, { 11696, 1690, 2 }, { 13691, 330, 1 }, { 16119, 340, 1 }, { 16335, 307, 1 },
    { 17533, 304, 1 }, { 17545, 289, 1 }, { 17552, 272, 1 }, { 17575, 275, 1 }, { 17597, 1610, 2 }, { 17612, 306, 1 },
    { 17613, 282, 1 }, { 17615, 290, 1 }, { 17616, 285, 1 }, { 17618, 293, 1 }, { 17626, 307, 1 }, { 17632, 317, 1 },
    { 17640, 311, 1 }, { 17645, 336, 1 }, { 17878, 274, 1 }, { 17886, 302, 1 }, { 17887, 320, 1 }, { 18228, 388, 1 },
    { 18268, 384, 1 }, { 18850, 276, 1 }, { 19533, 681, 1 }, { 19536, 718, 1 }, { 19913, 374, 1 }
};

new gMapaStatikBroj;

MapaVidljivo()
{
    Objekt_Maksimum(MAPA_VIDLJIVO + gMapaStatikBroj);
}

static MapaDomet(model)
{
    new lo = 0, hi = sizeof gMapaDomet - 1;
    while (lo <= hi)
    {
        new mid = (lo + hi) / 2;
        if (gMapaDomet[mid][0] == model) return mid;
        if (gMapaDomet[mid][0] < model) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

static bool:MapaDaleko(model)
{
    if (gMapaBezSitnih) for (new i = 0; i < sizeof gMapaSitni; i++) if (gMapaSitni[i] == model) return false;
    new lo = 0, hi = sizeof gMapaDaleko - 1;
    while (lo <= hi)
    {
        new mid = (lo + hi) / 2;
        if (gMapaDaleko[mid] == model) return true;
        if (gMapaDaleko[mid] < model) lo = mid + 1;
        else hi = mid - 1;
    }
    return false;
}

static MapaPrioritet(model)
{
    for (new i = 0; i < sizeof gMapaVeliki; i++) if (gMapaVeliki[i] == model) return 1;
    return 0;
}

static STREAMER_TAG_OBJECT:MapaStvori(model, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz)
{
    new d = MapaDomet(model);
    if (!gMapaInt && d != -1 && gMapaDomet[d][2] > 1) return Objekt_Stvori(model, x, y, z, rx, ry, rz, gMapaSvijet, 0, -1, float(gMapaDomet[d][1]), gMapaDomet[d][2]);
    if (!gMapaInt && MapaDaleko(model)) return Objekt_Stvori(model, x, y, z, rx, ry, rz, -1, 0, -1, MAPA_DALEKO, 1);
    return Objekt_Stvori(model, x, y, z, rx, ry, rz, gMapaSvijet, gMapaInt, -1, -1.0, MapaPrioritet(model));
}

STREAMER_TAG_OBJECT:MapaObjekt(model, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, Float:stream = 300.0, Float:draw = 300.0)
{
    new kolizija = gMapaBezKolizije ? 0 : Kolizija_Dodaj(model, x, y, z, rx, ry, rz);
    #pragma unused stream, draw
    new STREAMER_TAG_OBJECT:o = MapaStvori(model, x, y, z, rx, ry, rz);
    if (kolizija) Objekt_PostaviDodatak(o, kolizija);
    return o;
}

MapaUkloni(playerid, model, Float:x, Float:y, Float:z, Float:radius)
{
    if (playerid == INVALID_PLAYER_ID) return Kolizija_Ukloni(model, x, y, z, radius);
    return RemoveBuildingForPlayer(playerid, model, x, y, z, radius);
}

MapaStatik(model, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, Float:udaljenost = 0.0)
{
    #pragma unused udaljenost
    new STREAMER_TAG_OBJECT:o = MapaStvori(model, x, y, z, rx, ry, rz);
    if (!Objekt_Postoji(o)) return INVALID_OBJECT_ID;
    gMapaStatikBroj++;
    return _:o;
}

MapaStatikMaterijal(objectid, materialindex, modelid, const txd[], const tekstura[], boja = 0)
{
    return Objekt_Materijal(STREAMER_TAG_OBJECT:objectid, materialindex, modelid, txd, tekstura, boja);
}

MapaStatikTekst(objectid, const tekst[], materialindex = 0, OBJECT_MATERIAL_SIZE:velicina = OBJECT_MATERIAL_SIZE_256x128, const font[] = "Arial", fontsize = 24, bool:bold = true, boja = 0xFFFFFFFF, pozadina = 0, OBJECT_MATERIAL_TEXT_ALIGN:poravnanje = OBJECT_MATERIAL_TEXT_ALIGN_LEFT)
{
    return Objekt_MaterijalTekst(STREAMER_TAG_OBJECT:objectid, materialindex, tekst, _:velicina, font, fontsize, _:bold, boja, pozadina, _:poravnanje);
}

#define CreateDynamicObjectEx MapaObjekt
#define SetDynamicObjectMaterialText Objekt_MaterijalTekst
#define SetDynamicObjectMaterial Objekt_Materijal
#define CreateObject MapaStatik
#define SetObjectMaterialText MapaStatikTekst
#define SetObjectMaterial MapaStatikMaterijal
#define RemoveBuildingForPlayer MapaUkloni
