/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
/* appearance */
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const unsigned int borderpx         = 5;  /* border pixel of windows */
static const unsigned int gappx            = 5;  /* gap pixel around tiled windows */
static const unsigned int snap             = 8;  /* snap pixel */
static const int monoclemode               = 2;  /* automatically switch to tiled mode after opening 2 windows */
static const int showbar                   = 1; /* 0 means no bar */
static const int topbar                    = 1; /* 0 means bottom bar */
static const int horizpadbar               = 12; /* horizontal padding for statusbar */
static const int vertpadbar                = 13; /* vertical padding for statusbar */
static const int statusallmons             = 1; /* 0 means status only on the selected monitor */
static const char *fonts[]                 = {
	"Aa斯哈斯哈手写体:pixelsize=25:antialias=true:autohint=true",
	"NotoColorEmoji:pixelsize=21:antialias=true:autohint=true",
};
static const float rootcolor[]             = COLOR(0x000000ff);
/* This conforms to the xdg-protocol. Set the alpha to zero to restore the old behavior */
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f}; /* You can also use glsl colors */
static uint32_t colors[][3]                = {
	/*               fg          bg          border    */
	[SchemeNorm] = { 0xebdbb2ff, 0x32302fff, 0xa89984ff },
	[SchemeSel]  = { 0x32302fff, 0xa89984ff, 0xd3869bff },
	/* dwm leaves an urgent client's border alone: same as SchemeNorm */
	[SchemeUrg]  = { 0,          0,          0xa89984ff },
};
static int enableautoswallow = 1; /* enables autoswallowing newly spawned clients */
static float swallowborder = 0.0f; /* add this multiplied by borderpx to border when a client is swallowed */

/* tagging */
static char *tags[] = { "一", "二", "三", "四", "五", "六", "七", "八" };

/* logging */
static int log_level = WLR_ERROR;

static const Rule rules[] = {
	/* app_id     title           tags mask  isfloating  isterm  noswallow  monitor  scratchkey */
	{ "Gimp",     NULL,           0,         1,          0,      0,         -1,      0   }, /* X11 class */
	{ "gimp",     NULL,           0,         1,          0,      0,         -1,      0   }, /* Wayland app_id */
	{ "firefox",  NULL,           1 << 8,    0,          0,      -1,        -1,      0   }, /* 1 << 8 is masked to 0, as in dwm */
	{ "St",       NULL,           0,         0,          1,      0,         -1,      0   },
	{ NULL,       "Event Tester", 0,         0,          0,      1,         -1,      0   }, /* xev */
	/* scratchpads: keep these after the "St" rule, a later matching rule overrides isfloating */
	{ NULL,       "scratchpad",   0,         1,          1,      0,         -1,      's' },
    /* default/example rule: can be changed but cannot be eliminated; at least one rule must exist */
};

/* layout(s) */
#include "fibonacci.c"
#include "tcl.c"
static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "🐵",       monocle }, /* first entry is default */
	{ "🍌",       tile },
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[柱]",     tcl },
	{ "[@]",      spiral },
	{ "[\\]",     dwindle },
};
/* monocle shows this symbol when a client is visible; NULL shows "[n]" */
static const char *monoclesymbol = "🐒";

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland clients due to
 * https://gitlab.freedesktop.org/xorg/xserver/-/issues/899 */
static const MonitorRule monrules[] = {
	/* name       mfact nmaster scale layout       rotate/reflect              x  y  resx resy rate mode adaptive*/
	/* example of a HiDPI laptop monitor at 120Hz: { "eDP-1",    0.5f,  1,      2,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL, 0, 0, 0, 0, 120.000f, 0, 0}, */
	/*
	* mode chooses how resx, resy and rate are used:
	*  0 with resx, resy and rate all 0: the output's preferred mode
	*  0 otherwise: a listed mode of size resx x resy (the preferred size if
	*    resx/resy are 0) with the refresh closest to rate (the highest if
	*    rate is 0); the preferred mode if no listed mode has that size
	* -1 a custom mode resx x resy at rate (needs resx and resy)
	* >0 the mode at that index of the output's mode list (0-based, in
	*    wlr-randr order); the preferred mode if out of range
	* adaptive 1 asks for adaptive sync (VRR); it is left off if the output
	* rejects it
	*/
	{ "HDMI-A-1", 0.65f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL, 1920, 0, 0,    0,    0.0f,   0, 0}, /* dwm monitor 1, on the right */
	{ "DP-2",     0.65f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL, 0,    0, 1920, 1080, 144.0f, 0, 0}, /* dwm monitor 0, on the left */
	{ NULL,       0.65f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL, -1,  -1, 0,    0,    0.0f,   0, 0},
	/* default monitor rule: can be changed but cannot be eliminated; at least one monitor rule must exist */
};

