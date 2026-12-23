//#include "dob.h"
//#include <stdint.h>
//#include <math.h>

//// DOB 结构体，方位、俯仰可以各实例化一个
//typedef struct
//{
//    // 参数（和界面一一对应）
//    float gain;
//    float fu;        // 电机输入低通 Hz
//    float fy;        // 陀螺低通 Hz
//    float fq;        // Q二阶截止 Hz
//    float zeta;      // Q阻尼比
//    float out_lmt;   // 补偿限幅
//    float Kn;        // 标称模型增益
//    float Ts;        // 采样周期 s

//    // 系数（运行时初始化计算）
//    // 一阶低通: y(k) = b0*x(k) + b1*x(k-1) - a1*y(k-1)
//    float bu0, bu1, au1;
//    float by0, by1, ay1;
//    // 逆模型 Pn_inv = s/Kn 离散（积分对象逆）
//    float binv0, binv1, ainv1;
//    // 二阶Q: y(k) = b0*x(k)+b1*x(k-1)+b2*x(k-2) - a1*y(k-1)-a2*y(k-2)
//    float bq0, bq1, bq2, aq1, aq2;

//    // 状态缓存
//    float u_filt[2];
//    float y_filt[2];
//    float inv_out[2];
//    float q_out[3];
//    float d_hat;
//} DOB_t;

//// 初始化DOB参数，上电调用一次
//void DOB_Init(DOB_t *d)
//{
//    float tau_u = 1.0f/(2.0f*(float)M_PI*d->fu);
//    float tau_y = 1.0f/(2.0f*(float)M_PI*d->fy);
//    float wn    = 2.0f*(float)M_PI*d->fq;

//    // 一阶低通离散：Tustin双线性变换
//    // G(s) = 1/(tau*s+1)
//    float k_u = 2.0f*tau_u + d->Ts;
//    d->bu0 = d->Ts / k_u;
//    d->bu1 = d->Ts / k_u;
//    d->au1 = (2.0f*tau_u - d->Ts) / k_u;

//    float k_y = 2.0f*tau_y + d->Ts;
//    d->by0 = d->Ts / k_y;
//    d->by1 = d->Ts / k_y;
//    d->ay1 = (2.0f*tau_y - d->Ts) / k_y;

//    // 逆模型 Pn_inv(s)=s/Kn （Pn=Kn/s）
//    // s 双线性：s = (2/Ts)*(z-1)/(z+1)
//    d->binv0 = 2.0f/(d->Ts * d->Kn);
//    d->binv1 = -2.0f/(d->Ts * d->Kn);
//    d->ainv1 = 0.0f;

//    // 二阶Q滤波器 Q(s)=wn^2/(s^2 + 2*zeta*wn*s + wn^2) Tustin
//    float kq = 4.0f/(d->Ts*d->Ts) + 4.0f*zeta*wn/d->Ts + wn*wn;
//    d->bq0 = wn*wn / kq;
//    d->bq1 = 2.0f*wn*wn / kq;
//    d->bq2 = wn*wn / kq;
//    d->aq1 = (2.0f*wn*wn - 8.0f/(d->Ts*d->Ts)) / kq;
//    d->aq2 = (4.0f/(d->Ts*d->Ts) - 4.0f*zeta*wn/d->Ts + wn*wn) / kq;

//    // 状态清零
//    d->u_filt[0] = 0.0f; d->u_filt[1] = 0.0f;
//    d->y_filt[0] = 0.0f; d->y_filt[1] = 0.0f;
//    d->inv_out[0] = 0.0f; d->inv_out[1] = 0.0f;
//    d->q_out[0]=0; d->q_out[1]=0; d->q_out[2]=0;
//    d->d_hat = 0.0f;
//}

//// 每一个控制周期调用
//// u: 原始力矩指令（速度环PI输出）
//// y: 陀螺角速度测量值
//// 返回：d_hat 扰动补偿量，最终 u_final = u - d_hat
//float DOB_Calc(DOB_t *d, float u, float y)
//{
//    // 1. u 一阶低通
//    float uf = d->bu0 * u + d->bu1 * d->u_filt[1] - d->au1 * d->u_filt[0];
//    d->u_filt[1] = d->u_filt[0];
//    d->u_filt[0] = uf;

//    // 2. y 陀螺一阶低通
//    float yf = d->by0 * y + d->by1 * d->y_filt[1] - d->ay1 * d->y_filt[0];
//    d->y_filt[1] = d->y_filt[0];
//    d->y_filt[0] = yf;

//    // 3. 逆模型计算：Pn_inv * yf
//    float inv = d->binv0 * yf + d->binv1 * d->inv_out[1] - d->ainv1 * d->inv_out[0];
//    d->inv_out[1] = d->inv_out[0];
//    d->inv_out[0] = inv;

//    // 4. 误差信号 e = inv - uf
//    float e = inv - uf;

//    // 5. Q二阶滤波
//    float q = d->bq0 * e + d->bq1 * d->q_out[1] + d->bq2 * d->q_out[2]
//              - d->aq1 * d->q_out[0] - d->aq2 * d->q_out[1];
//    d->q_out[2] = d->q_out[1];
//    d->q_out[1] = d->q_out[0];
//    d->q_out[0] = q;

//    // 6. 增益 + 限幅
//    d->d_hat = d->gain * q;
//    if(d->d_hat > d->out_lmt) d->d_hat = d->out_lmt;
//    if(d->d_hat < -d->out_lmt) d->d_hat = -d->out_lmt;

//    return d->d_hat;
//}

//// ========== 使用示例 ==========
///*
//DOB_t dob_az;
//DOB_t dob_el;
//// 方位初始化
//dob_az.Ts      = 0.0005f;
//dob_az.Kn      = 0.8f;
//dob_az.gain    = 1.0f;
//dob_az.fu      = 80.0f;
//dob_az.fy      = 60.0f;
//dob_az.fq      = 15.0f;
//dob_az.zeta    = 0.707f;
//dob_az.out_lmt = 0.5f;
//DOB_Init(&dob_az);

//// 控制循环里
//float u_pi = SpeedPI_Calc(vel_ref, vel_fb);
//float d_az = DOB_Calc(&dob_az, u_pi, gyro_az);
//float u_final = u_pi - d_az;
//*/
