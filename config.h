/* Personal dwl configuration with community blur and gaps patches. */
/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
/* appearance */
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const unsigned int borderpx         = 0;  /* border pixel of windows */
static const int smartgaps                 = 0;
static int gaps                            = 1;
static const unsigned int gappx            = 8;
static const unsigned int snap             = 32; /* snap pixel */
static const float rootcolor[]             = COLOR(0x222222ff);
/* This conforms to the xdg-protocol. Set the alpha to zero to restore the old behavior */
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f}; /* You can also use glsl colors */
static const float bordercolor[] = COLOR(0x444444ff);
static const float focuscolor[] = COLOR(0x5ca6afff);
static const float urgentcolor[] = COLOR(0xe36a6aff);

/* Glossy glass: passes, radius, noise, brightness, contrast, saturation.
 * Super+Ctrl+B toggles it. */
#define blur_params 3, 6, 0.0, 1.1, 1.0, 1.5
static int blur_enabled = 1;
static const char *const layer_blur_namespaces[] = { "panel", "launcher", "notifications" };

/* tagging */
#define TAGCOUNT (9)

/* logging */
static int log_level = WLR_ERROR;

static const Rule rules[] = {


	{ "gimp", NULL, 0,            1,           -1 },
};

/* layout(s) */
static const Layout layouts[] = {

	{ "[]=",      tile },
	{ "><>",      NULL },
	{ "[M]",      monocle },
};

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland clients due to
 * https://gitlab.freedesktop.org/xorg/xserver/-/issues/899 */
static const MonitorRule monrules[] = {
	{ NULL, 0.60f, 1, 1, &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL, -1, -1 },
};

/* keyboard */
static const struct xkb_rule_names xkb_rules = {
	.layout = "latam",
	.options = NULL,
};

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

/* If you want to use the windows key for MODKEY, use WLR_MODIFIER_LOGO */
#define MODKEY WLR_MODIFIER_LOGO

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, KEY,            tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,KEY,toggletag,  {.ui = 1 << TAG} }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static const char *dmenucmd[] = { "dwl-launcher", NULL };
static const char *termcmd[] = { "dwl-terminal", NULL };
static const char *ncmpcppcmd[] = { "dwl-terminal", "-e", "ncmpcpp", NULL };
static const char *firefoxcmd[] = { "firefox", NULL };
static const char *t3codecmd[] = { "t3code-nightly", "--ozone-platform=wayland", NULL };
static const char *lfcmd[] = { "dwl-terminal", "-e", "lf", NULL };
static const char *bluetcmd[] = { "dwl-bluetooth", NULL };
static const char *calcmd[] = { "dwl-terminal", "-e", "calcurse", NULL };
static const char *localccmd[] = { "localc", NULL };
static const char *scrotcmd[] = { "dwl-screenshot", "full", NULL };
static const char *scrotsel[] = { "dwl-screenshot", "region", NULL };
static const char *brupcmd[] = { "dwl-controls", "brightness", "up", NULL };
static const char *brdowncmd[] = { "dwl-controls", "brightness", "down", NULL };
static const char *mpcToggle[] = { "/bin/mpc", "toggle", NULL };
static const char *mpcNext[] = { "/bin/mpc", "next", NULL };
static const char *mpcPrev[] = { "/bin/mpc", "prev", NULL };
static const char *upvol[] = { "dwl-controls", "volume", "up", NULL };
static const char *downvol[] = { "dwl-controls", "volume", "down", NULL };
static const char *mutevol[] = { "dwl-controls", "volume", "mute", NULL };
static const char *barcmd[] = { "dwl-status-mode", "toggle", NULL };
static const char *slfull[] = { "dwl-status-mode", "full", NULL };
static const char *slmini[] = { "dwl-status-mode", "mini", NULL };
static const char *notifhistory[] = { "dwl-notification-history", NULL };
static const char *monitortoggle[] = { "dwl-monitor-toggle", NULL };

