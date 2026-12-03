#ifndef CAMERA_MOTION_H
#define CAMERA_MOTION_H

/* Orbit angles wrap over a full unsigned 16-bit turn. */
#define CAMERA_HALF_TURN 0x8000
/* Finish tracking when the summed fixed-point axis distances are below two units. */
#define CAMERA_TRACKING_SNAP_DISTANCE 0x2000

#endif
