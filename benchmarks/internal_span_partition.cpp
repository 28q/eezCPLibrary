#include "../fast/dp/InternalSpanPartition.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <random>
#include <span>
#include <string_view>
#include <vector>

using Plan = eez::fast::InternalSpanPartition;
using Span = Plan::Span;
using I = std::int64_t;
using W = __int128_t;


// Independent DP. Materialize all segment costs for ending boundary r via
// a descending suffix sum of spans ending at r-1. Older spans remain in inc[l].
// Limit the visited l to the true maximum length, which benefits the baseline.
template<class T> struct Quadratic {
    static constexpr T inf=std::numeric_limits<T>::max();
    const std::vector<I>& fee;
    const std::vector<Span>& spans;
    const int n;
    std::vector<std::vector<int>> ends;
    Quadratic(const std::vector<I>& f, const std::vector<Span>& s)
        : fee(f), spans(s), n(int(f.size())), ends(n) {
        for (int i=0;i<int(spans.size());++i) ends[spans[i].last].push_back(i);
    }
    std::optional<W> solve(int lo,int hi,int groups) const {
        std::vector<T> dp(n+1,inf), next(n+1);
        dp[0]=0;
        for (int t=0;t<std::max(1,groups);++t) {
            std::vector<T> acc(n), column(n);
            std::fill(next.begin(),next.end(),inf);
            if (!groups) next[0]=0;
            for (int r=1;r<=n;++r) {
                T value=0,best=inf;
                const int start=std::max(0,r-hi);
                for (int idx:ends[r-1]) if (spans[idx].first>=start)
                    column[spans[idx].first]+=spans[idx].weight;
                for (int l=r-1;l>=start;--l) {
                    value+=column[l];
                    acc[l]+=value;
                    T past = groups ? dp[l] : next[l];
                    if (r-l>=lo && past!=inf)
                        best=std::min(best,past+T(fee[l])+acc[l]);
                }
                for (int idx:ends[r-1]) if (spans[idx].first>=start)
                    column[spans[idx].first]=0;
                next[r]=best;
            }
            dp.swap(next);
        }
        if (dp[n]==inf) return std::nullopt;
        return dp[n];
    }
};

static W witness_cost(const std::vector<int>& c,const std::vector<I>& fee,
                      const std::vector<Span>& s,int lo,int hi,int groups) {
    const int n=int(fee.size());
    if (c.empty() || c.front()!=0 || c.back()!=n) std::abort();
    if (groups && int(c.size())!=groups+1) std::abort();
    std::vector<int> idx(n);
    W result=0;
    for(int k=1;k<int(c.size());++k) {
        const auto l=c[k-1],r=c[k];
        if(l<0 || r>n || r-l<lo || r-l>hi) std::abort();
        result+=fee[l];
        for(int j=l;j<r;++j) idx[j]=k;
    }
    for(const auto& z:s) if(idx[z.first]==idx[z.last]) result+=z.weight;
    return result;
}

struct Data { std::vector<I> fee; std::vector<Span> spans; };
static Data make(int n,int m,bool sign,bool local) {
    Data d;
    std::mt19937_64 rng(81261);
    for(int i=0;i<n;++i) d.fee.push_back(I(rng()%61)-(sign?30:0));
    for(int i=0;i<m;++i) {
        const int a=rng()%n, b=local ? std::min(n-1,a+1+int(rng()%12)) : int(rng()%n);
        d.spans.push_back({std::min(a,b),std::max(a,b),I(rng()%61)-(sign?30:0)});
    }
    return d;
}

using Clock=std::chrono::steady_clock;
static double micros(Clock::time_point a,Clock::time_point b) {
    return std::chrono::duration<double,std::micro>(b-a).count();
}
static double median(std::vector<double> a) {
    std::sort(a.begin(),a.end());return a[a.size()/2];
}

