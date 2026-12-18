#include "../daily/geometry/ColoredNearestNeighbors.hpp"
#include <cassert>
#include <random>
using namespace eez::daily;
using C=ColoredNearestNeighbors;
using I=std::int64_t;
using Z=std::size_t;
I sq(IntPoint a,IntPoint b) {
    const auto x=a.x-b.x,y=a.y-b.y;
    return x*x+y*y;
}
void check(const C& index,std::span<const C::Site> p,IntPoint q,I excluded) {
    std::optional<std::pair<I,Z>> best;
    for (Z i=0;i<p.size();++i) if (p[i].color!=excluded) {
        auto score=std::pair{sq(p[i].point,q),i};
        if (!best || score<*best) best=score;
    }
    const auto got=index.nearest_other(q,excluded);
    assert(bool(got)==bool(best));
    if (best) assert(got->squared_distance==best->first && got->id==best->second);
}
int main() {
    std::mt19937 rng(9633);
    for (int t=0;t<4400;++t) {
        std::vector<C::Site> sites(rng()%50);
        auto xy=[&](){return IntPoint{int(rng()%15)-7,int(rng()%15)-7};};
        for (auto& s:sites) s={xy(),int(rng()%6)-3};
        const C index(sites);
        std::optional<std::tuple<I,Z,Z>> best;
        for (Z i=0;i<sites.size();++i) {
            check(index,sites,sites[i].point,sites[i].color);
            check(index,sites,xy(),int(rng()%8)-4);
            for (auto j=i+1;j<sites.size();++j) if (sites[i].color!=sites[j].color) {
                auto key=std::tuple{sq(sites[i].point,sites[j].point),i,j};
                if (!best || key<*best) best=key;
            }
        }
        const auto got=index.closest_pair();
        assert(bool(got)==bool(best));
        if (best) assert((std::tuple{got->squared_distance,got->first,got->second}==*best));
    }
    constexpr I c=1000000000;
    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const C::Site wide[]={{{-c,-c},lo},{{c,c},hi}};
    assert(C(wide).nearest_other(0)->squared_distance==8*c*c);
    const C::Site tied[]={{{0,0},0},{{-1,0},1},{{1,0},2},{{1,0},1},{{0,0},3}};
    const C tie(tied);
    const auto g=tie.closest_pair();
    assert(g && g->first==0 && g->second==4 && g->squared_distance==0);
    assert(tie.nearest_other({0,0},0)->id==4);
    assert(tie.nearest_other({0,1},3)->id==0);
    std::vector<C::Site> big(200000);
    for (int i=0;i<200000;++i) big[i]={{i,0},7};
    const C same(big);
    assert(!same.closest_pair() && !same.nearest_other({0,0},7));
    big.back().color=8;
    const C two(big);
    const auto r=two.closest_pair();
    assert(r && r->first==199998 && r->second==199999 && r->squared_distance==1);
}
