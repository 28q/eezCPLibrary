#include "../daily/geometry/PolarSectorIndex.hpp"
#include <cassert>
#include <cmath>
#include <numbers>
#include <random>
using namespace eez::daily;
using P=PolarSectorIndex;
using U=P::U;
using Z=std::size_t;

bool oracle(P::Sector s,IntPoint d) {
    if (s.full_circle || d==IntPoint{}) return true;
    constexpr auto tau=2*std::numbers::pi_v<long double>;
    auto angle=[](IntPoint a){return std::atan2(static_cast<long double>(a.y),static_cast<long double>(a.x));};
    auto ccw=[&](IntPoint a,IntPoint b) {
        auto x=std::fmod(angle(b)-angle(a)+tau,tau);
        return x>tau-1e-12L?0:x;
    };
    return ccw(s.first,d)<=ccw(s.first,s.last)+1e-12L;
}
int main() {
    std::mt19937 rng(85100);
    auto p=[&](){return IntPoint{int(rng()%27)-13,int(rng()%27)-13};};
    for (int t=0;t<3450;++t) {
        auto o=p();
        std::vector<IntPoint> points(rng()%44);
        for (auto& d:points) d=rng()%7?p():o;
        const P index(o,points);
        for (int i=0;i<35;++i) {
            auto a=p(),b=(i%9?p():a);
            if (a==IntPoint{}) a={1,0};
            if (b==IntPoint{}) b={0,1};
            P::Sector s{a,b,i%11==0};
            U l=rng()%500,r=l+rng()%700;
            std::vector<U> distances;
            Z count=0;
            for (auto d:points) {
                d={d.x-o.x,d.y-o.y};
                if (oracle(s,d)) {
                    const auto square=U(d.x*d.x+d.y*d.y);
                    distances.push_back(square);
                    count+=(l<=square && square<r);
                }
            }
            std::sort(distances.begin(),distances.end());
            assert(index.count(s,l,r)==count);
            assert(!index.kth_squared_distance(s,distances.size()));
            if (!distances.empty()) {
                auto j=rng()%distances.size();
                assert(index.kth_squared_distance(s,j)==distances[j]);
            }
        }
    }
    constexpr std::int64_t c=1000000000;
    const IntPoint corners[]={{-c,-c},{-c,c},{c,-c},{c,c},{c,c}};
    const P extreme({-c,-c},corners);
    const P::Sector diagonal{{2*c,2*c},{1,1}};
    assert(extreme.count(diagonal,0,std::numeric_limits<U>::max())==3);
    assert(extreme.kth_squared_distance(diagonal,2)==8*U(c)*c);
    assert(extreme.count(diagonal,1,8*U(c)*c)==0);
    const P::Sector wrap{{0,1},{0,-1}};
    assert(extreme.count(wrap,0,std::numeric_limits<U>::max())==2);
    std::vector<IntPoint> big(120000);
    for (int i=0;i<120000;++i) big[i]={i-60000,0};
    const P axis({0,0},big);
    const P::Sector ray{{1,0},{2,0}};
    assert(axis.count(ray,0,std::numeric_limits<U>::max())==60000);
    assert(axis.kth_squared_distance(ray,59999)==59999ULL*59999);
}
