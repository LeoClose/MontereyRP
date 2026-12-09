#if defined _mikser_included
	#endinput
#endif
#define _mikser_included

native Zvuk_Adresa(const url[]);
native ZvukStanicaUrl(id, const url[]) = Zvuk_Stanica;
native ZvukSpawn(playerid) = Zvuk_Spawn;
native ZvukKlip(playerid, const klip[], Float:jacina) = Zvuk_Klip;
native ZvukTocka(Float:x, Float:y, Float:z, vw, unutra, const klip[], Float:domet, Float:jacina = 1.0) = Zvuk_Tocka;
native ZvukBlizu(playerid, const klip[], Float:domet, Float:jacina = 1.0) = Zvuk_Blizu;
native ZvukSlusa(playerid, stanica, bool:okolina) = Zvuk_Slusa;
native ZvukIzvor(id, Float:x, Float:y, Float:z, vw, stanica, Float:domet, Float:jacina, vozilo, igrac) = Zvuk_Izvor;
native ZvukIzvorMakni(id) = Zvuk_IzvorMakni;
