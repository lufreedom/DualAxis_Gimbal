#include "track_ctrl.h"


// ==================== 目标丢失处理策略 ====================
//static void handle_target_loss(TrackState* state, DriverCmd* cmd, float dt) {
//    state->lost_target_cnt++;
//    
//    // 策略1: 短时丢失(1~3帧) - 保持上次速度
//    if (state->lost_target_cnt < 3) {
//        // 保持原指令不变
//        return;
//    }
//    
//    // 策略2: 中等丢失(4~10帧) - 减速
//    if (state->lost_target_cnt < 10) {
//        float decay = 0.8f;  // 每帧减速20%
//        cmd->vel_cmd_az *= decay;
//        cmd->vel_cmd_el *= decay;
//        return;
//    }
//    
//    // 策略3: 长时丢失 - 停止并解锁
//    cmd->vel_cmd_az = 0;
//    cmd->vel_cmd_el = 0;
//    state->locked = 0;
//    state->integral_az = 0;    // 清除积分
//    state->integral_el = 0;
//}
