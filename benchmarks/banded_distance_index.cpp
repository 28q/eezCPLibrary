#include "../fast/graph/BandedDistanceIndex.hpp"
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <numeric>
#include <queue>
#include <random>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

using F=eez::fast::BandedDistanceIndex;
using Arc=F::Arc;
using Q=std::pair<int,int>;
using Cost=std::int64_t;
using Clock=std::chrono::steady_clock;
using Ans=std::vector<std::optional<Cost>>;

// Baseline: CSR plus a single Dijkstra per pair (early exit on target), or
// reuse a search for all targets of the same source (stop at last target).
class Baseline {
    using Item=std::pair<Cost,int>;
    using P=std::pair<int,int>;
    static constexpr Cost inf=std::numeric_limits<Cost>::max();
    int n_;
    int epoch_=0;
    std::vector<int> head_,mark_;
    std::vector<std::pair<int,Cost>> to_;
    std::vector<Cost> dist_;
    std::vector<Item> heap_;
    void start(int source) {
        ++epoch_; heap_.clear();
        dist_[source]=0;mark_[source]=epoch_;heap_.emplace_back(0,source);
    }
    template<class Visit> void walk(Visit visit) {
        while(!heap_.empty()) {
            std::pop_heap(heap_.begin(),heap_.end(),std::greater<Item>());
            auto [cost,u]=heap_.back();heap_.pop_back();
            if(dist_[u]!=cost || mark_[u]!=epoch_) continue;
            if(visit(u,cost)) return;
            for(int i=head_[u];i<head_[u+1];++i) {
                const auto [v,w]=to_[i];
                const Cost next=cost+w; // synthetic weights are deliberately small
                if(mark_[v]==epoch_ && dist_[v]<=next) continue;
                dist_[v]=next;mark_[v]=epoch_;
                heap_.emplace_back(next,v);
                std::push_heap(heap_.begin(),heap_.end(),std::greater<Item>());
            }
        }
    }
public:
    Baseline(int n,std::span<const Arc> arcs):n_(n),head_(n+1),mark_(n),to_(arcs.size()),dist_(n,inf) {
        for(auto a:arcs) ++head_[a.from+1];
        std::partial_sum(head_.begin(),head_.end(),head_.begin());
        auto pos=head_;
        for(auto a:arcs) to_[pos[a.from]++]={a.to,a.weight};
    }
    Ans many(std::span<const Q> queries,bool grouped) {
        const int q=int(queries.size());
        Ans answer(q);
        if(!grouped) {
            for(int j=0;j<q;++j) {
                start(queries[j].first);
                walk([&](int u,Cost c) { if(u!=queries[j].second) return false; answer[j]=c;return true;});
            }
            return answer;
        }
        std::vector<std::vector<P>> source(n_);
        for(int j=0;j<q;++j) source[queries[j].first].emplace_back(queries[j].second,j);
        std::vector<int> first(n_,-1),next(q,-1);
        for(int s=0;s<n_;++s) if(!source[s].empty()) {
            int rem=int(source[s].size());
            for(auto [t,i]:source[s]) { next[i]=first[t];first[t]=i; }
            start(s);
            walk([&](int u,Cost d) {
                for(int i=first[u];i!=-1;i=next[i]) { answer[i]=d;--rem; }
                return rem==0;
            });
            for(auto [t,i]:source[s]) first[t]=-1;
        }
        return answer;
    }
};