/* keyboard */
static const struct xkb_rule_names xkb_rules = {
	/* can specify fields: rules, model, layout, variant, options */
	/* example:
	.options = "ctrl:nocaps",
	*/
	.options = NULL,
};

/* numlock and capslock */
static const int numlock = 1;
static const int capslock = 0;

static const int repeat_rate = 25;
static const int repeat_delay = 600;

/* Trackpad */
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 0;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
/* You can choose between:
LIBINPUT_CONFIG_SCROLL_NO_SCROLL
LIBINPUT_CONFIG_SCROLL_2FG
LIBINPUT_CONFIG_SCROLL_EDGE
LIBINPUT_CONFIG_SCROLL_ON_BUTTON_DOWN
*/
static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;

/* You can choose between:
LIBINPUT_CONFIG_CLICK_METHOD_NONE
LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS
LIBINPUT_CONFIG_CLICK_METHOD_CLICKFINGER
*/
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;

/* You can choose between:
LIBINPUT_CONFIG_SEND_EVENTS_ENABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED_ON_EXTERNAL_MOUSE
*/
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;

/* You can choose between:
LIBINPUT_CONFIG_ACCEL_PROFILE_FLAT
LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE
*/
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;

/* You can choose between:
LIBINPUT_CONFIG_TAP_MAP_LRM -- 1/2/3 finger tap maps to left/right/middle
LIBINPUT_CONFIG_TAP_MAP_LMR -- 1/2/3 finger tap maps to left/middle/right
*/
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;

#define MODKEY WLR_MODIFIER_ALT
#define WINDOWSKEY WLR_MODIFIER_LOGO

/* Shift combos use the level-0 keysym (XKB_KEY_c, XKB_KEY_0, XKB_KEY_comma):
 * keypress() tries the unshifted keysym of the key first */
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, KEY,            tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,KEY,toggletag,  {.ui = 1 << TAG} }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
/* wmenu: pango font description, colours as RRGGBB[AA] */
static const char menufont[] = "Comic Mono 15";
static const char col_dark[] = "32302f";
static const char col_light[] = "ebdbb2";
static const char col_accent_active[] = "d3869b";
static char menumon[32]; /* output name for wmenu -o, filled in spawn() */
static const char *menucmd[] = { "wmenu-run", "-o", menumon, "-f", menufont, "-N", col_dark, "-n", col_light, "-S", col_accent_active, "-s", col_dark, NULL };
static const char *termcmd[] = { "st", NULL };
/* first arg only serves to match against the scratch key in rules */
static const char *scratchpadcmd[] = { "s", "st", "-t", "scratchpad", NULL };
static const char *obsidian[] = { "obsidian", NULL };
static const char *librewolf[] = { "qutebrowser", NULL };
static const char *overskride[] = { "overskride", NULL };
static const char *signalapp[] = { "signal-desktop", NULL };
static const char *discord[] = { "discord", NULL };

