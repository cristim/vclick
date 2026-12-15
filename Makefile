PROTOCOL_DIR ?= $(shell pkg-config --variable=pkgdatadir wlr-protocols)
PROTOCOL = $(PROTOCOL_DIR)/unstable/wlr-virtual-pointer-unstable-v1.xml
CFLAGS ?= -O2 -Wall -Wextra
PREFIX ?= /usr/local

vclick: vclick.c wlr-virtual-pointer-unstable-v1-protocol.c wlr-virtual-pointer-unstable-v1-client-protocol.h
	$(CC) $(CFLAGS) -o $@ vclick.c wlr-virtual-pointer-unstable-v1-protocol.c $(shell pkg-config --cflags --libs wayland-client)

wlr-virtual-pointer-unstable-v1-client-protocol.h: $(PROTOCOL)
	wayland-scanner client-header $< $@

wlr-virtual-pointer-unstable-v1-protocol.c: $(PROTOCOL)
	wayland-scanner private-code $< $@

install: vclick
	install -Dm755 vclick $(DESTDIR)$(PREFIX)/bin/vclick

clean:
	rm -f vclick wlr-virtual-pointer-unstable-v1-client-protocol.h wlr-virtual-pointer-unstable-v1-protocol.c

.PHONY: install clean
