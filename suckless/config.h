static const unsigned int borderpx     = 2;
static const unsigned int snap         = 32;
static const int showbar               = 1;
static const int topbar                = 1;
static const int resizehints           = 1;
static const int lockfullscreen        = 1;
static const int refreshrate           = 120;
static const float mfact               = 0.55;
static const int nmaster               = 1;
static const char *fonts[]             = { "JetBrains Mono Nerd Font:size=12" };
static const char dmenufont[]          = "JetBrains Mono Nerd Font:size=12";

static const char col_bg[]             = "#212121";
static const char col_fg[]             = "#c8c8c8";
static const char col_border[]         = "#3a3a3a";
static const char col_sel_bg[]         = "#424242";
static const char col_sel_fg[]         = "#eeeeee";
static const char col_sel_border[]     = "#9e9e9e";

static const char *colors[][3]         = {
	[SchemeNorm] = { col_fg,     col_bg,     col_border     },
	[SchemeSel]  = { col_sel_fg, col_sel_bg, col_sel_border },
};

static const char *tags[] = { "1", "2", "3", "4", "5", "6" };
static const Rule rules[] = { { NULL, NULL, NULL, 0, 0, -1 } };

static const Layout layouts[] = {
	{ "", tile },
	{ "", NULL },
	{ "󰍉", monocle },
};

#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY, view,       {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY, toggleview, {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY, tag,        {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY, toggletag,  {.ui = 1 << TAG} },

static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = {
	"dmenu_run", "-fn", dmenufont,
	"-nb", col_bg, "-nf", col_fg, "-sb", col_sel_bg, "-sf", col_sel_fg, NULL
};
static const char *termcmd[]             = { "alacritty", NULL };
static const char *brup[]                = { "sh", "-c", "brightnessctl set +10% && notify-send 'Brightness' \"$(brightnessctl get)\"", NULL };
static const char *brdown[]              = { "sh", "-c", "brightnessctl set 10%- && notify-send 'Brightness' \"$(brightnessctl get)\"", NULL };
static const char *volup[]               = { "sh", "-c", "wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%+ && notify-send 'Volume' \"$(wpctl get-volume @DEFAULT_AUDIO_SINK@)\"", NULL };
static const char *voldown[]             = { "sh", "-c", "wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%- && notify-send 'Volume' \"$(wpctl get-volume @DEFAULT_AUDIO_SINK@)\"", NULL };
static const char *screenshotcmd[]       = { "sh", "-c", "mkdir -p \"$HOME/Pictures/screenshots\" && scrot \"$HOME/Pictures/screenshots/%Y-%m-%d_%H-%M-%S.png\"", NULL };
static const char *screenshotselectcmd[] = { "sh", "-c", "mkdir -p \"$HOME/Pictures/screenshots\" && scrot -s -f \"$HOME/Pictures/screenshots/%Y-%m-%d_%H-%M-%S.png\"", NULL };

static const Key keys[] = {
	{ MODKEY,           XK_space,  spawn,          {.v = dmenucmd } },
	{ MODKEY,           XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY,           XK_b,      togglebar,      {0} },
	{ MODKEY,           XK_Right,  focusstack,     {.i = +1 } },
	{ MODKEY,           XK_Left,   focusstack,     {.i = -1 } },
	{ MODKEY,           XK_Down,   setmfact,       {.f = -0.05} },
	{ MODKEY,           XK_Up,     setmfact,       {.f = +0.05} },
	{ MODKEY|ShiftMask, XK_Return, zoom,           {0} },
	{ MODKEY,           XK_Tab,    view,           {0} },
	{ MODKEY,           XK_q,      killclient,     {0} },
	{ MODKEY|ShiftMask, XK_space,  togglefloating, {0} },
	{ MODKEY,           XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask, XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,           XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,           XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask, XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask, XK_period, tagmon,         {.i = +1 } },
	TAGKEYS(XK_1, 0)
	TAGKEYS(XK_2, 1)
	TAGKEYS(XK_3, 2)
	TAGKEYS(XK_4, 3)
	TAGKEYS(XK_5, 4)
	TAGKEYS(XK_6, 5)
	{ MODKEY|ShiftMask, XK_q,      quit,           {0} },
	{ MODKEY|Mod1Mask,  XK_Up,     spawn,          {.v = brup } },
	{ MODKEY|Mod1Mask,  XK_Down,   spawn,          {.v = brdown } },
	{ MODKEY|Mod1Mask,  XK_Right,  spawn,          {.v = volup } },
	{ MODKEY|Mod1Mask,  XK_Left,   spawn,          {.v = voldown } },
	{ MODKEY,           XK_Print,  spawn,          {.v = screenshotcmd } },
	{ MODKEY|ShiftMask, XK_Print,  spawn,          {.v = screenshotselectcmd } },
};

static const Button buttons[] = {
	{ ClkLtSymbol,   0,      Button1, setlayout,      {0} },
	{ ClkLtSymbol,   0,      Button3, setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,   0,      Button2, zoom,           {0} },
	{ ClkStatusText, 0,      Button2, spawn,          {.v = termcmd } },
	{ ClkClientWin,  MODKEY, Button1, movemouse,      {0} },
	{ ClkClientWin,  MODKEY, Button2, togglefloating, {0} },
	{ ClkClientWin,  MODKEY, Button3, resizemouse,    {0} },
	{ ClkTagBar,     0,      Button1, view,           {0} },
	{ ClkTagBar,     0,      Button3, toggleview,     {0} },
	{ ClkTagBar,     MODKEY, Button1, tag,            {0} },
	{ ClkTagBar,     MODKEY, Button3, toggletag,      {0} },
};
