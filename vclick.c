// vclick: move a wlr virtual pointer to an absolute output position and optionally click.
// usage: vclick X Y [WIDTH HEIGHT] [click|move|down|up]   (default size 1280x720, default action click)
// A virtual pointer gives a headless wlroots seat its pointer capability, which swaymsg "seat cursor" does not.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wayland-client.h>
#include "wlr-virtual-pointer-unstable-v1-client-protocol.h"

#define BTN_LEFT 0x110

static struct wl_seat *seat;
static struct zwlr_virtual_pointer_manager_v1 *manager;

static void global(void *data, struct wl_registry *registry, uint32_t name, const char *interface, uint32_t version)
{
	(void) data;
	if (strcmp(interface, wl_seat_interface.name) == 0 && seat == NULL)
		seat = wl_registry_bind(registry, name, &wl_seat_interface, 1);
	else if (strcmp(interface, zwlr_virtual_pointer_manager_v1_interface.name) == 0)
		manager = wl_registry_bind(registry, name, &zwlr_virtual_pointer_manager_v1_interface, 1);
	(void) version;
}

static void global_remove(void *data, struct wl_registry *registry, uint32_t name)
{
	(void) data; (void) registry; (void) name;
}

static const struct wl_registry_listener listener = { global, global_remove };

static uint32_t now_ms(void)
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint32_t) (ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

static void pause_ms(long ms)
{
	struct timespec ts = { ms / 1000, (ms % 1000) * 1000000 };
	nanosleep(&ts, NULL);
}

int main(int argc, char **argv)
{
	if (argc < 3) {
		fprintf(stderr, "usage: vclick X Y [WIDTH HEIGHT] [click|move|down|up]\n");
		return 2;
	}
	uint32_t x = (uint32_t) atoi(argv[1]), y = (uint32_t) atoi(argv[2]), w = 1280, h = 720;
	const char *action = "click";
	if (argc >= 5) {
		w = (uint32_t) atoi(argv[3]);
		h = (uint32_t) atoi(argv[4]);
	}
	if (argc == 4)
		action = argv[3];
	else if (argc >= 6)
		action = argv[5];

	struct wl_display *display = wl_display_connect(NULL);
	if (display == NULL) {
		fprintf(stderr, "vclick: no Wayland display\n");
		return 1;
	}
	struct wl_registry *registry = wl_display_get_registry(display);
	wl_registry_add_listener(registry, &listener, NULL);
	wl_display_roundtrip(display);
	if (manager == NULL) {
		fprintf(stderr, "vclick: compositor has no zwlr_virtual_pointer_manager_v1\n");
		return 1;
	}
	struct zwlr_virtual_pointer_v1 *pointer = zwlr_virtual_pointer_manager_v1_create_virtual_pointer(manager, seat);
	wl_display_roundtrip(display);
	// The new pointer capability reaches clients first; give them a moment to bind wl_pointer.
	pause_ms(150);

	zwlr_virtual_pointer_v1_motion_absolute(pointer, now_ms(), x, y, w, h);
	zwlr_virtual_pointer_v1_frame(pointer);
	wl_display_roundtrip(display);
	pause_ms(80);
	if (strcmp(action, "click") == 0 || strcmp(action, "down") == 0) {
		zwlr_virtual_pointer_v1_button(pointer, now_ms(), BTN_LEFT, WL_POINTER_BUTTON_STATE_PRESSED);
		zwlr_virtual_pointer_v1_frame(pointer);
		wl_display_roundtrip(display);
		pause_ms(80);
	}
	if (strcmp(action, "click") == 0 || strcmp(action, "up") == 0) {
		zwlr_virtual_pointer_v1_button(pointer, now_ms(), BTN_LEFT, WL_POINTER_BUTTON_STATE_RELEASED);
		zwlr_virtual_pointer_v1_frame(pointer);
		wl_display_roundtrip(display);
		pause_ms(80);
	}
	zwlr_virtual_pointer_v1_destroy(pointer);
	wl_display_roundtrip(display);
	wl_display_disconnect(display);
	return 0;
}
