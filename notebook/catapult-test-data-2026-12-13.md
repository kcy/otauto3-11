# Catapult test data, 13 December 2026

Team 86000A. Every data line the robot logged to the VEX terminal during today's catapult testing, with the landing results noted at the time.

- **Time** is when the data was copied from the terminal (US Eastern), just after each run. The robot itself does not record the time of day.
- **Landing lists** are numbered in shot order. Unless noted, shot 1 of the log is the full-power shot from the startup cock, and the list starts with the next shot.
- **Column meanings** are in the header line before each kind of line (`cock,...` and `shot,...`). `cockmA` and `cockrpm` are the catapult motor current (mA) and speed (rpm) every 50 degrees of a cock.

## Run 1: First cock log after the cocking fixes (6:52 PM)

**Setup:** Full cock, 2.3 s time limit. Robot turned on; startup cock only.

```
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,1084,2303,timeout,0,1138
```

## Run 2: Broken terminal fragment (7:08 PM)

**Setup:** The radio link dropped part of a line.

```
ot,36,1
```

## Run 3: First trips after raising the time limit to 4 s (7:11 PM)

**Setup:** Full cocks, 2 F Up bar trips.

```
186000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,10,540,still,0,1984
cock,2,shot,39,1240,2773,still,0,1970
shot,number,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,51,71,-7,-10,80,7877,-91,2773,1240,still,0
cock,3,shot,39,1221,2755,still,0,1970
shot,2,bar,54,73,-4,-13,80,7828,-91,2755,1221,still,0
```

(No landing results recorded.)

## Run 4: Full cocks, higher catapult tilt (7:16 PM)

**Setup:** 6 F Up bar trips.

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,11,541,still,0,1970
cock,2,shot,40,1251,2764,still,0,1970
shot,number,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,53,73,-1,0,85,7927,4,2764,1251,still,0
cock,3,shot,40,1291,2808,still,0,1956
shot,2,bar,53,73,-10,-2,80,7903,6,2808,1291,still,0
cock,4,shot,39,1291,2829,still,0,1970
shot,3,bar,64,72,-7,-5,85,7921,5,2829,1291,still,0
cock,5,shot,39,1261,2777,still,0,1999
shot,4,bar,48,69,-9,-5,80,7893,5,2777,1261,still,0
cock,6,shot,40,1301,2863,still,0,1956
shot,5,bar,52,69,0,-6,80,7876,5,2863,1301,still,0
cock,7,shot,39,1182,2844,still,0,1984
shot,6,bar,63,80,-17,-9,85,7920,9,2844,1182,still,0
```

**Results noted (sent just after):** "These are all with the catapult tilted to a higher degree - but now they're all falling short at L2 and L1. At the earlier lower angle they were hitting L3 but mostly overshooting."

## Run 5: Full cocks, lower tilt (cockPercent 100) (7:36 PM)

**Setup:** F Up bar trips. From here on, the lower tilt.

**Results noted:** All overshot L3

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,1322,2949,still,0,1970
cock,2,shot,41,1233,2744,still,0,1970
shot,number,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,58,77,-12,0,85,7958,4,2744,1233,still,0
cock,3,shot,40,1228,2713,still,0,1956
shot,2,bar,64,82,-7,0,85,7922,5,2713,1228,still,0
```

## Run 6: TRAVEL 80% (7:40 PM)

**Setup:** cockPercent 80. Shot 1 fired from the startup cock (full).

