#include "../daily/geometry/OfflineRaySegmentHits.hpp"
#include <cassert>
#include <cstdlib>
#include <random>
using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;
using Z=std::size_t;
std::optional<FirstRaySegmentHit> oracle(IntPoint o,std::span<const RayHitSegment> s,IntPoint d) {
    std::optional<FirstRaySegmentHit> best;
    for (Z j=0;j<s.size();++j) {
        auto [a,b]=s[j];
        I x=a.x-o.x,y=a.y-o.y,u=b.x-a.x,v=b.y-a.y;
        I den=d.x*v-d.y*u,num=x*v-y*u,w=x*d.y-y*d.x;
        if (den<0) {den=-den;num=-num;w=-w;}
        if (den) {
            if (num<0 || w<0 || w>den) continue;
        } else {
            if (w || num) continue;
            // In the oracle choose a coordinate on the ray and intersect scalar intervals.
            const auto step=d.x?d.x:d.y;
            I p=d.x?x:y,q=p+(d.x?u:v);
            if (step<0) {p=-p;q=-q;}
            if (std::max(p,q)<0) continue;
            num=std::max(I(0),std::min(p,q)); den=std::abs(step);
        }
        const auto g=std::gcd(num,den);
        FirstRaySegmentHit r{j,U(num/g),U(den/g)};
        if (!best || r.numerator*best->denominator<best->numerator*r.denominator)
            best=r;
    }
    return best;
}
int main() {
    std::mt19937 rng(8603);
    auto point=[&](){return IntPoint{int(rng()%25)-12,int(rng()%25)-12};};
    for (int t=0;t<7600;++t) {
        auto o=point();
        std::vector<RayHitSegment> s(rng()%25);
        std::vector<IntPoint> rays(rng()%85);
        for (auto& d:rays) {do{d=point();}while(d==IntPoint{});}
        for (auto& e:s) e={point(),point()};
        if (t%4==0 && !s.empty()) s[0]={ {o.x+1,o.y+1},{o.x+5,o.y+5} };
        if (t%5==0 && s.size()>1) s.back()=s.front();
        if (t%7==0 && !rays.empty()) rays[0]={7,7};
        const auto got=offline_ray_segment_hits(o,s,rays);
        for (Z i=0;i<rays.size();++i) {
            const auto expect=oracle(o,s,rays[i]);
            assert(bool(got[i])==bool(expect));
            if (expect) assert(got[i]->segment==expect->segment &&
                got[i]->numerator==expect->numerator && got[i]->denominator==expect->denominator);
        }
    }
    constexpr I b=1000000000;
    const RayHitSegment wide[]={{{b,-b},{b,b}},{{b-1,-b},{b-1,b}}};
    const IntPoint rays[]={{2*b,0},{0,2*b},{-2*b,0}};
    const auto exact=offline_ray_segment_hits({-b,0},wide,rays);
    assert(exact[0] && exact[0]->segment==1 && exact[0]->numerator==2*b-1 && exact[0]->denominator==2*b);
    assert(!exact[1] && !exact[2]);
    std::vector<RayHitSegment> walls;
    for (int i=1;i<=1600;++i) walls.push_back({{i,-i},{i,i}});
    std::vector<IntPoint> queries(110000);
    for (int i=0;i<110000;++i) queries[i]={i+1,-i};
    const auto result=offline_ray_segment_hits({0,0},walls,queries);
    for (Z i=0;i<result.size();++i)
        assert(result[i] && result[i]->segment==0 && result[i]->numerator==1 && result[i]->denominator==i+1);
}
