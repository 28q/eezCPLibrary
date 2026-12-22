#include "../fast/optimization/RankedIntervalScheduleIndex.hpp"
#include "../daily/graph/KShortestWalk.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using Index=eez::fast::RankedIntervalScheduleIndex;
using Interval=Index::Interval;
using Weight=Index::Weight;

struct Run {
    std::vector<Weight> scores;
    std::size_t visited_jobs=0;
};

static Run legacy(const std::vector<Interval>& a,int k,bool) {
    Run out;
    for (const auto& s:eez::daily::k_best_interval_schedules(a,k)) {
        out.scores.push_back(s.weight);
        out.visited_jobs+=s.indices.size();
    }
    return out;
}

static Run specialized(const std::vector<Interval>& a,int k,bool witness) {
    const Index index(a);
    auto it=index.enumerate(witness?Index::WitnessMode::keep:Index::WitnessMode::scores_only);
    Run out;
    for (int i=0;i<k;++i) {
        const auto x=it.next();
        if (!x) break;
        out.scores.push_back(x->weight);
        if (x->handle) out.visited_jobs+=it.indices(*x->handle).size();
    }
    return out;
}

static Run generic(const std::vector<Interval>& input,int k,bool witness) {
    const int n=static_cast<int>(input.size());
    auto a=input;
    std::stable_sort(a.begin(),a.end(),[](auto x,auto y){return x.end<y.end;});
    std::vector<std::int64_t> ends;
    for (const auto x:a) ends.push_back(x.end);
    using G=eez::daily::KShortestWalk;
    std::vector<G::Edge> edges;
    std::vector<Weight> best(n+1);
    const auto checked=[](Weight x) {
        if (x<0||x>std::numeric_limits<G::Cost>::max()) std::abort();
        return static_cast<G::Cost>(x);
    };
    for (int i=1;i<=n;++i) {
        const auto x=a[i-1];
        const int j=static_cast<int>(std::upper_bound(ends.begin(),ends.end(),x.start)-ends.begin());
        best[i]=std::max(best[i-1],best[j]+x.weight);
        edges.push_back({i,i-1,checked(best[i]-best[i-1])});
        edges.push_back({i,j,checked(best[i]-best[j]-x.weight)});
    }
    const G graph(n+1,std::move(edges),0);
    auto it=graph.enumerate(n);
    Run out;
    for (int i=0;i<k;++i) {
        const auto x=it.next();
        if (!x) break;
        out.scores.push_back(best[n]-x->cost);
        if (witness)
            for (int id:it.edge_ids(x->handle)) out.visited_jobs+=id%2;
    }
    return out;
}

int main() {
    std::mt19937_64 rng(221215);
    const auto methods=std::array{legacy,specialized,generic};
    for (auto [n,k,shape,witness]:std::vector<std::tuple<int,int,int,bool>>{
            {2000,2800,0,true},{2000,2800,0,false},{4300,1700,1,true},
            {4300,1700,2,true},{9000,3,0,true},{9000,1,2,true}}) {
        std::vector<Interval> a(n);
        for (int i=0;i<n;++i) {
            const auto l=shape==2?0:shape==1?3*i:static_cast<std::int64_t>(rng()%4000);
            a[i]={l,l+(shape==1?1:shape==2?1+static_cast<std::int64_t>(rng()%1100):
                                         10+static_cast<std::int64_t>(rng()%250)),
                  static_cast<std::int64_t>(rng()%2001)-1000};
        }
        const auto expected=legacy(a,k,true);
        std::vector<double> times[3];
        std::size_t checksum=0;
        for (int i=0;i<5;++i) for (int j=0;j<3;++j) {
            const int p=(i+j)%3;
            const auto start=std::chrono::steady_clock::now();
            const auto got=methods[p](a,k,witness);
            times[p].push_back(std::chrono::duration<double,std::milli>(
                                   std::chrono::steady_clock::now()-start).count());
            if (got.scores!=expected.scores) std::abort();
            checksum+=got.visited_jobs;
        }
        for (auto& t:times) std::sort(t.begin(),t.end());
        std::cout<<"N="<<n<<" K="<<k<<" shape="<<shape<<" witness="<<witness
                 <<" legacy-eager/index/generic median ms: "<<times[0][2]<<" / "
                 <<times[1][2]<<" / "<<times[2][2]<<" (witness visits "<<checksum<<")"<<std::endl;
    }
}
