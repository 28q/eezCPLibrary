#include "../daily/geometry/ConvexAreaChord.hpp"
#include "../daily/geometry/ConvexHull.hpp"
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
using P = std::vector<IntPoint>;
using U = std::uint64_t;

static U arc_area(const P& p, std::size_t begin,std::size_t end) {
    std::int64_t s=0;
    for (auto i=begin;i!=end;) {
        const auto j=(i+1)%p.size();
        s+=p[i].x*p[j].y-p[i].y*p[j].x;
        i=j;
    }
    s+=p[end].x*p[begin].y-p[end].y*p[begin].x;
    return s<0 ? -s : s;
}

static void verify(const P& p,std::uint32_t a,std::uint32_t b) {
    const auto got=closest_convex_area_chord(p,a,b);
    if (p.size()<4) { assert(!got); return; }
    const U total=arc_area(p,0,p.size()-1);
    U best=std::numeric_limits<U>::max();
    for (std::size_t i=0;i<p.size();++i) {
        for (std::size_t d=2;d+1<p.size();++d) {
            const U part=arc_area(p,i,(i+d)%p.size());
            if (!part || part==total) continue;
            const U x=part*b,y=total*a;
            best=std::min(best,x<y ? y-x : x-y);
        }
    }
    if (best==std::numeric_limits<U>::max()) { assert(!got); return; }
    assert(got && got->polygon_area_twice==total && got->error_denominator==b);
    assert(got->first<p.size() && got->last<p.size());
    assert(got->last!=got->first && (got->last+1)%p.size()!=got->first &&
        (got->first+1)%p.size()!=got->last);
    assert(got->area_twice==arc_area(p,got->first,got->last));
    assert(0<got->area_twice && got->area_twice<total);
    assert(got->error_numerator<b && best==got->error_whole*b+got->error_numerator);
}

int main() {
    const P samples[]{
        { {3,0}, {2,3}, {-1,3}, {-3,1}, {-1,-1} },
        { {400000000,400000000}, {-400000000,400000000}, {-400000000,-400000000}, {400000000,-400000000} },
        { {-816,222}, {-801,-757}, {-165,-411}, {733,131}, {835,711}, {-374,979} }
    };
    const U expected[]{1,1280000000000000000ULL,157889};
    for (int i=0;i<3;++i) {
        const auto a=closest_convex_area_chord(samples[i],1,4);
        assert(a && 4*a->error_whole+a->error_numerator==expected[i]);
        verify(samples[i],1,4);
    }
    const P square{ {-1000000000,-1000000000}, {1000000000,-1000000000},
                    {1000000000,1000000000}, {-1000000000,1000000000} };
    constexpr auto q=std::numeric_limits<std::uint32_t>::max();
    const auto full=closest_convex_area_chord(square,1,q);
    assert(full && full->area_twice==4000000000000000000ULL &&
           full->polygon_area_twice==8000000000000000000ULL);
    assert(full->error_whole==3999999998137354850ULL && full->error_numerator==1440369250U);
    const auto above=closest_convex_area_chord(square,q-1,q);
    assert(above && above->error_whole==full->error_whole && above->error_numerator==full->error_numerator);
    verify({ {0,0}, {1,0}, {2,0}, {3,0} },1,3);

    std::mt19937 rng(56250);
    for (int t=0;t<12100;++t) {
        P p(rng()%55);
        for (auto& v:p) v={int(rng()%17)-8,int(rng()%17)-8};
        p=convex_hull(p,t%2==0);
        if (!p.empty()) std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        if (t%3==0) std::reverse(p.begin(),p.end());
        const auto d=1U+rng()%1000;
        verify(p,rng()%(d+1),d);
        if (t%7==0) { verify(p,0,1); verify(p,1,1); }
    }
    bool caught=false;
    try { (void) closest_convex_area_chord({},1,0); } catch (const std::invalid_argument&) { caught=true; }
    assert(caught);
    caught=false;
    try { (void) closest_convex_area_chord(P{ {0,1000000001} },1,2); }
    catch (const std::invalid_argument&) { caught=true; }
    assert(caught);

    P weak_square;
    for (std::int64_t i=0;i<40000;++i) weak_square.push_back({i,0});
    for (std::int64_t i=0;i<40000;++i) weak_square.push_back({40000,i});
    for (std::int64_t i=40000;i>0;--i) weak_square.push_back({i,40000});
    for (std::int64_t i=40000;i>0;--i) weak_square.push_back({0,i});
    const auto stress=closest_convex_area_chord(weak_square,1,2);
    assert(stress && stress->error_whole==0 && stress->error_numerator==0);
}
