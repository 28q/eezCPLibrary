#include "../fast/optimization/WeightedIntervalOverlap.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace eez::fast::weighted_overlap;

static void compare(const std::vector<WeightedInterval>& a,const std::vector<Interval>& q) {
    const auto ans=maximum(a,q);
    assert(ans.size()==q.size());
    for(std::size_t j=0;j<q.size();++j) {
        Result want{0,no_record,{0,0}};
        for(std::size_t i=0;i<a.size();++i) {
            const Coord l=std::max(a[i].l,q[j].l), r=std::min(a[i].r,q[j].r);
            if(r<=l) continue;
            const Wide score=(Wide(r)-l)*a[i].weight;
            if(score>want.score) want={score,i,{l,r}};
        }
        assert(ans[j].score==want.score && ans[j].record==want.record &&
               ans[j].overlap.l==want.overlap.l && ans[j].overlap.r==want.overlap.r);
    }
}
static void compare_histogram(const std::vector<Coord>& a,const std::vector<Interval>& q) {
    const auto ans=histogram(a,q);
    assert(ans.size()==q.size());
    for(std::size_t j=0;j<q.size();++j) {
        Wide want=0;
        for(Coord l=q[j].l;l<q[j].r;++l) {
            Coord h=LLONG_MAX;
            for(Coord r=l;r<q[j].r;++r) {
                h=std::min(h,a[r]);
                want=std::max(want,Wide(h)*(r+1-l));
            }
        }
        const auto& v=ans[j];
        assert(v.score==want);
        if(!v.score) { assert(v.record==no_record); continue; }
        const auto [l,r]=v.overlap;
        assert(l>=q[j].l && l<r && r<=q[j].r && l<=Coord(v.record) && Coord(v.record)<r);
        assert(*std::min_element(a.begin()+l,a.begin()+r)==a[v.record] && Wide(r-l)*a[v.record]==want);
    }
}
int main() {
    compare({{LLONG_MIN,LLONG_MAX,LLONG_MAX},{0,0,9},{0,1,3}},
            {{LLONG_MIN,LLONG_MAX},{-1,1},{LLONG_MAX,LLONG_MAX},{0,0}});
    compare({{0,6,2},{2,7,2},{2,7,2},{-5,6,2}},{{1,3},{3,6},{6,7},{7,9}});
    compare({},{{3,7}});
    compare_histogram({},{{0,0}});
    compare_histogram({1,1,3,1,1},{{0,5},{2,3}});
    compare_histogram({LLONG_MAX,LLONG_MAX,LLONG_MAX},{{0,3},{1,2}});
    std::mt19937_64 rnd(719370);
    for(int t=0;t<120;++t) {
        std::vector<WeightedInterval> a;
        std::vector<Interval> q;
        auto endpoint=[&]() -> Coord {
            if(t%3==0) {
                switch(rnd()%5) {
                    case 0: return LLONG_MIN+Coord(rnd()%17);
                    case 1: return LLONG_MAX-Coord(rnd()%17);
                }
            }
            return Coord(rnd()%151)-75;
        };
        const int n=t<100?int(rnd()%21):630;
        const int m=t<100?int(rnd()%21):1070;
        for(int j=0;j<n;++j) {
            auto l=endpoint(),r=endpoint();
            if(l>r) std::swap(l,r);
            a.push_back({l,r,t%2?Coord(rnd()%19):LLONG_MAX-Coord(rnd()%17)});
        }
        for(int j=0;j<m;++j) {
            auto l=endpoint(),r=endpoint();
            if(l>r) std::swap(l,r);
            q.push_back({l,r});
        }
        compare(a,q);
    }
    for(int t=0;t<55;++t) {
        const int n=t<50?int(rnd()%40+1):640;
        std::vector<Coord> a(n);
        std::vector<Interval> q;
        for(auto& h:a) h=rnd()%120;
        if(t<50) for(int l=0;l<=n;++l)
            for(int r=l;r<=n;++r) q.push_back({l,r});
        else for(int j=0;j<1550;++j) {
            const int l=rnd()%n,r=std::min(n,l+int(rnd()%60));
            q.push_back({l,r});
        }
        compare_histogram(a,q);
    }
    // Heavy offline path; a globally earliest equal bar is outside these clips.
    std::vector<Coord> uniform(1024,7);
    std::vector<Interval> broad;
    for(int i=0;i<2300;++i) broad.push_back({i%127+1,900-i%101});
    auto equal=histogram(uniform,broad);
    for(std::size_t i=0;i<broad.size();++i) {
        assert(equal[i].record==Id(broad[i].l));
        assert(equal[i].overlap.l==broad[i].l && equal[i].overlap.r==broad[i].r);
        assert(equal[i].score==Wide(7)*(broad[i].r-broad[i].l));
    }
    for(int i=0;i<4;++i) {
        bool caught=false;
        try {
            if(i==0) {
                const std::vector<WeightedInterval> a={{3,1,2}};
                maximum(a,{});
            }
            if(i==1) {
                const std::vector<WeightedInterval> a={{1,2,-2}};
                maximum(a,{});
            }
            if(i==2) {
                const std::vector<Interval> q={{3,2}};
                maximum({},q);
            }
            if(i==3) {
                const std::vector<Interval> q={{0,1}};
                histogram({},q);
            }
        } catch(const std::logic_error&) { caught=true; }
        assert(caught);
    }
}
