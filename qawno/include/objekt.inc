#if defined _INC_objekt
	#endinput
#endif
#define _INC_objekt

native STREAMER_TAG_OBJECT:Objekt_Stvori(modelid, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, svijet = -1, interijer = -1, igrac = -1, Float:domet = -1.0, prioritet = 0);
native Objekt_Unisti(STREAMER_TAG_OBJECT:objekt);
native Objekt_Postoji(STREAMER_TAG_OBJECT:objekt);
native Objekt_PostaviPoz(STREAMER_TAG_OBJECT:objekt, Float:x, Float:y, Float:z);
native Objekt_Poz(STREAMER_TAG_OBJECT:objekt, &Float:x, &Float:y, &Float:z);
native Objekt_PostaviRot(STREAMER_TAG_OBJECT:objekt, Float:rx, Float:ry, Float:rz);
native Objekt_Rot(STREAMER_TAG_OBJECT:objekt, &Float:rx, &Float:ry, &Float:rz);
native Objekt_Pomakni(STREAMER_TAG_OBJECT:objekt, Float:x, Float:y, Float:z, Float:brzina, Float:rx = -1000.0, Float:ry = -1000.0, Float:rz = -1000.0);
native Objekt_Zaustavi(STREAMER_TAG_OBJECT:objekt);
native Objekt_NaVozilo(STREAMER_TAG_OBJECT:objekt, vozilo, Float:ox, Float:oy, Float:oz, Float:rx, Float:ry, Float:rz);
native Objekt_Materijal(STREAMER_TAG_OBJECT:objekt, indeks, modelid, const txd[], const tekstura[], boja = 0);
native Objekt_MaterijalTekst(STREAMER_TAG_OBJECT:objekt, indeks, const tekst[], velicina = OBJECT_MATERIAL_SIZE_256x128, const font[] = "Arial", fontVelicina = 24, bold = 1, boja = 0xFFFFFFFF, pozadina = 0, poravnanje = 0);
native Objekt_Uredi(playerid, STREAMER_TAG_OBJECT:objekt);
native Objekt_Kamera(playerid, STREAMER_TAG_OBJECT:objekt);
native Objekt_Model(STREAMER_TAG_OBJECT:objekt);
native Objekt_PostaviModel(STREAMER_TAG_OBJECT:objekt, modelid);
native Objekt_Dodatak(STREAMER_TAG_OBJECT:objekt);
native Objekt_PostaviDodatak(STREAMER_TAG_OBJECT:objekt, vrijednost);
native Float:Objekt_Domet(STREAMER_TAG_OBJECT:objekt);
native Objekt_PostaviDomet(STREAMER_TAG_OBJECT:objekt, Float:domet);
native Objekt_PostaviPrioritet(STREAMER_TAG_OBJECT:objekt, prioritet);
native Objekt_PostaviSvijet(STREAMER_TAG_OBJECT:objekt, svijet);
native Objekt_Svjetovi(STREAMER_TAG_OBJECT:objekt, const svjetovi[], broj = sizeof svjetovi);
native Objekt_UBlizini(Float:x, Float:y, Float:z, STREAMER_TAG_OBJECT:izlaz[], broj = sizeof izlaz, Float:radijus = 300.0);
native Objekt_Vidljivih(playerid);
native Objekt_Ucitaj(playerid, Float:x, Float:y, Float:z, svijet = -1, interijer = -1);
native Objekt_Maksimum(broj);

forward OnObjektPomaknut(STREAMER_TAG_OBJECT:objectid);
forward OnObjektUredjen(playerid, STREAMER_TAG_OBJECT:objectid, response, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz);
