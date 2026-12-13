# nice!view (custom)

Add-on for ZMK's stock `nice_view` shield. On a split central it shows the battery
level of the first peripheral below the central's own battery (crossed out while the
peripheral is disconnected). To make room, the WPM graph is 2/3 of its original height.

## Usage

List it **after** the stock shield:

```yaml
include:
  - board: nice_nano//zmk
    shield: my_keyboard_left nice_view nice_view_custom
```

`CONFIG_NICE_VIEW_CUSTOM_PERIPHERAL_BATTERY=n` restores the stock layout.
The stock options (e.g. `CONFIG_NICE_VIEW_WIDGET_INVERTED`) keep working.

## How it stays in sync with upstream

Nothing from the stock shield is copied, except `custom_status_screen.c` (a few lines).

- Devicetree, Kconfig defaults and `.conf` come from the stock `nice_view` shield.
- `nice_view_custom.conf` turns off the stock widget build (`CONFIG_NICE_VIEW_WIDGET_STATUS=n`).
- `CMakeLists.txt` builds the widget sources directly from the ZMK checkout
  (`zmk/app/boards/shields/nice_view`). At configure time it copies upstream
  `widgets/status.c` and applies `status.c.patch` to it with `git apply`.

Upstream fixes to the nice!view are picked up on the next build. If upstream changes
`status.c` where the patch touches it, the build fails with
`nice_view_custom: status.c.patch no longer applies ...`.

## Updating the patch

```sh
cp zmk/app/boards/shields/nice_view/widgets/status.c /tmp/a.c
cp /tmp/a.c /tmp/b.c        # edit /tmp/b.c, re-applying the changes
diff -u --label a/status.c --label b/status.c /tmp/a.c /tmp/b.c \
  > config/boards/shields/nice_view_custom/status.c.patch
```
