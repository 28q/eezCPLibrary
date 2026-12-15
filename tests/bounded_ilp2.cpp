#include "../fast/optimization/BoundedILP2.hpp"
#include <cassert>
#include <climits>
#include <numeric>
#include <random>

using namespace eez::fast::ilp2;
using I = long long;
using Answer = std::optional<Solution>;

void equal(const Answer& a,const Answer& b) {
    assert(bool(a)==bool(b));
    if (a) assert(a->x==b->x && a->y==b->y && a->value==b->value);
}

// Explicit integer enumeration in lexicographic order, including near LLONG_MIN/MAX.
Answer brute(Box d,const std::vector<Constraint>& h,I p,I q) {
    if (d.xl>d.xr || d.yl>d.yr) return std::nullopt;
    Answer best;
    for (I x=d.xl;;++x) {
        for (I y=d.yl;;++y) {
            bool ok=true;
            for (auto t:h) if (Integer(t.a)*x+Integer(t.b)*y>t.c) { ok=false; break; }
            if (ok) {
                Integer val=Integer(p)*x+Integer(q)*y;
                if (!best || val<best->value) best=Solution{x,y,val};
            }
            if (y==d.yr) break;
        }
        if (x==d.xr) break;
    }
    return best;
}

int main() {
    std::mt19937_64 rng(347823791);
    auto range=[&](I l,I r) { return std::uniform_int_distribution<I>(l,r)(rng); };
    std::vector<I> special={LLONG_MIN,LLONG_MAX,-1,0,1,2,123456789012345678LL,-9876543210123456LL};
    auto val=[&] {return special[rng()%special.size()];};
    for (int rep=0;rep<2600;++rep) {
        int n=range(0,18);
        bool ext=rep%4==1;
        Box box{-11,13,-12,12};
        if (ext) {
            box.xl=rng()%2 ? LLONG_MIN : LLONG_MAX-9;
            box.yl=rng()%2 ? LLONG_MIN : LLONG_MAX-9;
            box.xr=box.xl+9;
            box.yr=box.yl+9;
        }
        if (rep%50==2) box.xr=box.xl;
        if (rep%50==3) box.yr=box.yl;
        if (rep%50==4) box.xr=-20;
        std::vector<Constraint> h;
        for (int i=0;i<n;++i) {
            if (ext) h.push_back({val(),val(),val()});
            else h.push_back({range(-8,8),range(-8,8),range(-15,69)});
        }
        I p=rep%2 ? val() : range(-20,20);
        I q=rep%2 ? val() : range(-20,20);
        equal(minimize(box,h,p,q),brute(box,h,p,q));
    }
    constexpr I M=8000000000000000000LL;
    const Box large{-M,M,-M,M};
    for (int rep=0;rep<900;++rep) {
        // a*x+b*y=0 has exactly the points (k*b,-k*a) for coprime a,b.
        I a=range(1,1000000000), b=range(1,1000000000);
        I g=std::gcd(a,b);
        a/=g; b/=g;
        I p=val(), q=val();
        if (rep%7==0) { p=a; q=b; }
        I k=std::min(M/a,M/b);
        if (Integer(p)*b-Integer(q)*a>=0) k=-k;
        equal(minimize(large,{{a,b,0},{-a,-b,0}},p,q),
              Solution{k*b,-k*a,Integer(p)*b*k-Integer(q)*a*k});
        assert(!minimize(large,{{2*a,2*b,1},{-2*a,-2*b,-1}},p,q));
    }
    for (I p:special) for (I q:special) {
        I x=p<0 ? LLONG_MAX : LLONG_MIN;
        I y=q<0 ? LLONG_MAX : LLONG_MIN;
        equal(minimize({LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX},{},p,q),
              Solution{x,y,Integer(p)*x+Integer(q)*y});
    }
    // The value may exceed signed 128-bit range at an extreme corner.
    equal(minimize({LLONG_MIN,LLONG_MIN,LLONG_MIN,LLONG_MIN},{},LLONG_MIN,LLONG_MIN),
          Solution{LLONG_MIN,LLONG_MIN,Integer(1)<<127});
    // Width strictly between 0 and 1: first feasible x can be far from the first real column.
    // 1 <= 3*y - x <= 2 excludes exactly x divisible by 3.
    equal(minimize({0,M,0,M},{{1,-3,-1},{-1,3,2}},1,0),Solution{1,1,1});
    equal(minimize({0,M,0,M},{{1,-1000000007,-1},{-1,1000000007,2}},1,0),
          Solution{1000000005,1,1000000005});
    assert(!minimize(large,{{0,0,-1}},0,0));
    equal(minimize(large,{{0,0,0}},0,0),Solution{-M,-M,0});
}
