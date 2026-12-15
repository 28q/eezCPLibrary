#include "../daily/data-structure/RegisteredFenwick2D.hpp"

#include <cassert>
#include <climits>
#include <map>
#include <random>

struct Sum {
    long long x=0,y=0; // no compound assignment/conversion from integer needed
    friend Sum operator+(Sum a,Sum b) { return {a.x+b.x,a.y+b.y}; }
    friend Sum operator-(Sum a,Sum b) { return {a.x-b.x,a.y-b.y}; }
    friend bool operator==(Sum,Sum)=default;
};
using BIT=eez::daily::RegisteredFenwick2D<Sum>;

int main() {
    std::mt19937 rng(680168);
    auto coord=[&]() -> long long {
        unsigned x=rng()%37;
        if (x==0) return LLONG_MIN;
        if (x==1) return LLONG_MAX;
        return int(x)-19;
    };
    for (int t=0;t<350;++t) {
        std::vector<BIT::Point> pts;
        std::map<BIT::Point,Sum> ref;
        int n=rng()%100;
        for(int i=0;i<n;++i) {
            BIT::Point p{coord(),coord()};
            pts.push_back(p);
            ref[p]=Sum{};
        }
        BIT b(pts);
        for(int i=0;i<220;++i) {
            BIT::Point p{coord(),coord()};
            if(i%2 && !pts.empty()) p=pts[rng()%pts.size()];
            Sum v{int(rng()%100)-50,int(rng()%200)-100};
            auto it=ref.find(p);
            assert(b.add(p.first,p.second,v)==(it!=ref.end()));
            if(it!=ref.end()) it->second=it->second+v;
            long long l=coord(),r=coord(),d=coord(),u=coord();
            if(i%3 && r<l) std::swap(l,r);
            if(i%3 && u<d) std::swap(d,u);
            Sum rect{},prefix{};
            for(auto [pt,w]:ref) {
                auto [x,y]=pt;
                if(l<=x && x<r && d<=y && y<u) rect=rect+w;
                if(x<r && y<u) prefix=prefix+w;
            }
            assert(b.rectangle(l,r,d,u)==rect);
            assert(b.prefix(r,u)==prefix);
        }
    }

    const std::vector<BIT::Point> extremes{{LLONG_MIN,LLONG_MIN},{LLONG_MAX,0},{0,LLONG_MAX}};
    BIT edge(extremes);
    for(auto [x,y]:extremes) assert(edge.add(x,y,{1,2}));
    assert((edge.prefix(LLONG_MAX,LLONG_MAX)==Sum{1,2}));
    assert(edge.rectangle(0,0,LLONG_MIN,LLONG_MAX)==Sum{});
    const std::vector<BIT::Point> diagonal{{0,0},{1,1}};
    BIT strict(diagonal);
    assert(!strict.add(0,1,{100,0}) && !strict.add(1,0,{100,0}));
    assert(strict.prefix(2,2)==Sum{});
}
