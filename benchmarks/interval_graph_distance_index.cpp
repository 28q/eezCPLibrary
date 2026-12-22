#include "../fast/graph/IntervalGraphDistanceIndex.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <queue>
#include <span>
#include <string_view>
#include <utility>
#include <vector>
#include <sys/resource.h>

using I = eez::daily::ColorInterval;
using Mode = eez::daily::IntervalOverlap;
using F = eez::fast::IntervalGraphDistanceIndex;
using N = std::int64_t;
using Query = std::pair<int,int>;

// Independent greedy binary lifting on maximal intervals. The first jump
// may access any interval that overlaps the source (using maximum right
// reach); after this the greedy walk only visits maximal intervals.
class Lift {
    std::span<const I> a_;
    const bool closed_;
    std::vector<int> can_reach_, needs_, roots_;
    std::vector<std::vector<int>> up_;
    bool ok(N l,N r) const { return closed_ ? l<=r : l<r; }
public:
    explicit Lift(std::span<const I> a,Mode mode):a_(a),closed_(mode==Mode::Closed) {
        std::vector<int> order(a.size());
        std::iota(order.begin(),order.end(),0);
        std::sort(order.begin(),order.end(),[&](int x,int y){
            if(a[x].left!=a[y].left) return a[x].left<a[y].left;
            return a[x].right>a[y].right;
        });
        std::vector<N> l,r;
        for(int i:order) {
            if(!ok(a[i].left,a[i].right)) continue;
            if(r.empty()||a[i].right>r.back()) { l.push_back(a[i].left); r.push_back(a[i].right); }
        }
        const int m=int(l.size());
        if(!m) return;
        can_reach_.resize(a.size()); needs_.resize(a.size()); roots_.resize(m);
        std::vector<int> p(m);
        for(int j=0,k=0;j<m;++j) {
            k=std::max(k,j);
            while(k+1<m&&ok(l[k+1],r[j])) ++k;
            p[j]=k;
        }
        for(int j=m;j--;) roots_[j]=p[j]==j?j:roots_[p[j]];
        for(int i:order) {
            const auto [lo,hi]=a[i];
            can_reach_[i]=int((closed_?std::upper_bound(l.begin(),l.end(),hi)
                                      :std::lower_bound(l.begin(),l.end(),hi))-l.begin())-1;
            needs_[i]=int((closed_?std::lower_bound(r.begin(),r.end(),lo)
                                  :std::upper_bound(r.begin(),r.end(),lo))-r.begin());
        }
        up_.push_back(std::move(p));
        for(int k=1;k<m;k*=2) {
            auto& prev=up_.back(); std::vector<int> p2(m);
            for(int j=0;j<m;++j) p2[j]=prev[prev[j]];
            up_.push_back(std::move(p2));
        }
    }
    int distance(int u,int v) const {
        if(u==v) return 0;
        if(!ok(a_[u].left,a_[u].right)||!ok(a_[v].left,a_[v].right)) return -1;
        if(a_[u].left>a_[v].left) std::swap(u,v);
        if(ok(a_[v].left,a_[u].right)) return 1;
        int s=can_reach_[u], t=needs_[v];
        if(s>=t) return 2;
        if(roots_[s]!=roots_[t]) return -1;
        int d=0;
        for(int j=int(up_.size());j--;) if(up_[j][s]<t) { d+=1<<j; s=up_[j][s]; }
        return d+3;
    }
};

struct Data {
    std::vector<I> v;
    std::vector<Query> q;
    Mode mode=Mode::HalfOpen;
};
static Data make(std::string_view kind,int n,int qn) {
    std::mt19937 rng(7236717);
    Data d;
    d.mode=kind=="dense-touching"?Mode::Closed:Mode::HalfOpen;
    for(int i=0;i<n;++i) {
        if(kind=="nested") {
            if(i%4==0) d.v.push_back({i,i+15});
            else d.v.push_back({i-6,i+7-int(rng()%7)}); // narrowed explicitly below
        } else if(kind=="dense-touching") d.v.push_back({100*(i/32),100*(i/32+1)});
        else if(kind=="sparse") d.v.push_back({13*(i/4)+i%4,13*(i/4)+2+i%4});
        else if(kind=="uniform-chain") d.v.push_back({i,i+3});
        else if(kind=="chain") d.v.push_back({i,i+2+int(rng()%6)});
        else d.v.push_back({i,i+2+int(rng()%3)});
    }
    std::shuffle(d.v.begin(),d.v.end(),rng);
    for(int i=0;i<qn;++i) {
        const int u=rng()%n;
        const int v=kind=="sparse" && i%2 ? (u+1)%n : rng()%n;
        d.q.emplace_back(u,v);
    }
    return d;
}