static const Key keys[] = {

	{ MODKEY,                       XKB_KEY_p,      spawn,          {.v = dmenucmd } },
	{ MODKEY|WLR_MODIFIER_SHIFT,             XKB_KEY_Return, spawn,          {.v = termcmd } },
	{ MODKEY,                       XKB_KEY_b,      spawn,          {.v = barcmd} },
	{ MODKEY|WLR_MODIFIER_CTRL, XKB_KEY_b, toggleblur, {0} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_b, toggleblurfocused, {0} },
	{ MODKEY, XKB_KEY_g, togglegaps, {0} },
	{ MODKEY,                       XKB_KEY_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XKB_KEY_k,      focusstack,     {.i = -1 } },
	{ MODKEY,                       XKB_KEY_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XKB_KEY_d,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XKB_KEY_h,      setmfact,       {.f = -0.05f} },
	{ MODKEY,                       XKB_KEY_l,      setmfact,       {.f = +0.05f} },
	{ MODKEY,                       XKB_KEY_Return, zoom,           {0} },
	{ MODKEY,                       XKB_KEY_Tab,    view,           {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT,    XKB_KEY_c,      killclient,     {0} },
	{ MODKEY,                       XKB_KEY_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY,                       XKB_KEY_f,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XKB_KEY_m,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XKB_KEY_space,  setlayout,      {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT,    XKB_KEY_space,  togglefloating, {0} },
	{ MODKEY,                       XKB_KEY_0,      view,           {.ui = ~0 } },
	{ MODKEY|WLR_MODIFIER_SHIFT,    XKB_KEY_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XKB_KEY_comma,  focusmon,       {.i = WLR_DIRECTION_LEFT } },
	{ MODKEY,                       XKB_KEY_period, focusmon,       {.i = WLR_DIRECTION_RIGHT } },
	{ MODKEY|WLR_MODIFIER_SHIFT,    XKB_KEY_comma,  tagmon,         {.i = WLR_DIRECTION_LEFT } },
	{ MODKEY|WLR_MODIFIER_SHIFT,    XKB_KEY_period, tagmon,         {.i = WLR_DIRECTION_RIGHT } },
	TAGKEYS(                        XKB_KEY_1,                      0),
	TAGKEYS(                        XKB_KEY_2,                      1),
	TAGKEYS(                        XKB_KEY_3,                      2),
	TAGKEYS(                        XKB_KEY_4,                      3),
	TAGKEYS(                        XKB_KEY_5,                      4),
	TAGKEYS(                        XKB_KEY_6,                      5),
	TAGKEYS(                        XKB_KEY_7,                      6),
	TAGKEYS(                        XKB_KEY_8,                      7),
	TAGKEYS(                        XKB_KEY_9,                      8),
	{ MODKEY|WLR_MODIFIER_SHIFT,             XKB_KEY_q,      quit,           {0} },
	{ 0, XKB_KEY_XF86AudioRaiseVolume, spawn, {.v = upvol } },
	{ 0, XKB_KEY_XF86AudioLowerVolume, spawn, {.v = downvol } },
	{ 0, XKB_KEY_XF86AudioMute,        spawn, {.v = mutevol } },
	{ MODKEY, XKB_KEY_XF86AudioRaiseVolume, spawn, {.v = upvol } },
	{ MODKEY,                       	XKB_KEY_s,      spawn,          {.v = slfull } },
	{ MODKEY|WLR_MODIFIER_SHIFT,            XKB_KEY_s,      spawn,          {.v = slmini } },
	{ MODKEY|WLR_MODIFIER_SHIFT,            XKB_KEY_d,      spawn,          {.v = monitortoggle } },
	{ MODKEY|WLR_MODIFIER_SHIFT,            XKB_KEY_n,      spawn,          {.v = notifhistory } },
	{ MODKEY|WLR_MODIFIER_SHIFT,            XKB_KEY_m,      spawn,          {.v = ncmpcppcmd } },
	{ MODKEY|WLR_MODIFIER_SHIFT, 		XKB_KEY_t,	spawn,	 	{.v = t3codecmd } },
	{ MODKEY|WLR_MODIFIER_SHIFT,            XKB_KEY_f,      spawn,          {.v = firefoxcmd } },
	{ MODKEY,                       	XKB_KEY_e,      spawn,          {.v = lfcmd } },
	{ MODKEY|WLR_MODIFIER_SHIFT,            XKB_KEY_b,      spawn,          {.v = bluetcmd } },
	{ MODKEY,                       	XKB_KEY_Print,  spawn,          {.v = scrotcmd } },
	{ MODKEY|WLR_MODIFIER_SHIFT,            XKB_KEY_Print,  spawn,          {.v = scrotsel } },
	{ MODKEY,                       	XKB_KEY_c,      spawn,          {.v = calcmd } },
	{ MODKEY|WLR_MODIFIER_SHIFT,            XKB_KEY_l,      spawn,          {.v = localccmd } },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_Prior,  zoom,           {.f = +1} },
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT, XKB_KEY_Next,   zoom,           {.f = -1} },
	{ 0,                            XKB_KEY_XF86MonBrightnessUp,   spawn, {.v = brupcmd } },
	{ 0,                            XKB_KEY_XF86MonBrightnessDown, spawn, {.v = brdowncmd } },
	{ 0,                            XKB_KEY_XF86AudioPlay,         spawn, {.v = mpcToggle } },
	{ 0,                            XKB_KEY_XF86AudioNext,         spawn, {.v = mpcNext } },
	{ 0,                            XKB_KEY_XF86AudioPrev,         spawn, {.v = mpcPrev } },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_e, togglefullscreen, {0} },
	{ WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT, XKB_KEY_BackSpace, quit, {0} },
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT, XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	{ MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
};

static const Axis axes[] = {
	{ 0, AxisUp, NULL, {0} },
};
