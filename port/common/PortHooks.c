/* FlxCollisions: the lower screen and the 3D depth of the hand port (game/port.c).
   ADAPTATION: Flash has no second screen and no stereo picture; the left eye is the original frame, without what the
   lower screen shows. */
#include "platform/flash/port_hooks.h"

/* the room is set back into the screen, the nuts and bolts fly a little in front of the walls */
/* as2c-base: fde51fde833c */
bool PortHooks_layer(void *object, float *depth)
{
	const FlxObject *o = object;
	if (as3_is(object, &FlxText_class)) {
		if (o->scrollFactor->x == 0) {
			return false; /* the hint line: the lower screen explains the controls */
		}
		*depth = 0.9f; /* "collision DEMO", painted on the far wall */
	} else if (as3_is(object, &FlxParticle_class)) {
		*depth = 0.25f;
	} else if (as3_is(object, &Player_class)) {
		*depth = 0.35f;
	} else if (!as3_is(object, &FlxTilemap_class) && !o->moves && o->allowCollisions == 0) {
		*depth = 0.9f; /* the decoration behind */
	} else {
		*depth = 0.45f; /* walls, crates, elevator, pusher, platform */
	}
	return true;
}

/* which demo is running and how hard the engine is working */
/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	static const char *const names[] = {"A platformer room", "300 bolts between 300 blocks", "A pile of 300 bolts"};
	static const char *const tips[] = {
		"Run and jump. Push the crates, ride the elevator,\nstand in the stream of bolts.",
		"Move the view around the 640x480 world\nwith the D-Pad.",
		"Move the platform under the falling bolts.\nHold A to move it faster."};
	char line[80];
	PortHooks_rect(dst, 0, 0, 320, 240, 0xFF233E58u);
	PortHooks_text(dst, 0, 6, 320, "FlxCollisions", 16, 0xFFFFFFFFu, "center", NULL);
	int demo = PORT_STATE(PlayState) != NULL ? 1 : PORT_STATE(PlayState2) != NULL ? 2 : PORT_STATE(PlayState3) != NULL ? 3 : 0;
	if (demo == 0) {
		return true;
	}
	snprintf(line, sizeof line, "DEMO %d / 3", demo);
	PortHooks_text(dst, 0, 36, 320, line, 16, 0xFFACBCD7u, "center", NULL);
	PortHooks_text(dst, 0, 60, 320, names[demo - 1], 8, 0xFFFFFFFFu, "center", NULL);
	PortHooks_text(dst, 0, 82, 320, tips[demo - 1], 8, 0xFFACBCD7u, "center", NULL);
	snprintf(line, sizeof line, "objects updated  %u", (unsigned)FlxBasic__ACTIVECOUNT);
	PortHooks_text(dst, 30, 126, 260, line, 8, 0xFFFFFFFFu, "left", NULL);
	PortHooks_bar(dst, 30, 138, 260, 10, FlxBasic__ACTIVECOUNT, 400, 0xFFACBCD7u);
	snprintf(line, sizeof line, "objects drawn    %u", (unsigned)FlxBasic__VISIBLECOUNT);
	PortHooks_text(dst, 30, 154, 260, line, 8, 0xFFFFFFFFu, "left", NULL);
	PortHooks_bar(dst, 30, 166, 260, 10, FlxBasic__VISIBLECOUNT, 700, 0xFFACBCD7u);
	PortHooks_text(dst, 0, 192, 320, "D-Pad: move   A/B: jump or faster   X: next demo", 8, 0xFFFFFFFFu, "center", NULL);
	return true;
}
