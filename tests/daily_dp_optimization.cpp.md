---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/BoundedKnapsack.hpp
    title: "\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
  - icon: ':warning:'
    path: daily/dp/DivideConquerDP.hpp
    title: "\u5206\u5272\u7D71\u6CBB DP \u6700\u9069\u5316\uFF08\u6700\u5DE6\u6700\
      \u5C0F\u4F4D\u7F6E\u304C\u5358\u8ABF\u306A\u884C\u5217\uFF09"
  - icon: ':warning:'
    path: daily/dp/KnuthOptimization.hpp
    title: "Knuth\u6700\u9069\u5316\u306B\u3088\u308B\u533A\u9593\u5206\u5272DP"
  - icon: ':warning:'
    path: daily/optimization/MonotoneConvexHullTrick.hpp
    title: "\u5358\u8ABF\u306A\u76F4\u7DDA\u8FFD\u52A0\u3068\u6700\u5C0F\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/BoundedKnapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/BoundedKnapsack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <deque>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct BoundedKnapsackItem\
    \ { int weight, count; long long value; };\n\n// Maximum value for every upper-bound\
    \ capacity, with an empty choice allowed.\ninline std::vector<long long> bounded_knapsack(const\
    \ std::vector<BoundedKnapsackItem>& items, int capacity) {\n    if (capacity <\
    \ 0) throw std::invalid_argument(\"bounded knapsack capacity\");\n    std::vector<long\
    \ long> dp;\n    if (!std::in_range<std::size_t>(capacity) || static_cast<std::size_t>(capacity)\
    \ >= dp.max_size())\n        throw std::length_error(\"bounded knapsack capacity\"\
    );\n    const auto c = static_cast<std::size_t>(capacity);\n    dp.resize(c +\
    \ 1);\n    long long bonus = 0;\n    for (auto [weight, count, value] : items)\
    \ {\n        if (weight < 0 || count < 0) throw std::invalid_argument(\"bounded\
    \ knapsack item\");\n        if (count == 0 || value <= 0 || weight > capacity)\
    \ continue;\n        if (weight == 0) {\n            bonus += value * count;\n\
    \            continue;\n        }\n        const auto w = static_cast<std::size_t>(weight);\n\
    \        const auto limit = static_cast<std::size_t>(std::min(count, capacity));\n\
    \        std::deque<std::pair<std::size_t, long long>> q;\n        for (std::size_t\
    \ r = 0; r < w; ++r) {\n            q.clear();\n            for (std::size_t t\
    \ = 0; t <= (c - r) / w; ++t) {\n                const auto j = r + t * w;\n \
    \               while (!q.empty() && t - q.front().first > limit) q.pop_front();\n\
    \                const auto evaluate = [&](const auto& e) {\n                \
    \    return e.second + value * static_cast<long long>(t - e.first);\n        \
    \        };\n                while (!q.empty() && evaluate(q.back()) <= dp[j])\
    \ q.pop_back();\n                q.emplace_back(t, dp[j]);\n                dp[j]\
    \ = evaluate(q.front());\n            }\n        }\n    }\n    for (auto& d :\
    \ dp) d += bonus;\n    return dp;\n}\n} // namespace eez::daily\n#line 2 \"daily/dp/DivideConquerDP.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/DivideConquerDP.hpp.html\n#line\
    \ 6 \"daily/dp/DivideConquerDP.hpp\"\n\nnamespace eez::daily {\n\n// Returns the\
    \ leftmost minimum column of each row.\n// The leftmost minima must be nondecreasing\
    \ in row order.\ntemplate<class Value>\nstd::vector<int> monotone_row_minima(int\
    \ rows, int cols, Value value) {\n    if (rows < 0 || cols < 0 || (rows && !cols))\n\
    \        throw std::invalid_argument(\"monotone row minima dimensions\");\n  \
    \  std::vector<int> opt(rows);\n    const auto visit = [&](auto&& self, int top,\
    \ int bottom, int lo, int hi) -> void {\n        if (top == bottom) return;\n\
    \        const int mid = top + (bottom - top) / 2;\n        int best = lo;\n \
    \       auto cost = value(mid, lo);\n        for (int k = lo + 1; k < hi; ++k)\
    \ {\n            auto candidate = value(mid, k);\n            if (candidate <\
    \ cost) {\n                cost = candidate;\n                best = k;\n    \
    \        }\n        }\n        opt[mid] = best;\n        self(self, top, mid,\
    \ lo, best + 1);\n        self(self, mid + 1, bottom, best, hi);\n    };\n   \
    \ visit(visit, 0, rows, 0, cols);\n    return opt;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/dp/KnuthOptimization.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/KnuthOptimization.hpp.html\n\
    #line 7 \"daily/dp/KnuthOptimization.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T> struct KnuthResult {\n    std::vector<std::vector<T>> dp;\n    std::vector<std::vector<int>>\
    \ split;\n};\n\n// dp[l][r] = cost(l,r) + min_{l<k<r}(dp[l][k]+dp[k][r]); intervals\
    \ [l,r).\n// Optimal split (leftmost tie) must satisfy the Knuth monotonicity\
    \ property.\ntemplate<class T, class Cost>\nKnuthResult<T> knuth_optimization(int\
    \ n, Cost cost) {\n    if (n < 0) throw std::invalid_argument(\"knuth size\");\n\
    \    const auto d = static_cast<std::size_t>(n) + 1;\n    KnuthResult<T> result{std::vector(d,\
    \ std::vector<T>(d)),\n                           std::vector(d, std::vector<int>(d,\
    \ -1))};\n    auto& [dp, opt] = result;\n    for (std::size_t l = 0; l + 1 < d;\
    \ ++l) opt[l][l + 1] = static_cast<int>(l + 1);\n    for (std::size_t len = 2;\
    \ len < d; ++len)\n        for (std::size_t l = 0; l + len < d; ++l) {\n     \
    \       const std::size_t r = l + len;\n            int lo = std::max(static_cast<int>(l)\
    \ + 1, opt[l][r - 1]);\n            const int hi = std::min(static_cast<int>(r)\
    \ - 1, opt[l + 1][r]);\n            if (lo > hi) throw std::invalid_argument(\"\
    empty Knuth split range\");\n            opt[l][r] = lo;\n            T best =\
    \ dp[l][lo] + dp[lo][r];\n            for (int k = lo + 1; k <= hi; ++k) {\n \
    \               T v = dp[l][k] + dp[k][r];\n                if (v < best) {\n\
    \                    best = v;\n                    opt[l][r] = k;\n         \
    \       }\n            }\n            dp[l][r] = best + cost(static_cast<int>(l),\
    \ static_cast<int>(r));\n        }\n    return result;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/optimization/MonotoneConvexHullTrick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/MonotoneConvexHullTrick.hpp.html\n\
    #line 4 \"daily/optimization/MonotoneConvexHullTrick.hpp\"\n#include <cstdint>\n\
    #line 6 \"daily/optimization/MonotoneConvexHullTrick.hpp\"\n#include <optional>\n\
    #line 8 \"daily/optimization/MonotoneConvexHullTrick.hpp\"\n\nnamespace eez::daily\
    \ {\n\nclass MonotoneConvexHullTrick {\n    struct Line { std::int64_t a, b; std::size_t\
    \ id; };\n    static constexpr std::int64_t limit = 1'000'000'000;\n    std::deque<Line>\
    \ hull_;\n    std::size_t size_ = 0;\n    std::optional<std::int64_t> last_x_;\n\
    \    static bool outside(std::int64_t x) { return x < -limit || x > limit; }\n\
    \    static std::int64_t eval(Line l, std::int64_t x) { return l.a * x + l.b;\
    \ }\n    static bool redundant(Line x, Line y, Line z) {\n        return (y.b\
    \ - x.b) * (y.a - z.a) >= (z.b - y.b) * (x.a - y.a);\n    }\n\npublic:\n    struct\
    \ Minimum { std::int64_t value; std::size_t id; };\n\n    // Slopes must be nonincreasing.\
    \ IDs follow order of insertion.\n    std::size_t add(std::int64_t a, std::int64_t\
    \ b) {\n        if (outside(a) || outside(b) || (!hull_.empty() && a > hull_.back().a))\n\
    \            throw std::invalid_argument(\"monotone CHT line\");\n        const\
    \ Line line{a, b, size_++};\n        if (!hull_.empty() && a == hull_.back().a)\
    \ {\n            if (b >= hull_.back().b) return line.id;\n            hull_.pop_back();\n\
    \        }\n        while (hull_.size() >= 2 && redundant(hull_[hull_.size() -\
    \ 2], hull_.back(), line))\n            hull_.pop_back();\n        hull_.push_back(line);\n\
    \        return line.id;\n    }\n\n    // Query x values must be nondecreasing.\
    \ Equal values select the earliest ID.\n    std::optional<Minimum> query(std::int64_t\
    \ x) {\n        if (outside(x) || (last_x_ && x < *last_x_))\n            throw\
    \ std::invalid_argument(\"monotone CHT query\");\n        last_x_ = x;\n     \
    \   while (hull_.size() >= 2 && eval(hull_[1], x) < eval(hull_[0], x))\n     \
    \       hull_.pop_front();\n        if (hull_.empty()) return std::nullopt;\n\
    \        return Minimum{eval(hull_.front(), x), hull_.front().id};\n    }\n};\n\
    } // namespace eez::daily\n#line 6 \"tests/daily_dp_optimization.cpp\"\n#include\
    \ <cassert>\n#line 8 \"tests/daily_dp_optimization.cpp\"\n#include <random>\n\n\
    int main() {\n    using namespace eez::daily;\n    std::mt19937 rng(38);\n   \
    \ auto rand = [&](int n) { return int(rng() % n); };\n    for (int rep = 0; rep\
    \ < 1500; ++rep) {\n        int rows = rand(130), cols = rand(130) + 1;\n    \
    \    std::vector<int> centers(rows), bias(cols);\n        for (int& x : centers)\
    \ x = rand(cols * 4) - cols;\n        for (int& x : bias) x = rand(120) - 60;\n\
    \        std::sort(centers.begin(), centers.end());\n        auto val = [&](int\
    \ i, int j) { int d = j - centers[i]; return d*d + bias[j]; };\n        auto got\
    \ = monotone_row_minima(rows, cols, val);\n        for (int i = 0; i < rows; ++i)\
    \ {\n            int best = 0;\n            for (int j = 1; j < cols; ++j) if\
    \ (val(i,j) < val(i,best)) best = j;\n            assert(got[i] == best);\n  \
    \      }\n    }\n    std::size_t queries = 0;\n    auto many = monotone_row_minima(1\
    \ << 15, 1 << 16, [&](int i, int j) {\n        ++queries;\n        auto d = std::int64_t(2\
    \ * i) - j;\n        return d * d;\n    });\n    for (std::size_t i = 0; i < many.size();\
    \ ++i) assert(many[i] == int(2*i));\n    assert(queries < 1'250'000);\n    for\
    \ (int rep = 0; rep < 1200; ++rep) {\n        const int n = rand(35);\n      \
    \  std::vector<long long> prefix(n+1);\n        for (int i = 0; i < n; ++i) prefix[i+1]\
    \ = prefix[i] + rand(rep % 3 ? 30 : 1);\n        auto cost = [&](int l, int r)\
    \ { return prefix[r] - prefix[l]; };\n        auto res = knuth_optimization<long\
    \ long>(n, cost);\n        std::vector slow(n+1, std::vector<long long>(n+1));\n\
    \        for (int len=2; len<=n; ++len) for (int l=0; l+len<=n; ++l) {\n     \
    \       int r=l+len, opt=l+1;\n            for (int k=l+2; k<r; ++k)\n       \
    \         if (slow[l][k]+slow[k][r] < slow[l][opt]+slow[opt][r]) opt=k;\n    \
    \        slow[l][r]=slow[l][opt]+slow[opt][r]+cost(l,r);\n            assert(res.dp[l][r]==slow[l][r]\
    \ && res.split[l][r]==opt);\n        }\n    }\n    for (int rep = 0; rep < 2200;\
    \ ++rep) {\n        const int n = rand(12), w = rand(70);\n        std::vector<BoundedKnapsackItem>\
    \ items(n);\n        std::vector<long long> slow(w+1);\n        for (auto& item\
    \ : items) {\n            item={rand(30),rand(8),rand(71)-11};\n            auto\
    \ [a,count,v]=item;\n            auto next=slow;\n            for(int c=0;c<=w;++c)\
    \ for(int k=1;k<=count && a*k<=c;++k)\n                next[c]=std::max(next[c],slow[c-k*a]+k*v);\n\
    \            slow.swap(next);\n        }\n        assert(bounded_knapsack(items,w)==slow);\n\
    \    }\n    const auto wide = bounded_knapsack({{1,1,9'000'000'000'000'000'000LL}},1000);\n\
    \    assert(wide.front()==0 && wide.back()==9'000'000'000'000'000'000LL);\n  \
    \  const auto stress = bounded_knapsack({{1,1'000'000'000,2},{0,4,3}},1'000'000);\n\
    \    assert(stress.front()==12 && stress.back()==2'000'012);\n    for (int rep\
    \ = 0; rep < 2400; ++rep) {\n        MonotoneConvexHullTrick hull;\n        std::vector<std::pair<long\
    \ long,long long>> lines;\n        long long a=30, x=-120;\n        for (int i=0;i<100;++i)\
    \ {\n            if (rand(3)) {\n                a-=rand(3);\n               \
    \ long long b=rand(rep % 2 == 0 ? 300 : 2)-1;\n                assert(hull.add(a,b)==lines.size());\n\
    \                lines.emplace_back(a,b);\n            } else {\n            \
    \    x+=rand(6);\n                auto best=hull.query(x);\n                assert(bool(best)==!lines.empty());\n\
    \                if (!best) continue;\n                std::pair<long long,std::size_t>\
    \ slow{lines.front().first*x+lines.front().second,0};\n                for(std::size_t\
    \ k=1;k<lines.size();++k)\n                    slow=std::min(slow,{lines[k].first*x+lines[k].second,k});\n\
    \                assert(best->value==slow.first && best->id==slow.second);\n \
    \           }\n        }\n    }\n    MonotoneConvexHullTrick extremes;\n    extremes.add(1'000'000'000,1'000'000'000);\n\
    \    extremes.add(0,0);\n    extremes.add(-1'000'000'000,1'000'000'000);\n   \
    \ assert(extremes.query(-1'000'000'000)->id==0);\n    assert(extremes.query(-1)->id==0);\n\
    \    assert(extremes.query(1)->id==1);\n    assert(extremes.query(1'000'000'000)->id==2);\n\
    }\n"
  code: "#include \"../daily/dp/BoundedKnapsack.hpp\"\n#include \"../daily/dp/DivideConquerDP.hpp\"\
    \n#include \"../daily/dp/KnuthOptimization.hpp\"\n#include \"../daily/optimization/MonotoneConvexHullTrick.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <random>\n\
    \nint main() {\n    using namespace eez::daily;\n    std::mt19937 rng(38);\n \
    \   auto rand = [&](int n) { return int(rng() % n); };\n    for (int rep = 0;\
    \ rep < 1500; ++rep) {\n        int rows = rand(130), cols = rand(130) + 1;\n\
    \        std::vector<int> centers(rows), bias(cols);\n        for (int& x : centers)\
    \ x = rand(cols * 4) - cols;\n        for (int& x : bias) x = rand(120) - 60;\n\
    \        std::sort(centers.begin(), centers.end());\n        auto val = [&](int\
    \ i, int j) { int d = j - centers[i]; return d*d + bias[j]; };\n        auto got\
    \ = monotone_row_minima(rows, cols, val);\n        for (int i = 0; i < rows; ++i)\
    \ {\n            int best = 0;\n            for (int j = 1; j < cols; ++j) if\
    \ (val(i,j) < val(i,best)) best = j;\n            assert(got[i] == best);\n  \
    \      }\n    }\n    std::size_t queries = 0;\n    auto many = monotone_row_minima(1\
    \ << 15, 1 << 16, [&](int i, int j) {\n        ++queries;\n        auto d = std::int64_t(2\
    \ * i) - j;\n        return d * d;\n    });\n    for (std::size_t i = 0; i < many.size();\
    \ ++i) assert(many[i] == int(2*i));\n    assert(queries < 1'250'000);\n    for\
    \ (int rep = 0; rep < 1200; ++rep) {\n        const int n = rand(35);\n      \
    \  std::vector<long long> prefix(n+1);\n        for (int i = 0; i < n; ++i) prefix[i+1]\
    \ = prefix[i] + rand(rep % 3 ? 30 : 1);\n        auto cost = [&](int l, int r)\
    \ { return prefix[r] - prefix[l]; };\n        auto res = knuth_optimization<long\
    \ long>(n, cost);\n        std::vector slow(n+1, std::vector<long long>(n+1));\n\
    \        for (int len=2; len<=n; ++len) for (int l=0; l+len<=n; ++l) {\n     \
    \       int r=l+len, opt=l+1;\n            for (int k=l+2; k<r; ++k)\n       \
    \         if (slow[l][k]+slow[k][r] < slow[l][opt]+slow[opt][r]) opt=k;\n    \
    \        slow[l][r]=slow[l][opt]+slow[opt][r]+cost(l,r);\n            assert(res.dp[l][r]==slow[l][r]\
    \ && res.split[l][r]==opt);\n        }\n    }\n    for (int rep = 0; rep < 2200;\
    \ ++rep) {\n        const int n = rand(12), w = rand(70);\n        std::vector<BoundedKnapsackItem>\
    \ items(n);\n        std::vector<long long> slow(w+1);\n        for (auto& item\
    \ : items) {\n            item={rand(30),rand(8),rand(71)-11};\n            auto\
    \ [a,count,v]=item;\n            auto next=slow;\n            for(int c=0;c<=w;++c)\
    \ for(int k=1;k<=count && a*k<=c;++k)\n                next[c]=std::max(next[c],slow[c-k*a]+k*v);\n\
    \            slow.swap(next);\n        }\n        assert(bounded_knapsack(items,w)==slow);\n\
    \    }\n    const auto wide = bounded_knapsack({{1,1,9'000'000'000'000'000'000LL}},1000);\n\
    \    assert(wide.front()==0 && wide.back()==9'000'000'000'000'000'000LL);\n  \
    \  const auto stress = bounded_knapsack({{1,1'000'000'000,2},{0,4,3}},1'000'000);\n\
    \    assert(stress.front()==12 && stress.back()==2'000'012);\n    for (int rep\
    \ = 0; rep < 2400; ++rep) {\n        MonotoneConvexHullTrick hull;\n        std::vector<std::pair<long\
    \ long,long long>> lines;\n        long long a=30, x=-120;\n        for (int i=0;i<100;++i)\
    \ {\n            if (rand(3)) {\n                a-=rand(3);\n               \
    \ long long b=rand(rep % 2 == 0 ? 300 : 2)-1;\n                assert(hull.add(a,b)==lines.size());\n\
    \                lines.emplace_back(a,b);\n            } else {\n            \
    \    x+=rand(6);\n                auto best=hull.query(x);\n                assert(bool(best)==!lines.empty());\n\
    \                if (!best) continue;\n                std::pair<long long,std::size_t>\
    \ slow{lines.front().first*x+lines.front().second,0};\n                for(std::size_t\
    \ k=1;k<lines.size();++k)\n                    slow=std::min(slow,{lines[k].first*x+lines[k].second,k});\n\
    \                assert(best->value==slow.first && best->id==slow.second);\n \
    \           }\n        }\n    }\n    MonotoneConvexHullTrick extremes;\n    extremes.add(1'000'000'000,1'000'000'000);\n\
    \    extremes.add(0,0);\n    extremes.add(-1'000'000'000,1'000'000'000);\n   \
    \ assert(extremes.query(-1'000'000'000)->id==0);\n    assert(extremes.query(-1)->id==0);\n\
    \    assert(extremes.query(1)->id==1);\n    assert(extremes.query(1'000'000'000)->id==2);\n\
    }\n"
  dependsOn:
  - daily/dp/BoundedKnapsack.hpp
  - daily/dp/DivideConquerDP.hpp
  - daily/dp/KnuthOptimization.hpp
  - daily/optimization/MonotoneConvexHullTrick.hpp
  isVerificationFile: false
  path: tests/daily_dp_optimization.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dp_optimization.cpp
layout: document
redirect_from:
- /library/tests/daily_dp_optimization.cpp
- /library/tests/daily_dp_optimization.cpp.html
title: tests/daily_dp_optimization.cpp
---
