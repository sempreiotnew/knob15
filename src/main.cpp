/*
 * SPDX-FileCopyrightText: 2024-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <Arduino.h>
#include <esp_display_panel.hpp>
#include <lvgl.h>
#include "lvgl_v8_port.h"

#include <ESP_Knob.h>
#include <Button.h>
#include <ui_interface/ui_interface.h>
#include <NimBLEDevice.h>
#include <ble/nimble.h>

// static NimBLEAdvertisedDevice* targetDevice = nullptr;
static const NimBLEAdvertisedDevice* targetDevice = nullptr;
static NimBLEClient* client = nullptr;
float temperature = 0, pressure = 0, humidity = 0, iaq = 0, gasResistance = 0, co2 = 0, voc = 0;

static unsigned long lastTouchMillis = 0;
static const unsigned long SCREEN_TIMEOUT_MS = 60000UL; // 1 minute
static bool screenIsOff = false;

static esp_panel::drivers::LCD *lcd_ptr = nullptr;

static void gesture_event_cb(lv_event_t * e);
static void touch_wake_cb(lv_event_t *e);

static void touch_wake_cb(lv_event_t *e)
{
    lastTouchMillis = millis();

    Serial.println("Screen TOUCHED");
    if (screenIsOff && lcd_ptr) {
        // Restore brightness
        lcd_ptr->setDisplayOnOff(true);
        screenIsOff = false;
        Serial.println("💡 SCREEN ON (touch)");
    }
}

/**
/* To use the built-in examples and demos of LVGL uncomment the includes below respectively.
 * You also need to copy `lvgl/examples` to `lvgl/src/examples`. Similarly for the demos `lvgl/demos` to `lvgl/src/demos`.
 */
// #include <demos/lv_demos.h>
// #include <examples/lv_examples.h>

#define GPIO_NUM_KNOB_PIN_A     6
#define GPIO_NUM_KNOB_PIN_B     5
#define GPIO_BUTTON_PIN         GPIO_NUM_0

using namespace esp_panel::drivers;
using namespace esp_panel::board;


int currentScreen = 0;

void notifyCallback(
    NimBLERemoteCharacteristic* characteristic,
    uint8_t* data,
    size_t length,
    bool isNotify
) {
    Serial.print("📩 Notification");
    
    String msg = String((char*)data).substring(0, length);

    Serial.println("📩 Received: " + msg);

    // Parse fields
    

    int tIndex = msg.indexOf("T:");
    int hIndex = msg.indexOf("H:");
    int pIndex = msg.indexOf("P:");
    int gasResistanceIndex = msg.indexOf("GR:");
    int co2Index = msg.indexOf("CO2:");
    int vocIndex = msg.indexOf("VOC:");
    int iaqIndex = msg.indexOf("IAQ:");

    if (tIndex != -1) {
        temperature = msg.substring(tIndex + 2, msg.indexOf(",", tIndex)).toFloat();
    }
    if (hIndex != -1) {
        humidity = msg.substring(hIndex + 2, msg.indexOf(",", hIndex)).toFloat();
    }
    if (pIndex != -1) {
        pressure = msg.substring(pIndex + 2, msg.indexOf(",", pIndex)).toFloat();
    }
    if (gasResistanceIndex != -1) {
        gasResistance = msg.substring(gasResistanceIndex + 3, msg.indexOf(",", gasResistanceIndex)).toFloat();
    }
    if (co2Index != -1) {
        co2 = msg.substring(co2Index + 4, msg.indexOf(",", co2Index)).toFloat();
    }
    if (vocIndex != -1) {
        voc = msg.substring(vocIndex + 4, msg.indexOf(",", vocIndex)).toFloat();
    }
    if (iaqIndex != -1) {
        iaq = msg.substring(iaqIndex + 4).toFloat();
    }
    

    lvgl_port_lock(-1);
    update_labels(temperature, humidity, pressure, gasResistance, iaq);
    lvgl_port_unlock();
    Serial.printf("✅ Parsed -> Temp: %.2f  Hum: %.2f Press %2.f Gas R %2.f IAQ: %.2f\n", temperature, humidity, pressure, gasResistance, iaq);
}



/*Knob event definition*/
ESP_Knob *knob;
void onKnobLeftEventCallback(int count, void *usr_data)
{
    // Serial.printf("Detect left event, count is %d\n", count);
    lvgl_port_lock(-1);
    // LVGL_knob_event((void*)KNOB_LEFT);
    lvgl_port_unlock();
}

void onKnobRightEventCallback(int count, void *usr_data)
{
    // Serial.printf("Detect right event, count is %d\n", count);
    lvgl_port_lock(-1);
    // LVGL_knob_event((void*)KNOB_RIGHT);
    lvgl_port_unlock();
}

static void SingleClickCb(void *button_handle, void *usr_data) {
    // Serial.println("Button Single Click");
    lvgl_port_lock(-1);
    // LVGL_button_event((void*)BUTTON_SINGLE_CLICK);
    ESP.restart();
    lvgl_port_unlock();
}

static void DoubleClickCb(void *button_handle, void *usr_data)
{
    // Serial.println("Button Double Click");
}