**Results noted:** This was 80% and it shot to L1 and floor, no L2.

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,10,540,still,0,1984
cock,2,shot,40,1005,1772,partial,0,831
shot,number,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,56,76,-15,-1,85,7932,4,1772,1005,partial,0
cock,3,shot,42,1002,1673,partial,0,773
shot,2,bar,60,77,-3,0,85,7912,3,1673,1002,partial,0
cock,4,shot,42,1007,1852,partial,0,1020
shot,3,bar,59,77,-2,1,80,7902,4,1852,1007,partial,0
cock,5,shot,40,1003,1696,partial,0,919
shot,4,bar,60,78,-20,-1,80,7906,4,1696,1003,partial,0
cock,6,shot,41,1007,1689,partial,0,919
shot,5,bar,52,69,-1,0,80,7901,3,1689,1007,partial,0
cock,7,shot,40,1004,1758,partial,0,758
shot,6,bar,62,82,-10,1,80,7894,4,1758,1004,partial,0
cock,8,shot,39,1009,1692,partial,0,802
shot,7,bar,53,70,-5,0,80,7888,3,1692,1009,partial,0
```

## Run 7: TRAVEL 90% (7:44 PM)

**Setup:** cockPercent 90. Shot 1 fired from the startup cock (full).

**Results noted:** This was 90% - 5 on L1, 1 on floor.  The first went on L3.

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,358,1370,still,0,1999
cock,2,shot,39,1131,2069,partial,0,905
shot,number,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,54,70,-12,-1,85,7934,4,2069,1131,partial,0
cock,3,shot,39,1132,1982,partial,0,1020
shot,2,bar,62,81,-13,-1,80,7895,3,1982,1132,partial,0
cock,4,shot,41,1133,1975,partial,0,992
shot,3,bar,52,69,-6,0,80,7883,3,1975,1133,partial,0
cock,5,shot,40,1129,1958,partial,0,963
shot,4,bar,60,79,-7,0,80,7876,2,1958,1129,partial,0
cock,6,shot,39,1131,1976,partial,0,963
shot,5,bar,56,76,-6,1,80,7875,3,1976,1131,partial,0
cock,7,shot,40,1127,1975,partial,0,992
shot,6,bar,49,68,-6,-1,80,7848,4,1975,1127,partial,0
cock,8,shot,39,1125,1956,partial,0,962
shot,7,bar,56,77,-8,0,80,7873,3,1956,1125,partial,0
```

## Run 8: TRAVEL 95% (7:47 PM)

**Setup:** cockPercent 95. Shot 1 fired from the startup cock (full).

**Results noted:** This was 95%, all 6 were on L2

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,247,1097,still,0,1984
cock,2,shot,40,1190,2188,partial,0,1095
shot,number,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,63,81,-9,0,85,7922,3,2188,1190,partial,0
cock,3,shot,40,1187,2226,partial,0,1283
shot,2,bar,52,70,-13,0,80,7876,3,2226,1187,partial,0
cock,4,shot,40,1189,2262,partial,0,1181
shot,3,bar,63,81,-16,1,80,7870,3,2262,1189,partial,0
cock,5,shot,39,1192,2256,partial,0,1313
shot,4,bar,54,72,-9,0,80,7858,4,2256,1192,partial,0
cock,6,shot,40,1188,2232,partial,0,1196
shot,5,bar,49,67,-8,0,80,7848,2,2232,1188,partial,0
cock,7,shot,40,1188,2219,partial,0,1255
shot,6,bar,56,75,-10,0,80,7863,3,2219,1188,partial,0
cock,8,shot,41,1189,2249,partial,0,1138
shot,7,bar,56,73,-13,0,80,7846,3,2249,1189,partial,0
```

## Run 9: TRAVEL 97%, round 1 (7:53 PM)

**Setup:** cockPercent 97. Shot 1 (yellow) fired from the startup cock (full).

**Results noted:** 2 on L3, 2 on L2, 1 L1, 2 overshot, yellow (100%) overshot

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,98,691,still,0,1984
cock,2,shot,39,1217,2341,partial,0,1123
shot,number,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,47,103,-11,0,85,7911,4,2341,1217,partial,0
cock,3,shot,39,1217,2339,partial,0,1153
shot,2,bar,55,73,-3,-1,80,7842,3,2339,1217,partial,0
cock,4,shot,40,1213,2240,partial,0,1007
shot,3,bar,56,74,-13,0,80,7850,3,2240,1213,partial,0
cock,5,shot,41,1213,2315,partial,0,1225
shot,4,bar,54,72,-6,0,80,7833,2,2315,1213,partial,0
cock,6,shot,39,1218,2382,partial,0,1138
shot,5,bar,54,72,-14,0,80,7834,3,2382,1218,partial,0
cock,7,shot,41,1218,2404,partial,0,1152
shot,6,bar,53,73,-8,-3,80,7828,3,2404,1218,partial,0
cock,8,shot,42,1212,2309,partial,0,1182
shot,7,bar,57,75,-16,0,80,7830,3,2309,1212,partial,0
cock,9,shot,41,1215,2325,partial,0,1240
shot,8,bar,54,72,-3,-7,80,7822,2,2325,1215,partial,0
```

