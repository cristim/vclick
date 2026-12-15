# vclick

Move and click the pointer in a wlroots compositor (sway, Hyprland, labwc and others) from the command line, through the `wlr-virtual-pointer-unstable-v1` protocol.

It is meant for headless test setups. A compositor started with no input devices (for example `WLR_BACKENDS=headless WLR_LIBINPUT_NO_DEVICES=1 sway`) has a seat with no pointer capability. There, `swaymsg seat seat0 cursor press button1` moves the compositor's cursor and focus but sends no pointer events to any client. vclick creates a virtual pointer, which gives the seat that capability, so clients receive real motion and button events. It does for clicks what [wtype](https://github.com/atx/wtype) does for keys.

## Build

Needs `wayland-scanner`, `libwayland-client` and the wlr-protocols XML files (Arch: `wayland`, `wlr-protocols`; Debian/Ubuntu: `libwayland-dev`, `wlr-protocols` or a copy of the XML).

```sh
make
sudo make install          # to /usr/local/bin
```

If pkg-config does not know wlr-protocols, point the Makefile at the files:

```sh
make PROTOCOL_DIR=/path/to/wlr-protocols
```

## Use

```sh
vclick X Y [WIDTH HEIGHT] [click|move|down|up]
```

- `X Y` is the position in output pixels. `WIDTH HEIGHT` is the extent those coordinates are relative to (default 1280 720), normally the output size.
- The action defaults to `click` (left press and release). `move` only moves the pointer. `down` and `up` press or release the left button, for drags.
- It talks to the compositor named by `WAYLAND_DISPLAY`.

```sh
vclick 485 55                 # left click at (485, 55) on a 1280x720 output
vclick 100 100 1920 1080 move
vclick 100 100 down; vclick 300 100 up   # drag
```

## Limits

- Left button only.
- Each call creates a new virtual pointer and destroys it at the end, with short pauses so clients can bind the new pointer first. A run takes a few hundred milliseconds.
- The compositor must offer `zwlr_virtual_pointer_manager_v1`. GNOME and KDE do not.

## License

MIT, see [LICENSE](LICENSE).