static const Key keys[] = {
	/* modifier                  key                  function          argument */
	{ WINDOWSKEY,                XKB_KEY_l,           spawn,            SHCMD("swaylock -f -c 000000 --key-hl-color 005577 --inside-wrong-color cc3333 --ring-wrong-color cc3333 --caps-lock-key-hl-color 551a8b") },
	{ MODKEY,                    XKB_KEY_Print,       spawn,            SHCMD("g=$(slurp) && grim -g \"$g\" \"$HOME/$(date +%Y-%m-%d-%H%M%S)_${g#* }_scrot.png\"") },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_o,           spawn,            {.v = obsidian} },
	{ MODKEY,                    XKB_KEY_w,           spawn,            {.v = librewolf} },
	{ MODKEY,                    XKB_KEY_e,           spawn,            {.v = overskride} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_a,           spawn,            {.v = signalapp} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_a,           spawn,            {.v = discord} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_s,           spawn,            SHCMD("cmus-remote --pause") },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_Up,          spawn,            SHCMD("amixer -D pipewire sset Master 4%+") },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_Down,        spawn,            SHCMD("amixer -D pipewire sset Master 4%-") },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_Right,       spawn,            SHCMD("cmus-remote --next") },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_Left,        spawn,            SHCMD("cmus-remote --prev") },
	{ MODKEY,                    XKB_KEY_g,           spawn,            SHCMD("~/dev/pinyin.sh") },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_g,           spawn,            SHCMD("~/dev/ask_chatgpt.sh") },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_p,           spawn,            SHCMD("~/dev/mpvp.sh") },
	{ MODKEY,                    XKB_KEY_y,           togglesticky,     {0} },
	{ MODKEY,                    XKB_KEY_p,           spawn,            {.v = menucmd} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Return,      spawn,            {.v = termcmd} },
	{ MODKEY,                    XKB_KEY_grave,       togglescratch,    {.v = scratchpadcmd} },
	{ MODKEY,                    XKB_KEY_b,           togglebar,        {0} },
	{ MODKEY,                    XKB_KEY_j,           focusstack,       {.i = +1} },
	{ MODKEY,                    XKB_KEY_k,           focusstack,       {.i = -1} },
	{ MODKEY,                    XKB_KEY_i,           incnmaster,       {.i = +1} },
	{ MODKEY,                    XKB_KEY_d,           incnmaster,       {.i = -1} },
	{ MODKEY,                    XKB_KEY_h,           setmfact,         {.f = -0.05f} },
	{ MODKEY,                    XKB_KEY_l,           setmfact,         {.f = +0.05f} },
	{ MODKEY,                    XKB_KEY_Return,      zoom,             {0} },
	{ MODKEY,                    XKB_KEY_Tab,         view,             {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_c,           killclient,       {0} },
	{ MODKEY,                    XKB_KEY_m,           setlayout,        {.v = &layouts[0]} },
	{ MODKEY,                    XKB_KEY_t,           setlayout,        {.v = &layouts[1]} },
	{ MODKEY,                    XKB_KEY_f,           setlayout,        {.v = &layouts[2]} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_t,           setlayout,        {.v = &layouts[3]} },
	{ MODKEY,                    XKB_KEY_r,           setlayout,        {.v = &layouts[4]} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_r,           setlayout,        {.v = &layouts[5]} },
	{ MODKEY,                    XKB_KEY_space,       setlayout,        {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_space,       togglefloating,   {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_f,           togglefullscreen, {0} },
	{ MODKEY,                    XKB_KEY_0,           view,             {.ui = ~0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_0,           tag,              {.ui = ~0} },
	{ MODKEY,                    XKB_KEY_comma,       focusmon,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                    XKB_KEY_period,      focusmon,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_comma,       tagmon,           {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_period,      tagmon,           {.i = WLR_DIRECTION_RIGHT} },
	TAGKEYS(                     XKB_KEY_1,           0),
	TAGKEYS(                     XKB_KEY_2,           1),
	TAGKEYS(                     XKB_KEY_3,           2),
	TAGKEYS(                     XKB_KEY_4,           3),
	TAGKEYS(                     XKB_KEY_5,           4),
	TAGKEYS(                     XKB_KEY_6,           5),
	TAGKEYS(                     XKB_KEY_7,           6),
	TAGKEYS(                     XKB_KEY_8,           7),
	TAGKEYS(                     XKB_KEY_9,           8), /* as in dwm: MOD+9 views the previous tagset, the rest are no-ops */
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_q,           quit,             {0} },

	/* Ctrl-Alt-Fx used to be handled by the X server. Ctrl-Alt-Backspace is
	 * not bound: Xorg's zap is off by default and dwm has no such binding */
	/* Ctrl-Alt-Fx is used to switch to another VT, if you don't know what a VT is
	 * do not remove them.
	 */
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	{ ClkLtSymbol, 0,      BTN_LEFT,   setlayout,      {0} },
	{ ClkLtSymbol, 0,      BTN_RIGHT,  setlayout,      {.v = &layouts[2]} },
	{ ClkTitle,    0,      BTN_MIDDLE, zoom,           {0} },
	{ ClkStatus,   0,      BTN_MIDDLE, spawn,          {.v = termcmd} },
	{ ClkClient,   MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ ClkClient,   MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ ClkClient,   MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
	{ ClkTagBar,   0,      BTN_LEFT,   view,           {0} },
	{ ClkTagBar,   0,      BTN_RIGHT,  toggleview,     {0} },
	{ ClkTagBar,   MODKEY, BTN_LEFT,   tag,            {0} },
	{ ClkTagBar,   MODKEY, BTN_RIGHT,  toggletag,      {0} },
};

/* dwm binds no scroll: this inert row (no function) passes every scroll to
 * the client, and keeps the array non-empty */
static const Axis axes[] = {
	{ .mod = 0, .dir = AxisUp, .func = NULL, .arg = {0} },
};
