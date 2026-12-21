---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/IntervalSet.hpp
    title: "\u533A\u9593\u96C6\u5408\uFF08\u8FFD\u52A0\u30FB\u524A\u9664\u30FB\u9023\
      \u7D50\u6210\u5206\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/KSmallestSum.hpp
    title: "\u5C0F\u3055\u3044 k \u500B\u306E\u548C\uFF08\u52D5\u7684\u591A\u91CD\u96C6\
      \u5408\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/MexSet.hpp
    title: "\u591A\u91CD\u96C6\u5408\u306E mex"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/OfflineDistinctCount.hpp
    title: "\u9759\u7684\u533A\u9593\u306E\u7570\u306A\u308B\u5024\u306E\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletMatrix.hpp
    title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
      \uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/IntervalSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalSet.hpp.html\n\
    #include <cassert>\n#include <concepts>\n#include <iterator>\n#include <map>\n\
    #include <optional>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<std::integral\
    \ Int>\nclass IntervalSet {\n    // Maximal nonempty, disjoint, non-adjacent half-open\
    \ components.\n    std::map<Int, Int> ranges_;\n\npublic:\n    const std::map<Int,\
    \ Int>& intervals() const noexcept { return ranges_; }\n\n    std::optional<std::pair<Int,\
    \ Int>> component(Int x) const {\n        auto it = ranges_.upper_bound(x);\n\
    \        if (it == ranges_.begin()) return std::nullopt;\n        --it;\n    \
    \    if (x >= it->second) return std::nullopt;\n        return std::pair{it->first,\
    \ it->second};\n    }\n\n    bool contains(Int x) const { return component(x).has_value();\
    \ }\n    bool covers(Int l, Int r) const {\n        assert(l <= r);\n        const\
    \ auto c = component(l);\n        return l == r || (c && r <= c->second);\n  \
    \  }\n\n    void add(Int l, Int r) {\n        assert(l <= r);\n        if (l ==\
    \ r) return;\n        auto it = ranges_.lower_bound(l);\n        if (it != ranges_.begin()\
    \ && std::prev(it)->second >= l) --it;\n        while (it != ranges_.end() &&\
    \ it->first <= r) {\n            if (it->first < l) l = it->first;\n         \
    \   if (r < it->second) r = it->second;\n            it = ranges_.erase(it);\n\
    \        }\n        ranges_.emplace_hint(it, l, r);\n    }\n\n    void erase(Int\
    \ l, Int r) {\n        assert(l <= r);\n        if (l == r) return;\n        auto\
    \ it = ranges_.lower_bound(l);\n        if (it != ranges_.begin() && std::prev(it)->second\
    \ > l) --it;\n        while (it != ranges_.end() && it->first < r) {\n       \
    \     const auto [a, b] = *it;\n            it = ranges_.erase(it);\n        \
    \    if (a < l) ranges_.emplace_hint(it, a, l);\n            if (r < b) {\n  \
    \              ranges_.emplace_hint(it, r, b);\n                break;\n     \
    \       }\n        }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/KSmallestSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/KSmallestSum.hpp.html\n\
    #include <cstddef>\n#line 5 \"daily/data-structure/KSmallestSum.hpp\"\n#include\
    \ <set>\n\nnamespace eez::daily {\n\ntemplate<class T, class Sum = T>\nclass KSmallestSum\
    \ {\n    std::multiset<T> lo_, hi_;\n    std::size_t k_;\n    Sum sum_{};\n\n\
    \    void balance() {\n        while (lo_.size() > k_) {\n            auto it\
    \ = std::prev(lo_.end());\n            sum_ -= Sum(*it);\n            hi_.insert(lo_.extract(it));\n\
    \        }\n        while (lo_.size() < k_ && !hi_.empty()) {\n            auto\
    \ it = hi_.begin();\n            sum_ += Sum(*it);\n            lo_.insert(hi_.extract(it));\n\
    \        }\n    }\n\npublic:\n    explicit KSmallestSum(std::size_t k = 0) : k_(k)\
    \ {}\n    std::size_t size() const { return lo_.size() + hi_.size(); }\n    std::size_t\
    \ k() const { return k_; }\n    Sum sum() const { return sum_; }\n    void set_k(std::size_t\
    \ k) { k_ = k; balance(); }\n\n    void insert(const T& x) {\n        if (!lo_.empty()\
    \ && !(*std::prev(lo_.end()) < x)) {\n            lo_.insert(x);\n           \
    \ sum_ += Sum(x);\n        } else {\n            hi_.insert(x);\n        }\n \
    \       balance();\n    }\n\n    bool erase_one(const T& x) {\n        if (auto\
    \ it = lo_.find(x); it != lo_.end()) {\n            sum_ -= Sum(*it);\n      \
    \      lo_.erase(it);\n            balance();\n            return true;\n    \
    \    }\n        if (auto it = hi_.find(x); it != hi_.end()) {\n            hi_.erase(it);\n\
    \            return true;\n        }\n        return false;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/data-structure/MexSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/MexSet.hpp.html\n\
    #line 5 \"daily/data-structure/MexSet.hpp\"\n#include <cstdint>\n#line 7 \"daily/data-structure/MexSet.hpp\"\
    \n\nnamespace eez::daily {\n\nclass MexSet {\n    std::map<std::int32_t, std::size_t>\
    \ freq_;\n    IntervalSet<std::int64_t> present_;\n\n    static std::int64_t end_after(std::int32_t\
    \ x) { return std::int64_t(x) + 1; }\n\npublic:\n    void insert(std::int32_t\
    \ x) {\n        if (++freq_[x] == 1 && x >= 0) present_.add(x, end_after(x));\n\
    \    }\n\n    bool erase_one(std::int32_t x) {\n        const auto it = freq_.find(x);\n\
    \        if (it == freq_.end()) return false;\n        if (--it->second == 0)\
    \ {\n            freq_.erase(it);\n            if (x >= 0) present_.erase(x, end_after(x));\n\
    \        }\n        return true;\n    }\n\n    std::size_t count(std::int32_t\
    \ x) const {\n        const auto it = freq_.find(x);\n        return it == freq_.end()\
    \ ? 0 : it->second;\n    }\n\n    std::int64_t mex() const {\n        const auto&\
    \ ranges = present_.intervals();\n        return !ranges.empty() && ranges.begin()->first\
    \ == 0 ? ranges.begin()->second : 0;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/data-structure/OfflineDistinctCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDistinctCount.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 5 \"daily/data-structure/FenwickTree.hpp\"\n#include <stdexcept>\n\
    #line 7 \"daily/data-structure/FenwickTree.hpp\"\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 6 \"daily/data-structure/OfflineDistinctCount.hpp\"\n#include <functional>\n\
    #line 10 \"daily/data-structure/OfflineDistinctCount.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T, class Compare = std::less<T>>\nstd::vector<std::size_t>\
    \ offline_distinct_count(\n    const std::vector<T>& a,\n    const std::vector<std::pair<std::size_t,\
    \ std::size_t>>& queries,\n    Compare compare = Compare{}) {\n    const auto\
    \ n = a.size();\n    const auto end = queries.size();\n    std::vector<std::size_t>\
    \ head(n + 1, end), next(end);\n    for (std::size_t i = 0; i < queries.size();\
    \ ++i) {\n        const auto [l, r] = queries[i];\n        assert(l <= r && r\
    \ <= n);\n        next[i] = head[r];\n        head[r] = i;\n    }\n\n    FenwickTree<std::size_t>\
    \ latest(n);\n    std::map<T, std::size_t, Compare> pos(std::move(compare));\n\
    \    std::vector<std::size_t> answer(queries.size());\n    for (std::size_t i\
    \ = 0; i < n; ++i) {\n        auto [it, fresh] = pos.try_emplace(a[i], i);\n \
    \       if (!fresh) {\n            latest.set(it->second, 0);\n            it->second\
    \ = i;\n        }\n        latest.add(i, 1);\n        for (auto id = head[i +\
    \ 1]; id != end; id = next[id])\n            answer[id] = latest.sum(queries[id].first,\
    \ i + 1);\n    }\n    return answer; // Queries ending at zero are empty and initialized\
    \ to zero.\n}\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/WaveletMatrix.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletMatrix.hpp.html\n\
    #include <algorithm>\n#line 10 \"daily/data-structure/WaveletMatrix.hpp\"\n\n\
    namespace eez::daily {\n\ntemplate<class T>\nclass WaveletMatrix {\n    struct\
    \ Level {\n        std::vector<std::size_t> zeros;\n        std::size_t split;\n\
    \    };\n    std::vector<T> values_;\n    std::vector<Level> levels_;\n    std::size_t\
    \ n_;\n\n    std::size_t id(const T& x) const {\n        return std::lower_bound(values_.begin(),\
    \ values_.end(), x) - values_.begin();\n    }\n\n    void validate(std::size_t\
    \ l, std::size_t r) const {\n        assert(l <= r && r <= n_);\n        (void)l;\n\
    \        (void)r;\n    }\n\npublic:\n    explicit WaveletMatrix(const std::vector<T>&\
    \ a) : values_(a), n_(a.size()) {\n        std::sort(values_.begin(), values_.end());\n\
    \        values_.erase(std::unique(values_.begin(), values_.end(),\n         \
    \                         [](const T& x, const T& y) { return !(x < y) && !(y\
    \ < x); }),\n                      values_.end());\n        if (values_.size()\
    \ <= 1) return;\n        std::vector<std::size_t> ids(n_), next(n_);\n       \
    \ for (std::size_t i = 0; i < n_; ++i) ids[i] = id(a[i]);\n        for (auto bit\
    \ = std::bit_width(values_.size() - 1); bit-- > 0;) {\n            std::vector<std::size_t>\
    \ z(n_ + 1);\n            for (std::size_t i = 0; i < n_; ++i)\n             \
    \   z[i + 1] = z[i] + (((ids[i] >> bit) & 1) == 0);\n            const auto split\
    \ = z.back();\n            std::size_t lo = 0, hi = split;\n            for (auto\
    \ x : ids) next[((x >> bit) & 1) ? hi++ : lo++] = x;\n            ids.swap(next);\n\
    \            levels_.push_back({std::move(z), split});\n        }\n    }\n\n \
    \   std::size_t size() const noexcept { return n_; }\n\n    T kth(std::size_t\
    \ l, std::size_t r, std::size_t k) const {\n        validate(l, r);\n        assert(k\
    \ < r - l);\n        std::size_t code = 0;\n        for (const auto& [z, split]\
    \ : levels_) {\n            const auto zl = z[l], zr = z[r], count = zr - zl;\n\
    \            code <<= 1;\n            if (k < count) {\n                l = zl;\n\
    \                r = zr;\n            } else {\n                k -= count;\n\
    \                code |= 1;\n                l = split + (l - zl);\n         \
    \       r = split + (r - zr);\n            }\n        }\n        return values_[code];\n\
    \    }\n\nprivate:\n    std::size_t less_id(std::size_t l, std::size_t r, std::size_t\
    \ bound) const {\n        if (bound >= values_.size()) return r - l;\n       \
    \ std::size_t answer = 0, bit = levels_.size();\n        for (const auto& [z,\
    \ split] : levels_) {\n            const auto zl = z[l], zr = z[r];\n        \
    \    if ((bound >> --bit) & 1) {\n                answer += zr - zl;\n       \
    \         l = split + (l - zl);\n                r = split + (r - zr);\n     \
    \       } else {\n                l = zl;\n                r = zr;\n         \
    \   }\n        }\n        return answer;\n    }\n\npublic:\n    std::size_t count_less(std::size_t\
    \ l, std::size_t r, const T& x) const {\n        validate(l, r);\n        return\
    \ less_id(l, r, id(x));\n    }\n\n    std::size_t count(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        validate(l, r);\n        const auto b = id(x);\n\
    \        if (b == values_.size() || x < values_[b]) return 0;\n        return\
    \ less_id(l, r, b + 1) - less_id(l, r, b);\n    }\n\n    std::size_t count(std::size_t\
    \ l, std::size_t r, const T& lo, const T& hi) const {\n        validate(l, r);\n\
    \        assert(!(hi < lo));\n        return less_id(l, r, id(hi)) - less_id(l,\
    \ r, id(lo));\n    }\n\n    std::optional<T> predecessor(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        const auto k = count_less(l, r, x);\n      \
    \  return k ? std::optional<T>(kth(l, r, k - 1)) : std::nullopt;\n    }\n\n  \
    \  std::optional<T> successor(std::size_t l, std::size_t r, const T& x) const\
    \ {\n        const auto k = count_less(l, r, x);\n        return k < r - l ? std::optional<T>(kth(l,\
    \ r, k)) : std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n#line 8 \"tests/daily_range_queries_and_sets.cpp\"\
    \n#include <climits>\n#line 10 \"tests/daily_range_queries_and_sets.cpp\"\n#include\
    \ <cstdlib>\n#line 13 \"tests/daily_range_queries_and_sets.cpp\"\n#include <numeric>\n\
    #line 15 \"tests/daily_range_queries_and_sets.cpp\"\n#include <random>\n#line\
    \ 17 \"tests/daily_range_queries_and_sets.cpp\"\n#include <string>\n#line 20 \"\
    tests/daily_range_queries_and_sets.cpp\"\n\nusing namespace eez::daily;\n\nstatic\
    \ void check_sets(std::mt19937& rng) {\n    for (unsigned round = 0; round < 60;\
    \ ++round) {\n        IntervalSet<int> segments;\n        MexSet mex;\n      \
    \  KSmallestSum<int, long long> low;\n        std::vector<bool> points(51);\n\
    \        std::multiset<int> values;\n        std::size_t k = 0;\n        for (int\
    \ t = 0; t < 900; ++t) {\n            int l = int(rng() % 52) - 25, r = int(rng()\
    \ % 52) - 25;\n            if (l > r) std::swap(l, r);\n            const bool\
    \ add = rng() % 2;\n            if (add) segments.add(l, r); else segments.erase(l,\
    \ r);\n            std::fill(points.begin() + (l + 25), points.begin() + (r +\
    \ 25), add);\n            std::map<int, int> expected;\n            for (int i\
    \ = -25; i < 26;) {\n                if (!points[i + 25]) { ++i; continue; }\n\
    \                const auto a = i;\n                while (i < 26 && points[i\
    \ + 25]) ++i;\n                expected.emplace(a, i);\n            }\n      \
    \      assert(segments.intervals() == expected);\n            assert(segments.covers(l,\
    \ r) == std::all_of(points.begin() + (l + 25), points.begin() + (r + 25),\n  \
    \                                                     [](bool x) { return x; }));\n\
    \            const int x = int(rng() % 48) - 8;\n            for (int p = -25;\
    \ p <= 26; ++p) {\n                std::optional<std::pair<int, int>> want;\n\
    \                for (const auto& [a, b] : expected) if (a <= p && p < b) want\
    \ = std::pair{a, b};\n                assert(segments.component(p) == want);\n\
    \                assert(segments.contains(p) == want.has_value());\n         \
    \   }\n            switch (rng() % 5) {\n            case 0: case 1:\n       \
    \         values.insert(x);\n                mex.insert(x);\n                low.insert(x);\n\
    \                break;\n            case 2: case 3: {\n                const\
    \ auto pos = values.find(x);\n                const bool present = pos != values.end();\n\
    \                assert(mex.erase_one(x) == present && low.erase_one(x) == present);\n\
    \                if (present) values.erase(pos);\n                break;\n   \
    \         }\n            case 4:\n                k = rng() % 140;\n         \
    \       low.set_k(k);\n                break;\n            }\n            long\
    \ long sum = 0;\n            std::size_t rem = k;\n            for (int v : values)\
    \ {\n                if (!rem) break;\n                --rem;\n              \
    \  sum += v;\n            }\n            int m = 0;\n            while (values.contains(m))\
    \ ++m;\n            assert(mex.mex() == m && mex.count(x) == values.count(x));\n\
    \            assert(low.sum() == sum && low.size() == values.size() && low.k()\
    \ == k);\n        }\n    }\n    IntervalSet<long long> wide;\n    wide.add(LLONG_MIN,\
    \ LLONG_MAX);\n    wide.erase(-2, 2);\n    assert(wide.covers(LLONG_MIN, -2) &&\
    \ wide.covers(2, LLONG_MAX));\n    assert(!wide.contains(LLONG_MAX) && !wide.contains(0));\n\
    \    wide.add(-2, 2);\n    assert(wide.intervals().size() == 1);\n    MexSet mex;\n\
    \    mex.insert(INT_MAX);\n    mex.insert(INT_MIN);\n    assert(mex.mex() == 0\
    \ && mex.count(INT_MAX) == 1 && mex.erase_one(INT_MIN));\n    KSmallestSum<int,\
    \ long long> low(5);\n    low.insert(INT_MIN);\n    low.insert(INT_MIN);\n   \
    \ assert(low.sum() == 2LL * INT_MIN);\n    low.set_k(0);\n    assert(low.sum()\
    \ == 0);\n}\n\nstatic void check_queries(std::mt19937& rng) {\n    for (unsigned\
    \ t = 0; t < 1200; ++t) {\n        const auto n = t % 113;\n        std::vector<int>\
    \ a(n);\n        for (auto& x : a) x = int(rng() % (1 + t % 53)) - int(t % 31);\n\
    \        if (n > 2 && t % 3 == 0) { a.front() = INT_MIN; a.back() = INT_MAX; }\n\
    \        const WaveletMatrix wm(a);\n        assert(wm.size() == n);\n       \
    \ std::vector<std::pair<std::size_t, std::size_t>> qs;\n        std::vector<std::size_t>\
    \ want_distinct;\n        for (int j = 0; j < 95; ++j) {\n            auto l =\
    \ rng() % (n + 1), r = rng() % (n + 1);\n            if (l > r) std::swap(l, r);\n\
    \            qs.emplace_back(l, r);\n            std::vector<int> sorted(a.begin()\
    \ + l, a.begin() + r);\n            std::sort(sorted.begin(), sorted.end());\n\
    \            want_distinct.push_back(std::set<int>(sorted.begin(), sorted.end()).size());\n\
    \            for (std::size_t k = 0; k < sorted.size(); ++k) assert(wm.kth(l,\
    \ r, k) == sorted[k]);\n            int x = int(rng() % 81) - 40, y = int(rng()\
    \ % 81) - 40;\n            if (x > y) std::swap(x, y);\n            if (j % 4\
    \ == 0) x = INT_MIN;\n            if (j % 4 == 1) y = INT_MAX;\n            const\
    \ auto lo = std::lower_bound(sorted.begin(), sorted.end(), x);\n            const\
    \ auto hi = std::lower_bound(sorted.begin(), sorted.end(), y);\n            assert(wm.count(l,\
    \ r, x) == std::size_t(std::count(sorted.begin(), sorted.end(), x)));\n      \
    \      assert(wm.count_less(l, r, x) == std::size_t(lo - sorted.begin()));\n \
    \           assert(wm.count(l, r, x, y) == std::size_t(hi - lo));\n          \
    \  assert(wm.predecessor(l, r, x) == (lo == sorted.begin() ? std::nullopt : std::optional<int>(*std::prev(lo))));\n\
    \            assert(wm.successor(l, r, x) == (lo == sorted.end() ? std::nullopt\
    \ : std::optional<int>(*lo)));\n        }\n        assert(offline_distinct_count(a,\
    \ qs) == want_distinct);\n    }\n    const std::vector<std::string> names{\"a\"\
    , \"\", \"ab\", \"a\"};\n    const WaveletMatrix wm(names);\n    assert(wm.kth(0,\
    \ 4, 0).empty() && wm.count(0, 4, std::string(\"a\")) == 2);\n    const auto abs_less\
    \ = [](int a, int b) { return std::abs(a) < std::abs(b); };\n    assert(offline_distinct_count(std::vector{2,\
    \ -2, 3}, {{0, 3}}, abs_less)[0] == 2);\n}\n\nint main() {\n    std::mt19937 rng(550919);\n\
    \    check_sets(rng);\n    check_queries(rng);\n}\n"
  code: "#include \"../daily/data-structure/IntervalSet.hpp\"\n#include \"../daily/data-structure/KSmallestSum.hpp\"\
    \n#include \"../daily/data-structure/MexSet.hpp\"\n#include \"../daily/data-structure/OfflineDistinctCount.hpp\"\
    \n#include \"../daily/data-structure/WaveletMatrix.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <climits>\n#include <cstddef>\n#include <cstdlib>\n\
    #include <functional>\n#include <map>\n#include <numeric>\n#include <optional>\n\
    #include <random>\n#include <set>\n#include <string>\n#include <utility>\n#include\
    \ <vector>\n\nusing namespace eez::daily;\n\nstatic void check_sets(std::mt19937&\
    \ rng) {\n    for (unsigned round = 0; round < 60; ++round) {\n        IntervalSet<int>\
    \ segments;\n        MexSet mex;\n        KSmallestSum<int, long long> low;\n\
    \        std::vector<bool> points(51);\n        std::multiset<int> values;\n \
    \       std::size_t k = 0;\n        for (int t = 0; t < 900; ++t) {\n        \
    \    int l = int(rng() % 52) - 25, r = int(rng() % 52) - 25;\n            if (l\
    \ > r) std::swap(l, r);\n            const bool add = rng() % 2;\n           \
    \ if (add) segments.add(l, r); else segments.erase(l, r);\n            std::fill(points.begin()\
    \ + (l + 25), points.begin() + (r + 25), add);\n            std::map<int, int>\
    \ expected;\n            for (int i = -25; i < 26;) {\n                if (!points[i\
    \ + 25]) { ++i; continue; }\n                const auto a = i;\n             \
    \   while (i < 26 && points[i + 25]) ++i;\n                expected.emplace(a,\
    \ i);\n            }\n            assert(segments.intervals() == expected);\n\
    \            assert(segments.covers(l, r) == std::all_of(points.begin() + (l +\
    \ 25), points.begin() + (r + 25),\n                                          \
    \             [](bool x) { return x; }));\n            const int x = int(rng()\
    \ % 48) - 8;\n            for (int p = -25; p <= 26; ++p) {\n                std::optional<std::pair<int,\
    \ int>> want;\n                for (const auto& [a, b] : expected) if (a <= p\
    \ && p < b) want = std::pair{a, b};\n                assert(segments.component(p)\
    \ == want);\n                assert(segments.contains(p) == want.has_value());\n\
    \            }\n            switch (rng() % 5) {\n            case 0: case 1:\n\
    \                values.insert(x);\n                mex.insert(x);\n         \
    \       low.insert(x);\n                break;\n            case 2: case 3: {\n\
    \                const auto pos = values.find(x);\n                const bool\
    \ present = pos != values.end();\n                assert(mex.erase_one(x) == present\
    \ && low.erase_one(x) == present);\n                if (present) values.erase(pos);\n\
    \                break;\n            }\n            case 4:\n                k\
    \ = rng() % 140;\n                low.set_k(k);\n                break;\n    \
    \        }\n            long long sum = 0;\n            std::size_t rem = k;\n\
    \            for (int v : values) {\n                if (!rem) break;\n      \
    \          --rem;\n                sum += v;\n            }\n            int m\
    \ = 0;\n            while (values.contains(m)) ++m;\n            assert(mex.mex()\
    \ == m && mex.count(x) == values.count(x));\n            assert(low.sum() == sum\
    \ && low.size() == values.size() && low.k() == k);\n        }\n    }\n    IntervalSet<long\
    \ long> wide;\n    wide.add(LLONG_MIN, LLONG_MAX);\n    wide.erase(-2, 2);\n \
    \   assert(wide.covers(LLONG_MIN, -2) && wide.covers(2, LLONG_MAX));\n    assert(!wide.contains(LLONG_MAX)\
    \ && !wide.contains(0));\n    wide.add(-2, 2);\n    assert(wide.intervals().size()\
    \ == 1);\n    MexSet mex;\n    mex.insert(INT_MAX);\n    mex.insert(INT_MIN);\n\
    \    assert(mex.mex() == 0 && mex.count(INT_MAX) == 1 && mex.erase_one(INT_MIN));\n\
    \    KSmallestSum<int, long long> low(5);\n    low.insert(INT_MIN);\n    low.insert(INT_MIN);\n\
    \    assert(low.sum() == 2LL * INT_MIN);\n    low.set_k(0);\n    assert(low.sum()\
    \ == 0);\n}\n\nstatic void check_queries(std::mt19937& rng) {\n    for (unsigned\
    \ t = 0; t < 1200; ++t) {\n        const auto n = t % 113;\n        std::vector<int>\
    \ a(n);\n        for (auto& x : a) x = int(rng() % (1 + t % 53)) - int(t % 31);\n\
    \        if (n > 2 && t % 3 == 0) { a.front() = INT_MIN; a.back() = INT_MAX; }\n\
    \        const WaveletMatrix wm(a);\n        assert(wm.size() == n);\n       \
    \ std::vector<std::pair<std::size_t, std::size_t>> qs;\n        std::vector<std::size_t>\
    \ want_distinct;\n        for (int j = 0; j < 95; ++j) {\n            auto l =\
    \ rng() % (n + 1), r = rng() % (n + 1);\n            if (l > r) std::swap(l, r);\n\
    \            qs.emplace_back(l, r);\n            std::vector<int> sorted(a.begin()\
    \ + l, a.begin() + r);\n            std::sort(sorted.begin(), sorted.end());\n\
    \            want_distinct.push_back(std::set<int>(sorted.begin(), sorted.end()).size());\n\
    \            for (std::size_t k = 0; k < sorted.size(); ++k) assert(wm.kth(l,\
    \ r, k) == sorted[k]);\n            int x = int(rng() % 81) - 40, y = int(rng()\
    \ % 81) - 40;\n            if (x > y) std::swap(x, y);\n            if (j % 4\
    \ == 0) x = INT_MIN;\n            if (j % 4 == 1) y = INT_MAX;\n            const\
    \ auto lo = std::lower_bound(sorted.begin(), sorted.end(), x);\n            const\
    \ auto hi = std::lower_bound(sorted.begin(), sorted.end(), y);\n            assert(wm.count(l,\
    \ r, x) == std::size_t(std::count(sorted.begin(), sorted.end(), x)));\n      \
    \      assert(wm.count_less(l, r, x) == std::size_t(lo - sorted.begin()));\n \
    \           assert(wm.count(l, r, x, y) == std::size_t(hi - lo));\n          \
    \  assert(wm.predecessor(l, r, x) == (lo == sorted.begin() ? std::nullopt : std::optional<int>(*std::prev(lo))));\n\
    \            assert(wm.successor(l, r, x) == (lo == sorted.end() ? std::nullopt\
    \ : std::optional<int>(*lo)));\n        }\n        assert(offline_distinct_count(a,\
    \ qs) == want_distinct);\n    }\n    const std::vector<std::string> names{\"a\"\
    , \"\", \"ab\", \"a\"};\n    const WaveletMatrix wm(names);\n    assert(wm.kth(0,\
    \ 4, 0).empty() && wm.count(0, 4, std::string(\"a\")) == 2);\n    const auto abs_less\
    \ = [](int a, int b) { return std::abs(a) < std::abs(b); };\n    assert(offline_distinct_count(std::vector{2,\
    \ -2, 3}, {{0, 3}}, abs_less)[0] == 2);\n}\n\nint main() {\n    std::mt19937 rng(550919);\n\
    \    check_sets(rng);\n    check_queries(rng);\n}\n"
  dependsOn:
  - daily/data-structure/IntervalSet.hpp
  - daily/data-structure/KSmallestSum.hpp
  - daily/data-structure/MexSet.hpp
  - daily/data-structure/OfflineDistinctCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/WaveletMatrix.hpp
  isVerificationFile: false
  path: tests/daily_range_queries_and_sets.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_range_queries_and_sets.cpp
layout: document
redirect_from:
- /library/tests/daily_range_queries_and_sets.cpp
- /library/tests/daily_range_queries_and_sets.cpp.html
title: tests/daily_range_queries_and_sets.cpp
---
