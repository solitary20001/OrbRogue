#include "Card.h"

int Card::orb_count() const
{
    if (id < 1 || id > Count) return 0;
    return (id == 10 || id == 17 || id == 18 || id == 24) ? 3 : 2;
}

int Card::orb_at(int index) const
{
    // 拓域、備援、蓄勢、導體、寒流、餘燼、迴響、血祭、生機、共鳴。
    static const int elements[Count + 1][3] = {
        {0, 0, 0}, {1, 1, 0}, {2, 2, 0}, {3, 3, 0}, {1, 2, 0},
        {2, 3, 0}, {3, 1, 0}, {1, 1, 0}, {3, 3, 0}, {2, 1, 0}, {1, 2, 3},
        {1,3,0}, {2,2,0}, {3,2,0}, {2,1,0}, {1,1,0}, {3,3,0}, {3,2,1}, {2,1,3},
        {1,2,0}, {2,3,0}, {3,1,0}, {2,2,0}, {3,3,0}, {1,3,2}
    };
    if (index < 0 || index >= orb_count()) return 0;
    return elements[id][index];
}
