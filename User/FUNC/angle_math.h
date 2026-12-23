#ifndef __ANGLE_MATH_H
#define __ANGLE_MATH_H

#define DPS_TO_RPM(dps)   ((dps) / 6.0f)
#define RPM_TO_DPS(rpm)   ((rpm) * 6.0f)

float Angle_Wrap_Deg_180(float angle);
float Encoder_SetZero(float raw_val);
float Encoder_GetRelativeAngle(float raw_val, float encoder_zero);

#endif

