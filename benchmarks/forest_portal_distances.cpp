#include "../fast/graph/ForestPortalDistanceIndex.hpp"
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <iostream>
#include <queue>
#include <random>
#include <span>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {

using Dist=ForestPortalDistanceIndex::Distance;
using Result=ForestPortalDistanceIndex::Result;
using Clock=std::chrono::steady_clock;
constexpr Dist inf=Dist{1}<<120;
struct Graph {
    int n;
    std::vector<ForestPortalEdge> edges;
    std::vector<int> portals;
    std::vector<Dist> chain_prefix;
};

Graph make(int n,int k,int attachment) {
    Graph graph{n,{},{},std::vector<Dist>(n)};
    std::mt19937_64 rng(222102);
    for (int i=1;i<n;++i) {
        const auto w=1+rng()%1000001;
        graph.edges.push_back({i-1,i,w});
        graph.chain_prefix[i]=graph.chain_prefix[i-1]+w;
    }
    for (int i=0;i<k;++i) graph.portals.push_back((i+1)*(n/(k+1)));
    for (int p:graph.portals) for (int j=0;j<attachment;++j)
        graph.edges.push_back({p,static_cast<int>(rng()%n),rng()%1001});
    for (int j=0;j<k;++j) for (int i=0;i<j;++i) if (rng()%3)
        graph.edges.push_back({graph.portals[i],graph.portals[j],rng()%100000});
    return graph;
}

class Dijkstra {
    using Item=std::pair<Dist,int>;
    std::vector<std::vector<std::pair<int,std::uint64_t>>> g_;
public:
    explicit Dijkstra(const Graph& graph):g_(graph.n) {
        for (auto [u,v,w]:graph.edges) {
            g_[u].emplace_back(v,w);g_[v].emplace_back(u,w);
        }
    }
    std::vector<Dist> run(int s,int target=-1,std::span<const unsigned char> disabled={}) const {
        std::vector<Dist> d(g_.size(),inf);
        std::priority_queue<Item,std::vector<Item>,std::greater<>> pending;
        d[s]=0;pending.emplace(0,s);
        while (!pending.empty()) {
            const auto [cost,u]=pending.top();pending.pop();
            if (cost!=d[u]) continue;
            if (u==target) break;
            for (const auto& [v,w]:g_[u]) if ((disabled.empty()||!disabled[v])&&cost+w<d[v]) {
                d[v]=cost+w;
                pending.emplace(d[v],v);
            }
        }
        return d;
    }
};

class StandardPortalIndex {
    const Graph& graph_;
    std::vector<std::vector<Dist>> rows_;
public:
    explicit StandardPortalIndex(const Graph& graph):graph_(graph) {
        const Dijkstra dijkstra(graph);
        for (int p:graph.portals) rows_.push_back(dijkstra.run(p));
    }
    Result distance(int u,int v) const {
        if (u>v) std::swap(u,v);
        // Direct chain distance in O(1), stronger than using an LCA here.
        auto best=graph_.chain_prefix[v]-graph_.chain_prefix[u];
        for (const auto& d:rows_) best=std::min(best,d[u]+d[v]);
        return best;
    }
};

class FewQueryScan {
    Dijkstra engine_;
public:
    explicit FewQueryScan(const Graph& graph):engine_(graph) {}
    Result distance(int u,int v) const { return engine_.run(u,v)[v]; }
};

struct Timed { double build,query,total; std::vector<Result> distances; };

template<class Create>
Timed time_it(const Create& create,std::span<const ForestPortalQuery> q) {
    const auto start=Clock::now();
    auto index=create();
    const auto built=Clock::now();
    std::vector<Result> out;
    out.reserve(q.size());
    for (const auto [u,v]:q) out.push_back(index.distance(u,v));
    const auto end=Clock::now();
    const auto ms=[](auto elapsed){return std::chrono::duration<double,std::milli>(elapsed).count();};
    return {ms(built-start),ms(end-built),ms(end-start),std::move(out)};
}
double median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}

