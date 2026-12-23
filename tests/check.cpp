#include "../CppCLR_WinFormsProject1/GameSession.h"
#include <cassert>
#include <cstdio>
#include <algorithm>
#ifdef NDEBUG
#error Keep assertions enabled when running checks.
#endif

int main() {
    // Compare each slot with the appropriate suffix of the input history.
    for (int code=0; code<6561; ++code) {
        int v=code, history[8];
        OrbSystem q;
        for (int i=0; i<8; ++i) {
            history[i]=1+v%3;
            v/=3;
            assert(q.push(history[i])==(i<3 ? 0 : history[i-3]));
            assert(q.size()==std::min(3,i+1));
            for (int j=0; j<q.size(); ++j)
                assert(q.at(j)==history[i+1-q.size()+j]);
        }
    }
    std::puts("Queue: 6561 sequences, 52488 pushes passed");
    OrbSystem e;
    e.push(1); e.push(2); e.push(3);
    assert(e.expand() && e.size()==4 && e.at(3)==1 && !e.expand());
    assert(e.push(0)==0 && e.push(4)==0 && e.size()==4);
    assert(e.push(2)==1 && e.at(0)==2 && e.at(1)==3 && e.at(2)==1 && e.at(3)==2);
    std::puts("Expansion and invalid input passed");
    GameSession g;
    g.difficulty_menu(123);
    for(int a=0;a<=5;++a) for(int b=0;b<=5;++b) for(int c=0;c<=5;++c) {
        g.lightningStacks=a; g.frostStacks=b; g.darkStacks=c;
        assert(g.frost_lightning_level()==std::min(a,b));
        assert(g.lightning_dark_level()==std::min(a,c));
        assert(g.frost_dark_level()==std::min(b,c));
    }
    std::puts("Fusion: 216 triples, 648 comparisons passed");
    int two=0,three=0;
    for(int i=1;i<=Card::Count;++i) {
        Card c(i); int n=c.orb_count();
        two+=n==2; three+=n==3;
        for(int j=0;j<n;++j) assert(c.orb_at(j)>=1 && c.orb_at(j)<=3);
        assert(!c.orb_at(-1) && !c.orb_at(n));
    }
    assert(two==20 && three==4);
    std::puts("Cards: 20 pairs and 4 triples passed");
    Player p;
    p.pos.X=100; p.pos.Y=100;
    assert(!p.move_toward(400,500,100,0.1f));
    assert(p.pos.X==106 && p.pos.Y==108);
    assert(p.move_toward(400,500,100,5));
    assert(p.pos.X==400 && p.pos.Y==500);
    std::puts("Movement: direction and arrival passed");
}
