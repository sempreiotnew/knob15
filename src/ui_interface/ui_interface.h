#pragma once
#include <lvgl.h>

// Expose the labels globally
extern lv_obj_t *labelTemperature;
extern lv_obj_t *labelHumidity;
extern lv_obj_t *labelPressure;
extern lv_obj_t *labelIAQ;
extern lv_obj_t *labelGasResistance;
extern lv_obj_t *labelLoading;
extern lv_obj_t* loadingScreen;

// Function to create all labels
void create_labels_ui();
void update_labels(float temperature, float humidity, float pressure, float gasR, float iaq);
void show_loading();
void hide_loading();
lv_obj_t *get_logo_no_shadow();
void remove_logo(lv_obj_t * logo);
void screen();