/*
 * Copyright (C) 2021      Andy Nguyen
 * Copyright (C) 2022-2023 Volodymyr Atamanenko
 *
 * This software may be modified and distributed under the terms
 * of the MIT license. See the LICENSE file for details.
 */

/**
 * @file  settings.c
 * @brief Loads and saves loader settings to a plain-text config file.
 */

#include <stdio.h>
#include <string.h>
#include "settings.h"

#define CONFIG_FILE_PATH DATA_PATH"config.txt"

int  setting_sampleSetting;
bool setting_sampleSetting2;
int  setting_analogDeadzone;
int  setting_showFps;
int  setting_fpsCap;

void settings_reset() {
    setting_sampleSetting  = 1;
    setting_sampleSetting2 = true;
    setting_analogDeadzone = 38;
    setting_showFps = 0;
    setting_fpsCap = 0;
}

void settings_load() {
    settings_reset();

    char buffer[30];
    int value;

    FILE *config = fopen(CONFIG_FILE_PATH, "r");

    if (config) {
        while (EOF != fscanf(config, "%[^ ] %d\n", buffer, &value)) {
            if 		(strcmp("setting_sampleSetting", buffer) == 0) 	setting_sampleSetting  = (int)value;
            else if (strcmp("setting_sampleSetting2", buffer) == 0) setting_sampleSetting2 = (bool)value;
            else if (strcmp("setting_analogDeadzone", buffer) == 0) setting_analogDeadzone = (int)value;
            else if (strcmp("setting_showFps", buffer) == 0) setting_showFps = value != 0;
            else if (strcmp("setting_fpsCap", buffer) == 0) setting_fpsCap = value == 30 ? 30 : 0;
        }
        fclose(config);
    }
}

void settings_save() {
    FILE *config = fopen(CONFIG_FILE_PATH, "w+");

    if (config) {
        fprintf(config, "%s %d\n", "setting_sampleSetting", (int)(setting_sampleSetting));
        fprintf(config, "%s %d\n", "setting_sampleSetting2", (int)(setting_sampleSetting2));
        fprintf(config, "%s %d\n", "setting_analogDeadzone", (int)(setting_analogDeadzone));
        fprintf(config, "%s %d\n", "setting_showFps", setting_showFps);
        fprintf(config, "%s %d\n", "setting_fpsCap", setting_fpsCap);
        fclose(config);
    }
}
