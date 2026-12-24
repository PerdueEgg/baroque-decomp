#include "globals.h"

/* Every function takes a set of layers: bit 0 = the first ... bit 3 = the fourth. */

void layers_setup(u16 layers, void *setup) {
    if (layers & 1) {
        layer_setup_s32(0, setup);
    }
    if (layers & 2) {
        layer_setup_s32(1, setup);
    }
    if (layers & 4) {
        layer_setup_s32(2, setup);
    }
    if (layers & 8) {
        layer_setup_s32(3, setup);
    }
}

void display_on(void) {
    SetDispMask(1);
}

void display_on_soon(void) {
    g_display_change = 1;
}

void display_off(void) {
    SetDispMask(0);
}

void display_off_soon(void) {
    g_display_change = -1;
}

void layers_show(u16 layers) {
    if (layers & 1) {
        g_layers[0].shown = 1;
    }
    if (layers & 2) {
        g_layers[1].shown = 1;
    }
    if (layers & 4) {
        g_layers[2].shown = 1;
    }
    if (layers & 8) {
        g_layers[3].shown = 1;
    }
}

void layers_hide(u16 layers) {
    if (layers & 1) {
        g_layers[0].shown = 0;
    }
    if (layers & 2) {
        g_layers[1].shown = 0;
    }
    if (layers & 4) {
        g_layers[2].shown = 0;
    }
    if (layers & 8) {
        g_layers[3].shown = 0;
    }
}

void layers_set_x(u16 layers, s32 x) {
    if (layers & 1) {
        g_layers[0].x = x;
    }
    if (layers & 2) {
        g_layers[1].x = x;
    }
    if (layers & 4) {
        g_layers[2].x = x;
    }
    if (layers & 8) {
        g_layers[3].x = x;
    }
}

void layers_set_y(u16 layers, s32 y) {
    if (layers & 1) {
        g_layers[0].y = y;
    }
    if (layers & 2) {
        g_layers[1].y = y;
    }
    if (layers & 4) {
        g_layers[2].y = y;
    }
    if (layers & 8) {
        g_layers[3].y = y;
    }
}

void layers_set_position(u16 layers, s32 x, s32 y) {
    if (layers & 1) {
        g_layers[0].x = x;
        g_layers[0].y = y;
    }
    if (layers & 2) {
        g_layers[1].x = x;
        g_layers[1].y = y;
    }
    if (layers & 4) {
        g_layers[2].x = x;
        g_layers[2].y = y;
    }
    if (layers & 8) {
        g_layers[3].x = x;
        g_layers[3].y = y;
    }
}

void layers_nothing_a(void) {
}

void layers_nothing_b(void) {
}

void layers_nothing_c(void) {
}

void layers_darken_on(u16 layers) {
    if (layers & 1) {
        g_layers[0].see_through = 1;
    }
    if (layers & 2) {
        g_layers[1].see_through = 1;
    }
    if (layers & 4) {
        g_layers[2].see_through = 1;
    }
    if (layers & 8) {
        g_layers[3].see_through = 1;
    }
}

void layers_set_priority(u16 layers, s16 priority) {
    if (layers & 1) {
        g_layers[0].priority = priority;
    }
    if (layers & 2) {
        g_layers[1].priority = priority;
    }
    if (layers & 4) {
        g_layers[2].priority = priority;
    }
    if (layers & 8) {
        g_layers[3].priority = priority;
    }
}
