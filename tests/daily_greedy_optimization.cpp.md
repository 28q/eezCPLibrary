---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/DeadlineScheduling.hpp
    title: "\u7DE0\u5207\u5185\u306B\u5B9F\u65BD\u3067\u304D\u308B\u4ED5\u4E8B\u306E\
      \u6700\u5927\u500B\u6570"
  - icon: ':warning:'
    path: daily/optimization/HuffmanTree.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u306E\u4E8C\u5206\u30DE\u30FC\u30B8\u6728"
  - icon: ':warning:'
    path: daily/optimization/KSmallestSubsetSums.hpp
    title: "\u90E8\u5206\u96C6\u5408\u548C\u306E\u5C0F\u3055\u3044\u65B9\u304B\u3089\
      K\u500B"
  - icon: ':warning:'
    path: daily/optimization/WeightedIntervalScheduling.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u533A\u9593\u30B9\u30B1\u30B8\u30E5\u30FC\u30EA\
      \u30F3\u30B0"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/DeadlineScheduling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/DeadlineScheduling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <numeric>\n#include <queue>\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct DeadlineJob { long long duration, deadline; };\n\
    struct DeadlineSchedule { long long finish; std::vector<std::size_t> indices;\
    \ };\n\n// One machine, time starts at 0, no release dates. Keep the maximum number\
    \ of jobs on time.\ninline DeadlineSchedule deadline_scheduling(const std::vector<DeadlineJob>&\
    \ jobs) {\n    std::vector<std::size_t> order(jobs.size());\n    std::iota(order.begin(),\
    \ order.end(), std::size_t{0});\n    for (auto [p,d] : jobs)\n        if (p <\
    \ 0 || d < 0) throw std::invalid_argument(\"negative duration or deadline\");\n\
    \    std::sort(order.begin(), order.end(), [&](auto i, auto j) {\n        return\
    \ std::tie(jobs[i].deadline, i) < std::tie(jobs[j].deadline, j);\n    });\n  \
    \  std::priority_queue<std::pair<long long, std::size_t>> queue;\n    std::vector<bool>\
    \ keep(jobs.size());\n    long long finish = 0;\n    for (auto i : order) {\n\
    \        const auto [p,d] = jobs[i];\n        if (p > d - finish) {\n        \
    \    if (queue.empty() || queue.top().first <= p) continue;\n            auto\
    \ [drop,j] = queue.top();\n            queue.pop();\n            keep[j] = false;\n\
    \            finish -= drop;\n        }\n        finish += p;\n        keep[i]\
    \ = true;\n        queue.emplace(p,i);\n    }\n    DeadlineSchedule result{finish,\
    \ {}};\n    result.indices.reserve(queue.size());\n    for (auto i : order) if\
    \ (keep[i]) result.indices.push_back(i);\n    return result;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/optimization/HuffmanTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/HuffmanTree.hpp.html\n\
    #line 4 \"daily/optimization/HuffmanTree.hpp\"\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#line 11 \"daily/optimization/HuffmanTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct HuffmanTree {\n    static constexpr auto none = std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::uint64_t weight; std::size_t left = none, right = none;\
    \ };\n    std::vector<Node> nodes;\n    std::vector<std::size_t> length;\n   \
    \ std::size_t root = none;\n    std::uint64_t cost = 0;\n};\n\n// Leaf i is the\
    \ i-th symbol. Internal nodes are appended in merge order.\ninline HuffmanTree\
    \ huffman_tree(const std::vector<std::uint64_t>& weights) {\n    HuffmanTree out;\n\
    \    using Entry = std::pair<std::uint64_t, std::size_t>;\n    std::vector<Entry>\
    \ leaves;\n    leaves.reserve(weights.size());\n    if (weights.size() > (out.nodes.max_size()\
    \ + 1) / 2)\n        throw std::length_error(\"Huffman tree too large\");\n  \
    \  if (!weights.empty()) out.nodes.reserve(weights.size() * 2 - 1);\n    for (std::size_t\
    \ i = 0; i < weights.size(); ++i) {\n        leaves.emplace_back(weights[i],i);\n\
    \        out.nodes.push_back({weights[i]});\n    }\n    std::priority_queue<Entry,\
    \ std::vector<Entry>, std::greater<>> queue(std::greater<>{}, std::move(leaves));\n\
    \    constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n    while\
    \ (queue.size() > 1) {\n        const auto [w,i] = queue.top(); queue.pop();\n\
    \        const auto [v,j] = queue.top(); queue.pop();\n        if (v > max - w\
    \ || w + v > max - out.cost)\n            throw std::overflow_error(\"Huffman\
    \ objective outside uint64\");\n        out.cost += w + v;\n        queue.emplace(w\
    \ + v,out.nodes.size());\n        out.nodes.push_back({w + v,i,j});\n    }\n \
    \   if (queue.empty()) return out;\n    out.root = queue.top().second;\n    std::vector<std::size_t>\
    \ depth(out.nodes.size());\n    for (std::size_t i = out.nodes.size(); i-- > weights.size();)\
    \ {\n        auto node = out.nodes[i];\n        depth[node.left] = depth[node.right]\
    \ = depth[i] + 1;\n    }\n    out.length.assign(depth.begin(), depth.begin() +\
    \ weights.size());\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/optimization/KSmallestSubsetSums.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/KSmallestSubsetSums.hpp.html\n\
    #line 12 \"daily/optimization/KSmallestSubsetSums.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Enumerates by multiplicity of index subsets. Includes the empty subset.\n\
    inline std::vector<std::int64_t> k_smallest_subset_sums(const std::vector<std::int64_t>&\
    \ a,\n                                                        std::size_t k) {\n\
    \    if (k == 0) return {};\n    constexpr auto max = std::uint64_t(std::numeric_limits<std::int64_t>::max());\n\
    \    std::uint64_t neg = 0, pos = 0;\n    std::vector<std::uint64_t> cost;\n \
    \   cost.reserve(a.size());\n    for (auto x : a) {\n        auto mag = x < 0\
    \ ? std::uint64_t(-(x + 1)) + 1 : std::uint64_t(x);\n        auto& total = x <\
    \ 0 ? neg : pos;\n        auto limit = x < 0 ? max + 1 : max;\n        if (mag\
    \ > limit - total) throw std::overflow_error(\"subset sums outside int64\");\n\
    \        total += mag;\n        cost.push_back(mag);\n    }\n    const auto apply\
    \ = [&](std::uint64_t diff) {\n        return diff >= neg ? static_cast<std::int64_t>(diff\
    \ - neg)\n                           : -1 - static_cast<std::int64_t>(neg - diff\
    \ - 1);\n    };\n    std::vector<std::int64_t> out{apply(0)};\n    if (cost.empty()\
    \ || k == 1) return out;\n    std::sort(cost.begin(), cost.end());\n    using\
    \ State = std::pair<std::uint64_t, std::size_t>;\n    std::priority_queue<State,\
    \ std::vector<State>, std::greater<>> queue;\n    queue.emplace(cost[0],0);\n\
    \    while (out.size() < k && !queue.empty()) {\n        auto [d,i] = queue.top();\n\
    \        queue.pop();\n        out.push_back(apply(d));\n        if (i + 1 < cost.size())\
    \ {\n            queue.emplace(d + cost[i + 1], i + 1);\n            queue.emplace(d\
    \ - cost[i] + cost[i + 1], i + 1);\n        }\n    }\n    return out;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/optimization/WeightedIntervalScheduling.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedIntervalScheduling.hpp.html\n\
    #line 10 \"daily/optimization/WeightedIntervalScheduling.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WeightedInterval { long long start, end, value; };\nstruct WeightedIntervalSchedule\
    \ { long long value; std::vector<std::size_t> indices; };\n\n// Select pairwise\
    \ disjoint half-open intervals; touching endpoints are allowed.\ninline WeightedIntervalSchedule\
    \ weighted_interval_scheduling(const std::vector<WeightedInterval>& intervals)\
    \ {\n    const auto n = intervals.size();\n    std::vector<std::size_t> order(n);\n\
    \    std::iota(order.begin(), order.end(), std::size_t{0});\n    for (const auto&\
    \ x : intervals)\n        if (x.start >= x.end) throw std::invalid_argument(\"\
    interval must have positive length\");\n    std::sort(order.begin(), order.end(),\
    \ [&](auto i, auto j) {\n        const auto& a = intervals[i];\n        const\
    \ auto& b = intervals[j];\n        return std::tie(a.end, a.start, i) < std::tie(b.end,\
    \ b.start, j);\n    });\n    std::vector<long long> ends, dp(n + 1);\n    std::vector<std::size_t>\
    \ prev(n + 1);\n    ends.reserve(n);\n    for (std::size_t i = 0; i < n; ++i)\
    \ {\n        const auto [l,r,v] = intervals[order[i]];\n        const auto p =\
    \ std::upper_bound(ends.begin(), ends.end(), l) - ends.begin();\n        if (v\
    \ > 0 && dp[p] > std::numeric_limits<long long>::max() - v)\n            throw\
    \ std::overflow_error(\"weighted interval objective\");\n        const auto take\
    \ = v > 0 ? dp[p] + v : 0;\n        dp[i + 1] = dp[i];\n        prev[i + 1] =\
    \ i;\n        if (take > dp[i]) {\n            dp[i + 1] = take;\n           \
    \ prev[i + 1] = static_cast<std::size_t>(p);\n        }\n        ends.push_back(r);\n\
    \    }\n    WeightedIntervalSchedule res{dp[n], {}};\n    for (auto i = n; i;\
    \ i = prev[i])\n        if (dp[i] != dp[i - 1]) res.indices.push_back(order[i\
    \ - 1]);\n    std::reverse(res.indices.begin(), res.indices.end());\n    return\
    \ res;\n}\n} // namespace eez::daily\n#line 6 \"tests/daily_greedy_optimization.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 10 \"tests/daily_greedy_optimization.cpp\"\
    \n#include <random>\n\nint main() {\n    using namespace eez::daily;\n    std::mt19937\
    \ rng(67942);\n    auto rand = [&](int n) { return int(rng()%n); };\n    for (int\
    \ rep=0;rep<1700;++rep) {\n        const int n=rand(13);\n        std::vector<WeightedInterval>\
    \ a(n);\n        for (auto& x:a) { x.start=rand(37)-10; x.end=x.start+1+rand(11);\
    \ x.value=rand(35)-10; }\n        const auto got=weighted_interval_scheduling(a);\n\
    \        long long best=0;\n        for (unsigned m=0;m<(1u<<n);++m) {\n     \
    \       bool ok=true;\n            long long val=0;\n            for (int i=0;i<n;++i)\
    \ if (m>>i&1) {\n                val+=a[i].value;\n                for (int j=0;j<i;++j)\
    \ if (m>>j&1)\n                    ok &= a[i].start>=a[j].end || a[j].start>=a[i].end;\n\
    \            }\n            if (ok) best=std::max(best,val);\n        }\n    \
    \    long long sum=0, end=std::numeric_limits<long long>::min();\n        for\
    \ (auto i:got.indices) {\n            assert(end<=a[i].start);\n            end=a[i].end;\n\
    \            sum+=a[i].value;\n        }\n        assert(got.value==best && got.value==sum);\n\
    \    }\n    for (int rep=0;rep<1600;++rep) {\n        const int n=rand(13);\n\
    \        std::vector<DeadlineJob> a(n);\n        for (auto& x:a) x={rand(12),rand(46)};\n\
    \        const auto res=deadline_scheduling(a);\n        std::vector<int> order(n);\n\
    \        std::iota(order.begin(),order.end(),0);\n        std::sort(order.begin(),order.end(),[&](int\
    \ i,int j){return a[i].deadline<a[j].deadline;});\n        int best=0;\n     \
    \   for (unsigned m=0;m<(1u<<n);++m) {\n            if (std::popcount(m)<=best)\
    \ continue;\n            long long t=0;\n            bool ok=true;\n         \
    \   for(int i:order) if (m>>i&1) {t+=a[i].duration;ok&=t<=a[i].deadline;}\n  \
    \          if(ok) best=std::popcount(m);\n        }\n        long long finish=0;\n\
    \        for (auto i:res.indices) { finish+=a[i].duration; assert(finish<=a[i].deadline);\
    \ }\n        assert(res.finish==finish && res.indices.size()==static_cast<std::size_t>(best));\n\
    \    }\n    constexpr auto max=std::numeric_limits<long long>::max();\n    bool\
    \ wrong_value=false;\n    try { (void)weighted_interval_scheduling({{0,1,max},{1,2,1}});\
    \ }\n    catch (const std::overflow_error&) { wrong_value=true; }\n    assert(wrong_value);\n\
    \    auto deadline=deadline_scheduling({{max,max},{max,max},{1,max},{0,max}});\n\
    \    assert(deadline.indices.size()==2 && deadline.finish==1);\n    constexpr\
    \ auto lo=std::numeric_limits<std::int64_t>::min(), hi=std::numeric_limits<std::int64_t>::max();\n\
    \    assert((k_smallest_subset_sums({lo,hi},10)==std::vector<std::int64_t>{lo,-1,0,hi}));\n\
    \    assert((k_smallest_subset_sums({lo,hi,0},8)==std::vector<std::int64_t>{lo,lo,-1,-1,0,0,hi,hi}));\n\
    \    bool overflow_sums=false;\n    try { (void)k_smallest_subset_sums({lo,-1},2);\
    \ }\n    catch (const std::overflow_error&) { overflow_sums=true; }\n    assert(overflow_sums);\n\
    \    for (int rep=0;rep<2000;++rep) {\n        const int n=rand(14);\n       \
    \ const auto k=static_cast<std::size_t>(rand((1<<n)+3));\n        std::vector<std::int64_t>\
    \ a(n);\n        for (auto& x:a) x=rand(29)-14;\n        std::vector<std::int64_t>\
    \ expected(1<<n);\n        for (unsigned m=1;m<(1u<<n);++m) expected[m]=expected[m&(m-1)]+a[std::countr_zero(m)];\n\
    \        std::sort(expected.begin(),expected.end());\n        expected.resize(std::min(k,expected.size()));\n\
    \        assert(k_smallest_subset_sums(a,k)==expected);\n    }\n    auto zeros=k_smallest_subset_sums(std::vector<std::int64_t>(180'000),180'000);\n\
    \    assert(zeros.size()==180'000 && std::all_of(zeros.begin(),zeros.end(),[](auto\
    \ x){return x==0;}));\n    for (int rep=0;rep<800;++rep) {\n        int n=rand(9);\n\
    \        std::vector<std::uint64_t> weights(n);\n        for (auto& x:weights)\
    \ x=rand(31);\n        const auto res=huffman_tree(weights);\n        std::vector<std::uint64_t>\
    \ dp(1<<n), sw(1<<n);\n        for(unsigned m=1;m<(1u<<n);++m) {\n           \
    \ sw[m]=sw[m&(m-1)]+weights[std::countr_zero(m)];\n            if(std::has_single_bit(m))\
    \ continue;\n            auto best=std::numeric_limits<std::uint64_t>::max();\n\
    \            for (auto s=(m-1)&m;s;s=(s-1)&m) best=std::min(best,dp[s]+dp[m^s]);\n\
    \            dp[m]=best+sw[m];\n        }\n        assert(res.cost==dp.back());\n\
    \        assert(res.length.size()==weights.size());\n        if(n==0) { assert(res.root==HuffmanTree::none\
    \ && res.nodes.empty()); continue; }\n        assert(res.root==res.nodes.size()-1\
    \ && res.nodes.size()==static_cast<std::size_t>(2*n-1));\n        std::vector<int>\
    \ depth(res.nodes.size(),-1), q{static_cast<int>(res.root)};\n        depth[q[0]]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i) {\n            auto at=q[i];\n  \
    \          const auto p=res.nodes[at];\n            if(at<n) { assert(p.left==HuffmanTree::none\
    \ && p.right==HuffmanTree::none); continue; }\n            assert(p.left<static_cast<std::size_t>(at)\
    \ && p.right<static_cast<std::size_t>(at));\n            assert(depth[p.left]==-1\
    \ && depth[p.right]==-1);\n            depth[p.left]=depth[p.right]=depth[at]+1;\n\
    \            q.push_back(static_cast<int>(p.left));\n            q.push_back(static_cast<int>(p.right));\n\
    \        }\n        assert(q.size()==res.nodes.size());\n        std::uint64_t\
    \ got=0;\n        for(int i=0;i<n;++i) { assert(res.length[i]==static_cast<std::size_t>(depth[i]));\
    \ got+=weights[i]*res.length[i]; }\n        assert(got==res.cost);\n    }\n  \
    \  bool overflow=false;\n    try { (void)huffman_tree({std::numeric_limits<std::uint64_t>::max(),1});\
    \ }\n    catch (const std::overflow_error&) { overflow=true; }\n    assert(overflow);\n\
    \    auto huge=huffman_tree(std::vector<std::uint64_t>(200'000,1));\n    assert(huge.nodes.size()==399'999\
    \ && huge.cost==3'537'856);\n}\n"
  code: "#include \"../daily/optimization/DeadlineScheduling.hpp\"\n#include \"../daily/optimization/HuffmanTree.hpp\"\
    \n#include \"../daily/optimization/KSmallestSubsetSums.hpp\"\n#include \"../daily/optimization/WeightedIntervalScheduling.hpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <limits>\n\
    #include <numeric>\n#include <random>\n\nint main() {\n    using namespace eez::daily;\n\
    \    std::mt19937 rng(67942);\n    auto rand = [&](int n) { return int(rng()%n);\
    \ };\n    for (int rep=0;rep<1700;++rep) {\n        const int n=rand(13);\n  \
    \      std::vector<WeightedInterval> a(n);\n        for (auto& x:a) { x.start=rand(37)-10;\
    \ x.end=x.start+1+rand(11); x.value=rand(35)-10; }\n        const auto got=weighted_interval_scheduling(a);\n\
    \        long long best=0;\n        for (unsigned m=0;m<(1u<<n);++m) {\n     \
    \       bool ok=true;\n            long long val=0;\n            for (int i=0;i<n;++i)\
    \ if (m>>i&1) {\n                val+=a[i].value;\n                for (int j=0;j<i;++j)\
    \ if (m>>j&1)\n                    ok &= a[i].start>=a[j].end || a[j].start>=a[i].end;\n\
    \            }\n            if (ok) best=std::max(best,val);\n        }\n    \
    \    long long sum=0, end=std::numeric_limits<long long>::min();\n        for\
    \ (auto i:got.indices) {\n            assert(end<=a[i].start);\n            end=a[i].end;\n\
    \            sum+=a[i].value;\n        }\n        assert(got.value==best && got.value==sum);\n\
    \    }\n    for (int rep=0;rep<1600;++rep) {\n        const int n=rand(13);\n\
    \        std::vector<DeadlineJob> a(n);\n        for (auto& x:a) x={rand(12),rand(46)};\n\
    \        const auto res=deadline_scheduling(a);\n        std::vector<int> order(n);\n\
    \        std::iota(order.begin(),order.end(),0);\n        std::sort(order.begin(),order.end(),[&](int\
    \ i,int j){return a[i].deadline<a[j].deadline;});\n        int best=0;\n     \
    \   for (unsigned m=0;m<(1u<<n);++m) {\n            if (std::popcount(m)<=best)\
    \ continue;\n            long long t=0;\n            bool ok=true;\n         \
    \   for(int i:order) if (m>>i&1) {t+=a[i].duration;ok&=t<=a[i].deadline;}\n  \
    \          if(ok) best=std::popcount(m);\n        }\n        long long finish=0;\n\
    \        for (auto i:res.indices) { finish+=a[i].duration; assert(finish<=a[i].deadline);\
    \ }\n        assert(res.finish==finish && res.indices.size()==static_cast<std::size_t>(best));\n\
    \    }\n    constexpr auto max=std::numeric_limits<long long>::max();\n    bool\
    \ wrong_value=false;\n    try { (void)weighted_interval_scheduling({{0,1,max},{1,2,1}});\
    \ }\n    catch (const std::overflow_error&) { wrong_value=true; }\n    assert(wrong_value);\n\
    \    auto deadline=deadline_scheduling({{max,max},{max,max},{1,max},{0,max}});\n\
    \    assert(deadline.indices.size()==2 && deadline.finish==1);\n    constexpr\
    \ auto lo=std::numeric_limits<std::int64_t>::min(), hi=std::numeric_limits<std::int64_t>::max();\n\
    \    assert((k_smallest_subset_sums({lo,hi},10)==std::vector<std::int64_t>{lo,-1,0,hi}));\n\
    \    assert((k_smallest_subset_sums({lo,hi,0},8)==std::vector<std::int64_t>{lo,lo,-1,-1,0,0,hi,hi}));\n\
    \    bool overflow_sums=false;\n    try { (void)k_smallest_subset_sums({lo,-1},2);\
    \ }\n    catch (const std::overflow_error&) { overflow_sums=true; }\n    assert(overflow_sums);\n\
    \    for (int rep=0;rep<2000;++rep) {\n        const int n=rand(14);\n       \
    \ const auto k=static_cast<std::size_t>(rand((1<<n)+3));\n        std::vector<std::int64_t>\
    \ a(n);\n        for (auto& x:a) x=rand(29)-14;\n        std::vector<std::int64_t>\
    \ expected(1<<n);\n        for (unsigned m=1;m<(1u<<n);++m) expected[m]=expected[m&(m-1)]+a[std::countr_zero(m)];\n\
    \        std::sort(expected.begin(),expected.end());\n        expected.resize(std::min(k,expected.size()));\n\
    \        assert(k_smallest_subset_sums(a,k)==expected);\n    }\n    auto zeros=k_smallest_subset_sums(std::vector<std::int64_t>(180'000),180'000);\n\
    \    assert(zeros.size()==180'000 && std::all_of(zeros.begin(),zeros.end(),[](auto\
    \ x){return x==0;}));\n    for (int rep=0;rep<800;++rep) {\n        int n=rand(9);\n\
    \        std::vector<std::uint64_t> weights(n);\n        for (auto& x:weights)\
    \ x=rand(31);\n        const auto res=huffman_tree(weights);\n        std::vector<std::uint64_t>\
    \ dp(1<<n), sw(1<<n);\n        for(unsigned m=1;m<(1u<<n);++m) {\n           \
    \ sw[m]=sw[m&(m-1)]+weights[std::countr_zero(m)];\n            if(std::has_single_bit(m))\
    \ continue;\n            auto best=std::numeric_limits<std::uint64_t>::max();\n\
    \            for (auto s=(m-1)&m;s;s=(s-1)&m) best=std::min(best,dp[s]+dp[m^s]);\n\
    \            dp[m]=best+sw[m];\n        }\n        assert(res.cost==dp.back());\n\
    \        assert(res.length.size()==weights.size());\n        if(n==0) { assert(res.root==HuffmanTree::none\
    \ && res.nodes.empty()); continue; }\n        assert(res.root==res.nodes.size()-1\
    \ && res.nodes.size()==static_cast<std::size_t>(2*n-1));\n        std::vector<int>\
    \ depth(res.nodes.size(),-1), q{static_cast<int>(res.root)};\n        depth[q[0]]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i) {\n            auto at=q[i];\n  \
    \          const auto p=res.nodes[at];\n            if(at<n) { assert(p.left==HuffmanTree::none\
    \ && p.right==HuffmanTree::none); continue; }\n            assert(p.left<static_cast<std::size_t>(at)\
    \ && p.right<static_cast<std::size_t>(at));\n            assert(depth[p.left]==-1\
    \ && depth[p.right]==-1);\n            depth[p.left]=depth[p.right]=depth[at]+1;\n\
    \            q.push_back(static_cast<int>(p.left));\n            q.push_back(static_cast<int>(p.right));\n\
    \        }\n        assert(q.size()==res.nodes.size());\n        std::uint64_t\
    \ got=0;\n        for(int i=0;i<n;++i) { assert(res.length[i]==static_cast<std::size_t>(depth[i]));\
    \ got+=weights[i]*res.length[i]; }\n        assert(got==res.cost);\n    }\n  \
    \  bool overflow=false;\n    try { (void)huffman_tree({std::numeric_limits<std::uint64_t>::max(),1});\
    \ }\n    catch (const std::overflow_error&) { overflow=true; }\n    assert(overflow);\n\
    \    auto huge=huffman_tree(std::vector<std::uint64_t>(200'000,1));\n    assert(huge.nodes.size()==399'999\
    \ && huge.cost==3'537'856);\n}\n"
  dependsOn:
  - daily/optimization/DeadlineScheduling.hpp
  - daily/optimization/HuffmanTree.hpp
  - daily/optimization/KSmallestSubsetSums.hpp
  - daily/optimization/WeightedIntervalScheduling.hpp
  isVerificationFile: false
  path: tests/daily_greedy_optimization.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_greedy_optimization.cpp
layout: document
redirect_from:
- /library/tests/daily_greedy_optimization.cpp
- /library/tests/daily_greedy_optimization.cpp.html
title: tests/daily_greedy_optimization.cpp
---
