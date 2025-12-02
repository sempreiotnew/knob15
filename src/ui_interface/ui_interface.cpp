#include <lvgl.h>

static lv_style_t style_bg;
static lv_style_t style_grid;
static lv_style_t style_glow;

/* --- Small animation for the LED glow --- */
static void glow_anim_cb(void *obj, int32_t v)
{
    lv_obj_set_style_shadow_width((lv_obj_t *)obj, v, 0);
}

void ui_create_tech_background()
{
    lv_obj_t *scr = lv_scr_act();

    /* ---------------------------
     * 1) DARK BACKGROUND
     * --------------------------- */
    lv_style_init(&style_bg);
    lv_style_set_bg_color(&style_bg, lv_color_hex(0x0A0A0F));
    lv_style_set_bg_grad_color(&style_bg, lv_color_hex(0x1A1A25));
    lv_style_set_bg_grad_dir(&style_bg, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(&style_bg, LV_OPA_COVER);

    lv_obj_add_style(scr, &style_bg, 0);


    /* ---------------------------
     * 2) TECHNOLOGY GRID LINES
     * --------------------------- */
    lv_obj_t *grid = lv_obj_create(scr);
    lv_obj_remove_style_all(grid);
    lv_obj_set_size(grid, LV_HOR_RES, LV_VER_RES);
    lv_obj_set_style_bg_opa(grid, LV_OPA_TRANSP, 0);

    lv_style_init(&style_grid);
    lv_style_set_border_color(&style_grid, lv_color_hex(0x22222F));
    lv_style_set_border_width(&style_grid, 1);
    lv_style_set_bg_opa(&style_grid, LV_OPA_TRANSP);

    // subtle vertical lines
    lv_obj_add_style(grid, &style_grid, LV_PART_MAIN);

    lv_obj_set_style_bg_img_src(grid, NULL, LV_PART_MAIN);

    // create vertical lines
    for (int x = 0; x < LV_HOR_RES; x += 25) {
        lv_obj_t *line = lv_obj_create(grid);
        lv_obj_remove_style_all(line);
        lv_obj_set_size(line, 1, LV_VER_RES);
        lv_obj_set_style_bg_color(line, lv_color_hex(0x202028), 0);
        lv_obj_set_style_bg_opa(line, 80, 0);
        lv_obj_set_pos(line, x, 0);
    }

    // create horizontal lines
    for (int y = 0; y < LV_VER_RES; y += 25) {
        lv_obj_t *line = lv_obj_create(grid);
        lv_obj_remove_style_all(line);
        lv_obj_set_size(line, LV_HOR_RES, 1);
        lv_obj_set_style_bg_color(line, lv_color_hex(0x202028), 0);
        lv_obj_set_style_bg_opa(line, 60, 0);
        lv_obj_set_pos(line, 0, y);
    }


    /* ---------------------------
     * 3) LED GLOW BEHIND LABELS
     * --------------------------- */
    lv_style_init(&style_glow);
    lv_style_set_radius(&style_glow, LV_RADIUS_CIRCLE);
    lv_style_set_bg_color(&style_glow, lv_color_hex(0x00C8FF));
    lv_style_set_bg_opa(&style_glow, 40);
    lv_style_set_shadow_color(&style_glow, lv_color_hex(0x00C8FF));
    lv_style_set_shadow_opa(&style_glow, 180);
    lv_style_set_shadow_width(&style_glow, 28);

    // One glow that pulses behind ALL labels
    lv_obj_t *glow = lv_obj_create(scr);
    lv_obj_remove_style_all(glow);
    lv_obj_add_style(glow, &style_glow, 0);

    lv_obj_set_size(glow, 250, 300);
    lv_obj_align(glow, LV_ALIGN_CENTER, 0, 0);

    // Animation (LED pulse)
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, glow);
    lv_anim_set_time(&a, 1800);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_values(&a, 20, 35);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_set_exec_cb(&a, glow_anim_cb);
    lv_anim_start(&a);
}
