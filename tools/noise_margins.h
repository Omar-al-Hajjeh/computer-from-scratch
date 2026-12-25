#ifndef NOISE_MARGINS_H
#define NOISE_MARGINS_H

typedef struct {
    double vol;
    double vil;
    double vih;
    double voh;
} GateLevels;

typedef enum {
    INPUT_LOW,
    INPUT_HIGH,
    INPUT_FORBIDDEN
} InputLevel;

typedef struct {
    double nml;
    double nmh;
    double immunity;
} NoiseMargins;

int valid_levels(GateLevels levels);
NoiseMargins calculate_margins(GateLevels levels);
InputLevel classify_input(GateLevels levels, double voltage);

#endif
