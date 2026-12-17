MapaSkateparkUkloni(playerid)
{
    RemoveBuildingForPlayer(playerid, 5390, 1919.520, -1400.900, 16.171, 0.250);
    RemoveBuildingForPlayer(playerid, 5575, 1919.520, -1400.900, 16.171, 0.250);
    RemoveBuildingForPlayer(playerid, 5415, 1916.939, -1400.890, 19.562, 0.250);
    RemoveBuildingForPlayer(playerid, 5663, 1919.449, -1400.880, 19.523, 0.250);
    RemoveBuildingForPlayer(playerid, 5400, 1913.130, -1370.500, 17.773, 0.250);
}

MapaSkatepark()
{
    gMapaInt = 0;
    new tmpobjid;
    tmpobjid = CreateDynamicObjectEx(5390, 1919.520019, -1400.900024, 16.171899, 0.000000, 0.000000, 0.000009, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 9920, "anotherbuildsfe", "grassgrn256", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 1, 9549, "beachbx_sfw", "NEWrockgrass_sfw", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 6, 10755, "airportrminl_sfse", "ws_airportconc1", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 7, 9514, "711_sfw", "ws_carpark2", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 8, 9514, "711_sfw", "ws_carpark2", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(5415, 1916.939941, -1400.890014, 19.562500, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 10755, "airportrminl_sfse", "ws_airportconc1", 0xFFFFFFFF);
    SetDynamicObjectMaterial(tmpobjid, 1, 14407, "carter_block", "mp_carter_bars", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(5400, 1913.130004, -1370.500000, 17.773399, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 18081, "cj_barb", "barberschr7b", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 1, 5407, "glenpark1x_lae", "craproad1_LAe", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(1660, 1885.128662, -1388.345214, 9.270326, 0.000000, 0.000000, 225.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 19480, "signsurf", "sign", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 1, 19480, "signsurf", "sign", 0x00000000);
    SetDynamicObjectMaterial(tmpobjid, 3, 9514, "711_sfw", "ws_carpark2", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(5820, 1916.718872, -1400.135375, 11.318104, 0.000000, 0.000000, 131.899978, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, -1, "none", "none", 0xFFFFFFFF);
    tmpobjid = CreateDynamicObjectEx(19741, 1867.597656, -1394.213256, 12.494165, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 9920, "anotherbuildsfe", "grassgrn256", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19741, 1873.757446, -1394.213256, 12.514165, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 9920, "anotherbuildsfe", "grassgrn256", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19741, 1867.597656, -1400.433471, 12.494165, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 9920, "anotherbuildsfe", "grassgrn256", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19741, 1867.607666, -1406.552978, 12.494165, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 9920, "anotherbuildsfe", "grassgrn256", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19482, 1917.834350, -1435.695922, 12.595258, 0.000000, 0.000000, 270.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 5390, "glenpark7_lae", "ganggraf01_LA", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19482, 1917.834350, -1435.695922, 12.595258, 0.000000, 0.000000, 270.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 5390, "glenpark7_lae", "ganggraf01_LA", 0x00000000);
    tmpobjid = CreateDynamicObjectEx(19482, 1907.503540, -1435.896118, 12.595258, 0.000000, 0.000000, 270.000000, 300.00, 300.00);
    SetDynamicObjectMaterial(tmpobjid, 0, 4981, "wiresetc2_las", "ganggraf03_LA", 0x00000000);
    CreateDynamicObjectEx(768, 1931.741088, -1359.147705, 14.617374, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(768, 1931.741088, -1384.387817, 12.577369, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(768, 1966.581176, -1401.978149, 13.327369, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(768, 1873.941528, -1394.318359, 12.347364, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(768, 1865.761108, -1407.988525, 12.347364, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(1372, 1967.900024, -1451.437255, 12.587397, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(1372, 1969.560913, -1451.437255, 12.587397, 0.000000, 0.000000, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(1372, 1911.349731, -1451.437255, 12.587397, 0.000000, 0.000007, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(1372, 1913.010620, -1451.437255, 12.587397, 0.000000, 0.000007, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(1372, 1864.879272, -1451.437255, 12.587397, 0.000000, 0.000015, 0.000000, 300.00, 300.00);
    CreateDynamicObjectEx(1372, 1866.540161, -1451.437255, 12.587397, 0.000000, 0.000015, 0.000000, 300.00, 300.00);
}
