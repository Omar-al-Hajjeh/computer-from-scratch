#include "../tools/noise_margins.h"

#include <assert.h>
#include <math.h>

int main(void) {
    GateLevels levels = {0.0, 1.0, 2.0, 3.5};
    GateLevels wrong = {0.0, 2.0, 1.0, 3.5};
    NoiseMargins margins;

    assert(valid_levels(levels));
    assert(!valid_levels(wrong));
    wrong = (GateLevels){0.0, 1.0, 1.0, 3.5};
    assert(!valid_levels(wrong));
    wrong = (GateLevels){0.0, 1.0, 2.0, INFINITY};
    assert(!valid_levels(wrong));

    margins = calculate_margins(levels);
    assert(margins.nml == 1.0);
    assert(margins.nmh == 1.5);
    assert(margins.immunity == 1.0);
    margins = calculate_margins((GateLevels){0.0, 1.5, 2.0, 3.0});
    assert(margins.immunity == 1.0);

    assert(classify_input(levels, 0.5) == INPUT_LOW);
    assert(classify_input(levels, 1.0) == INPUT_LOW);
    assert(classify_input(levels, 1.5) == INPUT_FORBIDDEN);
    assert(classify_input(levels, 2.0) == INPUT_HIGH);
    assert(classify_input(levels, 2.5) == INPUT_HIGH);
    assert(classify_input(levels, NAN) == INPUT_FORBIDDEN);
    return 0;
}