## Run 10: TRAVEL 97%, round 2 (8:01 PM)

**Setup:** cockPercent 97. Shot 1 fired from the startup cock (full). Cocks 5-7: F Down pressed while already cocked.

**Results noted:** 97%.  6 on L3.  100% one overshot

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,154,871,still,0,1984
cock,2,shot,40,1214,2359,partial,0,1182
shot,number,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,64,82,-5,-1,80,7831,6,2359,1214,partial,0
cock,3,shot,39,1214,2471,partial,0,1488
shot,2,bar,56,115,-7,-9,75,7787,6,2471,1214,partial,0
cock,4,shot,41,1215,2459,partial,0,1284
shot,3,bar,53,70,-8,0,75,7793,6,2459,1215,partial,0
cock,5,button,0,0,0,already,0,0
cock,6,button,0,0,0,already,0,0
cock,7,button,0,0,0,already,0,0
cock,8,shot,41,1213,2381,partial,0,1269
shot,4,bar,63,82,-8,0,75,7788,8,2381,1213,partial,0
cock,9,shot,40,1212,2414,partial,0,1065
shot,5,bar,55,73,-14,-1,75,7772,7,2414,1212,partial,0
cock,10,shot,40,1170,2684,still,0,1956
shot,6,bar,64,84,-3,-1,75,7780,9,2684,1170,still,0
cock,11,shot,40,1218,2469,partial,0,1313
shot,7,bar,63,83,-7,1,75,7769,9,2469,1218,partial,0
```

## Run 11: TRAVEL 97%, round 3 (8:07 PM)

**Setup:** cockPercent 97. The numbered list starts at log shot 2.

**Landings, in order:**

1. L3 dropped to L2
2. L3
3. over
4. L3 dropped to L2
5. L2
6. L3

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,18,541,still,0,1999
cock,2,shot,40,1213,2302,partial,0,1152
shot,number,kind,firedAt,readingBefore,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,62,80,-5,-10,95,8121,6,2302,1213,partial,0
cock,3,shot,40,1214,2341,partial,0,1123
shot,2,bar,64,84,-9,-5,90,8074,7,2341,1214,partial,0
cock,4,shot,39,1215,2441,partial,0,1591
shot,3,bar,50,70,-5,-2,90,8055,8,2441,1215,partial,0
cock,5,shot,40,1212,2348,partial,0,1166
shot,4,bar,53,70,-5,-1,90,8037,9,2348,1212,partial,0
cock,6,shot,40,1216,2280,partial,0,1152
shot,5,bar,60,79,-6,-1,90,8032,10,2280,1216,partial,0
cock,7,shot,41,1217,2315,partial,0,992
shot,6,bar,64,82,-3,-2,90,8031,11,2315,1217,partial,0
cock,8,shot,40,1215,2347,partial,0,1283
shot,7,bar,56,74,-6,-14,90,8012,11,2347,1215,partial,0
```

**Also noted:** "first cock is yellow and overshot at 100%"

## Run 12: TRAVEL 97%, round 4 (new atFire column) (8:15 PM)

**Setup:** cockPercent 97. Shot lines now show the cock each shot was fired from.

