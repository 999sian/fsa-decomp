#include "types.h"
#include "Dolphin/pad.h"
#include "math.h"

typedef struct PADClampRegion {
	u8 minTrigger;
	u8 maxTrigger;
	s8 minStick;
	s8 maxStick;
	s8 xyStick;
	s8 minSubstick;
	s8 maxSubstick;
	s8 xySubstick;
	s8 radStick;
	s8 radSubstick;
} PADClampRegion;

static const PADClampRegion ClampRegion = {
	// Triggers
	30,
	180,

	// Left stick
	15,
	72,
	40,

	// Right stick
	15,
	59,
	31,

	// Stick radii
	56,
	44,
};

/**
 * Removes the dead zone from a stick position and clamps it to the stick's octagonal gate.
 * The octagon's corners are at (max, 0), (xy, xy) and (0, max) in each quadrant, measured after
 * min (the dead zone) is subtracted. Positions outside are scaled back towards the centre.
 */
void ClampStick(s8* px, s8* py, s8 max, s8 xy, s8 min)
{
	int x = *px;
	int y = *py;
	int signX;
	int signY;
	int dist; // xy * max on the octagon's edge, more outside it

	// Work in the positive quadrant; the signs are put back at the end
	if (0 <= x) {
		signX = 1;
	} else {
		signX = -1;
		x     = -x;
	}

	if (0 <= y) {
		signY = 1;
	} else {
		signY = -1;
		y     = -y;
	}

	if (x <= min) {
		x = 0;
	} else {
		x -= min;
	}
	if (y <= min) {
		y = 0;
	} else {
		y -= min;
	}

	if (x == 0 && y == 0) {
		*px = *py = 0;
		return;
	}

	if (xy * y <= xy * x) {
		// Nearer the x axis: edge from (max, 0) to (xy, xy)
		dist = xy * x + (max - xy) * y;
		if (xy * max < dist) {
			x = (s8)(xy * max * x / dist);
			y = (s8)(xy * max * y / dist);
		}
	} else {
		// Nearer the y axis: edge from (0, max) to (xy, xy)
		dist = xy * y + (max - xy) * x;
		if (xy * max < dist) {
			x = (s8)(xy * max * x / dist);
			y = (s8)(xy * max * y / dist);
		}
	}

	*px = (s8)(signX * x);
	*py = (s8)(signY * y);
}

/**
 * Clamps a stick position in place to a circle: takes the dead zone `min` off each axis (inside it the axis
 * reads 0), then, if the result lies further than `radius` from the center, scales it back onto the circle,
 * keeping its direction.
 */
void ClampCircle(s8* px, s8* py, s8 radius, s8 min)
{
	int x = *px;
	int y = *py;
	int squared;
	int length;

	if (-min < x && x < min) {
		x = 0;
	} else if (0 < x) {
		x -= min;
	} else {
		x += min;
	}

	if (-min < y && y < min) {
		y = 0;
	} else if (0 < y) {
		y -= min;
	} else {
		y += min;
	}

	squared = x * x + y * y;
	if (radius * radius < squared) {
		length = dolsqrtf(squared);
		x      = (x * radius) / length;
		y      = (y * radius) / length;
	}

	*px = x;
	*py = y;
}

/**
 * @note Address: N/A
 * @note Size: 0x3C
 */
inline void ClampTrigger(u8* trigger, u8 min, u8 max)
{
	if (*trigger <= min) {
		*trigger = 0;
	} else {
		if (max < *trigger) {
			*trigger = max;
		}
		*trigger -= min;
	}
}

/**
 * Clamps the raw input of every connected controller to the range all controllers can reach: removes the dead zone
 * around the centre of both sticks, limits them to an octagon, and does the same for the travel of the L and R triggers.
 * status is an array of PAD_CHANMAX entries, as filled in by PADRead; entries with an error are left alone.
 */
void PADClamp(PADStatus* status)
{
	int chan;
	for (chan = 0; chan < PAD_CHANMAX; chan++, status++) {
		if (status->err != PAD_ERR_NONE) {
			continue;
		}

		ClampStick(&status->stickX, &status->stickY, ClampRegion.maxStick, ClampRegion.xyStick, ClampRegion.minStick);
		ClampStick(&status->substickX, &status->substickY, ClampRegion.maxSubstick, ClampRegion.xySubstick, ClampRegion.minSubstick);
		ClampTrigger(&status->triggerLeft, ClampRegion.minTrigger, ClampRegion.maxTrigger);
		ClampTrigger(&status->triggerRight, ClampRegion.minTrigger, ClampRegion.maxTrigger);
	}
}

/**
 * Like PADClamp, but limits both sticks to a circle instead of an octagon: for every controller without an error,
 * removes the dead zone of the sticks and of the L and R triggers and clamps them to the range all controllers can
 * reach. status is an array of PAD_CHANMAX entries, as filled in by PADRead.
 */
void PADClampCircle(PADStatus* status)
{
	int chan;
	for (chan = 0; chan < PAD_CHANMAX; ++chan, status++) {
		if (status->err != PAD_ERR_NONE) {
			continue;
		}

		ClampCircle(&status->stickX, &status->stickY, ClampRegion.radStick, ClampRegion.minStick);
		ClampCircle(&status->substickX, &status->substickY, ClampRegion.radSubstick, ClampRegion.minSubstick);
		ClampTrigger(&status->triggerLeft, ClampRegion.minTrigger, ClampRegion.maxTrigger);
		ClampTrigger(&status->triggerRight, ClampRegion.minTrigger, ClampRegion.maxTrigger);
	}
}
