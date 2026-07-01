#include "MY_GUI.h"
#include "lvgl/lvgl.h"

/* ��̬���� */
static lv_obj_t *screen1 = NULL;  // ��Ļ1 - ����Ļ
static lv_obj_t *screen2 = NULL;  // ��Ļ2 - ���ܲ˵���Ļ
static lv_obj_t *screen3 = NULL;  // ��Ļ3 - ѡ����Ļ

/* ��ǰ��Ļ���� */
static uint8_t current_screen = 0;

lv_obj_t *cell[9];
lv_obj_t *btn[8];

lv_obj_t *main_screen=NULL;
static lv_obj_t *HeartRate_Spo2_scr=NULL;
static lv_obj_t *Humiture_scr=NULL;
static lv_obj_t *Steps_scr=NULL;
static lv_obj_t *Calendar_scr=NULL;
static lv_obj_t *Alarmclock_scr=NULL;
static lv_obj_t *Sleep_scr=NULL;
static lv_obj_t *AI_scr = NULL;   // AI 屏幕对象

lv_obj_t *hr_value =NULL;
lv_obj_t *spo2_value=NULL;
lv_obj_t *temp_value=NULL;
lv_obj_t *humi_value=NULL;
lv_obj_t *HeartRate_Spo2_update_time=NULL;
lv_obj_t *Humiture_update_time=NULL;
lv_obj_t *label_time=NULL;
lv_obj_t *label_date=NULL;
lv_obj_t *calendar=NULL;
lv_obj_t *score_label=NULL;
lv_obj_t *advice_label=NULL;

lv_obj_t *alarm_hour_roller = NULL;
lv_obj_t *alarm_min_roller  = NULL;
static lv_obj_t *alarm_display_label = NULL;  // ������ʾ��ǩ
static lv_obj_t *alarm_set_btn = NULL;        // �������Ӱ�ť
static lv_obj_t *alarm_confirm_btn = NULL;    // ȷ�����Ӱ�ť
lv_obj_t *roller_container = NULL;     // ��������
static lv_obj_t *colon_label = NULL;

static uint8_t alarm_hour   = 0;   // ����Сʱ (0-23)
static uint8_t alarm_minute = 0;   // ���ӷ��� (0-59)
static bool alarm_is_set    = false; // �����Ƿ�������

static lv_obj_t *step_arc_big = NULL;
static lv_obj_t *step_arc_small = NULL;
static lv_obj_t *step_label = NULL;    // ������ʾ��ǩ
static lv_obj_t *cal_label = NULL;     // ��·����ʾ��ǩ

static lv_obj_t *sleep_target_label = NULL;    // ˯��Ŀ���ǩ
static lv_obj_t *sleep_bar = NULL;             // ˯�߽�����
static lv_obj_t *sleep_total_label = NULL;     // ˯����ʱ����ǩ
static lv_obj_t *sleep_update_label = NULL;    // ����ʱ���ǩ

// ͼƬ��Դ����

// ͼƬ��Դ����
LV_IMG_DECLARE(img_test);
LV_IMG_DECLARE(HeartRate);
LV_IMG_DECLARE(temperature);
LV_IMG_DECLARE(AI);
LV_IMG_DECLARE(Settings);
LV_IMG_DECLARE(Steps);
LV_IMG_DECLARE(Calendar);
LV_IMG_DECLARE(Alarmclock);
LV_IMG_DECLARE(Sleep);

const lv_img_dsc_t* IMG[9]={&HeartRate,&temperature,&AI,&Settings,&Steps,&Calendar,&Alarmclock,&Sleep,&Sleep};

/*
lv_event_get_code(e);    ��ȡ�¼�����
lv_event_get_target(e);  ��ȡ�����¼��Ķ���
*/

