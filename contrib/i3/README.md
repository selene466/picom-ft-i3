# i3 patches for picom-ft

Changes on top of r0-zero/picom (FT-Labs fork) for i3 on X11:

- Direction-aware workspace slide (mirrored when going to a lower workspace)
- Scratchpad and dock windows (the bar) slide down from above the screen
- Fix for stale ANIM_UNMAP state that stopped animations after the first switch

i3 unmaps and maps windows on a workspace switch, so picom cannot tell the direction.
`ws-dir` tells it, by setting the `_PICOM_WS_DIR` property on the root window
(0 lower, 1 higher, 3 scratchpad, 2 idle).

## Build

    meson setup build --buildtype=release
    ninja -C build
    install -m755 build/src/picom ~/.local/bin/picom-ft

    gcc -O2 -o ~/.local/bin/ws-dir contrib/i3/ws-dir.c -lxcb

## Config

`picom-ft.example.conf` is a tuned example (xrender, spring slides, bar slide-down, lock screen fade).

    mkdir -p ~/.config/picom
    cp contrib/i3/picom-ft.example.conf ~/.config/picom/picom-ft.conf

## Run

    i3-msg -t subscribe -m '["workspace","binding"]' | ws-dir &
    picom-ft -b --config ~/.config/picom/picom-ft.conf
