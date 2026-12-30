if [ -z "$DISPLAY" ] && [ "$(tty)" = /dev/tty1 ]; then
	rm -f "$HOME"/.serverauth.*
	startx
fi

