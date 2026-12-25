#include "noise_margins.h"

#include <math.h>

int valid_levels(GateLevels levels)
{
    return isfinite(levels.vol) && isfinite(levels.vil) &&
            isfinite(levels.vih) && isfinite(levels.voh) &&
            levels.vol < levels.vil && levels.vil < levels.vih &&
            levels.vih < levels.voh;
}

NoiseMargins calculate_margins(GateLevels levels)
{
    NoiseMargins margins;
    margins.nml = levels.vil - levels.vol;
    margins.nmh = levels.voh - levels.vih;
    margins.immunity = margins.nml < margins.nmh ? margins.nml : margins.nmh;
    return margins;
}

InputLevel classify_input(GateLevels levels, double voltage)
{
    if (!isfinite(voltage))
        return INPUT_FORBIDDEN;
    if (voltage <= levels.vil)
        return INPUT_LOW;
    if (voltage >= levels.vih)
        return INPUT_HIGH;
    return INPUT_FORBIDDEN;
}

#ifndef NOISE_MARGINS_NO_MAIN
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    GateLevels levels;
    NoiseMargins margins;
    double voltage;
    double *values[] = {&levels.vol, &levels.vil, &levels.vih, &levels.voh, &voltage};
    const char *prompts[] = {"VOL", "VIL", "VIH", "VOH", "Input voltage"};
    char line[256];
    size_t i;

    for (i = 0; i < 5; i++)
    {
        char *end;
        double value;
        if (i == 4)
        {
            if (!valid_levels(levels))
            {
                fprintf(stderr, "Require VOL < VIL < VIH < VOH.\n");
                return 1;
            }
            margins = calculate_margins(levels);
            printf("NML = %.2f V\nNMH = %.2f V\nNoise immunity = %.2f V\n",
                    margins.nml, margins.nmh, margins.immunity);
        }
        printf("%s (V): ", prompts[i]);
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            fprintf(stderr, "Could not read voltage.\n");
            return 1;
        }
        if (strchr(line, '\n') == NULL && !feof(stdin))
        {
            fprintf(stderr, "Voltage input is too long.\n");
            return 1;
        }
        errno = 0;
        value = strtod(line, &end);
        if (end == line || errno == ERANGE || !isfinite(value))
        {
            fprintf(stderr, "Enter a finite numeric voltage.\n");
            return 1;
        }
        while (isspace((unsigned char)*end))
            end++;
        if (*end != '\0')
        {
            fprintf(stderr, "Enter a finite numeric voltage.\n");
            return 1;
        }
        *values[i] = value;
    }

    switch (classify_input(levels, voltage))
    {
    case INPUT_LOW:
        printf("Input: 0\n");
        break;
    case INPUT_HIGH:
        printf("Input: 1\n");
        break;
    case INPUT_FORBIDDEN:
        printf("Input: forbidden\n");
        break;
    }
    return 0;
}
#endif
