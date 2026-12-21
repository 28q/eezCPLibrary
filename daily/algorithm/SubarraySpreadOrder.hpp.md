---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_subarray_spread_order.cpp
    title: tests/daily_subarray_spread_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySpreadOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySpreadOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubarraySpreadOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySpreadOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// A window's spread is max(window)-min(window),\
    \ compared as an unsigned integer.\nclass SubarraySpreadOrder {\npublic:\n   \
    \ using Value = std::int64_t;\n    using Count = std::uint64_t;\n    using Spread\
    \ = std::uint64_t;\n    struct Range {\n        std::size_t left, right;\n   \
    \     friend bool operator==(const Range&, const Range&) = default;\n    };\n\
    \    struct Witness {\n        Spread spread;\n        Range range;\n        friend\
    \ bool operator==(const Witness&, const Witness&) = default;\n    };\n\nprivate:\n\
    \    static constexpr auto unlimited = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<Value> a_;\n    Spread maximum_ = 0;\n\n    struct Queues {\n\
    \        std::vector<std::size_t> low,high;\n        explicit Queues(std::size_t\
    \ n) { low.reserve(n); high.reserve(n); }\n    };\n    static Spread distance(Value\
    \ low, Value high) { return Spread(high)-Spread(low); }\n    static void check_lengths(std::size_t\
    \ lo, std::size_t hi) {\n        if (!lo || lo > hi) throw std::invalid_argument(\"\
    subarray spread lengths\");\n    }\n    static Count row_count(std::size_t len,\
    \ std::size_t lo, std::size_t hi) {\n        return len < lo ? 0 : std::min(len,hi)-lo+1;\n\
    \    }\n\n    template<class Visit>\n    void scan(Spread bound, Queues& q, Visit\
    \ visit) const {\n        q.low.clear();\n        q.high.clear();\n        std::size_t\
    \ lh = 0, hh = 0, r = 0;\n        for (std::size_t l = 0; l < size(); ++l) {\n\
    \            while (r < size()) {\n                const auto x = a_[r];\n   \
    \             if (l < r && distance(std::min(x,a_[q.low[lh]]),\n             \
    \                         std::max(x,a_[q.high[hh]])) > bound) break;\n      \
    \          while (lh < q.low.size() && a_[q.low.back()] >= x) q.low.pop_back();\n\
    \                while (hh < q.high.size() && a_[q.high.back()] <= x) q.high.pop_back();\n\
    \                q.low.push_back(r);\n                q.high.push_back(r);\n \
    \               ++r;\n            }\n            if (!visit(l,r)) return;\n  \
    \          if (q.low[lh] == l) ++lh;\n            if (q.high[hh] == l) ++hh;\n\
    \        }\n    }\n    Count count(Spread bound, std::size_t lo, std::size_t hi,\
    \ Queues& q) const {\n        if (bound >= maximum_) return total(lo,hi);\n  \
    \      Count n = 0;\n        scan(bound,q,[&](auto l, auto r) { n += row_count(r-l,lo,hi);\
    \ return true; });\n        return n;\n    }\n    Count total(std::size_t lo,\
    \ std::size_t hi) const {\n        if (lo > size()) return 0;\n        hi = std::min(hi,size());\n\
    \        return Count(hi-lo+1)*(Count(size()-lo+1)+Count(size()-hi+1))/2;\n  \
    \  }\n\npublic:\n    explicit SubarraySpreadOrder(std::vector<Value> values) :\
    \ a_(std::move(values)) {\n        if (a_.size() > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"subarray spread size\");\n        if (!a_.empty())\
    \ {\n            const auto [lo,hi] = std::minmax_element(a_.begin(),a_.end());\n\
    \            maximum_ = distance(*lo,*hi);\n        }\n    }\n    std::size_t\
    \ size() const { return a_.size(); }\n\n    Count count_at_most(Spread bound,\
    \ std::size_t min_len = 1, std::size_t max_len = unlimited) const {\n        check_lengths(min_len,max_len);\n\
    \        if (min_len > size()) return 0;\n        if (bound >= maximum_) return\
    \ total(min_len,max_len);\n        Queues q(size());\n        return count(bound,min_len,max_len,q);\n\
    \    }\n    Count count_band(Spread lo, Spread hi, std::size_t min_len = 1,\n\
    \                     std::size_t max_len = unlimited) const {\n        check_lengths(min_len,max_len);\n\
    \        if (lo > hi || lo > maximum_ || min_len > size()) return 0;\n       \
    \ if (!lo && hi >= maximum_) return total(min_len,max_len);\n        Queues q(size());\n\
    \        return count(hi,min_len,max_len,q) - (lo ? count(lo-1,min_len,max_len,q)\
    \ : 0);\n    }\n    std::optional<Range> longest_at_most(Spread bound, std::size_t\
    \ min_len = 1,\n                                         std::size_t max_len =\
    \ unlimited) const {\n        check_lengths(min_len,max_len);\n        if (min_len\
    \ > size()) return std::nullopt;\n        if (bound >= maximum_) return Range{0,std::min(size(),max_len)};\n\
    \        Queues q(size());\n        std::optional<Range> best;\n        scan(bound,q,[&](auto\
    \ l,auto r) {\n            const auto len = std::min(r-l,max_len);\n         \
    \   if (len >= min_len && (!best || len > best->right-best->left)) best = Range{l,l+len};\n\
    \            return true;\n        });\n        return best;\n    }\n    std::optional<Count>\
    \ rank_of(std::size_t l, std::size_t r, std::size_t min_len = 1,\n           \
    \                      std::size_t max_len = unlimited) const {\n        check_lengths(min_len,max_len);\n\
    \        if (l >= r || r > size()) throw std::out_of_range(\"subarray spread interval\"\
    );\n        if (r-l < min_len || r-l > max_len) return std::nullopt;\n       \
    \ const auto [mn,mx] = std::minmax_element(a_.begin()+l,a_.begin()+r);\n     \
    \   const auto w = distance(*mn,*mx);\n        Queues q(size());\n        std::vector<Count>\
    \ previous(l+1);\n        Count ans = 0;\n        if (w) scan(w-1,q,[&](auto i,auto\
    \ end) {\n            const auto n = row_count(end-i,min_len,max_len);\n     \
    \       if (i <= l) previous[i] = n;\n            ans += n;\n            return\
    \ true;\n        });\n        scan(w,q,[&](auto i,auto end) {\n            if\
    \ (i == l) return false;\n            ans += row_count(end-i,min_len,max_len)-previous[i];\n\
    \            return true;\n        });\n        return ans + (r-l-min_len)-previous[l];\n\
    \    }\n    std::optional<Witness> kth(Count k, std::size_t min_len = 1,\n   \
    \                            std::size_t max_len = unlimited) const {\n      \
    \  check_lengths(min_len,max_len);\n        if (k >= total(min_len,max_len)) return\
    \ std::nullopt;\n        Queues q(size());\n        Spread lo = 0, hi = maximum_;\n\
    \        while (lo < hi) {\n            const auto m = std::midpoint(lo,hi);\n\
    \            if (count(m,min_len,max_len,q) > k) hi = m;\n            else lo\
    \ = m+1;\n        }\n        std::vector<Count> previous(size());\n        if\
    \ (lo) scan(lo-1,q,[&](auto l,auto r) {\n            previous[l] = row_count(r-l,min_len,max_len);\n\
    \            k -= previous[l];\n            return true;\n        });\n      \
    \  std::optional<Witness> ans;\n        scan(lo,q,[&](auto l,auto r) {\n     \
    \       const auto n = row_count(r-l,min_len,max_len)-previous[l];\n         \
    \   if (k >= n) { k -= n; return true; }\n            ans = Witness{lo,{l,l+min_len+std::size_t(previous[l]+k)}};\n\
    \            return false;\n        });\n        return ans;\n    }\n};\n\n} \
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySpreadOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySpreadOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// A window's spread is max(window)-min(window),\
    \ compared as an unsigned integer.\nclass SubarraySpreadOrder {\npublic:\n   \
    \ using Value = std::int64_t;\n    using Count = std::uint64_t;\n    using Spread\
    \ = std::uint64_t;\n    struct Range {\n        std::size_t left, right;\n   \
    \     friend bool operator==(const Range&, const Range&) = default;\n    };\n\
    \    struct Witness {\n        Spread spread;\n        Range range;\n        friend\
    \ bool operator==(const Witness&, const Witness&) = default;\n    };\n\nprivate:\n\
    \    static constexpr auto unlimited = std::numeric_limits<std::size_t>::max();\n\
    \    std::vector<Value> a_;\n    Spread maximum_ = 0;\n\n    struct Queues {\n\
    \        std::vector<std::size_t> low,high;\n        explicit Queues(std::size_t\
    \ n) { low.reserve(n); high.reserve(n); }\n    };\n    static Spread distance(Value\
    \ low, Value high) { return Spread(high)-Spread(low); }\n    static void check_lengths(std::size_t\
    \ lo, std::size_t hi) {\n        if (!lo || lo > hi) throw std::invalid_argument(\"\
    subarray spread lengths\");\n    }\n    static Count row_count(std::size_t len,\
    \ std::size_t lo, std::size_t hi) {\n        return len < lo ? 0 : std::min(len,hi)-lo+1;\n\
    \    }\n\n    template<class Visit>\n    void scan(Spread bound, Queues& q, Visit\
    \ visit) const {\n        q.low.clear();\n        q.high.clear();\n        std::size_t\
    \ lh = 0, hh = 0, r = 0;\n        for (std::size_t l = 0; l < size(); ++l) {\n\
    \            while (r < size()) {\n                const auto x = a_[r];\n   \
    \             if (l < r && distance(std::min(x,a_[q.low[lh]]),\n             \
    \                         std::max(x,a_[q.high[hh]])) > bound) break;\n      \
    \          while (lh < q.low.size() && a_[q.low.back()] >= x) q.low.pop_back();\n\
    \                while (hh < q.high.size() && a_[q.high.back()] <= x) q.high.pop_back();\n\
    \                q.low.push_back(r);\n                q.high.push_back(r);\n \
    \               ++r;\n            }\n            if (!visit(l,r)) return;\n  \
    \          if (q.low[lh] == l) ++lh;\n            if (q.high[hh] == l) ++hh;\n\
    \        }\n    }\n    Count count(Spread bound, std::size_t lo, std::size_t hi,\
    \ Queues& q) const {\n        if (bound >= maximum_) return total(lo,hi);\n  \
    \      Count n = 0;\n        scan(bound,q,[&](auto l, auto r) { n += row_count(r-l,lo,hi);\
    \ return true; });\n        return n;\n    }\n    Count total(std::size_t lo,\
    \ std::size_t hi) const {\n        if (lo > size()) return 0;\n        hi = std::min(hi,size());\n\
    \        return Count(hi-lo+1)*(Count(size()-lo+1)+Count(size()-hi+1))/2;\n  \
    \  }\n\npublic:\n    explicit SubarraySpreadOrder(std::vector<Value> values) :\
    \ a_(std::move(values)) {\n        if (a_.size() > std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"subarray spread size\");\n        if (!a_.empty())\
    \ {\n            const auto [lo,hi] = std::minmax_element(a_.begin(),a_.end());\n\
    \            maximum_ = distance(*lo,*hi);\n        }\n    }\n    std::size_t\
    \ size() const { return a_.size(); }\n\n    Count count_at_most(Spread bound,\
    \ std::size_t min_len = 1, std::size_t max_len = unlimited) const {\n        check_lengths(min_len,max_len);\n\
    \        if (min_len > size()) return 0;\n        if (bound >= maximum_) return\
    \ total(min_len,max_len);\n        Queues q(size());\n        return count(bound,min_len,max_len,q);\n\
    \    }\n    Count count_band(Spread lo, Spread hi, std::size_t min_len = 1,\n\
    \                     std::size_t max_len = unlimited) const {\n        check_lengths(min_len,max_len);\n\
    \        if (lo > hi || lo > maximum_ || min_len > size()) return 0;\n       \
    \ if (!lo && hi >= maximum_) return total(min_len,max_len);\n        Queues q(size());\n\
    \        return count(hi,min_len,max_len,q) - (lo ? count(lo-1,min_len,max_len,q)\
    \ : 0);\n    }\n    std::optional<Range> longest_at_most(Spread bound, std::size_t\
    \ min_len = 1,\n                                         std::size_t max_len =\
    \ unlimited) const {\n        check_lengths(min_len,max_len);\n        if (min_len\
    \ > size()) return std::nullopt;\n        if (bound >= maximum_) return Range{0,std::min(size(),max_len)};\n\
    \        Queues q(size());\n        std::optional<Range> best;\n        scan(bound,q,[&](auto\
    \ l,auto r) {\n            const auto len = std::min(r-l,max_len);\n         \
    \   if (len >= min_len && (!best || len > best->right-best->left)) best = Range{l,l+len};\n\
    \            return true;\n        });\n        return best;\n    }\n    std::optional<Count>\
    \ rank_of(std::size_t l, std::size_t r, std::size_t min_len = 1,\n           \
    \                      std::size_t max_len = unlimited) const {\n        check_lengths(min_len,max_len);\n\
    \        if (l >= r || r > size()) throw std::out_of_range(\"subarray spread interval\"\
    );\n        if (r-l < min_len || r-l > max_len) return std::nullopt;\n       \
    \ const auto [mn,mx] = std::minmax_element(a_.begin()+l,a_.begin()+r);\n     \
    \   const auto w = distance(*mn,*mx);\n        Queues q(size());\n        std::vector<Count>\
    \ previous(l+1);\n        Count ans = 0;\n        if (w) scan(w-1,q,[&](auto i,auto\
    \ end) {\n            const auto n = row_count(end-i,min_len,max_len);\n     \
    \       if (i <= l) previous[i] = n;\n            ans += n;\n            return\
    \ true;\n        });\n        scan(w,q,[&](auto i,auto end) {\n            if\
    \ (i == l) return false;\n            ans += row_count(end-i,min_len,max_len)-previous[i];\n\
    \            return true;\n        });\n        return ans + (r-l-min_len)-previous[l];\n\
    \    }\n    std::optional<Witness> kth(Count k, std::size_t min_len = 1,\n   \
    \                            std::size_t max_len = unlimited) const {\n      \
    \  check_lengths(min_len,max_len);\n        if (k >= total(min_len,max_len)) return\
    \ std::nullopt;\n        Queues q(size());\n        Spread lo = 0, hi = maximum_;\n\
    \        while (lo < hi) {\n            const auto m = std::midpoint(lo,hi);\n\
    \            if (count(m,min_len,max_len,q) > k) hi = m;\n            else lo\
    \ = m+1;\n        }\n        std::vector<Count> previous(size());\n        if\
    \ (lo) scan(lo-1,q,[&](auto l,auto r) {\n            previous[l] = row_count(r-l,min_len,max_len);\n\
    \            k -= previous[l];\n            return true;\n        });\n      \
    \  std::optional<Witness> ans;\n        scan(lo,q,[&](auto l,auto r) {\n     \
    \       const auto n = row_count(r-l,min_len,max_len)-previous[l];\n         \
    \   if (k >= n) { k -= n; return true; }\n            ans = Witness{lo,{l,l+min_len+std::size_t(previous[l]+k)}};\n\
    \            return false;\n        });\n        return ans;\n    }\n};\n\n} \
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarraySpreadOrder.hpp
  requiredBy:
  - tests/daily_subarray_spread_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarraySpreadOrder.hpp
layout: document
title: "\u6700\u5927\u5024\u3068\u6700\u5C0F\u5024\u306E\u5DEE\u3067\u533A\u9593\u3092\
  \u6570\u3048\u308B\u30FB\u9806\u4F4D\u4ED8\u3051\u3059\u308B"
---

整数列と、採用する連続区間の長さの範囲が与えられる。
各区間の幅を、その最大値と最小値の差とする。

幅が指定範囲に入る区間の個数、幅が上限以下の最長区間、幅の昇順で第 $k$ 番目の区間を求められる。
同じ幅の場合は半開座標 $(l,r)$ の辞書順とする。

## API

- `SubarraySpreadOrder(values)`：符号付き64ビットの静的な列を保持する。 `size()` は元の列長。
- `count_at_most(bound,min_len,max_len)`：幅が `bound` 以下の区間数。
- `count_band(lo,hi,min_len,max_len)`：幅が閉区間 $[lo,hi]$ に入る区間数。 $lo>hi$ なら $0$。
- `longest_at_most(bound,min_len,max_len)`：幅が上限以下の最長区間 `{left,right}`。同じ長さなら左端が最小。該当区間がなければ `nullopt`。
- `kth(k,min_len,max_len)`：幅順の $0$ 始まり第 $k$ 区間の `{spread,range}`。順位がなければ `nullopt`。
- `rank_of(l,r,min_len,max_len)`：指定区間の $0$ 始まり幅順位。区間長が指定範囲に入らなければ `nullopt`。

長さ制約は閉区間。既定はすべての非空区間。
最小長 $0$ や逆順の長さ帯は `std::invalid_argument`。`rank_of` に空区間・逆順・範囲外の座標を渡すと `std::out_of_range`。有効な区間で長さ帯の外なら `nullopt`。

列長は $N\le 2^{32}-1$。区間数と幅は `uint64_t`。
例えば `INT64_MIN` と `INT64_MAX` を含む区間の幅は $2^{64}-1$ になる。

## 計算量

構築・領域は $O(N)$。
個数・最長区間・指定区間の順位は最悪 $O(N)$。幅の上限が列全体の幅以上なら、`count_at_most`・`longest_at_most` は列を走査せず $O(1)$。
第 $k$ 区間は $O(NW)$。 $W$ は全体の幅の有効ビット数（最低 $1$、最大 $64$）。

二つの単調キューで、各左端に対して幅の条件を満たす最も遠い右端を求める。
区間を右に伸ばしても幅は減らないため、二つの幅上限に対する個数の差から幅帯を集計できる。
順位選択では幅を二分探索し、最後に幅が等しい区間の中から座標の順位を求める。

## 対応する問題

- [LeetCode 2762: Continuous Subarrays](https://leetcode.com/problems/continuous-subarrays/)：幅が $2$ 以下の個数。
- [LeetCode 1438: Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit](https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/)：幅が上限以下の最長区間。
