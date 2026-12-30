---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/OnlineRangeRecordIndex.hpp
    title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u30FB\u533A\u9593\u8D70\u67FB\u4E2D\u306E\
      \u6700\u5927\u5024\uFF0F\u6700\u5C0F\u5024\u306E\u66F4\u65B0\u4F4D\u7F6E\u306E\
      \u500B\u6570\u3068\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/OnlineRangeRecordIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OnlineRangeRecordIndex.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <functional>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// With std::less, a record exceeds\
    \ the running maximum (or equals it in weak mode).\ntemplate<class T, class Less\
    \ = std::less<>>\nclass OnlineRangeRecordIndex {\npublic:\n    enum class Direction\
    \ { forward, backward };\n    enum class Ties { strict, weak };\n    struct Profile\
    \ {\n        std::size_t count = 0;\n        std::optional<std::size_t> last;\n\
    \        friend bool operator==(const Profile&, const Profile&) = default;\n \
    \   };\n\nprivate:\n    using List = std::vector<std::size_t>;\n    std::vector<T>\
    \ values_;\n    [[no_unique_address]] Less less_;\n    std::size_t width_;\n \
    \   std::vector<std::array<List,4>> records_;\n\n    static std::size_t default_width(std::size_t\
    \ n) {\n        return n < 2 ? 1 : std::size_t(1) << ((std::bit_width(n-1)+1)/2);\n\
    \    }\n    bool qualifies(std::size_t i, std::size_t best, bool weak) const {\n\
    \        return best == size() || (weak ? !less_(values_[i], values_[best])\n\
    \                                     : less_(values_[best], values_[i]));\n \
    \   }\n    void rebuild(std::size_t b) {\n        const auto l = b*width_, len\
    \ = std::min(width_,size()-l);\n        for (int d = 0; d < 2; ++d) {\n      \
    \      auto& strict = records_[b][2*d];\n            auto& weak = records_[b][2*d+1];\n\
    \            strict.clear();\n            weak.clear();\n            auto best\
    \ = size();\n            for (std::size_t t = 0; t < len; ++t) {\n           \
    \     const auto i = l + (d != 0 ? len-1-t : t);\n                if (qualifies(i,best,false))\
    \ strict.push_back(i);\n                if (qualifies(i,best,true)) { weak.push_back(i);\
    \ best = i; }\n            }\n        }\n    }\n\n    // If kth is engaged, stop\
    \ once it is found and use result.last to return it.\n    Profile run(std::size_t\
    \ l, std::size_t r, Direction dir, Ties ties,\n                std::optional<std::size_t>\
    \ kth) const {\n        if (l > r || r > size()) throw std::out_of_range(\"record\
    \ index range\");\n        const bool reverse = dir == Direction::backward, weak\
    \ = ties == Ties::weak;\n        auto best = size();\n        std::size_t count\
    \ = 0;\n        while (l < r) {\n            const auto i = reverse ? r-1 : l,\
    \ b = i/width_, begin = b*width_;\n            const auto end = begin + std::min(width_,size()-begin);\n\
    \            const bool whole = reverse ? r == end && l <= begin : l == begin\
    \ && end <= r;\n            if (whole) {\n                const auto& a = records_[b][2*reverse+weak];\n\
    \                const auto it = std::partition_point(a.begin(),a.end(),\n   \
    \                 [&](std::size_t j) { return !qualifies(j,best,weak); });\n \
    \               const auto add = std::size_t(a.end()-it);\n                if\
    \ (kth && *kth-count < add) return {0,it[*kth-count]};\n                if (add\
    \ != 0) best = a.back();\n                count += add;\n                if (reverse)\
    \ r = begin;\n                else l = end;\n            } else {\n          \
    \      if (qualifies(i,best,weak)) {\n                    if (kth && *kth == count)\
    \ return {0,i};\n                    best = i;\n                    ++count;\n\
    \                }\n                if (reverse) --r;\n                else ++l;\n\
    \            }\n        }\n        if (kth || best == size()) return {count,std::nullopt};\n\
    \        return {count,best};\n    }\n\npublic:\n    explicit OnlineRangeRecordIndex(std::vector<T>\
    \ values, Less less = {},\n                                    std::size_t block_width\
    \ = 0)\n        : values_(std::move(values)), less_(std::move(less)),\n      \
    \    width_(block_width ? block_width : default_width(values_.size())),\n    \
    \      records_(values_.size()/width_ + (values_.size()%width_ != 0)) {\n    \
    \    for (std::size_t b = 0; b < records_.size(); ++b) rebuild(b);\n    }\n  \
    \  std::size_t size() const { return values_.size(); }\n    decltype(auto) get(std::size_t\
    \ i) const { return values_.at(i); }\n\n    void set(std::size_t i, T value) {\n\
    \        values_.at(i) = std::move(value);\n        rebuild(i/width_);\n    }\n\
    \    Profile profile(std::size_t l, std::size_t r, Direction d = Direction::forward,\n\
    \                    Ties t = Ties::strict) const {\n        return run(l,r,d,t,std::nullopt);\n\
    \    }\n    std::optional<std::size_t> kth(std::size_t l, std::size_t r, std::size_t\
    \ k,\n                                  Direction d = Direction::forward, Ties\
    \ t = Ties::strict) const {\n        return run(l,r,d,t,k).last;\n    }\n};\n\n\
    }  // namespace eez::daily\n#line 2 \"tests/daily_online_range_record_index.cpp\"\
    \n\n#include <cassert>\n#include <cstdint>\n#line 6 \"tests/daily_online_range_record_index.cpp\"\
    \n#include <limits>\n#include <random>\n#line 9 \"tests/daily_online_range_record_index.cpp\"\
    \n\nusing I = std::int64_t;\ntemplate<class Less>\nstatic void check(const eez::daily::OnlineRangeRecordIndex<I,Less>&\
    \ t, const std::vector<I>& a,\n                  std::size_t l, std::size_t r,\
    \ Less less, bool all) {\n    using Index = eez::daily::OnlineRangeRecordIndex<I,Less>;\n\
    \    for (int d = 0; d < 2; ++d) for (int w = 0; w < 2; ++w) {\n        const\
    \ auto dir = d ? Index::Direction::backward : Index::Direction::forward;\n   \
    \     const auto ties = w ? Index::Ties::weak : Index::Ties::strict;\n       \
    \ std::vector<std::size_t> rec;\n        for (std::size_t off = 0; off < r-l;\
    \ ++off) {\n            const auto i = d ? r-1-off : l+off;\n            bool\
    \ good = true;\n            // Check against every preceding element, not a running\
    \ extremum.\n            for (std::size_t j = 0; j < off && good; ++j) {\n   \
    \             const auto earlier = d ? r-1-j : l+j;\n                good = w\
    \ ? !less(a[i],a[earlier]) : less(a[earlier],a[i]);\n            }\n         \
    \   if (good) rec.push_back(i);\n        }\n        const auto p = t.profile(l,r,dir,ties);\n\
    \        assert(p.count == rec.size());\n        if (rec.empty()) assert(!p.last);\n\
    \        else {\n            assert(p.last == rec.back());\n            if (all)\
    \ {\n                for (std::size_t k = 0; k < rec.size(); ++k) assert(t.kth(l,r,k,dir,ties)\
    \ == rec[k]);\n            } else assert(t.kth(l,r,rec.size()/2,dir,ties) == rec[rec.size()/2]);\n\
    \        }\n        assert(!t.kth(l,r,rec.size(),dir,ties));\n        assert(!t.kth(l,r,std::numeric_limits<std::size_t>::max(),dir,ties));\n\
    \    }\n}\ntemplate<class Less>\nstatic void random_checks(Less less) {\n    std::mt19937_64\
    \ rng(195438);\n    const I vals[] = {std::numeric_limits<I>::min(),-2,-1,0,0,0,1,2,std::numeric_limits<I>::max()};\n\
    \    for (int trial = 0; trial < 160; ++trial) {\n        const std::size_t n\
    \ = 1 + rng()%110;\n        std::vector<I> a(n);\n        for (auto& x : a) x\
    \ = vals[rng()%9];\n        eez::daily::OnlineRangeRecordIndex<I,Less> t(a,less,trial%2\
    \ ? 0 : 1+rng()%(n+8));\n        for (int q = 0; q < 420; ++q) {\n           \
    \ if (rng()%2) {\n                const auto i = rng()%n;\n                const\
    \ auto x = vals[rng()%9];\n                t.set(i,x);\n                a[i] =\
    \ x;\n                assert(t.get(i) == x);\n            }\n            auto\
    \ l = rng()%(n+1), r = rng()%(n+1);\n            if (l > r) std::swap(l,r);\n\
    \            check(t,a,l,r,less,false);\n        }\n    }\n}\nint main() {\n \
    \   using Index = eez::daily::OnlineRangeRecordIndex<I>;\n    assert(Index({}).profile(0,0).count\
    \ == 0);\n    bool bad = false;\n    try { (void)Index({}).kth(0,1,0); } catch\
    \ (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad = false;\n\
    \    try { Index({}).set(0,5); } catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n    for (int code = 0; code < 2187; ++code) {\n       \
    \ std::vector<I> a(7);\n        int x = code;\n        for (auto& v : a) { v =\
    \ x%3; x /= 3; }\n        for (std::size_t b = 1; b <= 8; ++b) {\n           \
    \ Index t(a,{},b);\n            for (std::size_t l = 0; l <= a.size(); ++l)\n\
    \                for (std::size_t r = l; r <= a.size(); ++r) check(t,a,l,r,std::less<>{},true);\n\
    \        }\n    }\n    const auto sample = [](std::vector<I> a, const std::vector<std::size_t>&\
    \ expected) {\n        Index t(a);\n        for (std::size_t i = 0; i < a.size();\
    \ ++i)\n            assert(t.profile(i+1,a.size()).count == expected[i]);\n  \
    \  };\n    sample({2,1,4,3,5},{3,2,2,1,0});\n    sample({1,2,3,4},{3,2,1,0});\n\
    \    sample({1,9,6,5,2,7,10,4,8,3},{2,3,3,3,2,1,2,1,1,0});\n    random_checks(std::less<>{});\n\
    \    random_checks(std::greater<>{});\n    random_checks([](I a,I b) { return\
    \ (a > 0) < (b > 0); }); // equivalence classes\n    constexpr std::size_t n =\
    \ 150001;\n    std::vector<I> a(n);\n    for (std::size_t j = 0; j < n; ++j) a[j]\
    \ = j/2;\n    Index t(a);\n    assert(t.profile(0,n).count == (n+1)/2);\n    assert(t.kth(0,n,4800)\
    \ == 9600);\n    assert(t.profile(0,n,Index::Direction::backward,Index::Ties::weak).count\
    \ == 1);\n    t.set(0,std::numeric_limits<I>::max());\n    assert(t.profile(0,n).count\
    \ == 1 && t.get(0) == std::numeric_limits<I>::max());\n    eez::daily::OnlineRangeRecordIndex<bool>\
    \ bits({false,true,false,true});\n    bits.set(0,true);\n    assert(bits.get(0)\
    \ && bits.profile(0,4).count == 1);\n}\n"
  code: "#include \"../daily/data-structure/OnlineRangeRecordIndex.hpp\"\n\n#include\
    \ <cassert>\n#include <cstdint>\n#include <functional>\n#include <limits>\n#include\
    \ <random>\n#include <vector>\n\nusing I = std::int64_t;\ntemplate<class Less>\n\
    static void check(const eez::daily::OnlineRangeRecordIndex<I,Less>& t, const std::vector<I>&\
    \ a,\n                  std::size_t l, std::size_t r, Less less, bool all) {\n\
    \    using Index = eez::daily::OnlineRangeRecordIndex<I,Less>;\n    for (int d\
    \ = 0; d < 2; ++d) for (int w = 0; w < 2; ++w) {\n        const auto dir = d ?\
    \ Index::Direction::backward : Index::Direction::forward;\n        const auto\
    \ ties = w ? Index::Ties::weak : Index::Ties::strict;\n        std::vector<std::size_t>\
    \ rec;\n        for (std::size_t off = 0; off < r-l; ++off) {\n            const\
    \ auto i = d ? r-1-off : l+off;\n            bool good = true;\n            //\
    \ Check against every preceding element, not a running extremum.\n           \
    \ for (std::size_t j = 0; j < off && good; ++j) {\n                const auto\
    \ earlier = d ? r-1-j : l+j;\n                good = w ? !less(a[i],a[earlier])\
    \ : less(a[earlier],a[i]);\n            }\n            if (good) rec.push_back(i);\n\
    \        }\n        const auto p = t.profile(l,r,dir,ties);\n        assert(p.count\
    \ == rec.size());\n        if (rec.empty()) assert(!p.last);\n        else {\n\
    \            assert(p.last == rec.back());\n            if (all) {\n         \
    \       for (std::size_t k = 0; k < rec.size(); ++k) assert(t.kth(l,r,k,dir,ties)\
    \ == rec[k]);\n            } else assert(t.kth(l,r,rec.size()/2,dir,ties) == rec[rec.size()/2]);\n\
    \        }\n        assert(!t.kth(l,r,rec.size(),dir,ties));\n        assert(!t.kth(l,r,std::numeric_limits<std::size_t>::max(),dir,ties));\n\
    \    }\n}\ntemplate<class Less>\nstatic void random_checks(Less less) {\n    std::mt19937_64\
    \ rng(195438);\n    const I vals[] = {std::numeric_limits<I>::min(),-2,-1,0,0,0,1,2,std::numeric_limits<I>::max()};\n\
    \    for (int trial = 0; trial < 160; ++trial) {\n        const std::size_t n\
    \ = 1 + rng()%110;\n        std::vector<I> a(n);\n        for (auto& x : a) x\
    \ = vals[rng()%9];\n        eez::daily::OnlineRangeRecordIndex<I,Less> t(a,less,trial%2\
    \ ? 0 : 1+rng()%(n+8));\n        for (int q = 0; q < 420; ++q) {\n           \
    \ if (rng()%2) {\n                const auto i = rng()%n;\n                const\
    \ auto x = vals[rng()%9];\n                t.set(i,x);\n                a[i] =\
    \ x;\n                assert(t.get(i) == x);\n            }\n            auto\
    \ l = rng()%(n+1), r = rng()%(n+1);\n            if (l > r) std::swap(l,r);\n\
    \            check(t,a,l,r,less,false);\n        }\n    }\n}\nint main() {\n \
    \   using Index = eez::daily::OnlineRangeRecordIndex<I>;\n    assert(Index({}).profile(0,0).count\
    \ == 0);\n    bool bad = false;\n    try { (void)Index({}).kth(0,1,0); } catch\
    \ (const std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad = false;\n\
    \    try { Index({}).set(0,5); } catch (const std::out_of_range&) { bad = true;\
    \ }\n    assert(bad);\n    for (int code = 0; code < 2187; ++code) {\n       \
    \ std::vector<I> a(7);\n        int x = code;\n        for (auto& v : a) { v =\
    \ x%3; x /= 3; }\n        for (std::size_t b = 1; b <= 8; ++b) {\n           \
    \ Index t(a,{},b);\n            for (std::size_t l = 0; l <= a.size(); ++l)\n\
    \                for (std::size_t r = l; r <= a.size(); ++r) check(t,a,l,r,std::less<>{},true);\n\
    \        }\n    }\n    const auto sample = [](std::vector<I> a, const std::vector<std::size_t>&\
    \ expected) {\n        Index t(a);\n        for (std::size_t i = 0; i < a.size();\
    \ ++i)\n            assert(t.profile(i+1,a.size()).count == expected[i]);\n  \
    \  };\n    sample({2,1,4,3,5},{3,2,2,1,0});\n    sample({1,2,3,4},{3,2,1,0});\n\
    \    sample({1,9,6,5,2,7,10,4,8,3},{2,3,3,3,2,1,2,1,1,0});\n    random_checks(std::less<>{});\n\
    \    random_checks(std::greater<>{});\n    random_checks([](I a,I b) { return\
    \ (a > 0) < (b > 0); }); // equivalence classes\n    constexpr std::size_t n =\
    \ 150001;\n    std::vector<I> a(n);\n    for (std::size_t j = 0; j < n; ++j) a[j]\
    \ = j/2;\n    Index t(a);\n    assert(t.profile(0,n).count == (n+1)/2);\n    assert(t.kth(0,n,4800)\
    \ == 9600);\n    assert(t.profile(0,n,Index::Direction::backward,Index::Ties::weak).count\
    \ == 1);\n    t.set(0,std::numeric_limits<I>::max());\n    assert(t.profile(0,n).count\
    \ == 1 && t.get(0) == std::numeric_limits<I>::max());\n    eez::daily::OnlineRangeRecordIndex<bool>\
    \ bits({false,true,false,true});\n    bits.set(0,true);\n    assert(bits.get(0)\
    \ && bits.profile(0,4).count == 1);\n}\n"
  dependsOn:
  - daily/data-structure/OnlineRangeRecordIndex.hpp
  isVerificationFile: false
  path: tests/daily_online_range_record_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_online_range_record_index.cpp
layout: document
redirect_from:
- /library/tests/daily_online_range_record_index.cpp
- /library/tests/daily_online_range_record_index.cpp.html
title: tests/daily_online_range_record_index.cpp
---
