#include "../fast/optimization/WeightedIntervalOverlap.hpp"
#include <chrono>
#include <concepts>
#include <cstdlib>
#include <iostream>
#include <random>

using namespace eez::fast::weighted_overlap;
using Clock=std::chrono::steady_clock;
static double ms(Clock::time_point t) {
    return std::chrono::duration<double,std::milli>(Clock::now()-t).count();
}
static std::vector<Wide> direct(std::span<const WeightedInterval> a,std::span<const Interval> q) {
    std::vector<Wide> best(q.size());
    for(Id i=0;i<q.size();++i) for(const auto& r:a) {
        const auto l=std::max(r.l,q[i].l), h=std::min(r.r,q[i].r);
        if(l<h) best[i]=std::max(best[i],(Wide(h)-l)*r.weight);
    }
    return best;
}
static std::vector<Wide> range_stack(std::span<const Coord> a,std::span<const Interval> q) {
    std::vector<Wide> out(q.size());
    std::vector<Coord> stack;
    for(Id j=0;j<q.size();++j) {
        stack.clear();
        const auto [l,r]=q[j];
        for(Coord i=l;i<=r;++i) {
            while(!stack.empty() && (i==r || a[stack.back()]>a[i])) {
                const auto h=a[stack.back()];stack.pop_back();
                const Coord lo=stack.empty()?l:stack.back()+1;
                out[j]=std::max(out[j],Wide(i-lo)*h);
            }
            if(i<r) stack.push_back(i);
        }
    }
    return out;
}
static double median(std::vector<double> a) {
    std::sort(a.begin(),a.end()); return a[a.size()/2];
}
static void measure(std::string_view name,const std::invocable auto& fast,const std::invocable auto& slow) {
    std::vector<double> v,w;
    std::uint64_t check=0;
    for(int t=0;t<5;++t) {
        std::vector<Result> a;
        std::vector<Wide> b;
        auto x=[&]{auto s=Clock::now();a=fast();v.push_back(ms(s));};
        auto y=[&]{auto s=Clock::now();b=slow();w.push_back(ms(s));};
        if(t&1) { x();y(); } else { y();x(); }
        if(a.size()!=b.size()) std::abort();
        for(Id i=0;i<a.size();++i) {
            if(a[i].score!=b[i]) std::abort();
            check+=std::uint64_t(b[i]);
        }
    }
    std::cout<<name<<": "<<median(w)<<" -> "<<median(v)<<" ms, "
             <<median(w)/median(v)<<"x, checksum "<<check<<'\n';
}
int main() {
    std::mt19937_64 g(1337199);
    auto fixture=[&](int n,int m) {
        constexpr Coord width=130000;
        std::vector<WeightedInterval> a(n);
        std::vector<Interval> q(m);
        for(auto& v:a) {
            const Coord l=g()%width, r=g()%width;
            v={std::min(l,r),std::max(l,r),Coord(g()%100000)};
        }
        for(auto& v:q) {
            const Coord l=g()%width, r=g()%width;
            v={std::min(l,r),std::max(l,r)};
        }
        return std::pair{a,q};
    };
    {
        auto [a,q]=fixture(128,4);
        measure("weighted N=128 Q=4",[&]{return maximum(a,q);},[&]{return direct(a,q);});
    }
    {
        auto [a,q]=fixture(8192,10000);
        measure("weighted N=8192 Q=10000",[&]{return maximum(a,q);},[&]{return direct(a,q);});
    }
    for(const int narrow:{1,0}) {
        const int n=20000,m=4500;
        std::vector<Coord> a(n);
        std::vector<Interval> q(m);
        for(auto& h:a) h=g()%100000;
        for(auto& v:q) {
            const Coord l=g()%n, r=narrow ? std::min(Coord(n),l+Coord(g()%64)) : Coord(g()%n);
            v={std::min(l,r),std::max(l,r)};
        }
        measure(narrow?"histogram narrow N=20000 Q=4500":"histogram broad N=20000 Q=4500",
                [&]{return histogram(a,q);},[&]{return range_stack(a,q);});
    }
}