struct Data { int n,b; std::vector<Arc> arcs; std::vector<Q> q; };
static Data fixture(int n,int b,int q,bool few_sources,bool local) {
    std::mt19937 g(61138);
    Data d{n,b,{},{}};
    for(int i=0;i<n-1;++i) {
        d.arcs.push_back({i,i+1,1+Cost(g()%30)});
        d.arcs.push_back({i+1,i,1+Cost(g()%30)});
    }
    for(int i=0;i<n;++i) for(int j=0;j<3;++j) {
        const int x=i+(1+int(g()%b))*(g()%2 ? 1 : -1);
        if(x>=0&&x<n) d.arcs.push_back({i,x,Cost(g()%40)});
    }
    std::shuffle(d.arcs.begin(),d.arcs.end(),g);
    const int sources[4]{0,n/3,n/2,n-1};
    for(int i=0;i<q;++i) {
        const int s=few_sources?sources[i%4]:int(g()%n);
        const int t=local ? std::clamp(s+int(g()%41)-20,0,n-1) : int(g()%n);
        d.q.emplace_back(s,t);
    }
    return d;
}
static double ms(Clock::time_point a,Clock::time_point b) {
    return std::chrono::duration<double,std::milli>(b-a).count();
}
static double median(std::vector<double> v) { std::sort(v.begin(),v.end());return v[v.size()/2]; }
static void bench(std::string_view kind,int n,int b,int q,bool few,bool local) {
    const auto d=fixture(n,b,q,few,local);
    std::vector<double> x,y,z,fbuild,fquery;
    std::uint64_t check=0;
    std::size_t bytes=0;
    for(int i=0;i<5;++i) {
        Ans a,c,e;
        auto fast=[&]{
            const auto t0=Clock::now();
            const F ref(d.n,d.arcs,d.b);
            const auto t1=Clock::now();
            a.reserve(d.q.size());
            for(auto [u,v]:d.q) a.push_back(ref.distance(u,v));
            const auto t2=Clock::now();
            x.push_back(ms(t0,t2));fbuild.push_back(ms(t0,t1));fquery.push_back(ms(t1,t2));
            bytes=ref.table_bytes();
        };
        auto compare=[&](bool grouped,Ans& ans,std::vector<double>& times) {
            auto t0=Clock::now();
            Baseline base(d.n,d.arcs);
            ans=base.many(d.q,grouped);
            times.push_back(ms(t0,Clock::now()));
        };
        if(i&1) { fast();compare(true,e,z);compare(false,c,y); }
        else { compare(false,c,y);compare(true,e,z);fast(); }
        if(a!=c || a!=e) std::abort();
        for(auto v:a) check=check*1099511628211ULL+std::uint64_t(v.value_or(-1));
    }
    std::cout<<kind<<" n="<<n<<" b="<<b<<" q="<<q<<" m="<<d.arcs.size()
        <<" | early "<<median(y)<<" grouped "<<median(z)<<" indexed "<<median(x)
        <<" (build "<<median(fbuild)<<", query "<<median(fquery)<<") ms"
        <<" | "<<median(y)/median(x)<<"x early; "<<median(z)/median(x)<<"x grouped"
        <<" | table "<<bytes<<" bytes, check "<<check<<'\n';
}
static void wide_cross_check() {
    using W=__uint128_t;
    const W inf=W{1}<<120;
    std::mt19937_64 g(1966143303);
    int checked=0;
    for(int t=0;t<220;++t) {
        const int n=1+g()%22, b=std::min(n-1,int(g()%7));
        std::vector<Arc> arcs;
        std::vector<std::vector<W>> d(n,std::vector<W>(n,inf));
        for(int u=0;u<n;++u) {
            d[u][u]=0;
            for(int v=std::max(0,u-b);v<=std::min(n-1,u+b);++v) {
                if(g()%4 != 0) continue;
                for(int j=0;j<(u==v?1:2);++j) {
                    const Cost w=t%4 ? Cost(g()%11) :
                        g()%4==0 ? 0 : std::numeric_limits<Cost>::max()-Cost(g()%19);
                    arcs.push_back({u,v,w});
                    d[u][v]=std::min(d[u][v],W(w));
                    if(g()%3) break;
                }
            }
        }
        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)
            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
        const F f(n,arcs,b);
        for(int a=0;a<n;++a) for(int z=0;z<n;++z) {
            ++checked;
            bool over=false;
            std::optional<Cost> got;
            try { got=f.distance(a,z); } catch(const std::overflow_error&) { over=true; }
            if(d[a][z]==inf) { if(got||over) std::abort(); }
            else if(d[a][z]>W(std::numeric_limits<Cost>::max())) { if(!over) std::abort(); }
            else if(over||got!=Cost(d[a][z])) std::abort();
        }
    }
    std::cout<<checked<<" independent Floyd comparisons (128-bit, overflow/unreachable classification) agree\n";
}
int main(int argc,char** argv) {
    if(argc==2&&std::string_view(argv[1])=="check") { wide_cross_check(); return 0; }

    std::cout<<std::fixed<<std::setprecision(3);
    bench("tiny few queries",256,3,4,false,false);
    bench("small Q",16000,3,16,false,false);
    bench("narrow random",16000,3,1800,false,false);
    bench("narrow local",16000,3,1800,false,true);
    bench("groupable random",16000,3,1800,true,false);
    bench("wider random",16000,12,1000,false,false);
}
