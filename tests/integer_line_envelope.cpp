#include "../fast/geometry/DynamicConvexHull.hpp"
#include "../fast/geometry/IndexedDynamicHull.hpp"
#include "../fast/geometry/IntegerLineEnvelope.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>

using namespace eez::fast;
using I = std::int64_t;
using W = __int128_t;
using Run = IntegerLineRun;
using Line = Run::Line;
using List = std::vector<Line>;
constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();
constexpr auto imin = std::numeric_limits<std::int32_t>::min(), imax = std::numeric_limits<std::int32_t>::max();
int audits = 0;

template<class H>
struct Counted {
    const H& h;
    mutable int n = 0;
    auto minimum(I x, int y) const { ++n; return h.minimum(x,y); }
    auto maximum(I x, int y) const { ++n; return h.maximum(x,y); }
};

Line best(const List& s, I x, bool mx) {
    auto v = [&](Line p) { return W(p.first)*x + p.second; };
    return *std::min_element(s.begin(),s.end(),[&](Line p,Line q){
        if (v(p) == v(q)) return p < q;
        return mx ? v(p)>v(q) : v(p)<v(q);
    });
}
void append(std::vector<Run>& v,I l,I r,Line p) {
    if (!v.empty() && v.back().line == p) v.back().last = r;
    else v.push_back({l,r,p});
}
// Independent oracle: enumerate all x in short domains. In full-width domains,
// sample exact neighbors of every pairwise crossing, plus all gaps in between.
std::vector<Run> oracle(const List& s,I l,I r,bool mx) {
    std::vector<Run> out;
    if (s.empty() || r<l) return out;
    if (W(r)-l<=60) {
        for (W x=l;x<=r;++x) append(out,I(x),I(x),best(s,I(x),mx));
        return out;
    }
    std::vector<W> cuts{l,W(r)+1};
    for (auto a:s) for (auto b:s) if (a.first>b.first) {
        const W center=(W(b.second)-a.second)/(W(a.first)-b.first);
        for (int k=-2;k<=2;++k)
            if (W t=center+k;l<t && t<=r) cuts.push_back(t);
    }
    std::sort(cuts.begin(),cuts.end());
    cuts.erase(std::unique(cuts.begin(),cuts.end()),cuts.end());
    for (std::size_t i=1;i<cuts.size();++i) {
        I left=I(cuts[i-1]),right=I(cuts[i]-1);
        auto p=best(s,left,mx);
        assert(p==best(s,right,mx));
        append(out,left,right,p);
    }
    return out;
}
template<class H>
void check(const H& h,const List& s,I l,I r) {
    for (bool mx:{false,true}) {
        Counted<H> c{h};
        auto actual=mx ? maximum_line_runs(c,l,r):minimum_line_runs(c,l,r);
        assert(actual==oracle(s,l,r,mx));
        assert(c.n<=int(4*actual.size())+1);
        if (l>r) assert(c.n==0);
        for (auto run:actual)
            for (I x:{run.first,run.last})
                assert(run.value_at(x)==W(run.line.first)*x+run.line.second);
        ++audits;
    }
}
template<class H>
void edits(unsigned seed) {
    H h;
    List s;
    int live=0;
    std::mt19937 gen(seed);
    for(int trial=0;trial<900;++trial) {
        if(s.empty() || (s.size()<40 && gen()%2)) {
            Line p{int(gen()%21)-10,int(gen()%81)-40};
            if (!s.empty() && gen()%4==0) p=s[gen()%s.size()];
            h.insert(p); s.push_back(p); ++live;
        } else {
            auto at=s.begin()+gen()%s.size();
            assert(h.erase(*at)); s.erase(at); --live;
        }
        assert(h.size()==live);
        check(h,s,-17,19);
        if(trial%53==0) check(h,s,lo,hi);
    }
}
int main() {
    for(unsigned mask=0;mask<512;++mask) {
        DynamicConvexHull h;
        List s;
        for(int i=0;i<9;++i) if(mask&(1U<<i)) {
            s.emplace_back(i/3-1,i%3-1);
            h.insert(s.back());
        }
        for(I l=-2;l<=2;++l) for(I r=-2;r<=2;++r) check(h,s,l,r);
    }
    DynamicConvexHull h;
    List s{{imin,imax},{imax,imin},{0,imax},{0,imin},{1,imax},{1,imin},{-1,imax},{-1,imin}};
    for (Line p:s) h.insert(p);
    for(auto l:{lo,lo+1,-(I(1)<<32),I(-1),I(0),I(1),(I(1)<<32),hi-1,hi})
        for(auto r:{lo,lo+1,-(I(1)<<32),I(-1),I(0),I(1),(I(1)<<32),hi-1,hi})
            check(h,s,l,r);
    edits<DynamicConvexHull>(46);
    edits<IndexedDynamicHull>(47);
    // All 1,000 lines occupy real intervals, but only two ever win on integers.
    DynamicConvexHull thin;
    for(int i=0;i<1000;++i) thin.insert({2000*i,-i*i});
    Counted c{thin};
    auto v=maximum_line_runs(c,lo,hi);
    assert((v==std::vector<Run>{{lo,0,{0,0}},{1,hi,{1998000,-998001}}}));
    assert(c.n==4);
    std::cout<<audits<<" min/max envelope comparisons; 1,000 real pieces -> "<<v.size()
             <<" integer runs in "<<c.n<<" support calls\n";
}
