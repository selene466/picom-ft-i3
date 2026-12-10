// i3 workspace direction helper for picom-ft.
// usage: i3-msg -t subscribe -m '["workspace","binding"]' | ws-dir
// property _PICOM_WS_DIR: 0 = lower workspace, 1 = higher, 3 = scratchpad show/hide, 2 = idle
// build: gcc -O2 -o ~/.local/bin/ws-dir ws-dir.c -lxcb
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xcb/xcb.h>

static xcb_connection_t *c;
static xcb_window_t root;
static xcb_atom_t atom;

static void set(unsigned v) {
	xcb_change_property(c, XCB_PROP_MODE_REPLACE, root, atom, XCB_ATOM_CARDINAL, 32, 1, &v);
	xcb_flush(c);
}

static int num_after(const char *s, const char *key) {
	const char *p = strstr(s, key);
	if (!p) return -1;
	p = strstr(p, "\"num\":");
	return p ? atoi(p + 6) : -1;
}

int main(void) {
	c = xcb_connect(NULL, NULL);
	if (xcb_connection_has_error(c)) return 1;
	root = xcb_setup_roots_iterator(xcb_get_setup(c)).data->root;
	const char *n = "_PICOM_WS_DIR";
	xcb_intern_atom_reply_t *r = xcb_intern_atom_reply(c, xcb_intern_atom(c, 0, strlen(n), n), NULL);
	atom = r->atom;
	free(r);

	char *line = NULL;
	size_t cap = 0;
	int armed = 0;
	for (;;) {
		struct pollfd pf = {0, POLLIN, 0};
		int rc = poll(&pf, 1, armed ? 600 : -1);
		if (rc == 0) { set(2); armed = 0; continue; }
		if (getline(&line, &cap, stdin) < 0) break;
		if (strstr(line, "\"change\":\"run\"") && (strstr(line, "scratchpad show") || strstr(line, "sp-toggle"))) {
			set(3);
			armed = 1;
			continue;
		}
		if (!strstr(line, "\"change\":\"focus\"")) continue;
		int cur = num_after(line, "\"current\""), old = num_after(line, "\"old\"");
		if (cur < 0 || old < 0 || cur == old) continue;
		set(cur > old ? 1 : 0);
		armed = 1;
	}
	return 0;
}
