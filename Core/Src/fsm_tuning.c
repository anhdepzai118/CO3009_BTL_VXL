
#include "fsm_tuning.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "scheduler.h"

void fsm_tuning_enter(void)
{
    temp_green = time_green;
    temp_amber = time_amber;
    temp_red   = temp_green + temp_amber;

    status = TUNE_GREEN;
    clearTimer(0);
    clearTimer(1);
    setTimer(2, 250);
    traffic_set(1, LIGHT_GREEN);
    traffic_set(2, LIGHT_GREEN);
    button_clear_all();
}

void fsm_tuning_run(void)
{
    switch (status) {
    case TUNE_GREEN:
        if (timer_flag[2] == 1) {
            setTimer(2, 250);
            traffic_toggle_both(LIGHT_GREEN);
        }
        if (isButtonPressed(BTN_INC)) {
            temp_green = (temp_green < 89) ? (temp_green + 1) : 1;
            temp_red   = temp_green + temp_amber;
        }
        if (isButtonPressed(BTN_DEC)) {
            temp_green = (temp_green > 1) ? (temp_green - 1) : 89;
            temp_red   = temp_green + temp_amber;
        }
        if (isButtonPressed(BTN_MODE)) {
            status = TUNE_AMBER;
            setTimer(2, 250);
            traffic_set(1, LIGHT_AMBER);
            traffic_set(2, LIGHT_AMBER);
        }
        break;

    case TUNE_AMBER:
        if (timer_flag[2] == 1) {
            setTimer(2, 250);
            traffic_toggle_both(LIGHT_AMBER);
        }
        if (isButtonPressed(BTN_INC)) {
            temp_amber = (temp_amber < 10) ? (temp_amber + 1) : 1;
            temp_red   = temp_green + temp_amber;
        }
        if (isButtonPressed(BTN_DEC)) {
            temp_amber = (temp_amber > 1) ? (temp_amber - 1) : 10;
            temp_red   = temp_green + temp_amber;
        }
        if (isButtonPressed(BTN_MODE)) {
            time_green = temp_green;
            time_amber = temp_amber;
            time_red   = temp_green + temp_amber;

            lcd_notice_code = 1;
            SCH_Add_Task(global_clear_lcd_notice_oneshot, 150, 0);
            global_enter_auto_mode();
        }
        break;

    default:
        break;
    }
}
