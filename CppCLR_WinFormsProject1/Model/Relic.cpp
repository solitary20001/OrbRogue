#include "Relic.h"

int Relic::tier() const
{
    if (id==13 || id==14) return 0;
    if (id==15 || id==16) return 1;
    if (id>=9) return 2;
    if (id==1 || id==3 || id==6 || id==7) return 1;
    return 0;
}
