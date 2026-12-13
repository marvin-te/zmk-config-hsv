/*
 * Copyright (c) 2023 The ZMK Contributors
 * SPDX-License-Identifier: MIT
 *
 * Same as the stock nice_view custom_status_screen.c, but keyed on
 * CONFIG_NICE_VIEW_CUSTOM_WIDGET_STATUS (the stock one is disabled).
 */

#include "status.h"

lv_obj_t *zmk_display_status_screen() {
    static struct zmk_widget_status status_widget;

    lv_obj_t *screen = lv_obj_create(NULL);
    zmk_widget_status_init(&status_widget, screen);
    lv_obj_align(zmk_widget_status_obj(&status_widget), LV_ALIGN_TOP_LEFT, 0, 0);

    return screen;
}
