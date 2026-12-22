#include "../fast/graph/EdgeTrussness.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <span>
#include <string_view>
#include <utility>
#include <vector>
#include <sys/resource.h>

using Edge=std::pair<int,int>;

// Orient by (degree, id), enumerate all triangles once. Conventional indexed
// min heap for supports instead of linear bucket operations. Store incidences
// as vectors per edge for the baseline (small and simple).
static std::vector<int> heap_truss(int n,std::span<const Edge> edges) {
    const int m=int(edges.size());
    std::vector<int> deg(n), chosen(n,-1);
    for (const auto& [a,b]:edges) { ++deg[a]; ++deg[b]; }
    std::vector<std::vector<Edge>> out(n);
    for (int i=0;i<m;++i) {
        auto [a,b]=edges[i];
        if (std::pair{deg[a],a}>std::pair{deg[b],b}) std::swap(a,b);
        out[a].push_back({b,i});
    }
    std::vector<std::array<int,3>> triangles;
    std::vector<std::vector<int>> incident(m);
    for (int a=0;a<n;++a) {
        for (const auto& [b,u]:out[a]) chosen[b]=u;
        for (const auto& [b,u]:out[a]) for (const auto& [c,v]:out[b]) {
            if (chosen[c]<0) continue;
            const int t=int(triangles.size()), w=chosen[c];
            triangles.push_back({u,v,w});
            incident[u].push_back(t); incident[v].push_back(t); incident[w].push_back(t);
        }
        for (const auto& [b,u]:out[a]) chosen[b]=-1;
    }
    std::vector<int> support(m), hp(m), pos(m), truss(m);
    for (int i=0;i<m;++i) support[i]=int(incident[i].size());
    std::iota(hp.begin(),hp.end(),0);
    auto less=[&](int x,int y) { return support[x]<support[y]; };
    std::make_heap(hp.begin(),hp.end(),[&](int x,int y){return less(y,x);});
    for(int i=0;i<m;++i) pos[hp[i]]=i;
    auto sw=[&](int i,int j) {
        std::swap(hp[i],hp[j]); pos[hp[i]]=i; pos[hp[j]]=j;
    };
    std::vector<bool> dead(triangles.size());
    for (int i=0;i<m;++i) {
        const int e=hp[0], s=support[e];
        hp[0]=hp.back(); pos[hp[0]]=0; hp.pop_back(); pos[e]=-1;
        for (int p=0;2*p+1<int(hp.size());) {
            int q=2*p+1;
            if (q+1<int(hp.size()) && less(hp[q+1],hp[q])) ++q;
            if (!less(hp[q],hp[p])) break;
            sw(p,q); p=q;
        }
        truss[e]=s+2;
        for (int tt:incident[e]) if (!dead[tt]) {
            dead[tt]=true;
            for (int f:triangles[tt]) if (f!=e && support[f]>s) {
                --support[f];
                for(int p=pos[f];p>0;) {
                    int q=(p-1)/2;
                    if (!less(hp[p],hp[q])) break;
                    sw(p,q); p=q;
                }
            }
        }
    }
    return truss;
}

struct Data { int n; std::vector<Edge> edges; };
static Data make(std::string_view kind) {
    std::set<Edge> s;
    std::mt19937 rng(712615);
    int n=0;
    auto clique=[&](int a,int b) {
        for(int i=a;i<b;++i) for(int j=i+1;j<b;++j) s.insert({i,j});
    };
    if (kind=="tiny") { n=7; clique(0,3); clique(1,5); s.insert({0,6}); }
    else if (kind=="dense") { n=235; clique(0,180); clique(100,235); }
    else if (kind=="mixed") {
        n=6500;
        for(int i=0;i<320;i+=40) clique(i,i+72);
        for(int i=0;i<80000;++i) {
            int a=3*int(rng()%120), b=360+int(rng()%(n-360));
            s.insert({a,b});
        }
        for(int i=0;i<45000;++i) {
            int a=int(rng()%n), b=int(rng()%n);
            if (a!=b) s.insert(std::minmax(a,b));
        }
    } else if (kind=="regular") {
        n=9000;
        for(int i=0;i<n;++i) for(int j=1;j<=9;++j) s.insert(std::minmax(i,(i+j)%n));
    } else if (kind=="bipartite") {
        n=15000;
        for(int i=0;i<130000;++i) s.insert({int(rng()%(n/2)),n/2+int(rng()%(n/2))});
    } else std::abort();
    std::vector<Edge> edges(s.begin(),s.end());
    std::shuffle(edges.begin(),edges.end(),rng);
    return {n,std::move(edges)};
}
using Clock=std::chrono::steady_clock;
static double micros(Clock::time_point a, Clock::time_point b) {
    return std::chrono::duration<double,std::micro>(b-a).count();
}
static double median(std::vector<double> a) {
    std::sort(a.begin(),a.end());return a[a.size()/2];
}

static void bench(std::string_view kind) {
    const auto d=make(kind);
    const auto ref=heap_truss(d.n,d.edges);
    std::vector<double> a,b;
    std::int64_t sum=0;
    for(int trial=0;trial<5;++trial) {
        auto measure=[&](bool fast) {
            const auto t0=Clock::now();
            const auto v=fast?eez::fast::edge_trussness(d.n,d.edges):heap_truss(d.n,d.edges);
            const auto t1=Clock::now();
            if(v!=ref) { std::cerr<<"mismatch "<<kind<<'\n'; std::abort(); }
            sum+=std::accumulate(v.begin(),v.end(),std::int64_t(0));
            (fast?a:b).push_back(micros(t0,t1));
        };
        measure(trial&1);measure(!(trial&1));
    }
    std::cout<<kind<<" n="<<d.n<<" m="<<d.edges.size()<<" heap "<<median(b)
        <<" us index "<<median(a)<<" us ratio "<<median(b)/median(a)<<"x check "<<sum<<'\n';
}
int main(int argc,char** argv) {
    std::cout<<std::fixed<<std::setprecision(2);
    if (argc==3) {
        const auto d=make(argv[1]);
        const auto t0=Clock::now();
        const auto v=std::string_view(argv[2])=="fast" ? eez::fast::edge_trussness(d.n,d.edges)
                                                      : heap_truss(d.n,d.edges);
        const auto t1=Clock::now();
        rusage ru{};
        getrusage(RUSAGE_SELF,&ru);
        std::cout<<argv[1]<<' '<<argv[2]<<' '<<micros(t0,t1)<<" us max RSS "<<ru.ru_maxrss<<" KiB "
            <<std::accumulate(v.begin(),v.end(),std::int64_t(0))<<'\n';
    } else for(const auto kind:{"tiny","bipartite","regular","mixed","dense"}) bench(kind);
}
