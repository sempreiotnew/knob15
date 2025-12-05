#include "ui_interface.h"
#include "lvgl_v8_port.h"


// Global variables
lv_obj_t *labelTemperature = nullptr;
lv_obj_t *labelHumidity = nullptr;
lv_obj_t *labelPressure = nullptr;
lv_obj_t *labelIAQ = nullptr;
lv_obj_t *labelPressureSea = nullptr;
lv_obj_t *labelLoading = nullptr;
lv_obj_t * waiting_data = nullptr;

lv_obj_t *screen_main = nullptr;
LV_IMG_DECLARE(logo_no_shadow);

lv_obj_t * create_main_screen(){
    screen_main = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen_main, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(screen_main, LV_OPA_COVER, 0);
    lv_obj_set_style_text_color(screen_main, lv_color_white(), 0);
    lv_disp_load_scr(screen_main);
    return screen_main;
}

lv_obj_t *get_mini_logo_no_shadow(void) {
    lv_obj_clear_flag(lv_scr_act(), LV_OBJ_FLAG_SCROLLABLE); 
    
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(lv_scr_act(), LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_set_style_text_color(lv_scr_act(), lv_color_white(), LV_PART_MAIN);
    lv_obj_t *img = lv_img_create(lv_scr_act());
    lv_img_set_zoom(img, 32);
    lv_img_set_src(img, &logo_no_shadow);
    lv_obj_center(img);
    return img;
}



void create_labels_ui() {
    lvgl_port_lock(-1);

    if(labelLoading) {
        lv_obj_del(labelLoading);
        labelLoading = nullptr;
    } 

    waiting_data = lv_label_create(screen_main);

    lv_label_set_text(waiting_data, "Aguardando dados do sensor...");
    lv_obj_set_style_text_font(waiting_data, &lv_font_montserrat_20, 0);
    lv_obj_align(waiting_data, LV_ALIGN_CENTER, 0, 0);
    

    labelTemperature = lv_label_create(screen_main);
    lv_label_set_text(labelTemperature, "");
    lv_obj_set_style_text_font(labelTemperature, &lv_font_montserrat_30, 0);
    

    labelHumidity = lv_label_create(screen_main);
    lv_label_set_text(labelHumidity, "");
    lv_obj_set_style_text_font(labelHumidity, &lv_font_montserrat_30, 0);
    

    labelPressure = lv_label_create(screen_main);
    lv_label_set_text(labelPressure, "");
    lv_obj_set_style_text_font(labelPressure, &lv_font_montserrat_30, 0);

    labelPressureSea =  lv_label_create(screen_main);
    lv_label_set_text(labelPressureSea, "");
    lv_obj_set_style_text_font(labelPressureSea, &lv_font_montserrat_30, 0);
    

    int yStart = -80;
    int spacing = 40;
    

    lv_obj_align(get_mini_logo_no_shadow(), LV_ALIGN_CENTER, 0, yStart - 60);
    yStart = yStart + 30;
    lv_obj_align(labelTemperature, LV_ALIGN_CENTER, 0, yStart);
    lv_obj_align(labelHumidity, LV_ALIGN_CENTER, 0, yStart + spacing);
    lv_obj_align(labelPressure, LV_ALIGN_CENTER, 0, yStart + spacing*2);
    lv_obj_align(labelPressureSea, LV_ALIGN_CENTER, 0, yStart + spacing*3);    

    lvgl_port_unlock();
    lv_task_handler();
}

void show_loading() {
    lvgl_port_lock(-1);
    labelLoading = lv_label_create(lv_scr_act());
    lv_label_set_text(labelLoading, "Conectando bluetooth...");
    lv_obj_set_style_text_font(labelLoading, &lv_font_montserrat_30, 0);
    lv_obj_align(labelLoading, LV_ALIGN_CENTER, 0, 0);
    lvgl_port_unlock();
}

void hide_loading(){
    // Hide loading label on first data
    lv_obj_add_flag(labelLoading, LV_OBJ_FLAG_HIDDEN);
}

void update_labels(float temperature, float humidity, float pressure, float pressure_sea) {
    lvgl_port_lock(-1);
    char buf[32];

    if(waiting_data) {
        lv_obj_add_flag(waiting_data, LV_OBJ_FLAG_HIDDEN);
    }
    

    snprintf(buf, sizeof(buf), "Temp: %.2f C", temperature);
    lv_label_set_text(labelTemperature, buf);
    

    snprintf(buf, sizeof(buf), "Hum: %.2f %%", humidity);
    lv_label_set_text(labelHumidity, buf);
    
    
    snprintf(buf, sizeof(buf), "Pres: %.2f Pa", pressure);
    lv_label_set_text(labelPressure, buf);
    

    snprintf(buf, sizeof(buf), "Pres: %.2f Hpa", pressure_sea);
    lv_label_set_text(labelPressureSea, buf);
    

    lvgl_port_unlock();
}



lv_obj_t *get_logo_no_shadow(void) {
    lv_obj_clear_flag(lv_scr_act(), LV_OBJ_FLAG_SCROLLABLE); 
    // lv_coord_t sw = lv_disp_get_hor_res(NULL);
    // lv_coord_t sh = lv_disp_get_ver_res(NULL);

    // /* diameter = smallest screen dimension (ensure circle fits) */
    // lv_coord_t dia = LV_MIN(sw, sh);

    // /* Make display background color black too (helpful) */
    // lv_disp_set_bg_color(NULL, lv_color_black());

    // /* Create a centered black circle that covers the visible round area */
    // lv_obj_t *c = lv_obj_create(lv_scr_act());
    // lv_obj_remove_style_all(c);
    // lv_obj_set_size(c, dia, dia);
    // lv_obj_align(c, LV_ALIGN_CENTER, 0, 0);

    // /* make it a circle */
    // lv_obj_set_style_radius(c, dia / 2, 0);

    // /* fill it black, opaque */
    // lv_obj_set_style_bg_color(c, lv_color_black(), 0);
    // lv_obj_set_style_bg_opa(c, LV_OPA_COVER, 0);

    // /* send it to background so other widgets draw on top */
    // lv_obj_move_background(c);
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(lv_scr_act(), LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_set_style_text_color(lv_scr_act(), lv_color_white(), LV_PART_MAIN);
    lv_obj_t *img = lv_img_create(lv_scr_act());
    lv_img_set_zoom(img, 64);
    lv_img_set_src(img, &logo_no_shadow);
    lv_obj_center(img);
    return img;
}

void remove_logo(lv_obj_t * logo){
    lv_obj_del(logo);
}


void attach_gesture(lv_obj_t *scr, lv_event_cb_t event_cb, lv_event_code_t event_gesture) {
    lv_obj_add_event_cb(scr, event_cb, event_gesture, NULL);
}

