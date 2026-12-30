---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/KWayMerge.hpp
    title: "\u6574\u5217\u6E08\u307F\u8907\u6570\u5217\u306E\u9010\u6B21\u30DE\u30FC\
      \u30B8"
  - icon: ':warning:'
    path: daily/algorithm/OfflineDominance3D.hpp
    title: "3\u6B21\u5143\u7D2F\u7A4D\u91CD\u307F\uFF08\u76F4\u4EA4\u512A\u8D8A\u30AF\
      \u30A8\u30EA\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/ParallelBinarySearch.hpp
    title: "\u4E26\u5217\u4E8C\u5206\u63A2\u7D22\uFF08\u5404\u5358\u8ABF\u6761\u4EF6\
      \u304C\u521D\u3081\u3066\u771F\u306B\u306A\u308B\u6642\u523B\uFF09"
  - icon: ':warning:'
    path: daily/optimization/MaskSetCover.hpp
    title: "\u5C0F\u3055\u306A\u5168\u4F53\u96C6\u5408\u306E\u6700\u5C0F\u8CBB\u7528\
      \u88AB\u8986"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/KWayMerge.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/KWayMerge.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Compare = std::less<>>\nclass KWayMerge {\npublic:\n\
    \    struct Position { std::size_t source, index; };\n\nprivate:\n    std::vector<std::span<const\
    \ T>> sources_;\n    std::vector<Position> heap_;\n    Compare comp_;\n\n    auto\
    \ later() const {\n        return [this](Position a, Position b) {\n         \
    \   if (comp_(value(b), value(a))) return true;\n            if (comp_(value(a),\
    \ value(b))) return false;\n            return a.source > b.source;\n        };\n\
    \    }\n\npublic:\n    // The sorted underlying arrays are borrowed; only their\
    \ views are copied.\n    explicit KWayMerge(std::vector<std::span<const T>> sources,\
    \ Compare comp = {})\n        : sources_(std::move(sources)), comp_(std::move(comp))\
    \ {\n        for (std::size_t i = 0; i < sources_.size(); ++i)\n            if\
    \ (!sources_[i].empty()) heap_.push_back({i,0});\n        std::make_heap(heap_.begin(),\
    \ heap_.end(), later());\n    }\n\n    bool empty() const { return heap_.empty();\
    \ }\n    std::optional<Position> top() const {\n        if (empty()) return std::nullopt;\n\
    \        return heap_.front();\n    }\n    const T& value(Position p) const {\
    \ return sources_[p.source][p.index]; }\n\n    std::optional<Position> pop() {\n\
    \        if (empty()) return std::nullopt;\n        std::pop_heap(heap_.begin(),\
    \ heap_.end(), later());\n        auto head = heap_.back();\n        heap_.pop_back();\n\
    \        const auto [i,j] = head;\n        if (j + 1 < sources_[i].size()) {\n\
    \            heap_.push_back({i,j+1});\n            std::push_heap(heap_.begin(),\
    \ heap_.end(), later());\n        }\n        return head;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/OfflineDominance3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineDominance3D.hpp.html\n\
    #line 5 \"daily/algorithm/OfflineDominance3D.hpp\"\n#include <cstdint>\n#line\
    \ 7 \"daily/algorithm/OfflineDominance3D.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ Point3D { std::int64_t x, y, z; };\nstruct WeightedPoint3D { Point3D point;\
    \ long long weight; };\n\n// For each q return sum of all point weights with p.x\
    \ <= q.x, p.y <= q.y, p.z <= q.z.\ninline std::vector<long long> offline_dominance_3d(const\
    \ std::vector<WeightedPoint3D>& points,\n                                    \
    \              const std::vector<Point3D>& queries) {\n    struct Event { std::int64_t\
    \ x, y; std::size_t z, id; long long weight; };\n    std::vector<std::int64_t>\
    \ zs;\n    zs.reserve(points.size());\n    for (const auto& p : points) zs.push_back(p.point.z);\n\
    \    std::sort(zs.begin(), zs.end());\n    zs.erase(std::unique(zs.begin(), zs.end()),\
    \ zs.end());\n    std::vector<Event> a;\n    a.reserve(points.size() + queries.size());\n\
    \    const auto point_id = queries.size();\n    for (const auto& p : points) {\n\
    \        const auto [x,y,z] = p.point;\n        auto rank = std::lower_bound(zs.begin(),\
    \ zs.end(), z) - zs.begin();\n        a.push_back({x,y,static_cast<std::size_t>(rank)+1,point_id,p.weight});\n\
    \    }\n    for (std::size_t id = 0; id < queries.size(); ++id) {\n        const\
    \ auto [x,y,z] = queries[id];\n        auto rank = std::upper_bound(zs.begin(),\
    \ zs.end(), z) - zs.begin();\n        a.push_back({x,y,static_cast<std::size_t>(rank),id,0});\n\
    \    }\n    std::sort(a.begin(), a.end(), [&](const Event& a, const Event& b)\
    \ {\n        return a.x != b.x ? a.x < b.x : a.id == point_id && b.id != point_id;\n\
    \    });\n    std::vector<Event> temp(a.size());\n    std::vector<long long> ans(queries.size()),\
    \ bit(zs.size()+1);\n    const auto update = [&](std::size_t z, long long weight,\
    \ bool remove) {\n        for (; z < bit.size(); z += z & -z) {\n            if\
    \ (remove) bit[z] -= weight;\n            else bit[z] += weight;\n        }\n\
    \    };\n    const auto visit = [&](auto&& self, std::size_t l, std::size_t r)\
    \ -> void {\n        if (r - l < 2) return;\n        const auto m = l + (r-l)\
    \ / 2;\n        self(self,l,m);\n        self(self,m,r);\n        auto i=l;\n\
    \        for (auto j=m;j<r;++j) if (a[j].id != point_id) {\n            while\
    \ (i<m && a[i].y<=a[j].y) {\n                if (a[i].id==point_id) update(a[i].z,a[i].weight,false);\n\
    \                ++i;\n            }\n            long long s=0;\n           \
    \ for (auto z=a[j].z;z;z-=z&-z) s+=bit[z];\n            ans[a[j].id]+=s;\n   \
    \     }\n        for (auto k=l;k<i;++k)\n            if (a[k].id==point_id) update(a[k].z,a[k].weight,true);\n\
    \        std::merge(a.begin()+l,a.begin()+m,a.begin()+m,a.begin()+r,temp.begin()+l,\n\
    \                   [](const Event& a,const Event& b) { return a.y<b.y; });\n\
    \        std::copy(temp.begin()+l,temp.begin()+r,a.begin()+l);\n    };\n    visit(visit,0,a.size());\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ParallelBinarySearch.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelBinarySearch.hpp.html\n\
    #line 4 \"daily/algorithm/ParallelBinarySearch.hpp\"\n#include <limits>\n#include\
    \ <numeric>\n#include <stdexcept>\n#line 9 \"daily/algorithm/ParallelBinarySearch.hpp\"\
    \n\nnamespace eez::daily {\n\n// Prefix t has exactly t applied updates; first\
    \ true is in [0, updates], or updates+1.\ntemplate<class Reset, class Apply, class\
    \ Pred>\nstd::vector<int> parallel_binary_search(int updates, int queries, Reset\
    \ reset, Apply apply, Pred pred) {\n    if (updates < 0 || updates == std::numeric_limits<int>::max()\
    \ || queries < 0)\n        throw std::invalid_argument(\"parallel binary search\
    \ dimensions\");\n    std::vector<int> lo(queries, -1), hi(queries, updates +\
    \ 1);\n    std::vector<std::pair<int, int>> order;\n    order.reserve(queries);\n\
    \    for (;;) {\n        order.clear();\n        for (int q = 0; q < queries;\
    \ ++q) {\n            if (lo[q] + 1 >= hi[q]) continue;\n            const int\
    \ t = std::midpoint(lo[q], hi[q]);\n            order.emplace_back(t, q);\n  \
    \      }\n        if (order.empty()) return hi;\n        std::sort(order.begin(),\
    \ order.end());\n        reset();\n        int done = 0;\n        for (auto [t,\
    \ q] : order) {\n            while (done < t) apply(done++);\n            (pred(q)\
    \ ? hi[q] : lo[q]) = t;\n        }\n    }\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/optimization/MaskSetCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/MaskSetCover.hpp.html\n\
    #line 10 \"daily/optimization/MaskSetCover.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ CoverSet { std::uint32_t mask; long long cost; };\nstruct MaskSetCoverResult\
    \ { long long cost; std::vector<std::size_t> indices; };\n\n// Minimize cost over\
    \ subsets of the given sets, each used at most once.\ninline std::optional<MaskSetCoverResult>\
    \ mask_set_cover(int elements, const std::vector<CoverSet>& sets) {\n    if (elements\
    \ < 0 || elements > 22 || elements >= std::numeric_limits<std::size_t>::digits)\n\
    \        throw std::invalid_argument(\"mask set cover universe\");\n    const\
    \ auto full = (std::size_t{1} << elements) - 1;\n    std::vector<std::optional<long\
    \ long>> dp(full + 1);\n    std::vector<std::vector<bool>> take;\n    take.reserve(sets.size());\n\
    \    dp[0] = 0;\n    for (auto [set, cost] : sets) {\n        if (set > full)\
    \ throw std::invalid_argument(\"mask set cover set\");\n        auto& row = take.emplace_back(full\
    \ + 1);\n        for (std::size_t m = full + 1; m-- > 0;) {\n            auto\
    \ prev = dp[m & ~std::size_t(set)];\n            if (!prev) continue;\n      \
    \      auto cand = *prev + cost;\n            if (!dp[m] || cand < *dp[m]) {\n\
    \                dp[m] = cand;\n                row[m] = true;\n            }\n\
    \        }\n    }\n    if (!dp[full]) return std::nullopt;\n    MaskSetCoverResult\
    \ res{*dp[full], {}};\n    std::size_t remain = full;\n    for (auto i = sets.size();\
    \ i-- > 0;)\n        if (take[i][remain]) {\n            res.indices.push_back(i);\n\
    \            remain &= ~std::size_t(sets[i].mask);\n        }\n    std::reverse(res.indices.begin(),\
    \ res.indices.end());\n    return res;\n}\n} // namespace eez::daily\n#line 6\
    \ \"tests/daily_offline_toolkit.cpp\"\n#include <cassert>\n#line 8 \"tests/daily_offline_toolkit.cpp\"\
    \n#include <random>\n#include <tuple>\n\nint main() {\n    using namespace eez::daily;\n\
    \    std::mt19937 rng(472384);\n    const auto rnd = [&](int n) { return int(rng()\
    \ % n); };\n    for (int rep=0; rep<1400; ++rep) {\n        const int n=rnd(13),\
    \ k=rnd(10);\n        const auto all=(1u<<k)-1;\n        std::vector<CoverSet>\
    \ sets(n);\n        for (auto& s:sets) s={static_cast<unsigned>(rnd(all+1)),rnd(51)-25};\n\
    \        std::optional<long long> best;\n        for (int m=0;m<(1<<n);++m) {\n\
    \            unsigned cover=0;\n            long long cost=0;\n            for\
    \ (int i=0;i<n;++i) if ((m>>i)&1) { cover|=sets[i].mask; cost+=sets[i].cost; }\n\
    \            if (cover==all && (!best || cost<*best)) best=cost;\n        }\n\
    \        auto res=mask_set_cover(k,sets);\n        assert(bool(res)==bool(best));\n\
    \        if (res) {\n            unsigned cover=0;\n            long long cost=0;\n\
    \            assert(std::adjacent_find(res->indices.begin(),res->indices.end())==res->indices.end());\n\
    \            assert(std::is_sorted(res->indices.begin(),res->indices.end()));\n\
    \            for (auto i:res->indices) { cover|=sets[i].mask; cost+=sets[i].cost;\
    \ }\n            assert(cover==all && cost==res->cost && cost==*best);\n     \
    \   }\n    }\n    for (int rep=0; rep<1800; ++rep) {\n        const int n=rnd(130),\
    \ q=rnd(100);\n        std::vector<std::pair<int,int>> edges(n), pairs(q);\n \
    \       for (auto& [x,y]:edges) { x=rnd(8); y=rnd(8); }\n        for (auto& [x,y]:pairs)\
    \ { x=rnd(8); y=rnd(8); }\n        std::vector<int> component(8);\n        int\
    \ processed=0;\n        const auto reset=[&] {\n            for (int i=0;i<8;++i)\
    \ component[i]=i;\n            processed=0;\n        };\n        const auto apply=[&](int\
    \ index) {\n            assert(index==processed++);\n            const auto [x,y]=edges[index];\n\
    \            int a=component[x], b=component[y];\n            for (auto& u:component)\
    \ if (u==a) u=b;\n        };\n        const auto pred=[&](int index) {\n     \
    \       const auto [x,y]=pairs[index];\n            return component[x]==component[y];\n\
    \        };\n        const auto got=parallel_binary_search(n,q,reset,apply,pred);\n\
    \        std::vector<int> want(q,n+1);\n        reset();\n        for (int i=0;i<=n;++i)\
    \ {\n            for (int j=0;j<q;++j) if (pred(j)) want[j]=std::min(want[j],i);\n\
    \            if (i<n) apply(i);\n        }\n        assert(got==want);\n    }\n\
    \    const auto edge = parallel_binary_search(std::numeric_limits<int>::max()-1,0,\n\
    \                                              []{},[](int){},[](int){return true;});\n\
    \    assert(edge.empty());\n    for (int rep=0; rep<2200; ++rep) {\n        auto\
    \ point=[&](int box)->Point3D { return {rnd(box)-5,rnd(box)-5,rnd(box)-5}; };\n\
    \        std::vector<WeightedPoint3D> p(rnd(45));\n        std::vector<Point3D>\
    \ q(rnd(40));\n        for (auto& x:p) x={point(rep%9 ? 11 : 1),rnd(61)-30};\n\
    \        for (auto& x:q) x=point(rep%9 ? 15 : 1);\n        auto got=offline_dominance_3d(p,q);\n\
    \        for (std::size_t i=0;i<q.size();++i) {\n            long long sum=0;\n\
    \            for (auto x:p)\n                if (x.point.x<=q[i].x && x.point.y<=q[i].y\
    \ && x.point.z<=q[i].z) sum+=x.weight;\n            assert(got[i]==sum);\n   \
    \     }\n    }\n    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),\
    \ hi=std::numeric_limits<std::int64_t>::max();\n    auto got=offline_dominance_3d({{{lo,hi,lo},std::numeric_limits<long\
    \ long>::min()},{{hi,lo,hi},5}},\n                                  {{hi,hi,hi},{lo,hi,lo},{hi,lo,hi},{hi,hi,lo}});\n\
    \    assert((got==std::vector<long long>{std::numeric_limits<long long>::min()+5,\n\
    \                                       std::numeric_limits<long long>::min(),5,\n\
    \                                       std::numeric_limits<long long>::min()}));\n\
    \    std::vector<WeightedPoint3D> points(120'000);\n    std::vector<Point3D> queries(points.size());\n\
    \    for(std::size_t i=0;i<points.size();++i) {\n        auto x=static_cast<int>(i);\n\
    \        points[i]={{x,x,x},1};\n        queries[i]={x,x,x};\n    }\n    const\
    \ auto stress=offline_dominance_3d(points,queries);\n    for(std::size_t i=0;i<stress.size();++i)\
    \ assert(stress[i]==static_cast<long long>(i+1));\n    for (int rep=0; rep<1600;\
    \ ++rep) {\n        std::vector<std::vector<int>> arrays(rnd(28));\n        std::vector<std::span<const\
    \ int>> views;\n        std::vector<std::tuple<int,std::size_t,std::size_t>> expected;\n\
    \        auto cmp=[&](int a,int b){return rep%2 ? a<b : a>b;};\n        for (std::size_t\
    \ i=0;i<arrays.size();++i) {\n            auto& v=arrays[i];\n            v.resize(rnd(20));\n\
    \            for (auto& x:v) x=rnd(17)-8;\n            std::sort(v.begin(),v.end(),cmp);\n\
    \            for(std::size_t j=0;j<v.size();++j) expected.emplace_back(v[j],i,j);\n\
    \            views.emplace_back(v);\n        }\n        std::stable_sort(expected.begin(),expected.end(),[&](auto\
    \ a,auto b){\n            return cmp(std::get<0>(a),std::get<0>(b));\n       \
    \ });\n        KWayMerge merge(std::move(views),cmp);\n        for (auto [value,i,j]:expected)\
    \ {\n            auto top=merge.top().value();\n            auto p=merge.pop().value();\n\
    \            assert(top.source==i && p.source==i && top.index==j && p.index==j);\n\
    \            assert(merge.value(p)==value);\n        }\n        assert(merge.empty()\
    \ && !merge.top() && !merge.pop());\n    }\n}\n"
  code: "#include \"../daily/algorithm/KWayMerge.hpp\"\n#include \"../daily/algorithm/OfflineDominance3D.hpp\"\
    \n#include \"../daily/algorithm/ParallelBinarySearch.hpp\"\n#include \"../daily/optimization/MaskSetCover.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <random>\n\
    #include <tuple>\n\nint main() {\n    using namespace eez::daily;\n    std::mt19937\
    \ rng(472384);\n    const auto rnd = [&](int n) { return int(rng() % n); };\n\
    \    for (int rep=0; rep<1400; ++rep) {\n        const int n=rnd(13), k=rnd(10);\n\
    \        const auto all=(1u<<k)-1;\n        std::vector<CoverSet> sets(n);\n \
    \       for (auto& s:sets) s={static_cast<unsigned>(rnd(all+1)),rnd(51)-25};\n\
    \        std::optional<long long> best;\n        for (int m=0;m<(1<<n);++m) {\n\
    \            unsigned cover=0;\n            long long cost=0;\n            for\
    \ (int i=0;i<n;++i) if ((m>>i)&1) { cover|=sets[i].mask; cost+=sets[i].cost; }\n\
    \            if (cover==all && (!best || cost<*best)) best=cost;\n        }\n\
    \        auto res=mask_set_cover(k,sets);\n        assert(bool(res)==bool(best));\n\
    \        if (res) {\n            unsigned cover=0;\n            long long cost=0;\n\
    \            assert(std::adjacent_find(res->indices.begin(),res->indices.end())==res->indices.end());\n\
    \            assert(std::is_sorted(res->indices.begin(),res->indices.end()));\n\
    \            for (auto i:res->indices) { cover|=sets[i].mask; cost+=sets[i].cost;\
    \ }\n            assert(cover==all && cost==res->cost && cost==*best);\n     \
    \   }\n    }\n    for (int rep=0; rep<1800; ++rep) {\n        const int n=rnd(130),\
    \ q=rnd(100);\n        std::vector<std::pair<int,int>> edges(n), pairs(q);\n \
    \       for (auto& [x,y]:edges) { x=rnd(8); y=rnd(8); }\n        for (auto& [x,y]:pairs)\
    \ { x=rnd(8); y=rnd(8); }\n        std::vector<int> component(8);\n        int\
    \ processed=0;\n        const auto reset=[&] {\n            for (int i=0;i<8;++i)\
    \ component[i]=i;\n            processed=0;\n        };\n        const auto apply=[&](int\
    \ index) {\n            assert(index==processed++);\n            const auto [x,y]=edges[index];\n\
    \            int a=component[x], b=component[y];\n            for (auto& u:component)\
    \ if (u==a) u=b;\n        };\n        const auto pred=[&](int index) {\n     \
    \       const auto [x,y]=pairs[index];\n            return component[x]==component[y];\n\
    \        };\n        const auto got=parallel_binary_search(n,q,reset,apply,pred);\n\
    \        std::vector<int> want(q,n+1);\n        reset();\n        for (int i=0;i<=n;++i)\
    \ {\n            for (int j=0;j<q;++j) if (pred(j)) want[j]=std::min(want[j],i);\n\
    \            if (i<n) apply(i);\n        }\n        assert(got==want);\n    }\n\
    \    const auto edge = parallel_binary_search(std::numeric_limits<int>::max()-1,0,\n\
    \                                              []{},[](int){},[](int){return true;});\n\
    \    assert(edge.empty());\n    for (int rep=0; rep<2200; ++rep) {\n        auto\
    \ point=[&](int box)->Point3D { return {rnd(box)-5,rnd(box)-5,rnd(box)-5}; };\n\
    \        std::vector<WeightedPoint3D> p(rnd(45));\n        std::vector<Point3D>\
    \ q(rnd(40));\n        for (auto& x:p) x={point(rep%9 ? 11 : 1),rnd(61)-30};\n\
    \        for (auto& x:q) x=point(rep%9 ? 15 : 1);\n        auto got=offline_dominance_3d(p,q);\n\
    \        for (std::size_t i=0;i<q.size();++i) {\n            long long sum=0;\n\
    \            for (auto x:p)\n                if (x.point.x<=q[i].x && x.point.y<=q[i].y\
    \ && x.point.z<=q[i].z) sum+=x.weight;\n            assert(got[i]==sum);\n   \
    \     }\n    }\n    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),\
    \ hi=std::numeric_limits<std::int64_t>::max();\n    auto got=offline_dominance_3d({{{lo,hi,lo},std::numeric_limits<long\
    \ long>::min()},{{hi,lo,hi},5}},\n                                  {{hi,hi,hi},{lo,hi,lo},{hi,lo,hi},{hi,hi,lo}});\n\
    \    assert((got==std::vector<long long>{std::numeric_limits<long long>::min()+5,\n\
    \                                       std::numeric_limits<long long>::min(),5,\n\
    \                                       std::numeric_limits<long long>::min()}));\n\
    \    std::vector<WeightedPoint3D> points(120'000);\n    std::vector<Point3D> queries(points.size());\n\
    \    for(std::size_t i=0;i<points.size();++i) {\n        auto x=static_cast<int>(i);\n\
    \        points[i]={{x,x,x},1};\n        queries[i]={x,x,x};\n    }\n    const\
    \ auto stress=offline_dominance_3d(points,queries);\n    for(std::size_t i=0;i<stress.size();++i)\
    \ assert(stress[i]==static_cast<long long>(i+1));\n    for (int rep=0; rep<1600;\
    \ ++rep) {\n        std::vector<std::vector<int>> arrays(rnd(28));\n        std::vector<std::span<const\
    \ int>> views;\n        std::vector<std::tuple<int,std::size_t,std::size_t>> expected;\n\
    \        auto cmp=[&](int a,int b){return rep%2 ? a<b : a>b;};\n        for (std::size_t\
    \ i=0;i<arrays.size();++i) {\n            auto& v=arrays[i];\n            v.resize(rnd(20));\n\
    \            for (auto& x:v) x=rnd(17)-8;\n            std::sort(v.begin(),v.end(),cmp);\n\
    \            for(std::size_t j=0;j<v.size();++j) expected.emplace_back(v[j],i,j);\n\
    \            views.emplace_back(v);\n        }\n        std::stable_sort(expected.begin(),expected.end(),[&](auto\
    \ a,auto b){\n            return cmp(std::get<0>(a),std::get<0>(b));\n       \
    \ });\n        KWayMerge merge(std::move(views),cmp);\n        for (auto [value,i,j]:expected)\
    \ {\n            auto top=merge.top().value();\n            auto p=merge.pop().value();\n\
    \            assert(top.source==i && p.source==i && top.index==j && p.index==j);\n\
    \            assert(merge.value(p)==value);\n        }\n        assert(merge.empty()\
    \ && !merge.top() && !merge.pop());\n    }\n}\n"
  dependsOn:
  - daily/algorithm/KWayMerge.hpp
  - daily/algorithm/OfflineDominance3D.hpp
  - daily/algorithm/ParallelBinarySearch.hpp
  - daily/optimization/MaskSetCover.hpp
  isVerificationFile: false
  path: tests/daily_offline_toolkit.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_offline_toolkit.cpp
layout: document
redirect_from:
- /library/tests/daily_offline_toolkit.cpp
- /library/tests/daily_offline_toolkit.cpp.html
title: tests/daily_offline_toolkit.cpp
---
