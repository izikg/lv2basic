# LV2 Volume Plugin

A minimal LV2 plugin bundle with a single volume control port. The plugin multiplies the incoming audio signal by the `volume` control value.

## Files

- `src/volume.c` - LV2 plugin implementation
- `src/manifest.ttl` - source LV2 plugin manifest
- `Makefile` - build and test commands

## Requirements

- `gcc`
- `pkg-config`
- LV2 development headers and libraries (`lv2`) 
- `jalv` or another LV2 host for testing
- optional: JACK host (`jackd`, `qjackctl`, `Carla`, etc.)

On Debian/Ubuntu, install:

```bash
sudo apt install build-essential pkg-config lv2-dev jalv
```

## Build

```bash
make
```

This creates `volume.lv2/volume.so`.

## Install

```bash
make install
```

This installs the plugin into `~/.lv2` by default.

If you want to install somewhere else, override `PREFIX`:

```bash
make install PREFIX=/path/to/install
```

## Clean, install, and test

```bash
make clean
make install
```

Then test the installed plugin with `jalv`.

If you use PipeWire on Xubuntu, `pw-jack` lets you run JACK applications through PipeWire:

```bash
LV2_PATH=$HOME/.lv2 pw-jack jalv.gtk3 -s http://lv2basic.org/plugins/volume
```

If `jalv` already searches `~/.lv2`, you can omit `LV2_PATH`.

## Test

```bash
make test
```

This checks that `volume.lv2` exists, the bundle manifest is present, the plugin binary is built, and `volume.so` exports `lv2_descriptor`.

To run the plugin in a real LV2 host without install, use a clean parent directory containing only the bundle:

```bash
mkdir -p /tmp/lv2test
cp -r volume.lv2 /tmp/lv2test
LV2_PATH=/tmp/lv2test jalv -s http://lv2basic.org/plugins/volume
```

### Test with qpwgraph

`qpwgraph` shows your JACK/PipeWire graph in a visual node editor. To use it:

1. Start jalv with  `pw-jack`. 
2. Launch `qpwgraph`:

```bash
qpwgraph
```

3. In `qpwgraph`, locate the source application (for example `Firefox` or a JACK-aware player).
4. Locate the `LV2 Volume` plugin node.
5. Connect the source outputs to the plugin `input` ports.
6. Connect the plugin `output` ports to your system playback ports.

A working view looks like this:

- source app output → `LV2 Volume` input
- `LV2 Volume` output → `system:playback_1`
- `LV2 Volume` output → `system:playback_2`

When the connections are made, play audio in the source app and adjust the `volume` control.

## Install locally

```bash
make install
```

This installs the plugin into `~/.lv2` by default.

If you want to install somewhere else, override `PREFIX`:

```bash
make install PREFIX=/path/to/install
```

## Plugin behavior

- Input: mono audio in
- Output: mono audio out
- Control: `volume` from `0.0` to `1.0`

Set the `volume` control in your host to change the output level.
