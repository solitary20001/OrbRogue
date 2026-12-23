#pragma once
#include "../data_format.h"

// 彈頭使用世界座標，發射後速度固定。
struct BarrageBolt
{
    position pos = {};
    float vx = 0, vy = 0;
    float delay = 0, damage = 0;
    int owner = -1, kind = -1, style = 0;
    float travel = 0; // 冰晶目前這一段已飛行的距離
    bool returning = false;
    bool splitRock = false; // 大岩彈飛至分裂點後，由碎片接手
    int volley = 0; // 0 表示空位
};
