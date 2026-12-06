MapaHarborDepotUkloni(playerid)
{
    RemoveBuildingForPlayer(playerid, 5137, 2005.250, -2137.459, 16.515, 0.250);
    RemoveBuildingForPlayer(playerid, 5195, 2005.250, -2137.459, 16.515, 0.250);
    RemoveBuildingForPlayer(playerid, 5135, 2109.530, -2163.909, 16.789, 0.250);
    RemoveBuildingForPlayer(playerid, 5196, 2109.530, -2163.909, 16.789, 0.250);
}

MapaHarborDepot()
{
    gMapaInt = 0;
    new STREAMER_TAG_OBJECT:tmpobjid;
    tmpobjid = CreateDynamicObjectEx(5137, 2005.250000, -2137.459960, 16.515600, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 16093, "a51_ext", "corugwall_sandy", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 2, 6404, "beafron1_law2", "venshops02_law", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 3, 16093, "a51_ext", "corugwall_sandy", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 4, 1736, "cj_ammo", "CJ_Black_metal", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 5, 1736, "cj_ammo", "CJ_Black_metal", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 6, 9514, "711_sfw", "ws_carpark2", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(5135, 2109.530029, -2163.909912, 16.789100, 0.000000, 0.000000, -0.000009, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 3, 10101, "2notherbuildsfe", "Bow_Abpave_Gen", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 8, 9514, "711_sfw", "ws_carpark2", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 9, 3820, "boxhses_sfsx", "ws_green_wall1", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 10, 10252, "chgatedes", "corrugated2", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2109.860107, -2146.081298, 18.943309, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2109.860107, -2134.967773, 18.943309, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2099.410644, -2124.974121, 18.943309, 0.000000, 0.000000, 180.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2079.089355, -2124.974121, 18.943309, 0.000000, 0.000000, 180.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2058.720458, -2124.974121, 18.943309, 0.000000, 0.000000, 180.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2051.289062, -2124.974121, 18.943309, 0.000000, 0.000000, 180.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2099.410644, -2156.539794, 18.943309, 0.000000, -0.000007, 179.999954, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2079.089355, -2156.539794, 18.943309, 0.000000, -0.000007, 179.999954, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2073.555908, -2156.539794, 18.943309, 0.000000, -0.000007, 179.999954, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8674, 2063.572753, -2151.362304, 18.957752, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2030.420898, -2120.180908, 18.943309, 0.000000, 0.000000, 180.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2024.849487, -2120.180908, 18.943309, 0.000000, 0.000000, 180.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2014.808105, -2130.621582, 18.943309, 0.000000, 0.000000, 270.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(8673, 2014.808105, -2134.394775, 18.943309, 0.000000, 0.000000, 270.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4714, "lanlacma_tr_lan2", "sl_galleryrail1", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(3934, 2096.046142, -2133.130859, 18.911233, 0.000007, 0.000000, 89.999977, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "black64", 0xFFFFFFFF);
    tmpobjid = CreateDynamicObjectEx(3934, 2096.046142, -2147.861328, 18.911233, 0.000007, 0.000000, 89.999977, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "black64", 0xFFFFFFFF);
    tmpobjid = CreateDynamicObjectEx(19481, 2035.383300, -2119.940673, 16.121700, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "HARBOR", 130, "Impact", 50, 1, 0xFF000000, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2037.708618, -2119.948486, 14.703531, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "STATION |", 130, "Impact", 150, 1, 0xFF000000, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(3934, 2075.553710, -2133.130859, 18.911233, 0.000022, 0.000000, 89.999931, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "black64", 0xFFFFFFFF);
    tmpobjid = CreateDynamicObjectEx(3934, 2075.553710, -2147.861328, 18.911233, 0.000022, 0.000000, 89.999931, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "black64", 0xFFFFFFFF);
    tmpobjid = CreateDynamicObjectEx(3934, 2051.768798, -2133.130859, 18.911233, 0.000015, 0.000000, 89.999954, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "black64", 0xFFFFFFFF);
    tmpobjid = CreateDynamicObjectEx(3934, 2027.001342, -2133.130859, 18.911233, 0.000022, 0.000000, 89.999931, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "black64", 0xFFFFFFFF);
    tmpobjid = CreateDynamicObjectEx(3934, 2027.001342, -2147.861328, 18.911233, 0.000022, 0.000000, 89.999931, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 10765, "airportgnd_sfse", "black64", 0xFFFFFFFF);
    tmpobjid = CreateDynamicObjectEx(19482, 2033.848999, -2119.948486, 14.963537, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "Los Santos", 130, "Impact", 70, 0, 0xFF000000, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2030.088867, -2119.948486, 14.963537, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "Police Department", 130, "Impact", 70, 0, 0xFF000000, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2033.020996, -2119.948486, 14.443536, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "Air Division Depot", 130, "Impact", 70, 0, 0xFF000000, 0x00000000, 1);
}
