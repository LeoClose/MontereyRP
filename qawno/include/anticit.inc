#if defined _anticit_included
    #endinput
#endif
#define _anticit_included

native bool:Ac_ProvjeriKlijent(playerid, admin);
native bool:Ac_Snimaj(playerid, bool:ukljuci);
native bool:Ac_BrzinaModela(model, kmh);
native bool:Ac_VoziloMotor(vehicleid, razina);

forward OnAcDetekcija(playerid, kod, Float:podatak);
forward OnAcKlijent(playerid, admin, odgovoreno, ukupno, maska, rezultat);
