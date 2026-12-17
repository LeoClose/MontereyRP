MapaCityHallUkloni(playerid)
{
    RemoveBuildingForPlayer(playerid, 5402, 2049.870, -1400.890, 20.679, 0.250);
    RemoveBuildingForPlayer(playerid, 5578, 2049.870, -1400.890, 20.679, 0.250);
    RemoveBuildingForPlayer(playerid, 5403, 2050.070, -1401.209, 33.679, 0.250);
    RemoveBuildingForPlayer(playerid, 5579, 2050.070, -1401.209, 33.679, 0.250);
}

MapaCityHall()
{
    gMapaInt = 0;
    new tmpobjid;
    tmpobjid = CreateDynamicObjectEx(5402, 2049.870117, -1400.890014, 20.679700, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 2, 10755, "airportrminl_sfse", "ws_airportconc1", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 3, 3979, "civic01_lan", "crazy paving", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 4, 9920, "anotherbuildsfe", "grassgrn256", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 5, 19595, "lsappartments1", "carpet4-256x256", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(5403, 2050.070068, -1401.209960, 33.679698, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 9593, "hosbibalsfw", "2hospital4sfw", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 1, 9593, "hosbibalsfw", "2hospital6sfw", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 2, 7088, "casinoshops1", "hosp02_law", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 3, 9919, "grnwht_sfe", "sf_hospitaldr2", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 4, 10101, "2notherbuildsfe", "Bow_Abpave_Gen", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 5, 19480, "signsurf", "sign", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 6, 10765, "airportgnd_sfse", "black64", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 8, 10765, "airportgnd_sfse", "black64", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19482, 2032.311035, -1411.174682, 22.459377, 0.000000, 0.000000, 270.000000, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "MONTEREY", 130, "Impact", 100, 0, 0xFFFFFFFF, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2035.286010, -1411.174682, 22.459377, -0.000007, -0.000000, -89.999977, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "CITY", 130, "Impact", 100, 0, 0xFFFFFFFF, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2037.166503, -1411.174682, 22.459377, -0.000007, -0.000000, -89.999977, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "HALL", 130, "Impact", 100, 0, 0xFFFFFFFF, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2028.780517, -1411.174682, 22.459377, 0.000000, 0.000000, 270.000000, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "STATE OF", 130, "Impact", 100, 0, 0xFFFFFFFF, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2028.830566, -1411.134643, 22.459377, 0.000000, 0.000000, 270.000000, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "STATE OF", 130, "Impact", 100, 0, 0xFF000000, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2032.381103, -1411.164672, 22.459377, 0.000000, 0.000000, 270.000000, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "MONTEREY", 130, "Impact", 100, 0, 0xFF000000, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2035.346069, -1411.164672, 22.459377, -0.000007, -0.000000, -89.999977, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "CITY", 130, "Impact", 100, 0, 0xFF000000, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19482, 2037.236572, -1411.114624, 22.459377, -0.000007, -0.000000, -89.999977, 300.00, 300.00);
    SetDynamicObjectMaterialText(tmpobjid, 0, "HALL", 130, "Impact", 100, 0, 0xFF000000, 0x00000000, 1);
    tmpobjid = CreateDynamicObjectEx(19357, 2049.104980, -1406.012817, 48.645935, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 14577, "casinovault01", "dts_elevator_door", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(18850, 2069.889648, -1421.452392, 35.151920, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 9514, "711_sfw", "ws_carpark2", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 1, 10765, "airportgnd_sfse", "white", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 2, 10765, "airportgnd_sfse", "white", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 3, 10765, "airportgnd_sfse", "white", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 5, 10765, "airportgnd_sfse", "white", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(18850, 2029.749389, -1381.311767, 35.151920, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 9514, "711_sfw", "ws_carpark2", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 1, 10765, "airportgnd_sfse", "white", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 2, 19480, "signsurf", "sign", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 3, 19480, "signsurf", "sign", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 4, 19480, "signsurf", "sign", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 5, 10765, "airportgnd_sfse", "white", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 6, 19480, "signsurf", "sign", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19482, 1997.012695, -1407.241577, 20.181625, -11.300000, 0.000000, 180.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 5390, "glenpark7_lae", "ganggraf01_LA", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19357, 2040.673950, -1396.593872, 48.645935, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 14577, "casinovault01", "dts_elevator_door", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19445, 2049.893066, -1398.726684, 47.235965, 0.000000, 90.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 9514, "711_sfw", "ws_carpark2", 0xFFFFFFFF);
    CreateDynamicObjectEx(3850, 2049.883300, -1393.994628, 47.751869, 0.000000, 0.000000, 90.000000, 300.00, 300.00);
    CreateDynamicObjectEx(3850, 2051.594970, -1395.745483, 47.751869, 0.000000, 0.000000, 180.000000, 300.00, 300.00);
    CreateDynamicObjectEx(3850, 2051.574951, -1398.928588, 47.751869, 0.000000, 0.000000, 180.000000, 300.00, 300.00);
    CreateDynamicObjectEx(3850, 2051.594970, -1401.435424, 47.751869, 0.000000, 0.000000, 180.000000, 300.00, 300.00);
}
