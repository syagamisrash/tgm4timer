#include "main.c"
#include <assert.h>

int main(void) {
    g_app.currentConfigIndex = find_config_index_for_cursor_value(5);
    reset_timer_state();
    g_app.previousLevel = 11;
    g_app.currentGameTimerFrames = 15684;
    record_new_sections(409);
    for (int i=0; i<5; ++i) {
        g_app.currentGameTimerFrames -= 120;
        record_new_sections(409);
        assert(g_app.sectionTimes[i] < 0);
    }
    reset_timer_state();
    g_app.previousLevel = 99;
    g_app.currentGameTimerFrames = 25200-120;
    record_new_sections(100);
    g_app.currentGameTimerFrames -= 60;
    record_new_sections(101);
    assert(g_app.sectionTimes[0] < 0);
    g_app.previousLevel = 199;
    g_app.currentGameTimerFrames = 25200-120-1800;
    record_new_sections(203);
    assert(g_app.sectionTimes[1] == 30);
    reset_timer_state();
    g_app.screenInput = true;
    g_app.previousLevel = 499;
    g_app.lastRecordedSection = 3;
    g_app.sectionGameTimerFrames[3] = 15097;
    g_app.bestSectionTimes[4] = g_app.bestSectionTimes[5] = 999;
    g_app.currentGameTimerFrames = 12365;
    record_new_sections(506);
    assert(g_app.sectionTimes[4] > 45 && g_app.sectionTimes[4] < 46);
    g_app.previousLevel = 599;
    g_app.currentGameTimerFrames -= 1800;
    record_new_sections(600);
    assert(g_app.sectionTimes[5] == 30);
    assert(g_app.bestSectionTimes[4] == 999 && g_app.bestSectionTimes[5] == 999);
    return 0;
}
