/*
 * SV Cloud Gaming - PS3 graphical launcher
 * Requires PSL1GHT + Tiny3D (libtiny3d).
 *
 * Controls:
 *   D-Pad  : move/select
 *   CROSS  : open/confirm
 *   CIRCLE : back
 *   START  : exit
 *
 * This is a UI prototype. It does NOT implement cloud streaming, game DRM,
 * real ping/FPS telemetry, fan control, 4K upscaling, or game launching.
 */

#include <stdio.h>
#include <string.h>
#include <ppu-types.h>
#include <io/pad.h>
#include <tiny3d.h>

#define SCREEN_W 848.0f
#define SCREEN_H 512.0f

#define C_BG       0xFF080B0D
#define C_PANEL    0xFF11171B
#define C_PANEL2   0xFF172027
#define C_GREEN    0xFF76B900
#define C_LIME     0xFF9BE400
#define C_WHITE    0xFFF3F6F8
#define C_GREY     0xFF9AA5AE
#define C_DARK     0xFF263139
#define C_ORANGE   0xFFFFB347

typedef struct {
    const char *title;
    const char *genre;
    const char *status;
} Game;

static const Game games[] = {
    {"THE LAST OF US", "ACTION / ADVENTURE", "PS3 LIBRARY"},
    {"GRAND THEFT AUTO V", "OPEN WORLD", "PS3 LIBRARY"},
    {"RED DEAD REDEMPTION", "WESTERN / ACTION", "PS3 LIBRARY"},
    {"GOD OF WAR III", "ACTION / MYTHOLOGY", "PS3 LIBRARY"},
    {"UNCHARTED 2", "ADVENTURE", "PS3 LIBRARY"},
    {"GRAN TURISMO 6", "RACING", "PS3 LIBRARY"},
    {"FORTNITE", "CLOUD STREAMING", "STREAMING NOT CONFIGURED"}
};
#define GAME_COUNT ((int)(sizeof(games) / sizeof(games[0])))

enum { TAB_HOME = 0, TAB_LIBRARY, TAB_SETTINGS, TAB_STATUS, TAB_OVERLAY, TAB_COUNT };

static int current_tab = TAB_HOME;
static int selected_game = 0;
static int selected_nav = 0;
static int selected_setting = 0;
static int message_timer = 0;
static char message[96] = "WELCOME TO SV CLOUD GAMING";

static void rect(float x, float y, float w, float h, u32 color)
{
    tiny3d_SetPolygon(TINY3D_QUADS);
    tiny3d_VertexPos(x,     y,     65535);
    tiny3d_VertexColor(color);
    tiny3d_VertexPos(x + w, y,     65535);
    tiny3d_VertexPos(x + w, y + h, 65535);
    tiny3d_VertexPos(x,     y + h, 65535);
    tiny3d_End();
}

/* Tiny built-in 5x7 font. Text is drawn in uppercase ASCII. */
static const unsigned char font5x7[][5] = {
    {0x7E,0x11,0x11,0x11,0x7E}, /* A */
    {0x7F,0x49,0x49,0x49,0x36}, /* B */
    {0x3E,0x41,0x41,0x41,0x22}, /* C */
    {0x7F,0x41,0x41,0x22,0x1C}, /* D */
    {0x7F,0x49,0x49,0x49,0x41}, /* E */
    {0x7F,0x09,0x09,0x09,0x01}, /* F */
    {0x3E,0x41,0x49,0x49,0x7A}, /* G */
    {0x7F,0x08,0x08,0x08,0x7F}, /* H */
    {0x00,0x41,0x7F,0x41,0x00}, /* I */
    {0x20,0x40,0x41,0x3F,0x01}, /* J */
    {0x7F,0x08,0x14,0x22,0x41}, /* K */
    {0x7F,0x40,0x40,0x40,0x40}, /* L */
    {0x7F,0x02,0x0C,0x02,0x7F}, /* M */
    {0x7F,0x04,0x08,0x10,0x7F}, /* N */
    {0x3E,0x41,0x41,0x41,0x3E}, /* O */
    {0x7F,0x09,0x09,0x09,0x06}, /* P */
    {0x3E,0x41,0x51,0x21,0x5E}, /* Q */
    {0x7F,0x09,0x19,0x29,0x46}, /* R */
    {0x46,0x49,0x49,0x49,0x31}, /* S */
    {0x01,0x01,0x7F,0x01,0x01}, /* T */
    {0x3F,0x40,0x40,0x40,0x3F}, /* U */
    {0x1F,0x20,0x40,0x20,0x1F}, /* V */
    {0x3F,0x40,0x38,0x40,0x3F}, /* W */
    {0x63,0x14,0x08,0x14,0x63}, /* X */
    {0x07,0x08,0x70,0x08,0x07}, /* Y */
    {0x61,0x51,0x49,0x45,0x43}, /* Z */
    {0x3E,0x45,0x49,0x51,0x3E}, /* 0 */
    {0x00,0x21,0x7F,0x01,0x00}, /* 1 */
    {0x21,0x43,0x45,0x49,0x31}, /* 2 */
    {0x42,0x41,0x51,0x69,0x46}, /* 3 */
    {0x0C,0x14,0x24,0x7F,0x04}, /* 4 */
    {0x72,0x51,0x51,0x51,0x4E}, /* 5 */
    {0x1E,0x29,0x49,0x49,0x06}, /* 6 */
    {0x40,0x47,0x48,0x50,0x60}, /* 7 */
    {0x36,0x49,0x49,0x49,0x36}, /* 8 */
    {0x30,0x49,0x49,0x4A,0x3C}  /* 9 */
};

