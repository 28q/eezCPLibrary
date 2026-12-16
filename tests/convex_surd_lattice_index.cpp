#include "../daily/geometry/ConvexSurdLatticeIndex.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <cassert>
#include <iostream>
#include <random>

using I=boost::multiprecision::cpp_int;
using Index=eez::daily::ConvexSurdLatticeIndex<I>;
using S=Index::Surd;
using V=Index::Vertex;
static S z(I value) { return {std::move(value),0,1}; }

struct Pair { I a,b; };
static Pair minus(Pair a,Pair b) { return {a.a-b.a,a.b-b.b}; }
static Pair mul(Pair a,Pair b,int d) { return {a.a*b.a+d*a.b*b.b,a.a*b.b+a.b*b.a}; }
static int sign(const Pair& p,int d) {
    if (d==0 || p.b==0) return (p.a>0)-(p.a<0);
    if (p.a>=0 && p.b>=0) return 1;
    if (p.a<=0 && p.b<=0) return -1;
    const I c=p.a*p.a-d*p.b*p.b;
    return ((c>0)-(c<0))*(p.a>0 ? 1 : -1);
}
static bool inside(const std::vector<V>& v,int d,int x,int y) {
    int orientation=0;
    for (std::size_t i=0;i<v.size();++i) {
        const auto& a=v[i];
        const auto& b=v[(i+1)%v.size()];
        assert(a.x.c==b.x.c && a.x.c==a.y.c && a.y.c==b.y.c);
        const Pair dx{b.x.a-a.x.a,b.x.b-a.x.b}, dy{b.y.a-a.y.a,b.y.b-a.y.b};
        const Pair px{x*a.x.c-a.x.a,-a.x.b}, py{y*a.y.c-a.y.a,-a.y.b};
        const int side=sign(minus(mul(dx,py,d),mul(dy,px,d)),d);
        if (!side) continue;
        if (orientation && side!=orientation) return false;
        orientation=side;
    }
    return true;
}

int main() {
    std::mt19937 rng(10842);
    const std::vector<std::pair<int,int>> shapes[]={
        {{0,0},{3,0},{3,3},{0,3}},
        {{0,0},{2,-1},{4,0},{5,2},{2,4},{-1,2}},
        {{0,0},{4,0},{0,4}},
        {{0,0},{1,0},{3,0},{3,1},{3,3},{0,3},{0,2}}
    };
    std::size_t membership=0, ranks=0;
    for (int t=0;t<1300;++t) {
        auto poly=shapes[rng()%4];
        int d=std::vector<int>{0,1,2,3,5,9}[rng()%6];
        int x0=int(rng()%7)-3, y0=int(rng()%7)-3, den=1+rng()%4;
        int a=rng()%5,b=int(rng()%5)-2,c=int(rng()%5)-2,f=1+rng()%3;
        if (a*f-b*c==0) { a=2; b=c=0; }
        int irr=int(rng()%3)-1;
        // Irrational triangular shear x -> x+i sqrt(d) y preserves orientation.
        std::vector<V> v;
        for (auto [x,y]:poly) {
            I xx=a*x+b*y, yy=c*x+f*y;
            v.push_back({{xx+x0,irr*yy,den},{yy+y0,1,den}});
        }
        std::rotate(v.begin(),v.begin()+rng()%v.size(),v.end());
        if (rng()%2) std::reverse(v.begin(),v.end());
        if (rng()%2) v.push_back(v.front());
        if (rng()%2) { auto a0=v.front(); v.insert(v.begin()+1,std::move(a0)); }
        int xmin=int(rng()%15)-12,xmax=xmin+rng()%28;
        Index index(d,v,xmin,xmax);
        std::vector<std::pair<int,int>> expected;
        I sx=0,sy=0;
        for (int x=xmin;x<=xmax;++x) for (int y=-40;y<=40;++y) {
            ++membership;
            if (!inside(v,d,x,y)) continue;
            expected.emplace_back(x,y);
            sx+=x; sy+=y;
        }
        const auto& total=index.totals();
        assert(total.count==expected.size() && total.xsum==sx && total.ysum==sy);
        for (std::size_t i=0;i<expected.size();++i) {
            auto p=index.kth(i);
            assert(p.x==expected[i].first && p.y==expected[i].second);
            assert(index.rank_less(p.x,p.y)==i);
            ++ranks;
        }
        for (int i=0;i<16;++i) {
            const std::pair<int,int> key{int(rng()%38)-19,int(rng()%90)-45};
            assert(index.rank_less(key.first,key.second)==
                   std::lower_bound(expected.begin(),expected.end(),key)-expected.begin());
            ++ranks;
        }
    }

    const I low=INT64_MIN, high=INT64_MAX, width=I(1)<<64, full=I(1)<<128;
    const std::vector<V> rect={ {z(low),z(low)}, {z(high),z(low)}, {z(high),z(high)}, {z(low),z(high)} };
    Index wide(13,rect);
    assert(wide.totals().count==full);
    assert(wide.totals().xsum==-(full/2) && wide.totals().ysum==-(full/2));
    assert(wide.rank_less(INT64_MAX,high)==full-1);
    assert(wide.rank_less(0,0)==(full+width)/2);
    auto p=wide.kth(full-1);
    assert(p.x==INT64_MAX && p.y==high);
    p=wide.kth(width);
    assert(p.x==INT64_MIN+1 && p.y==low);
    p=wide.kth(0);
    assert(p.x==INT64_MIN && p.y==low);
    bool rejected=false;
    try { (void)wide.kth(full); } catch (const std::out_of_range&) {rejected=true;}
    assert(rejected);

    // Pell near-cancellation: (1+sqrt(2))^150 is huge, its conjugate positive tiny.
    Pair pell{1,0};
    for (int i=0;i<150;++i) pell=mul(pell,{1,1},2);
    const S tiny{pell.a,-pell.b,1};
    const std::vector<V> skinny={ {z(low),tiny}, {z(high),tiny},
        {z(high),{tiny.a+1,tiny.b,1}}, {z(low),{tiny.a+1,tiny.b,1}} };
    Index thin(2,skinny);
    assert(thin.totals().count==width && thin.totals().xsum==-(width/2) && thin.totals().ysum==width);
    assert(thin.kth(width-1).x==INT64_MAX && thin.kth(width-1).y==1);

    const std::vector<std::vector<std::pair<int,int>>> invalid = {
        {{0,0},{1,1},{2,2}}, {{0,0},{2,2},{0,2},{2,0}},
        {{0,0},{1,0},{1,1},{0,1},{0,0},{1,0},{1,1},{0,1}},
        {{0,0},{0,1},{2,0},{2,3},{0,3},{0,2}},
        {{0,0},{2,0},{2,2},{1,1},{0,2}},
        {{0,0},{2,0},{2,1},{1,1},{1,2},{0,2}}
    };
    for (const auto& vertices:invalid) {
        std::vector<V> v;
        for (auto [x,y]:vertices) v.push_back({z(x),z(y)});
        bool bad=false;
        try { (void)Index(2,v); } catch (const std::invalid_argument&) {bad=true;}
        assert(bad);
    }
    Index empty(2,rect,0,0);
    assert(empty.totals().count==width);
    Index clipped(2,skinny,0,0);
    assert(clipped.rank_less(-1,2)==0 && clipped.rank_less(1,-9999)==1);
    std::cout<<membership<<" exact halfplane membership checks, "<<ranks<<" ranks\n";
}
