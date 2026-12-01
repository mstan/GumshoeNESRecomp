/* Gumshoe's projection behind the engine's Widescreen mod (cyc_widescreen.h):
 * the engine owns the package, its Aspect option and the presented width;
 * this hook turns the game's wide stage rendering on or off and reads the
 * title's own choices (camera, HUD). */
#include "cyc_widescreen.h"
#include "mod_runtime.h"
#include "gumshoe_ws.h"

#include <stdio.h>

static void apply_widescreen(void *ctx, bool on, const char *aspect) {
    (void)ctx;
    if (!on) { gumshoe_ws_set_mod_enabled(0); return; }
    char hud[32] = "edges", camera[32] = "edges";
    nes_mod_option_value(CYC_WIDESCREEN_PACKAGE, CYC_WIDESCREEN_FEATURE, "hud", hud, sizeof hud);
    nes_mod_option_value(CYC_WIDESCREEN_PACKAGE, CYC_WIDESCREEN_FEATURE, "camera", camera, sizeof camera);
    gumshoe_ws_configure(aspect, hud, camera);
    gumshoe_ws_set_mod_enabled(1);
}

static const CycWidescreen s_widescreen = { apply_widescreen, NULL };

NES_MOD_CONSTRUCTOR(register_gumshoe_widescreen) {
    if (!cyc_widescreen_register(&s_widescreen))
        fprintf(stderr, "[Mods] Failed to register the Gumshoe widescreen hook\n");
}