static int glyph_index(char c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= '0' && c <= '9') return 26 + c - '0';
    return -1;
}

static void text_draw(float x, float y, const char *s, float scale, u32 color)
{
    float start = x;
    while (*s) {
        char c = *s++;
        if (c == '\n') { y += 10.0f * scale; x = start; continue; }
        int gi = glyph_index(c);
        if (gi >= 0) {
            int col, row;
            for (col = 0; col < 5; col++) {
                for (row = 0; row < 7; row++) {
                    if (font5x7[gi][col] & (1 << row))
                        rect(x + col * scale, y + row * scale, scale, scale, color);
                }
            }
        } else if (c == '-') {
            rect(x, y + 3 * scale, 4 * scale, scale, color);
        } else if (c == '.') {
            rect(x + 2 * scale, y + 6 * scale, scale, scale, color);
        } else if (c == '/') {
            rect(x + 3 * scale, y, scale, 7 * scale, color);
        } else if (c == ':') {
            rect(x + 2 * scale, y + 1 * scale, scale, scale, color);
            rect(x + 2 * scale, y + 5 * scale, scale, scale, color);
        }
        x += 7.0f * scale;
    }
}

static void label(float x, float y, const char *s, u32 color)
{
    text_draw(x, y, s, 1.35f, color);
}

static void draw_header(void)
{
    rect(0, 0, SCREEN_W, SCREEN_H, C_BG);
    rect(0, 0, 190, SCREEN_H, 0xFF0B1013);
    rect(188, 0, 2, SCREEN_H, 0xFF20292F);

    rect(22, 22, 42, 42, C_GREEN);
    label(31, 37, "SV", C_WHITE);
    label(76, 27, "SV CLOUD", C_WHITE);
    label(76, 45, "GAMING HUB PS3", C_LIME);

    const char *nav[TAB_COUNT] = {
        "HOME", "GAME LIBRARY", "CLOUD SETTINGS", "SYSTEM STATUS", "OVERLAY"
    };
    int i;
    for (i = 0; i < TAB_COUNT; i++) {
        float yy = 105.0f + i * 48.0f;
        if (i == selected_nav) {
            rect(12, yy - 9, 164, 36, 0xFF1B2B13);
            rect(12, yy - 9, 4, 36, C_LIME);
        }
        label(27, yy, nav[i], i == selected_nav ? C_WHITE : C_GREY);
    }

    rect(14, 420, 160, 68, C_PANEL);
    rect(14, 420, 160, 2, C_GREEN);
    label(25, 435, "SERVER STATUS", C_GREY);
    label(25, 454, "NOT CONNECTED", C_ORANGE);
}

static void draw_game_card(int idx, float x, float y, int selected)
{
    u32 top = selected ? 0xFF253B16 : C_PANEL2;
    rect(x, y, 194, 104, top);
    rect(x, y, 194, 3, selected ? C_LIME : C_DARK);
    if (selected) {
        rect(x - 2, y - 2, 198, 2, C_LIME);
        rect(x - 2, y + 104, 198, 2, C_LIME);
    }
    label(x + 12, y + 17, games[idx].title, C_WHITE);
    label(x + 12, y + 43, games[idx].genre, C_GREY);
    label(x + 12, y + 76, games[idx].status, idx == 6 ? C_ORANGE : C_LIME);
}

