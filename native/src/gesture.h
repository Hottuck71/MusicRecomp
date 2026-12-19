/* Playing without a Wii Remote: see gesture.c. */
#ifndef GESTURE_H
#define GESTURE_H
#include "host.h"

/* What the player holds down this field. */
typedef struct {
    int swing;    /* Space, a gamepad's right bumper: the right hand (the remote) plays a note */
    int alt;      /* V, a gamepad's left bumper: the left hand (the Nunchuk) */
    int left;     /* F: the same */
    int bow;      /* B, C or Z held: with swing held on, the right hand bows back and forth (violin, cello) */
    int drag;     /* the mouse's middle button: while held, moving the mouse moves the remote */
    float mx, my; /* the mouse, -1 to 1 across the window (y down) */
} GestureKeys;

typedef struct {
    int at, nat;       /* the field of each hand's stroke, right and left (0 = still) */
    int bowing;        /* fields the bow has been moving */
    GestureKeys last;
    float vx, vy;      /* the mouse's speed last field */
    int mouse_known;
} Gesture;

typedef struct {
    float remote[3];  /* acceleration to add, in g, in the accelerometer's axes: +x left, +y tip to base, +z up */
    float nunchuk[3]; /* the same for the Nunchuk */
} GestureOut;

/* Once a field: advances one player's hands from what they hold. */
void gesture_step(Gesture* g, const GestureKeys* in, GestureOut* out);

#endif
