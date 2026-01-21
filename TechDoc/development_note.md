# Development log
31 Aug 2025: 
    -   Dependencies have been installed
    -   Hardware camera OV2640 is tested with pass result.

2 Sep 2025:
    -   use IOT platform to testing feature: caputure 1 picture and push to http server.

13 Sep 2025:
    -   Simple frontend UI has been developed.
    -   Next action: Fix bug esp32 cannot connect to wifi as access point

20 Dec 2025:
    BUG: WIFI_ENABLE_WPA3_SAE is disable although the configuration has been enable. This configure consequences cannot connect to WPA3 access point ✅
    SOLUTION: Change connected router to L3.
    BUG: Webserver does not show any pictures
    BUG: ESP-32 resets sporadically because Brownout detector was triggered (fixed) ✅