**Results noted:**
- 100% (yellow) overshot
- 4 at 97% overshot
- 1 L2
- 1 hit L2 and fell off on the ground

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,80,611,still,0,1970
cock,2,shot,39,1219,2341,partial,0,1109
shot,number,kind,trigger,readingBefore,atFire,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,54,74,35,-8,0,90,8045,1,611,80,still,0
cock,3,shot,40,1219,2397,partial,0,1020
shot,2,bar,57,75,33,-14,-1,90,8010,2,2341,1219,partial,0
cock,4,shot,40,1200,2747,still,0,1970
shot,3,bar,60,79,34,-14,0,85,7989,2,2397,1219,partial,0
cock,5,shot,40,1000,2430,still,0,1970
shot,4,bar,60,79,33,-11,0,85,7975,2,2747,1200,still,0
cock,6,shot,40,1214,2438,partial,0,1240
shot,5,bar,48,66,34,-5,0,85,7963,3,2430,1000,still,0
cock,7,shot,40,1221,2403,partial,0,1065
shot,6,bar,62,81,33,-12,0,85,7979,2,2438,1214,partial,0
cock,8,shot,40,1213,2462,partial,0,1371
shot,7,bar,51,70,35,-11,0,85,7970,3,2403,1221,partial,0
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps
cock,1,startup,0,8,541,still,0,1984
```

## Run 13: Full cocks with band-loading logging (8:24 PM)

**Setup:** cockPercent 100, F Up bar trips. Added loadDeg/afterLoadDeg and the cockmA/cockrpm profile lines.

**Landings, in order:**

1. over
2. bounce off L3
3. bounce off L3
4. bounce on L3 but stayed
5. bounce on L3 and knocked off 4
6. bounce off L3

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps,loadDeg,afterLoadDeg
cock,1,startup,0,10,547,still,0,1984,10,0
cockmA,1,0
cockrpm,1,0
cock,2,shot,40,1292,2811,still,0,1984,714,578
cockmA,2,1984,203,0,0,0,0,14,0,73,29,28,73,262,204,247,539,569,729,744,831,889,903,948,919,1079,1065
cockrpm,2,0,121,123,120,126,119,119,122,124,122,122,122,120,113,87,94,86,86,80,73,69,66,68,62,54,58
shot,number,kind,trigger,readingBefore,atFire,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,51,69,38,0,0,85,7998,2,547,10,still,0
cock,3,shot,40,1261,2768,still,0,1970,660,601
cockmA,3,1956,0,0,102,29,0,0,0,0,0,43,204,233,510,568,481,568,669,861,832,904,992,889,1225,1123,1372
cockrpm,3,0,123,120,118,120,121,118,120,119,120,124,117,124,100,94,89,81,84,65,72,67,62,69,54,57,37
shot,2,bar,52,69,23,-7,-6,85,7983,5,2811,1292,still,0
cock,4,shot,40,1251,2763,still,0,1984,674,577
cockmA,4,2013,131,0,14,56,0,0,0,29,0,101,0,204,451,539,554,612,583,787,729,977,962,992,1182,1036,1854
cockrpm,4,0,123,123,120,122,117,122,117,119,119,126,120,116,89,90,85,85,79,71,74,68,61,62,53,59,9
shot,3,bar,61,82,20,-13,0,85,7964,7,2768,1261,still,0
cock,5,shot,40,1302,2828,still,0,1956,723,579
cockmA,5,1984,276,0,101,160,0,0,73,0,73,87,43,131,204,291,554,671,817,875,933,759,1006,1007,992,1168,1065,191,122,121,119,124,124,118,123,119,117,117,88,89,85,80,82,70,72,65,66,61,54,60,12
shot,4,bar,64,85,21,-3,-3,85,7969,8,2763,1251,still,0
cock,6,shot,39,1210,2723,still,0,1999,649,561
cockmA,6,1999,364,14,14,14,43,0,203,29,14,204,73,350,321,495,758,655,860,904,904,1007,903,1226,1226,1210
cockrpm,6,0,127,120,122,123,118,121,127,122,116,122,106,99,90,94,80,74,72,73,63,64,60,52,56,37
shot,5,bar,61,81,21,-5,-15,85,7948,8,2828,1302,still,0
cock,7,shot,40,1302,2826,still,0,1970,708,594
cockmA,7,1984,0,14,0,72,29,115,29,204,0,29,14,0,350,525,554,583,700,656,905,671,1006,992,977,1196,1007,2014
cockrpm,7,0,128,119,125,125,123,120,121,121,124,123,122,125,118,92,88,79,81,77,68,72,69,64,64,57,58,13
shot,6,bar,61,79,21,-16,-1,85,7962,10,2723,1210,still,0
cock,8,shot,40,1301,2832,still,0,1970,737,564
cockmA,8,1984,0,58,14,14,58,204,14,0,0,0,0,43,232,452,539,627,627,583,933,788,963,977,933,1108,1036,1867
cockrpm,8,0,128,119,119,120,118,123,115,117,120,121,117,117,115,90,91,90,78,81,68,71,63,56,58,56,55,15
shot,7,bar,65,85,21,-8,-13,85,7988,11,2826,1302,still,0
```