using Clock=std::chrono::steady_clock;
static double millis(Clock::time_point a,Clock::time_point b) {
    return std::chrono::duration<double,std::milli>(b-a).count();
}
static double median(std::vector<double> a) {
    std::sort(a.begin(),a.end());return a[a.size()/2];
}
static auto digest(const auto& s,const Data& d) {
    std::uint64_t z=1;
    for(auto [u,v]:d.q) z=z*1099511628211ULL+std::uint64_t(s.distance(u,v)+1);
    return z;
}

static void bench(std::string_view kind,int n,int q) {
    const auto d=make(kind,n,q);
    {
        const F x(d.v,d.mode);
        const Lift y(d.v,d.mode);
        for(auto [u,v]:d.q) if(x.distance(u,v)!=y.distance(u,v)) {
            std::cerr<<"mismatch "<<kind<<' '<<u<<' '<<v<<' '<<x.distance(u,v)<<' '<<y.distance(u,v)<<'\n'; std::abort();
        }
    }
    std::array<std::array<std::vector<double>,3>,2> t;
    std::uint64_t check=0;
    for(int i=0;i<5;++i) {
        std::uint64_t fast=0,base=0;
        auto time=[&](int lane,auto&& factory,std::uint64_t& z){
            auto t0=Clock::now();auto s=factory();auto t1=Clock::now();
            z=digest(s,d);auto t2=Clock::now();
            t[lane][0].push_back(millis(t0,t1)); t[lane][1].push_back(millis(t1,t2));
            t[lane][2].push_back(millis(t0,t2));
        };
        auto f=[&]{time(0,[&]{return F(d.v,d.mode);},fast);};
        auto b=[&]{time(1,[&]{return Lift(d.v,d.mode);},base);};
        if(i&1) { f();b(); } else { b();f(); }
        if(fast!=base) std::abort();
        check+=fast;
    }
    std::cout<<kind<<" n="<<n<<" q="<<q<<" build "<<median(t[1][0])<<" -> "<<median(t[0][0])
        <<" query "<<median(t[1][1])<<" -> "<<median(t[0][1])<<" total "<<median(t[1][2])
        <<" -> "<<median(t[0][2])<<" ms "<<median(t[1][2])/median(t[0][2])<<"x check "<<check<<'\n';
}

static void cross_check() {
    std::mt19937_64 g(8763119891);
    int cases=0;
    for(auto mode:{Mode::Closed,Mode::HalfOpen}) for(int t=0;t<100;++t) {
        int n=24;
        std::vector<I> a(n);
        auto point=[&]() -> N {
            if(t%6==0 && g()%2==0) return t%12==0 ? INT64_MIN+N(g()%51) : INT64_MAX-N(g()%51);
            return N(g()%53)-26;
        };
        for(auto& v:a) { N l=point(),r=point();v={std::min(l,r),std::max(l,r)}; }
        auto edges=[&](int u,int v) {
            if(u==v) return false;
            const N l=std::max(a[u].left,a[v].left), r=std::min(a[u].right,a[v].right);
            return mode==Mode::Closed?l<=r:l<r;
        };
        F f(a,mode); Lift b(a,mode);
        for(int s=0;s<n;++s) {
            std::vector<int> d(n,-1); d[s]=0;
            std::queue<int> q; q.push(s);
            while(!q.empty()) {
                int u=q.front();q.pop();
                for(int v=0;v<n;++v) if(d[v]==-1&&edges(u,v)) { d[v]=d[u]+1;q.push(v); }
            }
            for(int j=0;j<n;++j) {
                ++cases;
                if(f.distance(s,j)!=d[j] || b.distance(s,j)!=d[j]) std::abort();
                auto p=f.shortest_path(s,j);
                if(d[j]<0) { if(!p.empty()) std::abort(); continue; }
                if(p.size()!=std::size_t(d[j]+1)||p.front()!=s||p.back()!=j) std::abort();
                for(std::size_t k=1;k<p.size();++k) if(!edges(p[k-1],p[k])) std::abort();
            }
        }
    }
    std::cout<<cases<<" independent closed/half-open BFS distances and witnesses match\n";
}
int main(int argc,char** argv) {
    if(argc==2 && std::string_view(argv[1])=="check") { cross_check(); return 0; }
    std::cout<<std::fixed<<std::setprecision(4);
    if(argc==3) {
        const auto d=make(argv[1],120000,600000);
        std::uint64_t sum=0;
        if(std::string_view(argv[2])=="fast") { const F f(d.v,d.mode);sum=digest(f,d); }
        else { const Lift b(d.v,d.mode);sum=digest(b,d); }
        rusage u{};getrusage(RUSAGE_SELF,&u);
        std::cout<<argv[1]<<' '<<argv[2]<<" max RSS "<<u.ru_maxrss<<" KiB check "<<sum<<'\n';
        return 0;
    }
    bench("chain",64,4);
    bench("chain",120000,4);
    for(const auto k:{"chain","uniform-chain","nested","sparse","dense-touching"}) bench(k,120000,600000);
}