void run(std::string_view name,int n,int k,int attachment,std::size_t q,bool few) {
    const auto g=make(n,k,attachment);
    std::mt19937_64 rng(222121);
    std::vector<ForestPortalQuery> query;
    for (std::size_t i=0;i<q;++i)
        query.push_back({static_cast<int>(rng()%n),static_cast<int>(rng()%n)});
    const auto build_fast=[&]{return ForestPortalDistanceIndex(n,g.edges,g.portals);};
    const auto build_alt=[&]{return StandardPortalIndex(g);};
    const auto build_scan=[&]{return FewQueryScan(g);};
    std::vector<double> ours,pre,ask,other,other_pre,other_ask,direct;
    for (int i=0;i<3;++i) {
        Timed a,b;
        if (i%2) {a=time_it(build_fast,query);b=time_it(build_alt,query);}
        else {b=time_it(build_alt,query);a=time_it(build_fast,query);}
        if (a.distances!=b.distances) throw std::runtime_error("portal Dijkstra mismatch");
        if (few) {
            const auto c=time_it(build_scan,query);
            if (a.distances!=c.distances) throw std::runtime_error("early Dijkstra mismatch");
            direct.push_back(c.total);
        }
        ours.push_back(a.total);pre.push_back(a.build);ask.push_back(a.query);
        other.push_back(b.total);other_pre.push_back(b.build);other_ask.push_back(b.query);
    }
    std::cout<<name<<" N="<<n<<" M="<<g.edges.size()<<" K="<<k<<" Q="<<q<<std::fixed<<std::setprecision(2)
             <<" index="<<median(ours)<<"ms (build="<<median(pre)<<" query="<<median(ask)
             <<") K-Dijkstra="<<median(other)<<"ms (build="<<median(other_pre)<<" query="<<median(other_ask)<<")";
    if (few) std::cout<<" direct="<<median(direct)<<"ms";
    std::cout<<std::endl;
}

void run_masked() {
    constexpr int n=45000,k=14;
    const auto g=make(n,k,240);
    std::mt19937_64 rng(222124);
    std::vector<ForestPortalQuery> q;
    for (int i=0;i<27000;++i) q.push_back({static_cast<int>(rng()%n),static_cast<int>(rng()%n)});
    const std::vector<std::vector<int>> masks{{g.portals[1],g.portals[6],g.portals[12]},
        {g.portals[1],g.portals[4],g.portals[8],g.portals[13]},
        {g.portals[0],g.portals[3],g.portals[5],g.portals[7],g.portals[11]}};
    const auto clock_ms=[](auto elapsed){return std::chrono::duration<double,std::milli>(elapsed).count();};
    const auto index=[&] {
        const auto start=Clock::now();
        const ForestPortalDistanceIndex app(n,g.edges,g.portals);
        const auto built=Clock::now();
        std::vector<Result> out;
        for (const auto& mask:masks) {
            const auto batch=app.distances_avoiding(q,mask);
            out.insert(out.end(),batch.begin(),batch.end());
        }
        const auto end=Clock::now();
        return Timed{clock_ms(built-start),clock_ms(end-built),clock_ms(end-start),std::move(out)};
    };
    const auto dijkstra=[&] {
        const auto start=Clock::now();
        const Dijkstra engine(g);
        std::vector<Result> out;
        for (const auto& mask:masks) {
            std::vector<unsigned char> blocked(n);
            for (int p:mask) blocked[p]=1;
            std::vector<std::vector<Dist>> rows;
            for (int p:g.portals) if (!blocked[p]) rows.push_back(engine.run(p,-1,blocked));
            for (auto [u,v]:q) {
                if (u>v) std::swap(u,v);
                if (blocked[u]||blocked[v]) {out.push_back(std::nullopt);continue;}
                Dist best=inf;
                const auto split=std::lower_bound(mask.begin(),mask.end(),u);
                if (split==mask.end()||*split>v) best=g.chain_prefix[v]-g.chain_prefix[u];
                for (const auto& row:rows) best=std::min(best,row[u]+row[v]);
                out.push_back(best==inf?std::nullopt:Result{best});
            }
        }
        return Timed{0,0,clock_ms(Clock::now()-start),std::move(out)};
    };
    std::vector<double> total,build,ask,base;
    for (int i=0;i<3;++i) {
        Timed a,b;
        if (i%2) {a=index();b=dijkstra();} else {b=dijkstra();a=index();}
        if (a.distances!=b.distances) throw std::runtime_error("masked portal Dijkstra mismatch");
        total.push_back(a.total);build.push_back(a.build);ask.push_back(a.query);base.push_back(b.total);
    }
    std::cout<<"masked batches N="<<n<<" K="<<k<<" Q="<<q.size()*masks.size()
             <<" index="<<median(total)<<"ms (build="<<median(build)<<" query="<<median(ask)
             <<") K-Dijkstra per mask="<<median(base)<<"ms\n";
}

} // namespace

int main() {
    run("sparse attachments",100000,14,40,120000,false);
    run("many attachments",100000,18,1200,120000,false);
    run("few queries",100000,18,1200,6,true);
    run_masked();
}
