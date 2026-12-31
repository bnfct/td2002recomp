/* pad_motors.h: the four motors of an Xbox One or Series controller on
 * Windows. XInput, which SDL reads these pads through, only reaches the two
 * in the grips. See pad_motors.c. */
#ifndef PAD_MOTORS_H
#define PAD_MOTORS_H
#include <stdint.h>

/* A pad came to a port (or left it). Only for pads with trigger motors. */
void xbox_MotorsPad(int port, int present);
/* 1 once the port's pad can be driven here: its grip motors must then come
 * through xbox_MotorsGrips, as each way out sets all of them. */
int  xbox_MotorsReady(int port);
/* Levels 0..65535, held for ms unless set again. Never blocks. */
void xbox_MotorsGrips(int port, uint16_t left, uint16_t right, unsigned ms);
void xbox_MotorsTriggers(int port, uint16_t left, uint16_t right, unsigned ms);
/* The port's sticks and triggers, -1..1, to tell two pads apart. */
void xbox_MotorsReading(int port, const float axis[6]);
/* RECOMP_MOTORS_DRY=<file>: everything runs but the last call to the pad,
 * and what it would have got is written to the file. For tests. */
int  xbox_MotorsDry(void);
/* The same for a pad whose motors SDL drives: one line in that file. */
void xbox_MotorsDrySdl(int port, uint16_t l, uint16_t r);
/* Everything still, now. */
void xbox_MotorsStop(void);
#endif
