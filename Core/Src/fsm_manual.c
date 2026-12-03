
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"

void fsm_manual_run(void)
{
    switch (status) {
    case MAN_RED1_GREEN2:
        traffic_set(1, LIGHT_RED);
        traffic_set(2, LIGHT_GREEN);

        if (timer_flag[1] == 1) {
            setTimer(1, 1000);
            if (manual_elapsed < 999) manual_elapsed++;
        }

        if (isButtonPressed(BTN_SELECT)) {
            status = MAN_RED1_AMBER2;
            countdown1 = 2;
            countdown2 = 2;
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_AMBER);
            setTimer(0, 2000);
            setTimer(1, 1000);
        } else if (isButtonPressed(BTN_MODE)) {
            fsm_tuning_enter();
        }
        break;

    case MAN_RED1_AMBER2:
        traffic_set(1, LIGHT_RED);
        traffic_set(2, LIGHT_AMBER);

        if (timer_flag[1] == 1) {
            setTimer(1, 1000);
            if (countdown1 > 1) countdown1--;
            if (countdown2 > 1) countdown2--;
        }

        if (timer_flag[0] == 1) {
            status = MAN_GREEN1_RED2;
            manual_elapsed = 0;
            traffic_set(1, LIGHT_GREEN);
            traffic_set(2, LIGHT_RED);
            setTimer(1, 1000);
        } else if (isButtonPressed(BTN_MODE)) {
            fsm_tuning_enter();
        }
        break;

    case MAN_GREEN1_RED2:
        traffic_set(1, LIGHT_GREEN);
        traffic_set(2, LIGHT_RED);

        if (timer_flag[1] == 1) {
            setTimer(1, 1000);
            if (manual_elapsed < 999) manual_elapsed++;
        }

        if (isButtonPressed(BTN_SELECT)) {
            status = MAN_AMBER1_RED2;
            countdown1 = 2;
            countdown2 = 2;
            traffic_set(1, LIGHT_AMBER);
            traffic_set(2, LIGHT_RED);
            setTimer(0, 2000);
            setTimer(1, 1000);
        } else if (isButtonPressed(BTN_MODE)) {
            fsm_tuning_enter();
        }
        break;

    case MAN_AMBER1_RED2:
        traffic_set(1, LIGHT_AMBER);
        traffic_set(2, LIGHT_RED);

        if (timer_flag[1] == 1) {
            setTimer(1, 1000);
            if (countdown1 > 1) countdown1--;
            if (countdown2 > 1) countdown2--;
        }

        if (timer_flag[0] == 1) {
            status = MAN_RED1_GREEN2;
            manual_elapsed = 0;
            traffic_set(1, LIGHT_RED);
            traffic_set(2, LIGHT_GREEN);
            setTimer(1, 1000);
        } else if (isButtonPressed(BTN_MODE)) {
            fsm_tuning_enter();
        }
        break;

    default:
        break;
    }
}
