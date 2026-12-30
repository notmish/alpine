# My minimal Alpine Linux usage Guide.

Device: Dell Inspiron 5559<br>
Ram: 8G<br>
Disk: 256G + 256G

> (package names change between releases, always check the latest dependency list from the web. use: `apk search <name>`)<br>
> (disable Secure Boot in bios. for dual boot also disable Fast Startup in windows.)

## Contents

- [1. Base Install](#1-base-install)
- [2. Dual Boot with Windows](#2-dual-boot-with-windows)
- [3. Xorg Base and Build Dependencies](#3-xorg-base-and-build-dependencies)
- [4. GPU Drivers](#4-gpu-drivers)
- [5. Sound and DBus](#5-sound-and-dbus)
- [6. File Manager and Mounting](#6-file-manager-and-mounting)
- [7. Brightness, Screenshot, Wallpaper, Notification](#7-brightness-screenshot-wallpaper-notification)
- [8. Fonts](#8-fonts)
- [9. Themes](#9-themes)
- [10. Touchpad](#10-touchpad)
- [11. Extra Softwares](#11-extra-softwares)
- [12. Build dwm and slstatus](#12-build-dwm-and-slstatus)
- [13. Now these are inside ~/.xinitrc](#13-now-these-are-inside-xinitrc)
- [14. Daily Usage](#14-daily-usage)

---

## 1. Base Install:

booted using Alpine linux x86_64 standard iso. logged in as root.

```sh
setup-interfaces
```

> this is for the network, you can always do this to connect to a wifi or ethernet

```sh
fdisk -l
```

> check disk names and sizes first. choosing a whole disk in setup-alpine ERASES it, never pick the windows disk

```sh
setup-alpine
```

> this is for the whole installation, make sure to create your user and enable community repo (or later: setup-apkrepos -c). after this reboot once, remove the usb, login as your user

after login:

```sh
doas whoami
```

> check if doas is available, should print root. if not, install and set it up for your user as root

```sh
doas apk update && doas apk upgrade
```

```sh
groups
```

> your user needs: wheel audio video input netdev. add a missing one with: doas addgroup $USER &lt;group&gt;, then login again

## 2. Dual Boot with Windows:

make sure to install packages and set up for easy switching of OSs

```sh
doas apk add os-prober efibootmgr intel-ucode
```

edit `/etc/default/grub` and add these two lines:

```sh
GRUB_DISABLE_BOOTNEXT=true
```

> stops the extra "EFI BootNext" menu entries, new in GRUB 2.16

```sh
GRUB_DISABLE_OS_PROBER=false
```

> lets grub find windows

```sh
doas grub-mkconfig -o /boot/grub/grub.cfg
```

> regen grub config after every edit

```sh
efibootmgr
```

> lists boot entries. to put alpine first: doas efibootmgr -o XXXX,YYYY (or do it from bios if u dont want to use this command)

## 3. Xorg Base and Build Dependencies:

```sh
doas setup-xorg-base
```

> installs xorg, xinit, mesa and also sets up udev (setup-devd udev)

```sh
doas setup-devd udev
```

> only needed if udev is not running: rc-service udev status

```sh
doas apk add git build-base libx11-dev libxft-dev libxinerama-dev freetype-dev fontconfig-dev linux-headers xrdb picom gcompat openal-soft util-linux xdg-desktop-portal dmenu
```

> openal-soft is the 3D audio API for games, gcompat is for glibc programs

after installing picom make sure to copy the example picom config to `~/.config/picom/`

```sh
apk info -L picom
```

> shows where the example config is

## 4. GPU Drivers:

```sh
doas apk add pciutils mesa-va-gallium mesa-vulkan-intel intel-media-driver linux-firmware-i915
```

```sh
lspci | grep -E 'VGA|Display|3D'
```

> install the next line only if an AMD GPU shows up

```sh
doas apk add mesa-vulkan-ati linux-firmware-radeon
```

## 5. Sound and DBus:

```sh
doas apk add dbus dbus-x11 pipewire wireplumber pipewire-pulse pipewire-alsa alsa-utils
```

```sh
doas apk add pipewire-openrc wireplumber-openrc
```

> optional, only for openrc user services. NOT needed when started from .xinitrc, never use both

```sh
doas rc-update add dbus default && doas rc-service dbus start
```

customize your alsa audio and mic by lowering the boost and capture levels

```sh
alsamixer
```

> F3 for speaker (playback), F4 for mic (capture), F6 to select soundcard. on default soundcard lower all mic levels to 22, do the same for the normal one too

```sh
doas alsactl store
```

> save the state

```sh
doas rc-update add alsa
```

> restores the saved state on every boot

## 6. File Manager and Mounting:

```sh
doas apk add thunar thunar-volman thunar-archive-plugin thunar-media-tags-plugin tumbler gvfs gvfs-fuse gvfs-smb udisks2 polkit fuse-openrc ntfs-3g
doas rc-update add fuse default && doas rc-service fuse start
doas rc-update add polkit default && doas rc-service polkit start
```

without elogind, allow your user (wheel) to mount drives. create `/etc/polkit-1/rules.d/10-mount.rules` :

```js
polkit.addRule(function(action, subject) {
  if (action.id.indexOf("org.freedesktop.udisks2.") == 0 && subject.isInGroup("wheel")) {
    return polkit.Result.YES;
  }
});
```

## 7. Brightness, Screenshot, Wallpaper, Notification:

```sh
doas apk add brightnessctl scrot xclip feh dunst dunstify libnotify slock
```

> dunstify is optional, notify-send from libnotify is enough

### volume and brightness:

```sh
wpctl set-volume -l 1.0 @DEFAULT_AUDIO_SINK@ 5%+
```

> volume, use + or - at last. -l 1.0 stops at 100%

```sh
wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle
```

> mute

```sh
brightnessctl set +10%
```

> brightness increase

```sh
brightnessctl set 10%-
```

> brightness decrease

### screenshots:

```sh
mkdir -p ~/Pictures/screenshots && scrot ~/Pictures/screenshots/%Y-%m-%d_%H-%M-%S.png
```

> fullscreen

```sh
mkdir -p ~/Pictures/screenshots && scrot -s -f ~/Pictures/screenshots/%Y-%m-%d_%H-%M-%S.png
```

> selection

### wallpaper:

```sh
feh --bg-fill ~/Pictures/Wallpaper/angel.jpg
```

> example. it creates ~/.fehbg, which .xinitrc runs

### notification: make sure volume and brightness shortcuts notify what and how much changed.

example lines for dwm `config.h` (the `\"` is only for C strings):

```c
brightnessctl set +10% && notify-send 'Brightness' \"$(brightnessctl get)\"
wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%+ && notify-send 'Volume' \"$(wpctl get-volume @DEFAULT_AUDIO_SINK@)\"
```

## 8. Fonts:

```sh
doas apk add fontconfig font-jetbrains-mono-nerd ttf-dejavu ttf-liberation ttf-freefont font-noto font-noto-bengali font-noto-emoji && fc-cache -f
```

> jetbrains nerd font is required by the dwm config (text and bar icons)

## 9. Themes:

materia is currently in edge/testing. add this line to `/etc/apk/repositories`:

```text
@testing https://dl-cdn.alpinelinux.org/alpine/edge/testing
```

```sh
doas apk update
```

```sh
doas apk add materia-dark-compact-gtk3@testing materia-dark-compact-gtk4@testing
```

> widget themes

```sh
doas apk add papirus-icon-theme
```

> icon theme

install bibata modern ice manually (not in the alpine repo): extract it into `~/.icons/`

just make text files instead of lxappearance bloat.

`~/.config/gtk-3.0/settings.ini` and `~/.config/gtk-4.0/settings.ini` :

```ini
[Settings]
gtk-theme-name=Materia-dark-compact
gtk-icon-theme-name=Papirus-Dark
gtk-cursor-theme-name=Bibata-Modern-Ice
```

`~/.Xresources` :

```text
Xcursor.theme: Bibata-Modern-Ice
```

## 10. Touchpad:

```sh
doas mkdir -p /etc/X11/xorg.conf.d
```

create `/etc/X11/xorg.conf.d/40-touchpad.conf` for tap to click:

```text
Section "InputClass"
  Identifier "touchpad"
  MatchIsTouchpad "on"
  Driver "libinput"
  Option "Tapping" "on"
  Option "NaturalScrolling" "true"
EndSection
```

## 11. Extra Softwares:

```sh
doas apk add librewolf alacritty
```

> browser and terminal

```sh
doas apk add gpu-screen-recorder@testing
```

> screen record, uses the @testing repo from step 9. if it fails take help from ai

## 12. Build dwm and slstatus:

```sh
mkdir -p ~/.local/src && cd ~/.local/src
git clone https://git.suckless.org/dwm
git clone https://git.suckless.org/slstatus
```

now make your own dwm and slstatus `config.h`, put them in each folder, then:

```sh
cd ~/.local/src/dwm && doas make clean install
cd ~/.local/src/slstatus && doas make clean install
```

## 13. Now these are inside ~/.xinitrc :

```sh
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
```

to start X automatically after login on tty1, add to `~/.profile` :

```sh
if [ -z "$DISPLAY" ] && [ "$(tty)" = /dev/tty1 ]; then startx; fi
```

(or just type `startx`)

Also add this to delete orphan .serveraut files after poweroff and reboot on `~/.profile`:

```sh
if [ -z "$DISPLAY" ] && [ "$(tty)" = /dev/tty1 ]; then
	rm -f "$HOME"/.serverauth.*
	startx
fi
```

And to not need password for doas reboot and poweroff add these 2 line on `/etc/doas.d/power.conf`:

```text
permit nopass :wheel cmd poweroff
permit nopass :wheel cmd reboot
```

## 14. Daily Usage:

```sh
doas apk update && doas apk upgrade
```

> update system

```sh
apk search <name>
```

```sh
doas apk add <name>
```

```sh
doas apk del <name>
```

> find, install, remove

```sh
rc-status
```

> running services

```sh
wpctl status
```

> audio devices

```sh
doas poweroff
```

```sh
doas reboot
```

```sh
doas sh -c 'echo mem > /sys/power/state'
```

> suspend. run slock first to lock the screen

### keys (from my config.h, Mod = Super):

```text
Mod+Space dmenu | Mod+Return terminal | Mod+q close | Mod+Shift+q quit dwm
Mod+Left/Right focus | Mod+Up/Down master size | Mod+Shift+Return move to master
Mod+1..6 view tag | Mod+Shift+1..6 send to tag | Mod+b bar | Mod+Shift+Space float
Mod+Alt+arrows brightness (up/down) and volume (left/right)
Mod+Print screenshot | Mod+Shift+Print selection
layouts: click the layout icon on the bar
```