static void bench(std::string_view kind,int n,int m,int lo,int hi,int groups,bool sign,bool local) {
    const auto d=make(n,m,sign,local);
    const auto& f=d.fee;
    const auto& s=d.spans;
    {
        const Plan plan{std::span<const I>(f),std::span<const Span>(s)};
        auto ans = groups ? plan.exact_groups(groups,lo,hi,true) : plan.any_groups(lo,hi,true);
        auto ref = Quadratic<I>(f,s).solve(lo,hi,groups);
        if (bool(ref)!=bool(ans) || (ans && (*ref!=ans->cost || ans->cost!=witness_cost(ans->cuts,f,s,lo,hi,groups)))) {
            std::cerr << "case " << kind << " disagrees\n"; std::abort();
        }
    }
    std::vector<double> a,b,c,ab,bc;
    I checksum=0;

    for(int trial=0;trial<5;++trial) {
        std::optional<W> x,y;
        auto fast = [&] {
            auto t0=Clock::now();
            const Plan plan{std::span<const I>(f),std::span<const Span>(s)};
            auto t1=Clock::now();
            auto ans=groups?plan.exact_groups(groups,lo,hi,false):plan.any_groups(lo,hi,false);
            auto t2=Clock::now();
            a.push_back(micros(t0,t1));b.push_back(micros(t1,t2));ab.push_back(micros(t0,t2));
            if(ans) x=ans->cost;
        };
        auto slow = [&] {
            auto t0=Clock::now();
            const Quadratic<I> base(f,s);
            auto t1=Clock::now();
            y=base.solve(lo,hi,groups);
            auto t2=Clock::now();
            c.push_back(micros(t1,t2));bc.push_back(micros(t0,t2));
        };
        if(trial&1) { slow();fast(); } else { fast();slow(); }
        if (x!=y) std::abort();
        if (x) checksum+=I(*x);
    }
    std::cout<<kind<<" | n="<<n<<" m="<<m<<" L="<<lo<<" U="<<hi<<" K="<<groups
        <<" | quad total "<<median(bc)<<" us | fast build "<<median(a)<<" us + solve "<<median(b)
        <<" us = median total "<<median(ab)<<" us | end-to-end "<<median(bc)/median(ab)
        <<"x | checksum "<<checksum<<'\n';
}

static void cross_check() {
    std::mt19937_64 rng(0x24e8a55d2);
    for (int trial=0;trial<1800;++trial) {
        const int n=1+rng()%21, m=rng()%200, lo=1+rng()%n, hi=lo+rng()%(n-lo+1);
        const int groups=rng()%(n+2);
        auto weight=[&]()->I {
            if (trial%3) return int(rng()%101)-50;
            const I e=I(rng()%61)-30;
            if (rng()%3==0) return INT64_MIN+int(rng()%200);
            if (rng()%3==0) return INT64_MAX-int(rng()%200);
            return e;
        };
        std::vector<I> fee(n); for (auto& x:fee) x=weight();
        std::vector<Span> spans;
        for (int i=0;i<m;++i) {
            const auto a=int(rng()%n), b=int(rng()%n);
            spans.push_back({std::min(a,b),std::max(a,b),weight()});
        }
        const Plan plan{std::span<const I>(fee),std::span<const Span>(spans)};
        const Quadratic<W> oracle(fee,spans);
        auto x=oracle.solve(lo,hi,0);
        auto y=plan.any_groups(lo,hi);
        if (bool(x)!=bool(y) || (y && (*x!=y->cost ||
                y->cost!=witness_cost(y->cuts,fee,spans,lo,hi,0)))) std::abort();
        x=groups ? oracle.solve(lo,hi,groups) : std::nullopt;
        y=plan.exact_groups(groups,lo,hi);
        if (bool(x)!=bool(y) || (y && (*x!=y->cost ||
                y->cost!=witness_cost(y->cuts,fee,spans,lo,hi,groups)))) std::abort();
    }
    std::cout<<"3600 independent signed and 128-bit endpoint cases matched\n";
}
int main(int argc,char** argv) {
    if (argc>1 && std::string_view(argv[1])=="check") { cross_check(); return 0; }
    std::cout<<std::fixed<<std::setprecision(2);
    bench("tiny/signed",16,32,1,16,0,true,false);
    bench("short segments",4096,8192,1,7,0,true,true);
    bench("medium/positive",1024,2048,1,1024,0,false,false);
    bench("large/signed",6144,12288,1,6144,0,true,false);
    bench("dense/signed",512,131072,1,512,0,true,false);
    bench("exact K",2048,4096,1,2048,8,true,false);
}
