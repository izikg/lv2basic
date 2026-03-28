CC ?= gcc
PKG_CONFIG ?= pkg-config
CFLAGS ?= -std=c11 -Wall -Wextra -O2 $(shell $(PKG_CONFIG) --cflags lv2)
LDFLAGS ?= $(shell $(PKG_CONFIG) --libs lv2)

PREFIX ?= $(HOME)/.lv2
PLUGIN_DIR = volume.lv2
PLUGIN_SO = $(PLUGIN_DIR)/volume.so
SRC_MANIFEST = src/manifest.ttl
PLUGIN_MANIFEST = $(PLUGIN_DIR)/manifest.ttl

.PHONY: all clean install test

all: $(PLUGIN_SO)

$(PLUGIN_DIR):
	mkdir -p "$@"

$(PLUGIN_MANIFEST): $(SRC_MANIFEST) | $(PLUGIN_DIR)
	cp "$<" "$@"

$(PLUGIN_SO): src/volume.c $(PLUGIN_MANIFEST)
	$(CC) $(CFLAGS) -shared -fPIC -o "$@" src/volume.c $(LDFLAGS)

clean:
	rm -rf $(PLUGIN_DIR)

install: all
	mkdir -p "$(DESTDIR)$(PREFIX)"
	cp -r $(PLUGIN_DIR) "$(DESTDIR)$(PREFIX)/"

test: all
	test -d $(PLUGIN_DIR)
	test -f $(PLUGIN_DIR)/manifest.ttl
	test -f $(PLUGIN_SO)
	readelf -s $(PLUGIN_SO) | grep -q lv2_descriptor
	@if command -v lv2ls >/dev/null 2>&1; then \
		LV2_PATH=$(PWD) lv2ls | grep -q http://lv2basic.org/plugins/volume; \
	fi
