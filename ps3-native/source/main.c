/*
 * PS3 Cloud Gaming — minimal PSL1GHT homebrew launcher scaffold
 *
 * This builds cleanly to an installable PS3 .pkg using ps3dev/PSL1GHT.
 * It initializes the DualShock 3 controller, prints a compatibility notice
 * to TTY stdout (for ps3load / RPCS3), and exits cleanly on START or CIRCLE.
 *
 * NOTE: It is NOT a working GeForce NOW streaming client. The PS3 does not
 * have a modern browser engine, WebRTC stack, or DRM required by GeForce NOW.
 */

#include <stdio.h>
#include <ppu-types.h>
#include <io/pad.h>
#include <sys/process.h>

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    padInfo padinfo;
    padData paddata;
    int running = 1;

    printf("========================================\n");
    printf("  PS3 CLOUD GAMING — HOMEBREW SCAFFOLD  \n");
    printf("========================================\n");
    printf("Compatibility notice:\n");
    printf("  GeForce NOW is not supported on PS3.\n");
    printf("  Press START or CIRCLE to exit.\n");

    ioPadInit(7);

    while (running) {
        ioPadGetInfo(&padinfo);
        for (int i = 0; i < MAX_PADS; i++) {
            if (padinfo.status[i]) {
                ioPadGetData(i, &paddata);
                if (paddata.BTN_START || paddata.BTN_CIRCLE) {
                    running = 0;
                    break;
                }
            }
        }
    }

    ioPadEnd();
    return 0;
}
