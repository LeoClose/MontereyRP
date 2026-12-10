#if defined _INC_objekt
	#endinput
#endif
#define _INC_objekt

#if !defined FLOAT_INFINITY
	#define FLOAT_INFINITY (Float:0x7F800000)
#endif

native Objekt_Stvori(modelid, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, svijet = -1, interijer = -1, igrac = -1, Float:domet = -1.0, prioritet = 0);
native Objekt_Unisti(objekt);
native Objekt_Postoji(objekt);
native Objekt_PostaviPoz(objekt, Float:x, Float:y, Float:z);
native Objekt_Poz(objekt, &Float:x, &Float:y, &Float:z);
native Objekt_PostaviRot(objekt, Float:rx, Float:ry, Float:rz);
native Objekt_Rot(objekt, &Float:rx, &Float:ry, &Float:rz);
native Objekt_Pomakni(objekt, Float:x, Float:y, Float:z, Float:brzina, Float:rx = -1000.0, Float:ry = -1000.0, Float:rz = -1000.0);
native Objekt_Zaustavi(objekt);
native Objekt_NaVozilo(objekt, vozilo, Float:ox, Float:oy, Float:oz, Float:rx, Float:ry, Float:rz);
native Objekt_Materijal(objekt, indeks, modelid, const txd[], const tekstura[], boja = 0);
native Objekt_MaterijalTekst(objekt, indeks, const tekst[], velicina = OBJECT_MATERIAL_SIZE_256x128, const font[] = "Arial", fontVelicina = 24, bold = 1, boja = 0xFFFFFFFF, pozadina = 0, poravnanje = 0);
native Objekt_Uredi(playerid, objekt);
native Objekt_Kamera(playerid, objekt);
native Objekt_Model(objekt);
native Objekt_PostaviModel(objekt, modelid);
native Objekt_Dodatak(objekt);
native Objekt_PostaviDodatak(objekt, vrijednost);
native Float:Objekt_Domet(objekt);
native Objekt_PostaviDomet(objekt, Float:domet);
native Objekt_PostaviPrioritet(objekt, prioritet);
native Objekt_PostaviSvijet(objekt, svijet);
native Objekt_Svjetovi(objekt, const svjetovi[], broj = sizeof svjetovi);
native Objekt_UBlizini(Float:x, Float:y, Float:z, izlaz[], broj = sizeof izlaz, Float:radijus = 300.0);
native Objekt_Vidljivih(playerid);
native Objekt_Ucitaj(playerid, Float:x, Float:y, Float:z, svijet = -1, interijer = -1);
native Objekt_Maksimum(broj);
native Objekt_Osvjezi(playerid);

native Oznaka_Stvori(const tekst[], boja, Float:x, Float:y, Float:z, Float:crtanje, prikIgrac = INVALID_PLAYER_ID, prikVozilo = INVALID_VEHICLE_ID, los = 0, svijet = -1, interijer = -1, igrac = -1, Float:domet = 200.0);
native Oznaka_Unisti(oznaka);
native Oznaka_Postoji(oznaka);
native Oznaka_Tekst(oznaka, boja, const tekst[]);
native Oznaka_Prijevod(oznaka, jezik, const tekst[]);
native Oznaka_PostaviPoz(oznaka, Float:x, Float:y, Float:z);
native Oznaka_Poz(oznaka, &Float:x, &Float:y, &Float:z);
native Oznaka_Svijet(oznaka);
native Oznaka_Interijer(oznaka);
native Oznaka_SakrijZa(playerid, oznaka, bool:sakrij);
native Oznaka_Jezik(playerid, jezik);

native Pickup_Stvori(modelid, tip, Float:x, Float:y, Float:z, svijet = -1, interijer = -1, igrac = -1, Float:domet = 200.0);
native Pickup_Unisti(pickup);
native Pickup_Postoji(pickup);
native Pickup_SakrijZa(playerid, pickup, bool:sakrij);

native Ikona_Stvori(Float:x, Float:y, Float:z, tip, boja, svijet = -1, interijer = -1, igrac = -1, Float:domet = 200.0, stil = MAPICON_LOCAL);
native Ikona_Unisti(ikona);
native Ikona_Postoji(ikona);
native Ikona_PostaviPoz(ikona, Float:x, Float:y, Float:z);
native Ikona_Igraci(ikona, const igraci[], broj = sizeof igraci);
native Ikona_MakniIgraca(ikona, playerid);

native Cilj_Stvori(tip, Float:x, Float:y, Float:z, Float:nx, Float:ny, Float:nz, Float:velicina, svijet = -1, interijer = -1, igrac = -1, Float:domet = 200.0);
native Cilj_Unisti(cilj);

native Zona_Kugla(Float:x, Float:y, Float:z, Float:radijus, svijet = -1, interijer = -1, igrac = -1);
native Zona_Poligon(const Float:tocke[], Float:minz, Float:maxz, broj = sizeof tocke, svijet = -1, interijer = -1, igrac = -1);
native Zona_Unisti(zona);
native Zona_Postoji(zona);
native Zona_NaVozilo(zona, vozilo, Float:ox, Float:oy, Float:oz);
native Zona_Dodatak(zona);
native Zona_PostaviDodatak(zona, vrijednost);
native Zona_SakrijZa(playerid, zona, bool:sakrij);

native Aktor_SakrijZa(playerid, actorid, bool:sakrij);

forward OnObjektPomaknut(objectid);
forward OnZonaUsao(playerid, areaid);
forward OnZonaIzasao(playerid, areaid);
forward OnCiljUsao(playerid, checkpointid);
forward OnObjektUredjen(playerid, objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz);
