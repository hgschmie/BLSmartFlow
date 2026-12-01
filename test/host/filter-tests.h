#pragma once

int filterRequest(std::map<std::string, String> params) {
    webServer.params = std::move(params);
    webServer.responses.clear();
    handleFilterLifetime();
    assert(webServer.responses.size() == 1);
    return webServer.responses.front();
}
int setHours(const char *fan, const char *hours) {
    return filterRequest({{"fan",fan},{"hours",hours}});
}
void assertFilters(int first, int second) {
    handleSensorData();
    auto doc = response();
    assert(doc["filters"][0]["remainingMinutes"] == first);
    assert(doc["filters"][1]["remainingMinutes"] == second);
}
void filterTests() {
    check("legacy controllers start with two disabled filters and perform no counter writes", [] {
        putConfig(legacyConfig); reboot();
        assertPWM(200,80,80); // Legacy temperature curve.
        mockMillis = 120000;
        assertFilters(0,0);
        assert(mockFilterNvs.commits == 0 && savedConfig() == legacyConfig);
    });
    check("filter usage counts partial runs, including Post Print, once at any positive output", [] {
        assert(options({{"fansSynchronized","off"},{"staticfan","on"},{"staticfanspeed","1"},
            {"staticfan2","on"},{"staticfanspeed2","0"},{"postPrint2","on"},{"postPrintSeconds2","60"}}) == 200);
        assert(setHours("1","2")==200 && setHours("2","3")==200);
        mockMillis=35000; assertFilters(120,180);
        assert(options({{"fansSynchronized","off"},{"staticfan","on"},{"staticfanspeed","0"}})==200);
        mockMillis=135000; assertFilters(120,180);
        finishPrint(); assertPWM(0,0,100);
        assert(options({{"fansSynchronized","off"},{"staticfan","on"},{"staticfanspeed","100"}})==200);
        mockMillis+=25000; assertFilters(119,180);
        mockMillis+=35000; assertFilters(119,179);
        assertPWM(0,100,0);
        assertFilters(119,179); // Polling the same instant cannot double-charge.
    });
    check("synchronized fan filters persist independently through replacement and reboot", [] {
        assert(options({{"staticfan","on"},{"staticfanspeed","73"}})==200);
        assert(setHours("1","150")==200 && setHours("2","20")==200);
        mockMillis=3600000;
        assertFilters(149*60,19*60);
        const auto config = savedConfig();
        assert(setHours("1","150")==200); // Saving the same rating preserves usage.
        assertFilters(149*60,19*60);
        assert(filterRequest({{"fan","2"},{"reset","1"}})==200);
        assertFilters(149*60,20*60);
        reboot(); assertFilters(149*60,20*60);
        assert(setHours("1","80")==200); assertFilters(80*60,20*60);
        assert(setHours("2","0")==200); assertFilters(80*60,0);
        reboot(); assertFilters(80*60,0);
        assert(savedConfig()==config);
    });
    check("expiry saturates at zero and never affects PWM, across millis rollover", [] {
        assert(options({{"staticfan","on"},{"staticfanspeed","44"}})==200);
        mockMillis=UINT32_MAX-55000;
        assert(setHours("1","1")==200); mockMillis += 60000;
        assertFilters(59,0);
        mockMillis += 4*3600000; assertFilters(0,0); assertPWM(0,44,44);
        auto doc = response(); assert(doc["filters"][0]["hours"]==1);
        const unsigned commits = mockFilterNvs.commits;
        mockMillis += 100000; assertFilters(0,0);
        assert(mockFilterNvs.commits==commits);
        reboot(); assertFilters(0,0);
        assert(filterRequest({{"fan","1"},{"reset","1"}})==200); assertFilters(60,0);
    });
    check("bad filter input and failed writes preserve the saved rating and used time", [] {
        assert(setHours("1","6000")==200);
        for (const char *bad : {"", "-1", "1.5", "65536", "9999999999", "60x"})
            assert(setHours("1",bad)==400);
        assert(setHours("3","1")==400 && filterRequest({{"fan","1"}})==400);
        assert(filterRequest({{"fan","1"},{"hours","2"},{"reset","1"}})==400);
        assert(options({{"staticfan","on"},{"staticfanspeed","70"}})==200);
        mockMillis=60000; assertFilters(359999,0);
        mockFilterNvs.commitFails=true;
        assert(setHours("1","4")==500 && filterRequest({{"fan","1"},{"reset","1"}})==500);
        assertFilters(359999,0);
        mockMillis+=60000; assertFilters(359998,0);
        assert(response()["filters"][0]["storageError"]==true);
        const unsigned attempts=mockFilterNvs.commits;
        mockMillis+=5000; assertFilters(359998,0); assert(mockFilterNvs.commits==attempts);
        mockFilterNvs.commitFails=false;
        mockMillis+=5000; assertFilters(359998,0);
        reboot(); assertFilters(359998,0);
    });
    check("unreadable filter storage is retried without losing usage or renewing the filter", [] {
        assert(options({{"staticfan","on"},{"staticfanspeed","80"}})==200);
        assert(setHours("1","10")==200);
        mockMillis=60000; assertFilters(599,0);
        reboot(); mockFilterNvs.readFails=true;
        handleSensorData(); assert(response()["filters"][0].isNull());
        assert(setHours("1","20")==503);
        mockMillis=60000; mockFilterNvs.readFails=false; assertFilters(598,0);
    });
}
