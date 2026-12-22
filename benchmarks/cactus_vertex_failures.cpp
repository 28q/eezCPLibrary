#include "../daily/graph/BatchEdgeFailureConnectivity.hpp"
#include "../fast/graph/CactusVertexFailureIndex.hpp"
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <optional>
#include <random>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

using namespace eez::fast;

namespace {
using Clock=std::chrono::steady_clock;
using Edge=std::pair<int,int>;
using Answer=CactusVertexFailureAnswer;
struct Query { int u,v;std::optional<int> a,b; };

std::vector<Answer> offline_edges(int n,const std::vector<Edge>& e,const std::vector<Query>& q) {
    std::vector<std::vector<std::size_t>> incidence(n);
    for (std::size_t i=0;i<e.size();++i) {
        incidence[e[i].first].push_back(i);
        incidence[e[i].second].push_back(i);
    }
    std::vector<eez::daily::BatchEdgeFailureQuery> input;
    input.reserve(q.size());
    for (const auto& x:q) {
        auto& y=input.emplace_back(eez::daily::BatchEdgeFailureQuery{x.u,x.v,{}});
        if (x.a) y.removed_edges.insert(y.removed_edges.end(),incidence[*x.a].begin(),incidence[*x.a].end());
        if (x.b&&x.b!=x.a)
            y.removed_edges.insert(y.removed_edges.end(),incidence[*x.b].begin(),incidence[*x.b].end());
    }
    const auto raw=eez::daily::batch_edge_failure_connectivity(n,e,input);
    std::vector<Answer> out;
    out.reserve(q.size());
    for (std::size_t i=0;i<q.size();++i) {
        const auto& x=q[i];
        const auto& y=raw[i];
        const bool alive_u=x.u!=x.a&&x.u!=x.b,alive_v=x.v!=x.a&&x.v!=x.b;
        const int removed=int(x.a.has_value())+int(x.b&&x.a!=x.b);
        out.push_back({alive_u&&alive_v&&y.connected,y.components-removed,
                       alive_u?y.size_a:0,alive_v?y.size_b:0});
    }
    return out;
}

std::vector<Answer> fresh_bfs(int n,const std::vector<Edge>& e,const std::vector<Query>& q) {
    std::vector<std::vector<int>> adj(n);
    for (const auto& [u,v]:e) {adj[u].push_back(v);adj[v].push_back(u);}
    std::vector<int> label(n),queue,sizes;
    std::vector<Answer> out;
    for (const auto& x:q) {
        std::fill(label.begin(),label.end(),-1);
        sizes.clear();
        if (x.a) label[*x.a]=-2;
        if (x.b) label[*x.b]=-2;
        for (int s=0;s<n;++s) if (label[s]==-1) {
            const int id=static_cast<int>(sizes.size());
            label[s]=id;
            queue={s};
            for (std::size_t i=0;i<queue.size();++i)
                for (int v:adj[queue[i]]) if (label[v]==-1) {label[v]=id;queue.push_back(v);}
            sizes.push_back(static_cast<int>(queue.size()));
        }
        const int a=label[x.u],b=label[x.v];
        out.push_back({a>=0&&a==b,static_cast<int>(sizes.size()),a<0?0:sizes[a],b<0?0:sizes[b]});
    }
    return out;
}

struct Run { double build,ask,total;std::vector<Answer> answer; };
const auto ms=[](auto t){return std::chrono::duration<double,std::milli>(t).count();};

Run run_index(int n,const std::vector<Edge>& e,const std::vector<Query>& q) {
    const auto start=Clock::now();
    const CactusVertexFailureIndex index(n,e);
    const auto built=Clock::now();
    std::vector<Answer> out;
    out.reserve(q.size());
    for (const auto& x:q) out.push_back(index.query(x.u,x.v,x.a,x.b));
    const auto end=Clock::now();
    return {ms(built-start),ms(end-built),ms(end-start),std::move(out)};
}
template<class F>
auto run_baseline(F f) {
    const auto start=Clock::now();
    auto result=f();
    return std::pair{ms(Clock::now()-start),std::move(result)};
}
double median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}

void run(std::string_view name,int n,std::size_t q,bool flower,bool few) {
    std::mt19937_64 rng(222217);
    std::vector<Edge> e;
    for (int v=1;v<n;) {
        const int anchor=flower?0:v-1;
        const int more=std::min(n-v,flower?2:1+static_cast<int>(rng()%6));
        int p=anchor;
        for (int i=0;i<more;++i) {e.emplace_back(p,v);p=v++;}
        if (more>1||rng()%3==0) e.emplace_back(p,anchor);
    }
    std::vector<Query> query;
    for (std::size_t i=0;i<q;++i) {
        const int a=flower&&i%43==0?0:static_cast<int>(rng()%n);
        const int b=i%3==0?a:static_cast<int>(rng()%n);
        query.push_back({static_cast<int>(rng()%n),static_cast<int>(rng()%n),a,b});
    }
    std::vector<double> build,ask,total,offline,scan;
    for (int repetition=0;repetition<3;++repetition) {
        Run a;
        std::pair<double,std::vector<Answer>> b;
        const auto batch=[&]{return offline_edges(n,e,query);};
        if (repetition%2) {a=run_index(n,e,query);b=run_baseline(batch);}
        else {b=run_baseline(batch);a=run_index(n,e,query);}
        if (a.answer!=b.second) throw std::runtime_error("offline edge baseline disagreement");
        if (few) {
            const auto direct=run_baseline([&]{return fresh_bfs(n,e,query);});
            if (a.answer!=direct.second) throw std::runtime_error("BFS baseline disagreement");
            scan.push_back(direct.first);
        }
        build.push_back(a.build);ask.push_back(a.ask);total.push_back(a.total);offline.push_back(b.first);
    }
    std::cout<<name<<" n="<<n<<" q="<<q<<std::fixed<<std::setprecision(2)
             <<" index="<<median(total)<<"ms (build="<<median(build)<<" query="<<median(ask)
             <<") offline edges="<<median(offline)<<"ms";
    if (few) std::cout<<" BFS="<<median(scan)<<"ms";
    std::cout<<std::endl;
}
} // namespace

int main() {
    run("chain of cycles",85000,60000,false,false);
    run("flower with repeated hub faults",26000,6400,true,false);
    run("few queries",85000,8,false,true);
}
