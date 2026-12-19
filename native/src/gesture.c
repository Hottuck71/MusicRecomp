/* Playing without a Wii Remote: the keyboard, the mouse, and gamepads without motion sensors.

   Wii Music hears a note in each hand's accelerometer: a hand brought down and stopped, as on a piano's keys, a drum
   or across a guitar's strings. A key or button press here makes that motion: the hand goes down a little way and
   stops, then comes back up slowly, and the remote (or the Nunchuk) reads what a real one held in that hand would.
   The stand-in remote adds it to its resting reading (fake_remote.c).

     Space / right bumper        the right hand, with the remote
     V or F / left bumper        the left hand, with the Nunchuk
     Space held on with B, C or Z    the right hand bows back and forth: the violin and cello sound while one of those
                                 buttons is held and the remote keeps moving
     middle mouse button         held, the mouse becomes the remote: move it the way you'd play

   A press during a stroke starts the next one at once, so fast playing isn't held up. Everything is counted in video
   fields from what the player holds, so online every PC makes the same motion from the same inputs (net.c sends the
   result, not the keys). */
#include <math.h>
#include <string.h>
#include "gesture.h"

#define PI 3.14159265f
#define DT (1.0f / 60.0f)
#define GRAVITY 9.81f
#define DOWN_FIELDS 5.0f  /* how long the hand takes to come down */
#define UP_FIELDS 14.0f   /* and to go back up, gently enough not to sound */
#define STROKE 0.12f      /* how far it moves, in metres: about 5 g as it stops */

/* Eases from a to b over n fields, still at both ends. */
static float ease(float a, float b, float t, float n) {
    if (t <= 0) return a;
    if (t >= n) return b;
    return a + (b - a) * (0.5f - 0.5f * cosf(PI * t / n));
}

/* The hand's height t fields into a stroke. */
static float height(float t) {
    return t < DOWN_FIELDS ? ease(0, -STROKE, t, DOWN_FIELDS) : ease(-STROKE, 0, t - DOWN_FIELDS, UP_FIELDS);
}

/* Bowing: the hand drawn from side to side, along the remote, which lies across the body as a bow does. */
#define BOW_AFTER 12      /* fields held before the stroke turns into bowing */
#define BOW_FIELDS 40.0f  /* there and back */
#define BOW_PULL 0.9f     /* g at each end */

/* Advances one hand's stroke, adding its acceleration. *at is its field, 0 when still. */
static void stroke(int* at, int pressed, float out[3]) {
    if (pressed) *at = 1;
    if (!*at) return;
    float t = (float)(*at);
    float push = (height(t + 1) - 2 * height(t) + height(t - 1)) / (DT * DT) / GRAVITY;
    out[2] += push;
    if (++*at > (int)(DOWN_FIELDS + UP_FIELDS) + 1) *at = 0;
}

void gesture_step(Gesture* g, const GestureKeys* in, GestureOut* out) {
    memset(out, 0, sizeof *out);
    stroke(&g->at, in->swing && !g->last.swing, out->remote);
    stroke(&g->nat, (in->alt && !g->last.alt) || (in->left && !g->last.left), out->nunchuk);

    int bowing = in->swing && in->bow && g->last.swing;
    g->bowing = bowing ? g->bowing + 1 : 0;
    if (g->bowing > BOW_AFTER) {
        out->remote[1] += BOW_PULL * sinf(2 * PI * (float)(g->bowing - BOW_AFTER) / BOW_FIELDS);
        g->at = 0;
    }

    /* The mouse with its middle button held: the remote follows the hand. Its acceleration is the change in the
       mouse's speed; a flick of half the window in a tenth of a second is a firm stroke. */
    if (in->drag) {
        float vx = in->mx - g->last.mx, vy = in->my - g->last.my;
        if (g->mouse_known) {
            float k = 14.0f;
            out->remote[0] += -(vx - g->vx) * k; /* the window's right is the remote's -x */
            out->remote[2] += -(vy - g->vy) * k; /* and its down is the remote's -z */
        }
        g->vx = vx;
        g->vy = vy;
        g->mouse_known = 1;
    } else {
        g->mouse_known = 0;
        g->vx = g->vy = 0;
    }
    g->last = *in;
}