static void draw_home(void)
{
    label(218, 28, "SV CLOUD GAMING", C_WHITE);
    label(218, 52, "YOUR PLAYSTATION 3 GAME HUB", C_GREY);

    rect(215, 82, 610, 142, 0xFF111A1E);
    rect(215, 82, 5, 142, C_GREEN);
    label(239, 105, "WELCOME TO SV CLOUD", C_LIME);
    label(239, 130, "GAMES  -  LIBRARY  -  SETTINGS", C_WHITE);
    label(239, 157, "SELECT A GAME TO VIEW ITS DETAILS", C_GREY);
    label(239, 190, "CROSS: SELECT     CIRCLE: BACK", C_GREY);

    label(218, 250, "FEATURED GAMES", C_WHITE);
    draw_game_card(0, 218, 278, selected_game == 0);
    draw_game_card(1, 424, 278, selected_game == 1);
    draw_game_card(6, 630, 278, selected_game == 6);

    rect(218, 402, 606, 65, C_PANEL);
    label(235, 418, "SERVER: NOT CONFIGURED", C_ORANGE);
    label(235, 441, "CLOUD STREAMING IS A FUTURE MODULE", C_GREY);
}

static void draw_library(void)
{
    int i;
    label(218, 28, "GAME LIBRARY", C_WHITE);
    label(218, 52, "D-PAD TO BROWSE  -  CROSS FOR DETAILS", C_GREY);
    for (i = 0; i < GAME_COUNT; i++) {
        int col = i % 3;
        int row = i / 3;
        draw_game_card(i, 218 + col * 206, 91 + row * 126, selected_game == i);
    }
    rect(218, 365, 606, 78, C_PANEL);
    label(235, 382, games[selected_game].title, C_LIME);
    label(235, 406, games[selected_game].genre, C_GREY);
    label(235, 426, games[selected_game].status, C_ORANGE);
}

static void draw_settings(void)
{
    const char *items[] = {
        "VIDEO MODE  -  SYSTEM DEFAULT",
        "FRAME TARGET  -  30 FPS UI TARGET",
        "SERVER REGION  -  NOT CONNECTED",
        "FSR UPSCALING  -  NOT AVAILABLE",
        "HDR OUTPUT  -  DISPLAY DEPENDENT",
        "SAVE SETTINGS  -  UI ONLY"
    };
    int i;
    label(218, 28, "CLOUD SETTINGS", C_WHITE);
    label(218, 52, "OPTIONS ARE PLACEHOLDERS UNTIL BACKEND SUPPORT", C_GREY);
    for (i = 0; i < 6; i++) {
        float yy = 100 + i * 48;
        rect(218, yy, 606, 36, i == selected_setting ? 0xFF253B16 : C_PANEL);
        if (i == selected_setting) rect(218, yy, 4, 36, C_LIME);
        label(235, yy + 13, items[i], i == selected_setting ? C_WHITE : C_GREY);
    }
}

static void draw_status(void)
{
    label(218, 28, "SYSTEM STATUS", C_WHITE);
    label(218, 52, "LIVE HARDWARE TELEMETRY IS NOT IMPLEMENTED", C_GREY);

    rect(218, 100, 190, 105, C_PANEL);
    rect(424, 100, 190, 105, C_PANEL);
    rect(630, 100, 194, 105, C_PANEL);
    label(235, 119, "CELL CPU", C_GREY);
    label(235, 153, "N/A", C_LIME);
    label(441, 119, "RSX GPU", C_GREY);
    label(441, 153, "N/A", C_LIME);
    label(647, 119, "PING", C_GREY);
    label(647, 153, "N/A", C_ORANGE);

    rect(218, 230, 606, 82, C_PANEL);
    label(235, 250, "REAL VALUES REQUIRE HARDWARE API", C_WHITE);
    label(235, 276, "NO FAKE FPS, TEMPERATURE OR NETWORK DATA", C_GREY);
}

static void draw_overlay(void)
{
    label(218, 28, "SV CLOUD OVERLAY", C_WHITE);
    label(218, 52, "IN-GAME HUD CONCEPT", C_GREY);
    rect(218, 100, 606, 210, C_PANEL);
    rect(238, 120, 566, 170, 0xFF080D10);
    rect(252, 134, 160, 42, 0xCC172719);
    rect(252, 134, 3, 42, C_LIME);
    label(266, 149, "FPS: --", C_WHITE);
    rect(430, 134, 160, 42, 0xCC172719);
    rect(430, 134, 3, 42, C_LIME);
    label(444, 149, "PING: --", C_WHITE);
    label(252, 220, "OVERLAY PREVIEW ONLY", C_GREY);
}

