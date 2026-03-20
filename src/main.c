#include "pico/stdlib.h"
#include "pico/bootrom.h"
#include "bsp/board_api.h"
#include "tusb.h"
#include "class/hid/hid.h"

#define NUM_BUTTONS 9

void type_string(const char* str, uint button_pin) {
    while (!gpio_get(button_pin));
    sleep_ms(50);

    for (int i = 0; str[i] != '\0'; i++) {
        uint8_t keycode[6] = {0};
        uint8_t modifier = 0;
        char c = str[i];

        if (c >= 'A' && c <= 'Z') {
            modifier = KEYBOARD_MODIFIER_LEFTSHIFT;
            keycode[0] = HID_KEY_A + (c - 'A');
        } else if (c >= 'a' && c <= 'z') {
            keycode[0] = HID_KEY_A + (c - 'a');
        } else if (c >= '1' && c <= '9') {
            keycode[0] = HID_KEY_1 + (c - '1');
        } else if (c == '0') {
            keycode[0] = HID_KEY_0;
        } else if (c == '!') {
            modifier = KEYBOARD_MODIFIER_LEFTSHIFT;
            keycode[0] = HID_KEY_1;
        } else if (c == '@') {
            modifier = KEYBOARD_MODIFIER_LEFTSHIFT;
            keycode[0] = HID_KEY_2;
        } else if (c == '.') {
            keycode[0] = HID_KEY_PERIOD;
        } else if (c == ',') {
            keycode[0] = HID_KEY_COMMA;
        } else if (c == ' ') {
            keycode[0] = HID_KEY_SPACE;
        }

        tud_hid_keyboard_report(0, modifier, keycode);
        sleep_ms(50);
        tud_hid_keyboard_report(0, 0, NULL);
        sleep_ms(50);
    }
}

int main() {
    board_init();
    tusb_init();
    sleep_ms(10);

    const uint led_pin = 25;
    const uint buttons[NUM_BUTTONS] = {7, 5, 6, 4, 3, 2, 1, 0, 27};

    // Led initialization
    gpio_init(led_pin);
    gpio_set_dir(led_pin, GPIO_OUT);

    for (int i = 0; i < NUM_BUTTONS; i++) {
        gpio_init(buttons[i]);
        gpio_set_dir(buttons[i], GPIO_IN);
        gpio_pull_up(buttons[i]);
    }

    while(true) {
        tud_task();
        
        if (tud_hid_ready()) {
            uint8_t keycode[6] = {0};
                
            if (!gpio_get(buttons[0])) {
                // Ctrl + C
                keycode[0] = HID_KEY_C;
                tud_hid_keyboard_report(0, KEYBOARD_MODIFIER_LEFTCTRL, keycode);
                sleep_ms(50);
                tud_hid_keyboard_report(0, 0, NULL);
                sleep_ms(50);
            } else if(!gpio_get(buttons[1])) {
                // Ctrl + V
                keycode[0] = HID_KEY_V;
                tud_hid_keyboard_report(0, KEYBOARD_MODIFIER_LEFTCTRL, keycode);
                sleep_ms(50);
                tud_hid_keyboard_report(0, 0, NULL);
                sleep_ms(50);
            } else if (!gpio_get(buttons[2])) {
                // Screenshot
                keycode[0] = HID_KEY_PRINT_SCREEN;
                tud_hid_keyboard_report(0, KEYBOARD_MODIFIER_LEFTCTRL, keycode);
                sleep_ms(50);
                tud_hid_keyboard_report(0, 0, NULL);
                sleep_ms(50);
            } else if (!gpio_get(buttons[3])) {
                // Ctrl + Z
                keycode[0] = HID_KEY_Z;
                tud_hid_keyboard_report(0, KEYBOARD_MODIFIER_LEFTCTRL, keycode);
                sleep_ms(50);
                tud_hid_keyboard_report(0, 0, NULL);
                sleep_ms(50);
            } else if (!gpio_get(buttons[4])) {
                // Ctrl + S
                keycode[0] = HID_KEY_S;
                tud_hid_keyboard_report(0, KEYBOARD_MODIFIER_LEFTCTRL, keycode);
                sleep_ms(50);
                tud_hid_keyboard_report(0, 0, NULL);
                sleep_ms(50);
            } else if (!gpio_get(buttons[5])) {
                // Super + Q -> Terminal (My HyprLand shortcut)
                keycode[0] = HID_KEY_Q;
                tud_hid_keyboard_report(0, KEYBOARD_MODIFIER_LEFTGUI, keycode);
                sleep_ms(50);
                tud_hid_keyboard_report(0, 0, NULL);
                sleep_ms(50);
            } else if (!gpio_get(buttons[6])) {
                type_string("What a save!", buttons[6]);
                while (!gpio_get(buttons[6]));
                sleep_ms(200);
            } else if (!gpio_get(buttons[7])) {
                type_string("Amazing!", buttons[7]);
                while (!gpio_get(buttons[7]));
                sleep_ms(200);
            } else if (!gpio_get(buttons[8])) {
                type_string("I do not have any idea what to bind it to.", buttons[8]);
                while (!gpio_get(buttons[8]));
                sleep_ms(200);
            } else {
                tud_hid_keyboard_report(0, 0, NULL);
            }   
        }
    }
}