static void alarm_confirm_event_cb(lv_event_t *e)
{
    alarm_hour   = lv_roller_get_selected(alarm_hour_roller);
    alarm_minute = lv_roller_get_selected(alarm_min_roller);
    alarm_is_set = true;

    // ������ʾ��ǩ
    lv_label_set_text_fmt(alarm_display_label, "%02d:%02d", alarm_hour, alarm_minute);

    // ���ع�����������ʾ��ǩ�����ð�ť
    lv_obj_add_flag(roller_container, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(alarm_display_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(alarm_set_btn, LV_OBJ_FLAG_HIDDEN);

    // ��������������Ӵ����߼������籣�� alarm_hour �� alarm_minute
}

// �������Ӱ�ť�ص�
static void alarm_set_event_cb(lv_event_t *e)
{
    // ����Ѿ����ù����ӣ��ָ�֮ǰ��ֵ
    if (alarm_is_set) {
        lv_roller_set_selected(alarm_hour_roller, alarm_hour, LV_ANIM_OFF);
        lv_roller_set_selected(alarm_min_roller, alarm_minute, LV_ANIM_OFF);
    } else {
        // Ĭ����ʾ 00:00
        lv_roller_set_selected(alarm_hour_roller, 0, LV_ANIM_OFF);
        lv_roller_set_selected(alarm_min_roller, 0, LV_ANIM_OFF);
    }

    // �л�����
    lv_obj_add_flag(alarm_display_label, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(alarm_set_btn, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clear_flag(roller_container, LV_OBJ_FLAG_HIDDEN);
}

void Gesture_cb(lv_event_t *e)
{
    lv_obj_t *target= lv_event_get_target(e);
    static lv_dir_t dir;
    if(target==HeartRate_Spo2_scr)
    {
        dir=lv_indev_get_gesture_dir(lv_indev_get_act());
        if(dir==LV_DIR_RIGHT)
        {
        lv_scr_load(main_screen);
        lv_obj_del_async(HeartRate_Spo2_scr);
        HeartRate_Spo2_scr=NULL;
        }
    }

    if(target==Humiture_scr)
    {
        dir=lv_indev_get_gesture_dir(lv_indev_get_act());
        if(dir==LV_DIR_RIGHT)
        {
        lv_scr_load(main_screen);
        lv_obj_del_async(Humiture_scr);
        Humiture_scr=NULL;
        }
    }

    if(target==Steps_scr)
    {
        dir=lv_indev_get_gesture_dir(lv_indev_get_act());
        if(dir==LV_DIR_RIGHT)
        {
        lv_scr_load(main_screen);
        lv_obj_del_async(Steps_scr);
        Steps_scr=NULL;
        }
    }

    if(target==Calendar_scr)
    {
        dir=lv_indev_get_gesture_dir(lv_indev_get_act());
        if(dir==LV_DIR_RIGHT)
        {
        lv_scr_load(main_screen);
        lv_obj_del_async(Calendar_scr);
        Calendar_scr=NULL;
        }
    }

    if(target==Alarmclock_scr)
    {
        dir=lv_indev_get_gesture_dir(lv_indev_get_act());
        if(dir==LV_DIR_RIGHT)
        {
        lv_scr_load(main_screen);
        lv_obj_del_async(Alarmclock_scr);
        Calendar_scr=NULL;
        }
    }
		
    if(target==Sleep_scr)
    {
        dir=lv_indev_get_gesture_dir(lv_indev_get_act());
        if(dir==LV_DIR_RIGHT)
        {
        lv_scr_load(main_screen);
        lv_obj_del_async(Sleep_scr);
        Sleep_scr=NULL;
        }
    }

        if (target == AI_scr) {
        dir = lv_indev_get_gesture_dir(lv_indev_get_act());
        if (dir == LV_DIR_RIGHT) {
            lv_scr_load(main_screen);
            lv_obj_del_async(AI_scr);
            AI_scr = NULL;
        }
			}
}

void CreateHeartRate_Spo2_scr(void)
{
    /* ---------- ������Ļ ---------- */
    HeartRate_Spo2_scr = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(HeartRate_Spo2_scr, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_clear_flag(HeartRate_Spo2_scr, LV_OBJ_FLAG_SCROLLABLE);  // ��ֹ����

    /* ---------- ���� ---------- */
    lv_obj_t *title = lv_label_create(HeartRate_Spo2_scr);
    lv_label_set_text(title, "HeartRate&Spo2");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_20, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    /* ========== ���ʿ�Ƭ ========== */
    lv_obj_t *hr_card = lv_obj_create(HeartRate_Spo2_scr);
    lv_obj_set_size(hr_card, 200, 90);
    lv_obj_align(hr_card, LV_ALIGN_TOP_MID, 0, 50);
    lv_obj_set_style_radius(hr_card, 12, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(hr_card, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(hr_card, 0, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(hr_card, 10, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(hr_card, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(hr_card, 10, LV_STATE_DEFAULT);
    lv_obj_clear_flag(hr_card, LV_OBJ_FLAG_SCROLLABLE);

    // ����ͼ��
    lv_obj_t *hr_icon = lv_label_create(hr_card);
    lv_label_set_text(hr_icon, LV_SYMBOL_CHARGE);   // ����ͼ��ռλ
    lv_obj_set_style_text_font(hr_icon, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(hr_icon, lv_color_hex(0xFF3B30), LV_STATE_DEFAULT);
    lv_obj_align(hr_icon, LV_ALIGN_LEFT_MID, 10, 0);

    // ������ֵ
    hr_value = lv_label_create(hr_card);
    lv_label_set_text_fmt(hr_value, "%d BPM",96);
    lv_obj_set_style_text_font(hr_value, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(hr_value, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align_to(hr_value, hr_icon, LV_ALIGN_OUT_RIGHT_MID, 20, 0);

    /* ========== Ѫ����Ƭ ========== */
    lv_obj_t *spo2_card = lv_obj_create(HeartRate_Spo2_scr);
    lv_obj_set_size(spo2_card, 200, 90);
    lv_obj_align(spo2_card, LV_ALIGN_TOP_MID, 0, 155);
    lv_obj_set_style_radius(spo2_card, 12, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(spo2_card, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(spo2_card, 0, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(spo2_card, 10, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(spo2_card, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(spo2_card, 10, LV_STATE_DEFAULT);
    lv_obj_clear_flag(spo2_card, LV_OBJ_FLAG_SCROLLABLE);

    // Ѫ��ͼ��
    lv_obj_t *spo2_icon = lv_label_create(spo2_card);
    lv_label_set_text(spo2_icon, LV_SYMBOL_CHARGE);   // Ѫ��ͼ��ռλ
    lv_obj_set_style_text_font(spo2_icon, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(spo2_icon, lv_color_hex(0x34C759), LV_STATE_DEFAULT);  // ��ɫ
    lv_obj_align(spo2_icon, LV_ALIGN_LEFT_MID, 10, 0);

    // Ѫ����ֵ
    spo2_value = lv_label_create(spo2_card);
    lv_label_set_text_fmt(spo2_value, "%d %%",98);
    lv_obj_set_style_text_font(spo2_value, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(spo2_value, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align_to(spo2_value, spo2_icon, LV_ALIGN_OUT_RIGHT_MID, 20, 0);

    /* ---------- ����ʱ�� ---------- */
    HeartRate_Spo2_update_time = lv_label_create(HeartRate_Spo2_scr);
    lv_label_set_text(HeartRate_Spo2_update_time, "Loaded 10:25");
    lv_obj_set_style_text_font(HeartRate_Spo2_update_time, &lv_font_montserrat_14, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(HeartRate_Spo2_update_time, lv_color_hex(0x808080), LV_STATE_DEFAULT);
    lv_obj_align(HeartRate_Spo2_update_time, LV_ALIGN_BOTTOM_MID, 0, -15);

    /* ---------- �����¼� ---------- */
    lv_obj_add_event_cb(HeartRate_Spo2_scr, Gesture_cb, LV_EVENT_GESTURE, NULL);

    lv_scr_load(HeartRate_Spo2_scr);
}

void CreateHumiture_scr(void)
{
    /* ---------- ������Ļ ---------- */
    Humiture_scr = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(Humiture_scr, lv_color_hex(0x000000), LV_STATE_DEFAULT);

    /* ---------- ���� ---------- */
    lv_obj_t *title = lv_label_create(Humiture_scr);
    lv_label_set_text(title, "Humiture");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    /* ========== �¶ȿ�Ƭ ========== */
    lv_obj_t *temp_card = lv_obj_create(Humiture_scr);
    lv_obj_set_size(temp_card, 200, 90);
    lv_obj_align(temp_card, LV_ALIGN_TOP_MID, 0, 50);
    lv_obj_set_style_radius(temp_card, 12, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(temp_card, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(temp_card, 0, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(temp_card, 10, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(temp_card, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(temp_card, 10, LV_STATE_DEFAULT);

    // �¶�ͼ��
    lv_obj_t *temp_icon = lv_label_create(temp_card);
    lv_label_set_text(temp_icon, LV_SYMBOL_WARNING);
    lv_obj_set_style_text_font(temp_icon, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(temp_icon, lv_color_hex(0xFF6B35), LV_STATE_DEFAULT);
    lv_obj_align(temp_icon, LV_ALIGN_LEFT_MID, 10, 0);
		
    // �¶���ֵ
    temp_value = lv_label_create(temp_card);
    lv_label_set_text_fmt(temp_value, "%.1f C",0.0);
    lv_obj_set_style_text_font(temp_value, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(temp_value, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align_to(temp_value, temp_icon, LV_ALIGN_OUT_RIGHT_MID, 20, 0);

    /* ========== ʪ�ȿ�Ƭ ========== */
   
    
    lv_obj_t *humi_card = lv_obj_create(Humiture_scr);
    lv_obj_set_size(humi_card, 200, 90);
    lv_obj_align(humi_card, LV_ALIGN_TOP_MID, 0, 155);
    lv_obj_set_style_radius(humi_card, 12, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(humi_card, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(humi_card, 0, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(humi_card, 10, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(humi_card, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(humi_card, 10, LV_STATE_DEFAULT);
    lv_obj_clear_flag(humi_card, LV_OBJ_FLAG_SCROLLABLE);

    // ʪ��ͼ��

    lv_obj_t *humi_icon = lv_label_create(humi_card);
    lv_label_set_text(humi_icon, LV_SYMBOL_CHARGE);   // ʪ��ͼ��ռλ
    lv_obj_set_style_text_font(humi_icon, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(humi_icon, lv_color_hex(0x35A2FF), LV_STATE_DEFAULT);
    lv_obj_align(humi_icon, LV_ALIGN_LEFT_MID, 10, 0);

    // ʪ����ֵ

    humi_value = lv_label_create(humi_card);
    lv_label_set_text_fmt(humi_value, "%.1f %%",0.0);
    lv_obj_set_style_text_font(humi_value, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(humi_value, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align_to(humi_value, humi_icon, LV_ALIGN_OUT_RIGHT_MID, 20, 0);

    /* ---------- ����ʱ�� ---------- */
    Humiture_update_time = lv_label_create(Humiture_scr);
    lv_label_set_text(Humiture_update_time, "Loaded 10:25");
    lv_obj_set_style_text_font(Humiture_update_time, &lv_font_montserrat_14, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(Humiture_update_time, lv_color_hex(0x808080), LV_STATE_DEFAULT);
    lv_obj_align(Humiture_update_time, LV_ALIGN_BOTTOM_MID, 0, -15);

    /* ---------- �����¼� ---------- */
    lv_obj_add_event_cb(Humiture_scr, Gesture_cb, LV_EVENT_GESTURE, NULL);

    lv_scr_load(Humiture_scr);
}

void CreateAI_scr(void)
{
    /* ---------- 创建屏幕 ---------- */
    AI_scr = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(AI_scr, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_clear_flag(AI_scr, LV_OBJ_FLAG_SCROLLABLE);

    /* ---------- 标题 ---------- */
    lv_obj_t *title = lv_label_create(AI_scr);
    lv_label_set_text(title, "AI Health");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_20, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    /* ========== 评分卡片 ========== */
    lv_obj_t *score_card = lv_obj_create(AI_scr);
    lv_obj_set_size(score_card, 200, 90);
    lv_obj_align(score_card, LV_ALIGN_TOP_MID, 0, 50);
    lv_obj_set_style_radius(score_card, 12, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(score_card, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(score_card, 0, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(score_card, 10, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(score_card, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(score_card, 10, LV_STATE_DEFAULT);
    lv_obj_clear_flag(score_card, LV_OBJ_FLAG_SCROLLABLE);

    // 评分数字（示例 85）
    score_label = lv_label_create(score_card);
    lv_label_set_text_fmt(score_label, "%d", 0);
    lv_obj_set_style_text_font(score_label, &lv_font_montserrat_30, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(score_label, lv_color_hex(0x4CAF50), LV_STATE_DEFAULT);
    lv_obj_center(score_label);

    /* ========== 建议卡片 ========== */
		
    lv_obj_t * advice_card = lv_obj_create(AI_scr);
    lv_obj_set_size(advice_card, 200, 90);
    lv_obj_align(advice_card, LV_ALIGN_TOP_MID, 0, 155);  // 与温湿度卡片位置一致
    lv_obj_set_style_radius(advice_card, 12, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(advice_card, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(advice_card, 0, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(advice_card, 10, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(advice_card, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(advice_card, 10, LV_STATE_DEFAULT);
    lv_obj_clear_flag(advice_card, LV_OBJ_FLAG_SCROLLABLE);

    // 建议文本（支持换行）
    advice_label = lv_label_create(advice_card);
		
    lv_label_set_text(advice_label, "Keep exercising\nand sleep well!");
    lv_obj_set_style_text_font(advice_label, &lv_font_montserrat_16, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(advice_label, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_center(advice_label);

    /* ---------- 手势事件 ---------- */
    lv_obj_add_event_cb(AI_scr, Gesture_cb, LV_EVENT_GESTURE, NULL);

    /* ---------- 加载屏幕 ---------- */
    lv_scr_load(AI_scr);
}
void CreateSettings_scr(void)
{
    // ��ʵ��
}

void CreateSteps_scr(void)
{
    Steps_scr = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(Steps_scr, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_clear_flag(Steps_scr, LV_OBJ_FLAG_SCROLLABLE);

    /* ========== ��Բ����ʾ���� 0~6000�� ========== */
    step_arc_big = lv_arc_create(Steps_scr);
    lv_obj_set_size(step_arc_big, 200, 200);
    lv_arc_set_bg_angles(step_arc_big, 180, 360);
    lv_arc_set_range(step_arc_big, 0, 6000);
    lv_arc_set_value(step_arc_big, 0);

    // ������ť
    lv_obj_set_style_bg_opa(step_arc_big, LV_OPA_TRANSP, LV_PART_KNOB);
    lv_obj_clear_flag(step_arc_big, LV_OBJ_FLAG_CLICKABLE);

    // Բ����ϸ 24
    lv_obj_set_style_arc_color(step_arc_big, lv_color_hex(0xFF3B30), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(step_arc_big, 24, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(step_arc_big, lv_color_hex(0x2A2A2A), LV_PART_MAIN);
    lv_obj_set_style_arc_width(step_arc_big, 24, LV_PART_MAIN);

    lv_obj_center(step_arc_big);

    /* ========== СԲ����ʾ��·�� 0~400kcal ========== */
    step_arc_small = lv_arc_create(Steps_scr);
    lv_obj_set_size(step_arc_small, 140, 140);          // ֱ��С�ڴ�Բ����Ƕ����ʾ
    lv_arc_set_bg_angles(step_arc_small, 180, 360);
    lv_arc_set_range(step_arc_small, 0, 400);
    lv_arc_set_value(step_arc_small, 0);

    lv_obj_set_style_bg_opa(step_arc_small, LV_OPA_TRANSP, LV_PART_KNOB);
    lv_obj_set_style_pad_all(step_arc_small, 0, LV_PART_KNOB);
    lv_obj_clear_flag(step_arc_small, LV_OBJ_FLAG_CLICKABLE);

    // Բ����ϸ 18
    lv_obj_set_style_arc_color(step_arc_small, lv_color_hex(0xFF9500), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(step_arc_small, 18, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(step_arc_small, lv_color_hex(0x2A2A2A), LV_PART_MAIN);
    lv_obj_set_style_arc_width(step_arc_small, 18, LV_PART_MAIN);

    lv_obj_center(step_arc_small);   // �����ڴ�Բ��

    /* ========== ��ǩ ========== */
    step_label = lv_label_create(Steps_scr);
    lv_label_set_text_fmt(step_label, "%d/6000",1000);
    lv_obj_set_style_text_font(step_label, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(step_label, lv_color_hex(0xFF3B30), LV_STATE_DEFAULT);
    lv_obj_align(step_label, LV_ALIGN_BOTTOM_MID, 0, -100);

    // ������λ
    lv_obj_t *step_unit = lv_label_create(Steps_scr);
    lv_label_set_text(step_unit, "Steps");
    lv_obj_set_style_text_font(step_unit, &lv_font_montserrat_14, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(step_unit, lv_color_hex(0x808080), LV_STATE_DEFAULT);
    lv_obj_align_to(step_unit, step_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    // ��·����ֵ
    cal_label = lv_label_create(Steps_scr);
    lv_label_set_text_fmt(cal_label, "%d/500", (int)lv_arc_get_value(step_arc_small));
    lv_obj_set_style_text_font(cal_label, &lv_font_montserrat_16, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(cal_label, lv_color_hex(0xFF9500), LV_STATE_DEFAULT);
    lv_obj_align_to(cal_label, step_unit, LV_ALIGN_OUT_BOTTOM_MID, 0, 15);

    // ��·�ﵥλ
    lv_obj_t *cal_unit = lv_label_create(Steps_scr);
    lv_label_set_text(cal_unit, "kcal");
    lv_obj_set_style_text_font(cal_unit, &lv_font_montserrat_14, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(cal_unit, lv_color_hex(0x808080), LV_STATE_DEFAULT);
    lv_obj_align_to(cal_unit, cal_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    /* �����¼� */
    lv_obj_add_event_cb(Steps_scr, Gesture_cb, LV_EVENT_GESTURE, NULL);

    lv_scr_load(Steps_scr);
}

void CreateCalendar_scr(void)
{
    Calendar_scr=lv_obj_create(NULL);
		
    lv_obj_set_style_bg_color( Calendar_scr,lv_color_hex(0x000000),LV_STATE_DEFAULT);
	
    calendar=lv_calendar_create(Calendar_scr);
    lv_obj_set_size(calendar,220,240);
    lv_obj_align_to(calendar,Calendar_scr,LV_ALIGN_CENTER,0,0);
    lv_obj_set_style_border_width(calendar,0,LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(calendar,lv_color_hex(0x000000),LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(calendar,lv_color_hex(0xffffff),LV_STATE_DEFAULT);

//    lv_calendar_set_today_date(calendar,2026,6,1);
    lv_calendar_set_showed_date(calendar,2026,6);
	
    lv_obj_t *header = lv_calendar_header_arrow_create(calendar);
    lv_obj_clear_flag(header, LV_OBJ_FLAG_SCROLLABLE); 
    lv_obj_set_size(header,220,40);
    lv_obj_align_to(header,calendar,LV_ALIGN_OUT_TOP_MID,0,-50);
    lv_obj_set_style_bg_color(header, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(header, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);

    lv_obj_update_layout(calendar);
    lv_obj_add_event_cb(Calendar_scr,Gesture_cb,LV_EVENT_GESTURE,NULL);

    lv_scr_load(Calendar_scr);
}

void CreateAlarmclock_scr(void)
{
    /* ������Ļ */
    Alarmclock_scr = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(Alarmclock_scr, lv_color_hex(0x000000), LV_STATE_DEFAULT);

    /* ���� */
    lv_obj_t *title = lv_label_create(Alarmclock_scr);
    lv_label_set_text(title, "Alarmclock");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_20, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    /* ---------- ������ʾ��ǩ ---------- */
    alarm_display_label = lv_label_create(Alarmclock_scr);
    if (alarm_is_set) {
        lv_label_set_text_fmt(alarm_display_label, "%02d:%02d", alarm_hour, alarm_minute);
    } else {
        lv_label_set_text(alarm_display_label, "NO Alarmclock");
    }
    lv_obj_set_style_text_font(alarm_display_label, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(alarm_display_label, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(alarm_display_label, LV_ALIGN_CENTER, 0, -30);

    /* ---------- ���ð�ť ---------- */
    alarm_set_btn = lv_btn_create(Alarmclock_scr);
    lv_obj_set_size(alarm_set_btn, 160, 45);
    lv_obj_align(alarm_set_btn, LV_ALIGN_CENTER, 0, 70);
    lv_obj_set_style_radius(alarm_set_btn, 10, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(alarm_set_btn, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(alarm_set_btn, 0, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(alarm_set_btn, 8, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(alarm_set_btn, lv_color_hex(0x000000), LV_STATE_DEFAULT);

    lv_obj_t *btn_label = lv_label_create(alarm_set_btn);
    lv_label_set_text(btn_label, "SET Alarmclock");
    lv_obj_set_style_text_font(btn_label, &lv_font_montserrat_18, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(btn_label, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_center(btn_label);

    lv_obj_add_event_cb(alarm_set_btn, alarm_set_event_cb, LV_EVENT_CLICKED, NULL);

    /* ---------- ����ѡ������ ---------- */
    roller_container = lv_obj_create(Alarmclock_scr);
    lv_obj_set_size(roller_container, 180, 240);
    lv_obj_set_style_bg_opa(roller_container, LV_OPA_TRANSP, LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(roller_container, 0, LV_STATE_DEFAULT);
    lv_obj_center(roller_container);
		lv_obj_clear_flag(roller_container, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(roller_container, LV_OBJ_FLAG_HIDDEN);

    // Сʱ����
    alarm_hour_roller = lv_roller_create(roller_container);
    lv_roller_set_options(alarm_hour_roller,
        "00\n01\n02\n03\n04\n05\n06\n07\n08\n09\n"
        "10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n"
        "20\n21\n22\n23", LV_ROLLER_MODE_NORMAL);
    lv_roller_set_visible_row_count(alarm_hour_roller, 3);
    lv_obj_set_width(alarm_hour_roller, 80);
    lv_obj_set_style_text_font(alarm_hour_roller, &lv_font_montserrat_20, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(alarm_hour_roller, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(alarm_hour_roller, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(alarm_hour_roller, 0, LV_STATE_DEFAULT);
    lv_obj_align(alarm_hour_roller, LV_ALIGN_CENTER, -50, -20);

    // ���ӹ���
    alarm_min_roller = lv_roller_create(roller_container);
    lv_roller_set_options(alarm_min_roller,
        "00\n01\n02\n03\n04\n05\n06\n07\n08\n09\n"
        "10\n11\n12\n13\n14\n15\n16\n17\n18\n19\n"
        "20\n21\n22\n23\n24\n25\n26\n27\n28\n29\n"
        "30\n31\n32\n33\n34\n35\n36\n37\n38\n39\n"
        "40\n41\n42\n43\n44\n45\n46\n47\n48\n49\n"
        "50\n51\n52\n53\n54\n55\n56\n57\n58\n59", LV_ROLLER_MODE_NORMAL);
    lv_roller_set_visible_row_count(alarm_min_roller, 3);
    lv_obj_set_width(alarm_min_roller, 80);
    lv_obj_set_style_text_font(alarm_min_roller, &lv_font_montserrat_20, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(alarm_min_roller, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(alarm_min_roller, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(alarm_min_roller, 0, LV_STATE_DEFAULT);
    lv_obj_align(alarm_min_roller, LV_ALIGN_CENTER, 50, -20);

    // ð��
    colon_label = lv_label_create(roller_container);
    lv_label_set_text(colon_label, ":");
    lv_obj_set_style_text_font(colon_label, &lv_font_montserrat_24, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(colon_label, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(colon_label, LV_ALIGN_CENTER, 0, 0);

    // ȷ�ϰ�ť
    alarm_confirm_btn = lv_btn_create(roller_container);
    lv_obj_set_size(alarm_confirm_btn, 120, 40);
    lv_obj_align(alarm_confirm_btn, LV_ALIGN_CENTER, 0, 80);
    lv_obj_set_style_radius(alarm_confirm_btn, 10, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(alarm_confirm_btn, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(alarm_confirm_btn, 0, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(alarm_confirm_btn, 8, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(alarm_confirm_btn, lv_color_hex(0x000000), LV_STATE_DEFAULT);

    lv_obj_t *confirm_label = lv_label_create(alarm_confirm_btn);
    lv_label_set_text(confirm_label, "SET");
    lv_obj_set_style_text_font(confirm_label, &lv_font_montserrat_18, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(confirm_label, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_center(confirm_label);

    lv_obj_add_event_cb(alarm_confirm_btn, alarm_confirm_event_cb, LV_EVENT_CLICKED, NULL);

    /* �������� */
    lv_obj_add_event_cb(Alarmclock_scr, Gesture_cb, LV_EVENT_GESTURE, NULL);

    lv_scr_load(Alarmclock_scr);
}

void CreateSleep_scr(void)
{
    /* ������Ļ */
    Sleep_scr = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(Sleep_scr, lv_color_hex(0x000000), LV_STATE_DEFAULT);

    /* ---------- ���� "Sleep" ---------- */
    lv_obj_t *title = lv_label_create(Sleep_scr);
    lv_label_set_text(title, "Sleep");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_20, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    /* ---------- ��Ϣ��Ƭ ---------- */
    lv_obj_t *card = lv_obj_create(Sleep_scr);
    lv_obj_set_size(card, 210, 80);
    lv_obj_align(card, LV_ALIGN_TOP_MID, 0, 50);
    lv_obj_set_style_radius(card, 12, LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(card, lv_color_hex(0x1A1A1A), LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(card, 0, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(card, 10, LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(card, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(card, 10, LV_STATE_DEFAULT);

    /* ��Ƭ�ڣ�Ŀ��˯��ʱ�� */
    sleep_target_label = lv_label_create(card);
    lv_label_set_text_fmt(sleep_target_label, "Target: %d h",8);
    lv_obj_set_style_text_font(sleep_target_label, &lv_font_montserrat_14, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(sleep_target_label, lv_color_hex(0x808080), LV_STATE_DEFAULT);
    lv_obj_align(sleep_target_label, LV_ALIGN_TOP_LEFT, 0, 0);

    /* ˯�߿�ʼʱ�� (���) */
    lv_obj_t *start_time_label = lv_label_create(card);
    lv_label_set_text_fmt(start_time_label, "%d:%d",23,20);
    lv_obj_set_style_text_font(start_time_label, &lv_font_montserrat_16, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(start_time_label, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(start_time_label, LV_ALIGN_LEFT_MID, 0, 0);

    /* ˯�߽���ʱ�� (�Ҳ�) */
    lv_obj_t *end_time_label = lv_label_create(card);
    lv_label_set_text_fmt(end_time_label, "%d:%d",7,30);
    lv_obj_set_style_text_font(end_time_label, &lv_font_montserrat_16, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(end_time_label, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(end_time_label, LV_ALIGN_RIGHT_MID, 0, 0);

    /* ������ */
    sleep_bar = lv_bar_create(card);
    lv_obj_set_size(sleep_bar, 100, 14);
    lv_obj_align(sleep_bar, LV_ALIGN_CENTER, 0, 0);
    lv_bar_set_range(sleep_bar, 0, 480);          // 8СʱĿ�� = 480����
    lv_bar_set_value(sleep_bar, 450, LV_ANIM_OFF); // ��ʾ˯�� 450���� = 7.5Сʱ
    // ���ý�������ʽ
    lv_obj_set_style_bg_color(sleep_bar, lv_color_hex(0x333333), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(sleep_bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(sleep_bar, 4, LV_PART_MAIN);
    lv_obj_set_style_anim_time(sleep_bar, 0, LV_PART_MAIN); // ��ֹ����

    lv_obj_set_style_bg_color(sleep_bar, lv_color_hex(0x6C63FF), LV_PART_INDICATOR); // ��ɫָʾ��
    lv_obj_set_style_radius(sleep_bar, 4, LV_PART_INDICATOR);

    /* ---------- ˯����ʱ����ǩ ---------- */
    sleep_total_label = lv_label_create(Sleep_scr);
    lv_label_set_text(sleep_total_label, "Total: 7h 30m");
    lv_obj_set_style_text_font(sleep_total_label, &lv_font_montserrat_18, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(sleep_total_label, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
    lv_obj_align(sleep_total_label, LV_ALIGN_TOP_MID, 0, 170);  // ��Ƭ�·�

    /* ---------- ����ʱ���ǩ ---------- */
    sleep_update_label = lv_label_create(Sleep_scr);
    lv_label_set_text(sleep_update_label, "Loaded 08:00");
    lv_obj_set_style_text_font(sleep_update_label, &lv_font_montserrat_14, LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(sleep_update_label, lv_color_hex(0x808080), LV_STATE_DEFAULT);
    lv_obj_align(sleep_update_label, LV_ALIGN_BOTTOM_MID, 0, -15);

    /* �����¼� */
    lv_obj_add_event_cb(Sleep_scr, Gesture_cb, LV_EVENT_GESTURE, NULL);

    lv_scr_load(Sleep_scr);
}

/* ��Ļ�л����� */
static void switch_screen(uint8_t screen_idx)
{
    if(screen_idx == current_screen) return;

    lv_scr_load_anim_t anim_type;

    /* ���ݵ�ǰ��Ļ��Ŀ����Ļѡ�񶯻� */
    if(current_screen == 0) {
        /* ������Ļ�л� */
        if(screen_idx == 1) {
            anim_type = LV_SCR_LOAD_ANIM_MOVE_TOP;  /* ���ϻ���������Ļ2 */
        } else if(screen_idx == 2) {
            anim_type = LV_SCR_LOAD_ANIM_MOVE_LEFT;  /* ���󻬶�������Ļ3 */
        } else {
            anim_type = LV_SCR_LOAD_ANIM_FADE_ON;
        }
    } else if(screen_idx == 0) {
        /* ��������Ļ */
        if(current_screen == 1) {
            anim_type = LV_SCR_LOAD_ANIM_MOVE_BOTTOM;  /* ���»����������� */
        } else if(current_screen == 2) {
            anim_type = LV_SCR_LOAD_ANIM_MOVE_RIGHT;  /* ���һ����������� */
        } else {
            anim_type = LV_SCR_LOAD_ANIM_FADE_ON;
        }
    } else {
        anim_type = LV_SCR_LOAD_ANIM_FADE_ON;
    }

    current_screen = screen_idx;

    switch(screen_idx) {
        case 0:
            lv_scr_load_anim(screen1, anim_type, 200, 0, false);
            break;
        case 1:
            lv_scr_load_anim(screen2, anim_type, 200, 0, false);
            break;
        case 2:
            lv_scr_load_anim(screen3, anim_type, 200, 0, false);
            break;
    }
}

void FunctionMeun_cb(lv_event_t *e)
{   main_screen=lv_scr_act();

    lv_obj_t *target=lv_event_get_target(e);

    if(target==cell[0])
        {
            // ��������Ѫ������
            CreateHeartRate_Spo2_scr();
        }
    if(target==cell[1])
        {
            CreateHumiture_scr();
        }
    if(target==cell[2])
        {
            CreateAI_scr();
        }
    if(target==cell[3])
        {
            CreateSettings_scr();
        }
    if(target==cell[4])
        {
            CreateSteps_scr();
        }
    if(target==cell[5])
        {
             CreateCalendar_scr();
        }
    if(target==cell[6])
        {
            CreateAlarmclock_scr();
        }
    if(target==cell[7])
        {
            CreateSleep_scr();
        }
    if(target==cell[8])
        {   
            CreateHeartRate_Spo2_scr();
        }
}

void Option_cb(lv_event_t *e)
{
    lv_obj_t *target=lv_event_get_target(e);
    for(uint8_t i=0;i<6;i++)
    {
        if(target==btn[i])
        {
            // ���ڴ˴���ѡ�ť���
        }
    }
}

void led_event_cb(lv_event_t *e)
{
    lv_obj_t *led= lv_event_get_target(e);
    lv_led_toggle(led);
}

/* ����Ļ���ƻص� */
static void screen_gesture_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());

        /* ����Ļ(screen1)���ƴ��� */
        if(current_screen == 0) {
            if(dir == LV_DIR_TOP) {
                /* ���ϻ����л�����Ļ2 */
                switch_screen(1);
            }
            else if(dir == LV_DIR_LEFT) {
                /* ���󻬶��л�����Ļ3 */
                switch_screen(2);
            }
        }
        /* ��Ļ2(screen2)���ƴ��� */
        else if(current_screen == 1) {
            if(dir == LV_DIR_BOTTOM) {
                /* ���»�����������Ļ */
                switch_screen(0);
            }
        }
        /* ��Ļ3(screen3)���ƴ��� */
        else if(current_screen == 2) {
            if(dir == LV_DIR_RIGHT) {
                /* ���һ�����������Ļ */
                switch_screen(0);
            }
        }
    }
}

uint8_t i=0;
void my_gui(void)
{
    /* ��Ļ1 - ����Ļ */
    screen1 = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen1, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_add_event_cb(screen1, screen_gesture_event_cb, LV_EVENT_GESTURE, NULL);

    lv_obj_t *wallpaper = lv_img_create(screen1);
    lv_img_set_src(wallpaper, &img_test);

    label_time = lv_label_create(screen1);
    label_date = lv_label_create(screen1);

    lv_obj_set_style_text_color(label_time, lv_color_hex(0xffffff), LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(label_time, &lv_font_montserrat_40, LV_STATE_DEFAULT);
    lv_label_set_text_fmt(label_time, "%d:%d", 16, 52);

    lv_obj_set_style_text_color(label_date, lv_color_hex(0xffffff), LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(label_date, &lv_font_montserrat_20, LV_STATE_DEFAULT);
    lv_label_set_text_fmt(label_date, "%d/%d  %s", 5, 29, "Sunday");

  
    lv_obj_set_pos(label_time, 70, 180);
    lv_obj_align_to(label_date, label_time, LV_ALIGN_OUT_BOTTOM_MID, 0, 0);

    /* ��Ļ2 - ���ܲ˵���Ļ */
    screen2 = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen2, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_add_event_cb(screen2, screen_gesture_event_cb, LV_EVENT_GESTURE, NULL);

    lv_obj_set_style_pad_row(screen2, 15, LV_STATE_DEFAULT);
    lv_obj_set_style_pad_column(screen2, 10, LV_STATE_DEFAULT);
    lv_obj_set_layout(screen2, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(screen2, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(screen2, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    static lv_style_t style_circle;
    lv_style_init(&style_circle);
    lv_style_set_radius(&style_circle, LV_RADIUS_CIRCLE);
    lv_style_set_border_width(&style_circle, 0);
    lv_style_set_bg_opa(&style_circle, 0);
    lv_style_set_clip_corner(&style_circle, true);

    for(uint8_t i = 0; i < 9; i++)
    {
        cell[i] = lv_btn_create(screen2);
        lv_obj_set_size(cell[i], 70, 70);
        lv_obj_add_style(cell[i], &style_circle, LV_STATE_DEFAULT);
        lv_obj_set_scroll_dir(cell[i], LV_DIR_NONE);
        lv_obj_add_event_cb(cell[i], FunctionMeun_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t *imgs = lv_img_create(cell[i]);
        lv_img_set_src(imgs, IMG[i]);
        lv_obj_center(imgs);
    }

    /* ��Ļ3 - ѡ����Ļ */
    screen3 = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen3, lv_color_hex(0x000000), LV_STATE_DEFAULT);
    lv_obj_add_event_cb(screen3, screen_gesture_event_cb, LV_EVENT_GESTURE, NULL);

    lv_obj_set_style_pad_row(screen3, 15, LV_STATE_DEFAULT);
    lv_obj_set_style_pad_column(screen3, 10, LV_STATE_DEFAULT);
    lv_obj_set_layout(screen3, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(screen3, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(screen3, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    const char *tab_icons[6] = {
        LV_SYMBOL_CHARGE,
        LV_SYMBOL_BELL,
        LV_SYMBOL_SETTINGS,
        LV_SYMBOL_BATTERY_FULL,
        LV_SYMBOL_BLUETOOTH,
        LV_SYMBOL_BARS
    };

    static lv_style_t Option_style;
    lv_style_init(&Option_style);
    lv_style_set_bg_color(&Option_style, lv_color_hex(0x2d2d2d));
    lv_style_set_border_width(&Option_style, 0);
    lv_style_set_bg_opa(&Option_style, LV_OPA_COVER);
    lv_style_set_radius(&Option_style, 20);

    static lv_style_t btn_pressed_style;
    lv_style_init(&btn_pressed_style);
    lv_style_set_bg_color(&btn_pressed_style, lv_color_hex(0x404040));
    lv_style_set_bg_opa(&btn_pressed_style, LV_OPA_COVER);

    for(uint8_t i = 0; i < 6; i++)
    {
        btn[i] = lv_btn_create(screen3);
        lv_obj_set_size(btn[i], 100, 65);
        lv_obj_add_style(btn[i], &Option_style, LV_STATE_DEFAULT);
        lv_obj_add_style(btn[i], &btn_pressed_style, LV_STATE_PRESSED);

        lv_obj_t *icon_label = lv_label_create(btn[i]);
        lv_label_set_text(icon_label, tab_icons[i]);
        lv_obj_set_style_text_color(icon_label, lv_color_hex(0xFFFFFF), LV_STATE_DEFAULT);
        lv_obj_set_style_text_font(icon_label, &lv_font_montserrat_40, LV_STATE_DEFAULT);

        lv_obj_set_flex_flow(btn[i], LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flex_align(btn[i], LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

        lv_obj_add_event_cb(btn[i], Option_cb, LV_EVENT_CLICKED, NULL);
    }

    /* ���õ�ǰ��ĻΪ����Ļ */
    main_screen = screen1;
    current_screen = 0;
    lv_scr_load(screen1);
}

void Refresh_HeartRate_Spo2_scr(uint8_t *HeartRate,float *BloodOxygen,int8_t *state)
{
        if(HeartRate_Spo2_scr!=NULL)
    {
        if(*state==1)
        {   

            lv_label_set_text_fmt(hr_value,"%dBPM",*HeartRate);
            lv_label_set_text_fmt(spo2_value,"%.0f%%",*BloodOxygen);
        }
        else if(*state==0)
        {
            lv_label_set_text_fmt(hr_value,"Place");
            lv_label_set_text_fmt(spo2_value,"Place");
        }
        else if(*state==-1)
        {
            lv_label_set_text_fmt(hr_value,"Retry");
            lv_label_set_text_fmt(spo2_value,"Retry");
        }

    }
}

void Refresh_Humiture_scr(float *Teperture,float *Humidity)
{
    if(Humiture_scr!=NULL)
    {

    lv_label_set_text_fmt(temp_value, "%.2f C",*Teperture);
    lv_label_set_text_fmt(humi_value, "%.2f %%",*Humidity);

    }
}

void Refresh_Steps_scr(uint16_t *steps,uint16_t *kcal)
{
        if(Steps_scr!=NULL)
    {
        lv_label_set_text_fmt(step_label, "%d/6000",*steps);
        lv_arc_set_value(step_arc_big, *steps);
        lv_arc_set_value(step_arc_small, *kcal);
        lv_label_set_text_fmt(cal_label, "%d/500", *kcal);

        
    }
}
const char* weekday_to_str(uint8_t weekday)
{
    
    static const char* weekdays[] = {
        "",              // 索引0 不使用
        "Monday",        // 1
        "Tuesday",       // 2
        "Wednesday",     // 3
        "Thursday",      // 4
        "Friday",        // 5
        "Saturday",      // 6
        "Sunday"         // 7
    };
    
    if (weekday < 1 || weekday > 7) {
        return "Unknown";
    }
    return weekdays[weekday];
}

//显示主屏幕时间，各个分屏幕的刷新时间
void Refresh_Time(MyRTC_t *time)
{
    
    lv_label_set_text_fmt(label_date, "%2d/%2d  %s", time->Month, time->Date, weekday_to_str(time->WeekDay));
    lv_label_set_text_fmt(label_time, "%02d:%02d", time->Hours, time->Minutes);
    
        if(Humiture_scr!=NULL)
    {
        lv_label_set_text_fmt(Humiture_update_time, "Loaded %d:%d",time->Hours, time->Minutes);
    }
     if(HeartRate_Spo2_scr!=NULL)
    {
        lv_label_set_text_fmt(HeartRate_Spo2_update_time, "Loaded %d:%d",time->Hours, time->Minutes);
    }

    if(Calendar_scr!=NULL)
    {
    lv_calendar_set_today_date(calendar,time->Year,time->Month,time->Date);
    lv_calendar_set_showed_date(calendar,time->Year,time->Month);
		
    }
}

void Refresh_Falldown(uint8_t *flag)
{
       
}

void Refresh_Ai_scr(float *score,char *str)
{
	if(AI_scr!=NULL)
	{
		lv_label_set_text_fmt(score_label, "%.1f", *score);
    lv_label_set_text_fmt(advice_label, "%s",str);
		
	}
}