static void draw_footer(void)
{
    rect(205, 480, 630, 1, 0xFF263139);
    label(218, 491, "SV CLOUD  |  PS3 HOMEBREW UI PROTOTYPE", C_GREY);
    if (message_timer > 0) {
        rect(390, 440, 435, 28, 0xFF1D2C15);
        label(402, 450, message, C_LIME);
        message_timer--;
    }
}

static void draw_screen(void)
{
    draw_header();
    switch (current_tab) {
        case TAB_HOME:     draw_home(); break;
        case TAB_LIBRARY:  draw_library(); break;
        case TAB_SETTINGS: draw_settings(); break;
        case TAB_STATUS:   draw_status(); break;
        case TAB_OVERLAY:  draw_overlay(); break;
    }
    draw_footer();
}

static void notify(const char *s)
{
    strncpy(message, s, sizeof(message) - 1);
    message[sizeof(message) - 1] = '\0';
    message_timer = 180;
}

static void activate_selection(void)
{
    if (current_tab == TAB_HOME || current_tab == TAB_LIBRARY) {
        if (selected_game == 6)
            notify("FORTNITE CLOUD STREAM NOT CONFIGURED");
        else
            notify("GAME SELECTED - LAUNCH MODULE NOT CONNECTED");
    } else if (current_tab == TAB_SETTINGS) {
        notify("SETTING IS A UI PLACEHOLDER");
    } else {
        notify("THIS PANEL IS A PREVIEW");
    }
}

int main(int argc, char *argv[])
{
    padInfo padinfo;
    padData paddata;
    u32 previous = 0;
    int running = 1;
    (void)argc;
    (void)argv;

    ioPadInit(7);
    tiny3d_Init(1024 * 1024);

    while (running) {
        u32 buttons = 0;
        memset(&paddata, 0, sizeof(paddata));
        ioPadGetInfo(&padinfo);
        if (padinfo.status[0]) {
            ioPadGetData(0, &paddata);
            buttons = paddata.BTN_UP | paddata.BTN_DOWN |
                      paddata.BTN_LEFT | paddata.BTN_RIGHT |
                      paddata.BTN_CROSS | paddata.BTN_CIRCLE |
                      paddata.BTN_START | paddata.BTN_L1 | paddata.BTN_R1;
        }

        u32 pressed = buttons & ~previous;
        previous = buttons;

        if (pressed & paddata.BTN_START) {
            running = 0;
        } else if (pressed & paddata.BTN_L1) {
            if (selected_nav > 0) selected_nav--;
            current_tab = selected_nav;
        } else if (pressed & paddata.BTN_R1) {
            if (selected_nav < TAB_COUNT - 1) selected_nav++;
            current_tab = selected_nav;
        } else if (pressed & paddata.BTN_CIRCLE) {
            if (current_tab != TAB_HOME) {
                current_tab = TAB_HOME;
                selected_nav = TAB_HOME;
            } else {
                notify("YOU ARE ON THE HOME SCREEN");
            }
        } else if (pressed & paddata.BTN_UP) {
            if (current_tab == TAB_LIBRARY || current_tab == TAB_HOME) {
                if (selected_game >= 3) selected_game -= 3;
            } else if (current_tab == TAB_SETTINGS) {
                if (selected_setting > 0) selected_setting--;
            } else {
                if (selected_nav > 0) selected_nav--;
                current_tab = selected_nav;
            }
        } else if (pressed & paddata.BTN_DOWN) {
            if (current_tab == TAB_LIBRARY || current_tab == TAB_HOME) {
                if (selected_game < GAME_COUNT - 3) selected_game += 3;
                if (selected_game >= GAME_COUNT) selected_game = GAME_COUNT - 1;
            } else if (current_tab == TAB_SETTINGS) {
                if (selected_setting < 5) selected_setting++;
            } else {
                if (selected_nav < TAB_COUNT - 1) selected_nav++;
                current_tab = selected_nav;
            }
        } else if (pressed & paddata.BTN_LEFT) {
            if (current_tab == TAB_LIBRARY || current_tab == TAB_HOME) {
                if (selected_game > 0) selected_game--;
            }
        } else if (pressed & paddata.BTN_RIGHT) {
            if (current_tab == TAB_LIBRARY || current_tab == TAB_HOME) {
                if (selected_game < GAME_COUNT - 1) selected_game++;
            }
        } else if (pressed & paddata.BTN_CROSS) {
            if (current_tab == TAB_HOME && selected_nav != TAB_HOME) {
                current_tab = selected_nav;
            } else {
                activate_selection();
            }
        }

        tiny3d_Clear(C_BG, TINY3D_CLEAR_ALL);
        tiny3d_Project2D();
        draw_screen();
        tiny3d_Flip();
    }

    ioPadEnd();
    return 0;
}