static void LongPressStartCb(void *button_handle, void *usr_data) {
    // Serial.println("Button Long Press Start");
    lvgl_port_lock(-1);
    // LVGL_button_event((void*)BUTTON_LONG_PRESS_START);
    lvgl_port_unlock();
}


// lv_obj_t *screen_main;
lv_obj_t *screen_details;
lv_obj_t *screen_settings;

void set_call_back(lv_obj_t *src){
    attach_gesture(src, touch_wake_cb);
    attach_gesture(src, gesture_event_cb);
}

void screen(){
    

    // Create SCREEN 2
    screen_details = lv_obj_create(NULL);
    lv_obj_t *label_details = lv_label_create(screen_details);
    lv_label_set_text(label_details, "DETAIL SCREEN");
    lv_obj_center(label_details);
    set_call_back(screen_details);
}




static void gesture_event_cb(lv_event_t * e)
{
    if(lv_event_get_code(e) != LV_EVENT_GESTURE) return;

    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_get_act());

    if(dir == LV_DIR_RIGHT) {
        Serial.println("➡️  Swipe RIGHT");
        Serial.println(currentScreen);

        if(currentScreen == 0) {
            screen();
            lv_disp_load_scr(screen_details);
            currentScreen = 1;
        }
        else if(currentScreen == 1) {
            lv_disp_load_scr(screen_main);
            currentScreen = 0;
        }
    }

    // else if(dir == LV_DIR_LEFT) {
    //     Serial.println("⬅️  Swipe LEFT");
    //     Serial.println(currentScreen);

    //     if(currentScreen == 2) {
    //         lv_disp_load_scr(screen_details);
    //         currentScreen = 1;
    //     }
    //     else if(currentScreen == 1) {
    //         lv_disp_load_scr(screen_details);
    //         currentScreen = 0;
    //     }
    // }
}




void setup()
{
    Serial.begin(115200);

    Serial.println("Initializing board");
    Board *board = new Board();
    board->init();
#if LVGL_PORT_AVOID_TEARING_MODE
    auto lcd = board->getLCD();
    // When avoid tearing function is enabled, the frame buffer number should be set in the board driver
    lcd->configFrameBufferNumber(LVGL_PORT_DISP_BUFFER_NUM);
#if ESP_PANEL_DRIVERS_BUS_ENABLE_RGB && CONFIG_IDF_TARGET_ESP32S3
    auto lcd_bus = lcd->getBus();
    /**
     * As the anti-tearing feature typically consumes more PSRAM bandwidth, for the ESP32-S3, we need to utilize the
     * "bounce buffer" functionality to enhance the RGB data bandwidth.
     * This feature will consume `bounce_buffer_size * bytes_per_pixel * 2` of SRAM memory.
     */
    if (lcd_bus->getBasicAttributes().type == ESP_PANEL_BUS_TYPE_RGB) {
        static_cast<BusRGB *>(lcd_bus)->configRGB_BounceBufferSize(lcd->getFrameWidth() * 10);
    }
#endif
#endif
    assert(board->begin());

    lcd_ptr = board->getLCD();

    // Initialize last activity
    lastTouchMillis = millis();

    // Attach touch event to screen
    
    Serial.println("Initializing LVGL");
    lvgl_port_init(board->getLCD(), board->getTouch());
    create_main_screen();
    lv_obj_t *logo = get_logo_no_shadow();
    set_call_back(screen_main);



    /*knob initialization*/
    Serial.println("Initialize Knob device");
    knob = new ESP_Knob(GPIO_NUM_KNOB_PIN_A, GPIO_NUM_KNOB_PIN_B);
    knob->begin();
    knob->attachLeftEventCallback(onKnobLeftEventCallback);
    knob->attachRightEventCallback(onKnobRightEventCallback);

    Serial.println("Initialize Button device");
    Button *btn = new Button(GPIO_BUTTON_PIN, false);
    btn->attachSingleClickEventCb(&SingleClickCb, NULL);
    btn->attachDoubleClickEventCb(&DoubleClickCb, NULL);
    btn->attachLongPressStartEventCb(&LongPressStartCb, NULL);
    

    delay(5000);
    remove_logo(logo);
    show_loading();
    
    startBLEScan();
    
    Serial.println("Creating UI");
    /* Lock the mutex due to the LVGL APIs are not thread-safe */
    lv_coord_t sw = lv_disp_get_hor_res(NULL);
    lv_coord_t sh = lv_disp_get_ver_res(NULL);
    Serial.printf("LVGL screen: %d x %d\n", sw, sh);


}

void loop()
{   
    targetDevice = getTargetDevice();
    if (targetDevice != nullptr && (client == nullptr || !client->isConnected())) {
        client = connectToServer(notifyCallback);
        hide_loading();
        create_labels_ui();
        currentScreen == 0;
    } 
    delay(1000);

    if (!screenIsOff && (millis() - lastTouchMillis > SCREEN_TIMEOUT_MS)) {
        if (lcd_ptr) {
            lcd_ptr->setDisplayOnOff(false);
            screenIsOff = true;
            Serial.println("🕶 SCREEN OFF (timeout)");
        }
    }

}