## Run 14: STRETCH 90%, 200 ms press (8:42 PM)

**Setup:** cockFromStretch true, cockStretchPercent 90, barSettleMs 200. The numbered list starts at log shot 2.

**Landings, in order:**

1. L2
2. L2 then fell to L1 (took 1 with it)
3. L2
4. L3 then over and off
5. L2
6. L3 then over and off

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps,loadDeg,afterLoadDeg,batteryMv
cock,1,startup,0,12,550,short,0,1999,12,0,7878
cockmA,1,0
cockrpm,1,0
cock,2,shot,39,1219,2361,stretch,0,1138,672,546,7810
cockmA,2,1984,29,14,14,0,72,0,204,0,43,14,467,131,131,554,466,685,612,817,861,890,904,919,1182,1226
cockrpm,2,1,126,121,120,119,120,115,116,119,119,122,115,120,112,97,94,80,82,75,70,64,59,69,53,52
shot,number,kind,trigger,readingBefore,atFire,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,50,67,21,-9,0,85,7913,5,550,12,short,0
cock,3,shot,40,1234,2325,stretch,0,1342,687,546,7810
cockmA,3,1984,160,0,43,14,160,73,14,29,146,0,43,0,232,204,452,510,642,612,919,832,846,933,861,1182
cockrpm,3,0,125,124,123,119,122,121,124,116,123,117,121,118,117,103,90,78,87,82,70,74,69,62,62,51
shot,2,bar,55,75,21,-9,-15,80,7899,6,2361,1219,stretch,0
cock,4,shot,40,1212,2332,stretch,0,1197,665,547,7800
cockmA,4,1984,189,14,29,29,43,29,102,131,0,29,102,204,14,496,525,685,714,744,831,890,948,1022,1226,1123
cockrpm,4,0,120,121,119,118,124,114,118,118,121,119,125,119,111,101,95,78,75,70,73,72,64,60,58,54
shot,3,bar,54,74,21,-4,-3,80,7873,6,2325,1234,stretch,0
cock,5,shot,40,1216,2341,stretch,0,1152,669,546,7783
cockmA,5,1984,115,0,29,0,87,0,72,72,0,87,14,232,364,554,525,583,539,700,700,846,1036,903,1065,1035
cockrpm,5,0,121,121,118,116,124,121,122,123,113,118,123,117,113,88,92,85,81,73,69,74,58,71,56,58
shot,4,bar,54,77,19,0,-1,80,7874,7,2332,1212,stretch,0
cock,6,shot,41,1235,2366,stretch,0,1109,689,546,7784
cockmA,6,1999,72,43,175,43,0,29,87,14,0,0,87,29,87,232,554,466,569,613,919,846,919,1007,1065,1138
cockrpm,6,0,125,123,124,119,120,118,121,127,116,119,119,120,118,105,83,83,78,77,70,69,67,61,66,51
shot,5,bar,64,84,33,-6,0,80,7884,4,2341,1216,stretch,0
cock,7,shot,40,1246,2404,stretch,0,1211,699,547,7779
cockmA,7,1999,160,43,160,204,0,0,0,0,14,14,87,102,189,335,334,569,700,729,802,831,1065,963,1022,1240
cockrpm,7,0,121,122,121,120,118,120,125,117,124,121,124,119,117,85,84,94,84,80,64,75,70,62,64,53
shot,6,bar,52,71,33,-6,0,80,7868,5,2366,1235,stretch,0
cock,8,shot,40,1180,2312,stretch,0,1093,637,543,7769
cockmA,8,1984,14,14,0,0,43,232,72,160,14,87,175,248,262,349,641,655,685,860,933,977,963,1007,1225
cockrpm,8,0,122,121,119,124,122,122,119,125,117,123,113,112,96,98,81,72,70,73,77,59,57,61,55
shot,7,bar,65,85,35,-10,0,80,7865,7,2404,1246,stretch,0
```

## Run 15: Back sensor test, robot parked by hand at the bar (8:48 PM)

**Setup:** Backdis on the brain status page, re-parked 5 times.

```
backdis parked at the bar:
reading 1 - 32
reading 2 - 32
reading 3 - 30
reading 4 - 36
reading 5 - 36
```

## Run 16: STRETCH 90%, 600 ms press (8:54 PM)

**Setup:** barSettleMs 600. Battery about 70-75%. (The paste starts at cock 2.)

**Landings, in order:**

1. L3 then over and off
2. L2 side
3. L2
4. L2
5. L2
6. L3

```
cock,2,shot,39,1209,2331,stretch,0,1153,667,542,7676
cockmA,2,2013,160,87,131,204,0,43,0,160,43,189,87,218,232,465,335,583,583,861,846,919,978,949,1197,1123
cockrpm,2,0,127,120,121,117,119,124,115,123,125,121,120,121,113,101,94,78,78,72,71,71,63,65,56,48
shot,number,kind,trigger,readingBefore,atFire,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,57,75,34,0,0,75,7766,5,1736,662,stretch,0
cock,3,shot,39,1206,2335,stretch,0,1240,660,545,7676
cockmA,3,1999,102,72,100,87,58,0,14,43,146,29,0,248,437,393,642,743,569,772,700,933,1124,948,1152,1255
cockrpm,3,0,128,119,116,118,123,124,118,118,125,121,125,119,100,100,99,80,81,77,66,72,58,65,56,52
shot,2,bar,52,72,33,0,0,75,7731,6,2331,1209,stretch,0
cock,4,shot,39,1169,2274,stretch,0,1503,627,541,7665
cockmA,4,1999,14,0,43,14,262,0,0,145,0,28,203,306,422,452,510,714,642,861,772,977,1036,933,1138
cockrpm,4,0,123,121,119,119,124,120,118,118,120,119,122,109,95,99,86,82,82,66,65,63,60,57,52
shot,3,bar,62,82,32,0,0,75,7749,7,2335,1206,stretch,0
cock,5,shot,41,1220,2345,stretch,0,1153,675,544,7654
cockmA,5,1984,203,29,87,14,0,43,29,58,43,14,175,204,232,365,408,496,714,802,962,817,919,949,1020,1226
cockrpm,5,0,116,125,120,125,118,123,121,121,121,121,122,121,104,85,93,76,73,71,68,69,61,63,62,50
shot,4,bar,65,85,31,0,0,70,7717,9,2274,1169,stretch,0
cock,6,shot,40,1220,2353,stretch,0,1109,680,540,7647
cockmA,6,1984,334,233,0,0,145,146,0,0,43,0,350,58,277,437,364,627,700,802,889,627,948,1022,1006,1065
cockrpm,6,0,125,119,124,120,117,117,122,121,120,118,127,120,115,103,100,82,78,77,71,74,63,57,63,57
shot,5,bar,60,78,35,0,0,70,7705,9,2345,1220,stretch,0
cock,7,shot,40,1221,2365,stretch,0,1327,679,541,7633
cockmA,7,1999,72,0,14,14,0,14,29,0,0,14,146,102,364,481,393,598,744,846,919,846,1093,1006,1109,1124
cockrpm,7,0,127,124,119,122,120,115,119,121,122,124,122,123,109,103,97,85,80,71,64,72,61,63,58,58
shot,6,bar,48,67,32,0,0,70,7709,10,2353,1220,stretch,0
cock,8,shot,40,1114,2184,stretch,0,1226,573,541,7628
cockmA,8,1970,174,0,29,0,58,0,29,0,131,218,277,525,554,714,729,657,875,846,992,1050,1080,1226
cockrpm,8,0,122,124,123,120,121,121,122,116,119,118,123,96,87,88,78,80,69,75,67,63,56,49
shot,7,bar,61,80,34,0,0,70,7718,10,2365,1221,stretch,0
```

## Run 17: STRETCH 90%, 600 ms press, repeat (8:59 PM)

**Setup:** Fresh battery (intended 92%, but the setting was still 90).

**Landings, in order:**

1. L2
2. L2
3. L2 rolled to floor
4. L3 and slid off
5. L2
6. L3 and slid off

```
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps,loadDeg,afterLoadDeg,batteryMv
cock,1,startup,0,52,550,still,0,1970,52,0,8148
cockmA,1,0,1809
cockrpm,1,0,23
cock,2,shot,38,1062,2139,stretch,0,1299,515,546,8000
cockmA,2,1999,43,0,0,0,14,28,160,204,87,350,160,379,612,714,817,846,890,933,963,1007,1123
cockrpm,2,0,121,124,118,120,116,127,121,121,121,100,98,93,85,80,75,71,75,61,62,57,50
shot,number,kind,trigger,readingBefore,atFire,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,53,71,32,0,0,95,8109,3,550,52,still,0
cock,3,shot,40,1099,2066,stretch,0,1020,557,542,8015
cockmA,3,1999,160,0,0,43,100,56,0,14,14,29,73,146,365,365,729,686,773,890,802,948,1036
cockrpm,3,0,124,126,123,122,119,115,123,125,113,121,100,99,92,89,82,84,77,73,71,63,64
shot,2,bar,53,71,35,0,0,95,8098,2,2139,1062,stretch,0
cock,4,shot,42,1137,2122,stretch,0,1036,590,547,8002
cockmA,4,1984,204,0,14,131,0,0,14,175,0,43,0,217,452,218,525,758,657,890,846,903,1036,1079
cockrpm,4,0,120,123,115,126,120,126,117,124,118,128,115,109,109,91,94,81,84,74,73,68,62,61
shot,3,bar,58,77,35,0,0,90,8071,3,2066,1099,stretch,0
cock,5,shot,40,1148,2256,stretch,0,1138,607,540,7982
cockmA,5,1999,131,146,43,0,72,0,58,160,29,101,174,349,451,452,598,598,729,875,890,962,904,1109
cockrpm,5,0,123,122,123,121,121,120,121,125,122,121,109,95,87,93,82,81,75,69,67,60,64,53
shot,4,bar,48,66,34,0,0,90,8042,4,2122,1137,stretch,0
cock,6,shot,40,1108,2136,stretch,0,1196,563,544,7990
cockmA,6,2013,102,14,28,28,14,0,0,14,102,73,232,438,525,525,612,700,846,919,963,1065,992,1166
cockrpm,6,0,121,124,117,116,121,124,123,120,122,120,103,107,100,89,78,82,73,70,72,58,70,53
shot,5,bar,60,78,33,0,0,90,8064,5,2256,1148,stretch,0
cock,7,shot,40,1144,2237,stretch,0,1226,603,540,7958
cockmA,7,1970,43,0,0,0,29,0,14,0,28,102,131,58,320,539,554,714,787,758,889,1095,1007,1138
cockrpm,7,0,123,120,120,120,119,125,123,118,123,116,118,101,93,100,70,85,79,73,69,62,68,54
shot,6,bar,60,78,33,0,0,90,8048,6,2136,1108,stretch,0
cock,8,shot,40,1070,2034,stretch,0,1065,524,546,7979
cockmA,8,1999,0,0,0,58,175,14,58,43,0,0,233,451,349,379,671,669,875,802,978,1007,1007
cockrpm,8,0,125,123,117,123,121,120,116,121,123,112,100,101,96,93,86,85,72,70,66,61,62
shot,7,bar,62,81,34,0,0,90,8047,6,2237,1144,stretch,0
```

## Run 18: STRETCH 94%, 600 ms press (9:06 PM)

**Setup:** cockStretchPercent 94. Started in Automation mode by mistake, then restarted in Semi-Auto.

**Landings, in order:**

1. L3
2. L3
3. L2
4. L2
5. L2
6. L2

```
86000A v2 started: Automation mode
86000A v2 started: Semi-Auto mode
cock,number,source,releaseDeg,travelDeg,ms,stoppedBy,motorTempC,currentMilliamps,loadDeg,afterLoadDeg,batteryMv
cock,1,startup,0,154,843,still,0,1970,83,70,8032
cockmA,1,0,1006,1007,1576
cockrpm,1,0,53,58,29
cock,2,shot,40,1140,2268,stretch,0,1080,570,570,7944
cockmA,2,1984,0,14,102,43,0,0,189,0,58,116,130,349,408,642,758,700,890,802,992,992,1049,1109
cockrpm,2,0,121,125,120,121,120,121,126,120,125,120,113,103,102,88,84,72,73,75,61,64,59,54
shot,number,kind,trigger,readingBefore,atFire,leftRpm,rightRpm,battery%,batteryMv,heading,cockMs,cockTravelDeg,cockStoppedBy,motorTempC
shot,1,bar,58,77,33,0,0,90,8042,1,843,154,still,0
cock,3,shot,42,1185,2353,stretch,0,1035,620,565,7946
cockmA,3,1970,43,14,29,189,43,14,43,0,72,0,306,145,540,495,802,641,817,772,890,919,919,1138,1123
cockrpm,3,0,123,122,119,118,120,122,122,120,117,123,110,109,96,93,83,78,77,74,73,61,66,51,53
shot,2,bar,49,66,32,0,0,85,7997,2,2268,1140,stretch,0
cock,4,shot,41,1120,2143,stretch,0,1255,552,567,7934
cockmA,4,1984,291,14,14,0,29,14,0,0,218,115,87,408,539,554,700,685,772,832,933,1050,904,1108
cockrpm,4,0,124,124,123,122,118,121,130,117,121,121,106,95,91,93,80,80,71,63,71,61,67,54
shot,3,bar,60,78,35,0,0,90,8012,2,2353,1185,stretch,0
cock,5,shot,41,1194,2295,stretch,0,1182,624,570,7939
cockmA,5,1956,58,43,87,56,29,29,0,146,29,29,115,102,306,554,481,568,773,671,817,933,963,1020,1196
cockrpm,5,0,126,124,119,125,124,118,120,117,121,118,119,109,105,94,85,83,85,76,72,67,60,67,56
shot,4,bar,54,72,35,0,0,85,7980,2,2143,1120,stretch,0
cock,6,shot,41,1229,2386,stretch,0,1166,664,564,7932
cockmA,6,1970,174,160,43,0,0,29,0,87,146,160,87,159,291,277,495,539,744,685,890,802,846,948,1050,1036
cockrpm,6,0,123,124,120,121,119,122,119,118,120,125,121,107,109,90,91,87,78,81,68,73,67,57,57,53
shot,5,bar,65,84,35,0,0,85,7976,2,2295,1194,stretch,0
cock,7,shot,42,1095,2130,stretch,0,1196,528,567,7903
cockmA,7,1970,115,43,14,43,14,0,0,0,58,0,248,393,539,452,583,613,949,715,963,1006,919
cockrpm,7,0,128,119,122,124,125,120,121,121,116,115,95,104,96,83,77,83,71,72,63,61,57
shot,6,bar,57,75,34,0,0,85,7983,3,2386,1229,stretch,0
cock,8,shot,41,1245,2433,stretch,0,1109,675,570,7918
cockmA,8,1956,320,102,0,189,29,0,101,0,101,29,146,87,189,248,540,583,642,656,875,846,903,977,1109,1313
cockrpm,8,0,122,124,121,119,117,117,122,120,121,119,122,111,110,101,99,83,76,78,69,74,63,61,62,50
shot,7,bar,56,77,35,0,0,85,7969,3,2130,1095,stretch,0
```
