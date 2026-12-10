#pragma once

enum FisherStateType
{
    FisherState_Start,
    FisherState_CheckBait, // 检查状态
    FisherState_Bait, // 上鱼饵
    FisherState_Bait2, // 上鱼饵(经典模式)
    FisherState_Casting, // 抛杆
    FisherState_FindFloat, // 定位浮标
    FisherState_WaitBite, // 等待咬钩
    FisherState_PullUp, // 提竿
    FisherState_PullUpByKey, // 提竿(交互键)
    FisherState_WaitFloatHide, // 等待浮标消失
    FisherState_Jump, // 跳跃
};
