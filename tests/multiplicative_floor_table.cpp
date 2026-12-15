#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>
#include "../daily/math/MultiplicativeFloorTable.hpp"

using T=eez::daily::MultiplicativeFloorTable<int>;
using U=std::uint64_t;

struct Mod8 {
    U x;
    Mod8(U y):x(y&7) {}
    friend Mod8 operator+(Mod8 a,Mod8 b) { return a.x+b.x; }
    friend Mod8 operator-(Mod8 a,Mod8 b) { return a.x+8-b.x; }
    friend Mod8 operator*(Mod8 a,Mod8 b) { return a.x*b.x; }
};

int main() {
    int checked=0;
    std::mt19937 rng(9432);
    for (int turn=0;turn<1200;++turn) {
        const U n=turn<500 ? turn : rng()%10000;
        const U a=rng()%80,b=rng()%60,c=rng()%30;
        const auto power=[&](U p,U e,U pw) -> Mod8 {
            U t=1;
            for (U i=0;i<e;++i) t*=p;
            assert(t==pw);
            return (p%2)*a+b*e+c*pw*e;
        };
        std::vector<Mod8> primer(n+1,0), answer(n+1,0);
        std::vector<bool> comp(n+1);
        for (U p=2;p<=n;++p)
            if (!comp[p] && p<=n/p)
                for (U i=p*p;i<=n;i+=p) comp[i]=true;
        for (U x=1;x<=n;++x) {
            primer[x]=primer[x-1];
            if (x>=2 && !comp[x]) primer[x]=primer[x]+power(x,1,x);
            U y=x;
            Mod8 r=1;
            for (U p=2;p<=y/p;++p) if (y%p==0) {
                U e=0,w=1;
                do { y/=p; ++e; w*=p; } while (y%p==0);
                r=r*power(p,e,w);
            }
            if (y>1) r=r*power(y,1,y);
            answer[x]=answer[x-1]+r;
        }
        const eez::daily::MultiplicativeFloorTable<Mod8> table(
            n,0,1,power,[&](U v){return primer[v];});
        assert(table.at(0).x==0);
        std::size_t i=0;
        for (U d=1;d<=n;) {
            const U v=n/d;
            assert(table.quotient_at(i++)==v && table.at(v).x==answer[v].x);
            ++checked;
            d=n/v+1;
        }
        assert(i==table.size());
        try { (void)table.quotient_at(i); assert(false); }
        catch (const std::out_of_range&) {}
    }
    const auto f=[](U,U,U){return 1;};
    const auto g=[](U){return 0;};
    try { (void)T(std::numeric_limits<U>::max(),0,1,f,g,10); assert(false); }
    catch (const std::length_error&) {}
    try { (void)T(10,0,1,f,g).at(4); assert(false); }
    catch (const std::out_of_range&) {}
    try { (void)T(10,0,1,f,g).at(11); assert(false); }
    catch (const std::out_of_range&) {}
    std::cout<<checked<<" quotient sums\n";
}
