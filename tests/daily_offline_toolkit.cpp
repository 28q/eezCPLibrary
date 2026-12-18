#include "../daily/algorithm/KWayMerge.hpp"
#include "../daily/algorithm/OfflineDominance3D.hpp"
#include "../daily/algorithm/ParallelBinarySearch.hpp"
#include "../daily/optimization/MaskSetCover.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <tuple>

int main() {
    using namespace eez::daily;
    std::mt19937 rng(472384);
    const auto rnd = [&](int n) { return int(rng() % n); };
    for (int rep=0; rep<1400; ++rep) {
        const int n=rnd(13), k=rnd(10);
        const auto all=(1u<<k)-1;
        std::vector<CoverSet> sets(n);
        for (auto& s:sets) s={static_cast<unsigned>(rnd(all+1)),rnd(51)-25};
        std::optional<long long> best;
        for (int m=0;m<(1<<n);++m) {
            unsigned cover=0;
            long long cost=0;
            for (int i=0;i<n;++i) if ((m>>i)&1) { cover|=sets[i].mask; cost+=sets[i].cost; }
            if (cover==all && (!best || cost<*best)) best=cost;
        }
        auto res=mask_set_cover(k,sets);
        assert(bool(res)==bool(best));
        if (res) {
            unsigned cover=0;
            long long cost=0;
            assert(std::adjacent_find(res->indices.begin(),res->indices.end())==res->indices.end());
            assert(std::is_sorted(res->indices.begin(),res->indices.end()));
            for (auto i:res->indices) { cover|=sets[i].mask; cost+=sets[i].cost; }
            assert(cover==all && cost==res->cost && cost==*best);
        }
    }
    for (int rep=0; rep<1800; ++rep) {
        const int n=rnd(130), q=rnd(100);
        std::vector<std::pair<int,int>> edges(n), pairs(q);
        for (auto& [x,y]:edges) { x=rnd(8); y=rnd(8); }
        for (auto& [x,y]:pairs) { x=rnd(8); y=rnd(8); }
        std::vector<int> component(8);
        int processed=0;
        const auto reset=[&] {
            for (int i=0;i<8;++i) component[i]=i;
            processed=0;
        };
        const auto apply=[&](int index) {
            assert(index==processed++);
            const auto [x,y]=edges[index];
            int a=component[x], b=component[y];
            for (auto& u:component) if (u==a) u=b;
        };
        const auto pred=[&](int index) {
            const auto [x,y]=pairs[index];
            return component[x]==component[y];
        };
        const auto got=parallel_binary_search(n,q,reset,apply,pred);
        std::vector<int> want(q,n+1);
        reset();
        for (int i=0;i<=n;++i) {
            for (int j=0;j<q;++j) if (pred(j)) want[j]=std::min(want[j],i);
            if (i<n) apply(i);
        }
        assert(got==want);
    }
    const auto edge = parallel_binary_search(std::numeric_limits<int>::max()-1,0,
                                              []{},[](int){},[](int){return true;});
    assert(edge.empty());
    for (int rep=0; rep<2200; ++rep) {
        auto point=[&](int box)->Point3D { return {rnd(box)-5,rnd(box)-5,rnd(box)-5}; };
        std::vector<WeightedPoint3D> p(rnd(45));
        std::vector<Point3D> q(rnd(40));
        for (auto& x:p) x={point(rep%9 ? 11 : 1),rnd(61)-30};
        for (auto& x:q) x=point(rep%9 ? 15 : 1);
        auto got=offline_dominance_3d(p,q);
        for (std::size_t i=0;i<q.size();++i) {
            long long sum=0;
            for (auto x:p)
                if (x.point.x<=q[i].x && x.point.y<=q[i].y && x.point.z<=q[i].z) sum+=x.weight;
            assert(got[i]==sum);
        }
    }
    constexpr auto lo=std::numeric_limits<std::int64_t>::min(), hi=std::numeric_limits<std::int64_t>::max();
    auto got=offline_dominance_3d({{{lo,hi,lo},std::numeric_limits<long long>::min()},{{hi,lo,hi},5}},
                                  {{hi,hi,hi},{lo,hi,lo},{hi,lo,hi},{hi,hi,lo}});
    assert((got==std::vector<long long>{std::numeric_limits<long long>::min()+5,
                                       std::numeric_limits<long long>::min(),5,
                                       std::numeric_limits<long long>::min()}));
    std::vector<WeightedPoint3D> points(120'000);
    std::vector<Point3D> queries(points.size());
    for(std::size_t i=0;i<points.size();++i) {
        auto x=static_cast<int>(i);
        points[i]={{x,x,x},1};
        queries[i]={x,x,x};
    }
    const auto stress=offline_dominance_3d(points,queries);
    for(std::size_t i=0;i<stress.size();++i) assert(stress[i]==static_cast<long long>(i+1));
    for (int rep=0; rep<1600; ++rep) {
        std::vector<std::vector<int>> arrays(rnd(28));
        std::vector<std::span<const int>> views;
        std::vector<std::tuple<int,std::size_t,std::size_t>> expected;
        auto cmp=[&](int a,int b){return rep%2 ? a<b : a>b;};
        for (std::size_t i=0;i<arrays.size();++i) {
            auto& v=arrays[i];
            v.resize(rnd(20));
            for (auto& x:v) x=rnd(17)-8;
            std::sort(v.begin(),v.end(),cmp);
            for(std::size_t j=0;j<v.size();++j) expected.emplace_back(v[j],i,j);
            views.emplace_back(v);
        }
        std::stable_sort(expected.begin(),expected.end(),[&](auto a,auto b){
            return cmp(std::get<0>(a),std::get<0>(b));
        });
        KWayMerge merge(std::move(views),cmp);
        for (auto [value,i,j]:expected) {
            auto top=merge.top().value();
            auto p=merge.pop().value();
            assert(top.source==i && p.source==i && top.index==j && p.index==j);
            assert(merge.value(p)==value);
        }
        assert(merge.empty() && !merge.top() && !merge.pop());
    }
}
