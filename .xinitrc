#!/bin/sh
if [ -z "$XDG_RUNTIME_DIR" ]; then
        export XDG_RUNTIME_DIR="/tmp/$(id -u)-runtime-dir"
        mkdir -pm 0700 "$XDG_RUNTIME_DIR"
fi
eval "$(dbus-launch --sh-syntax --exit-with-session)"
[ -f ~/.Xresources ] && xrdb -merge ~/.Xresources
[ -f ~/.fehbg ] && sh ~/.fehbg &
pipewire &
sleep 1
wireplumber &
pipewire-pulse &
picom &
slstatus &
dunst &
exec dwm
