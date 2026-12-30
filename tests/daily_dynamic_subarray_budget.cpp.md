---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicSubarrayBudget.hpp
    title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u30FB\u533A\u9593\u548C\u304C\u4E0A\u9650\
      \u4EE5\u4E0B\u306E\u9023\u7D9A\u533A\u9593\u306E\u500B\u6570\u3068\u6700\u9577\
      \u9577"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicSubarrayBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubarrayBudget.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass DynamicSubarrayBudget {\n    using U = std::uint64_t;\n\
    \    using Len = std::uint32_t;\n    struct Entry {\n        U count = 0;\n  \
    \      Len prefix = 0, suffix = 0, best = 0, begin = 0;\n        void offer(Len\
    \ length, Len start) {\n            if (length > best || (length == best && start\
    \ < begin)) {\n                best = length;\n                begin = start;\n\
    \            }\n        }\n    };\n    struct Summary {\n        Len length =\
    \ 0;\n        unsigned total = 0;\n        std::vector<Entry> budget;\n      \
    \  explicit Summary(unsigned cap) : budget(cap+1) {}\n    };\n\npublic:\n    struct\
    \ Interval {\n        std::size_t l, r;\n    };\n    struct Result {\n       \
    \ U count;\n        std::optional<Interval> longest;\n    };\n\n    DynamicSubarrayBudget(std::vector<U>\
    \ costs, unsigned cap, std::size_t block_size = 32)\n        : a_(std::move(costs)),\
    \ cap_(cap) {\n        if (cap_ > 64 || !block_size) throw std::invalid_argument(\"\
    DynamicSubarrayBudget settings\");\n        if (size() > std::numeric_limits<Len>::max())\
    \ throw std::length_error(\"DynamicSubarrayBudget size\");\n        width_ = std::min(block_size,std::max<std::size_t>(1,size()));\n\
    \        const auto blocks = size()/width_ + (size()%width_ != 0);\n        while\
    \ (base_ < blocks) {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"\
    DynamicSubarrayBudget tree\");\n            base_ *= 2;\n        }\n        tree_.reserve(2*base_);\n\
    \        for (std::size_t i = 0; i < 2*base_; ++i) tree_.emplace_back(cap_);\n\
    \        for (std::size_t b = 0; b < blocks; ++b) tree_[base_+b] = build(edge(b),edge(b+1));\n\
    \        for (auto p = base_-1; p; --p) pull(p);\n    }\n\n    std::size_t size()\
    \ const { return a_.size(); }\n    unsigned budget_cap() const { return cap_;\
    \ }\n    U get(std::size_t i) const { return a_.at(i); }\n\n    void set(std::size_t\
    \ i, U cost) {\n        if (a_.at(i) == cost) return;\n        const auto b =\
    \ i/width_;\n        a_[i] = cost;\n        tree_[base_+b] = build(edge(b),edge(b+1));\n\
    \        for (auto p = (base_+b)/2; p; p /= 2) pull(p);\n    }\n\n    Result query(std::size_t\
    \ l, std::size_t r, unsigned budget) const {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"DynamicSubarrayBudget range\");\n        if (budget\
    \ > cap_) throw std::out_of_range(\"DynamicSubarrayBudget budget\");\n       \
    \ if (l == r) return {0,std::nullopt};\n        const auto first = l/width_ +\
    \ (l%width_ != 0), last = r/width_;\n        Summary summary(cap_);\n        if\
    \ (first >= last) summary = build(l,r);\n        else {\n            auto left\
    \ = build(l,first*width_), right = build(last*width_,r);\n            for (auto\
    \ a = first+base_, b = last+base_; a < b; a /= 2, b /= 2) {\n                if\
    \ (a%2) left = join(left,tree_[a++]);\n                if (b%2) right = join(tree_[--b],right);\n\
    \            }\n            summary = join(left,right);\n        }\n        const\
    \ auto& x = summary.budget[budget];\n        if (!x.best) return {x.count,std::nullopt};\n\
    \        return {x.count,Interval{l+x.begin,l+x.begin+x.best}};\n    }\n\nprivate:\n\
    \    std::vector<U> a_;\n    unsigned cap_;\n    std::size_t width_ = 1, base_\
    \ = 1;\n    std::vector<Summary> tree_;\n\n    std::size_t edge(std::size_t block)\
    \ const {\n        return block > size()/width_ ? size() : block*width_;\n   \
    \ }\n\n    unsigned penalty(std::size_t i) const {\n        return static_cast<unsigned>(std::min(a_[i],U{cap_+1}));\n\
    \    }\n\n    Summary build(std::size_t l,std::size_t r) const {\n        Summary\
    \ out(cap_);\n        out.length = static_cast<Len>(r-l);\n        for (std::size_t\
    \ i = l; i < r && out.total <= cap_; ++i)\n            out.total = std::min(cap_+1,out.total+penalty(i));\n\
    \        for (unsigned k = 0; k <= cap_; ++k) {\n            auto& x = out.budget[k];\n\
    \            unsigned sum = 0;\n            auto left = l;\n            for (auto\
    \ j = l; j < r; ++j) {\n                sum += penalty(j);\n                while\
    \ (sum > k) sum -= penalty(left++);\n                const auto len = static_cast<Len>(j+1-left);\n\
    \                if (left == l) x.prefix = len;\n                if (j+1 == r)\
    \ x.suffix = len;\n                x.count += len;\n                x.offer(len,static_cast<Len>(left-l));\n\
    \            }\n        }\n        return out;\n    }\n\n    Summary join(const\
    \ Summary& a,const Summary& b) const {\n        if (!a.length) return b;\n   \
    \     if (!b.length) return a;\n        Summary out(cap_);\n        out.length\
    \ = a.length+b.length;\n        out.total = std::min(cap_+1,a.total+b.total);\n\
    \        for (unsigned k = 0; k <= cap_; ++k) {\n            const auto& p = a.budget[k];\n\
    \            const auto& q = b.budget[k];\n            auto& x = out.budget[k];\n\
    \            x.prefix = a.total > k ? p.prefix : a.length+b.budget[k-a.total].prefix;\n\
    \            x.suffix = b.total > k ? q.suffix : b.length+a.budget[k-b.total].suffix;\n\
    \            x.count = p.count+q.count;\n            x.offer(p.best,p.begin);\n\
    \            x.offer(q.best,a.length+q.begin);\n            Len previous = 0;\n\
    \            for (unsigned i = 0; i <= k; ++i) {\n                const Len left\
    \ = a.budget[i].suffix;\n                const Len right = b.budget[k-i].prefix;\n\
    \                // Suffix lengths 1..left all fit; their newly admitted count\
    \ is left-previous.\n                x.count += U(left-previous)*right;\n    \
    \            previous = left;\n                if (left && right) x.offer(left+right,a.length-left);\n\
    \            }\n        }\n        return out;\n    }\n\n    void pull(std::size_t\
    \ p) { tree_[p] = join(tree_[2*p],tree_[2*p+1]); }\n};\n\n} // namespace eez::daily\n\
    #line 3 \"tests/daily_dynamic_subarray_budget.cpp\"\n#include <cassert>\n#line\
    \ 6 \"tests/daily_dynamic_subarray_budget.cpp\"\n#include <random>\n#line 8 \"\
    tests/daily_dynamic_subarray_budget.cpp\"\n\nusing eez::daily::DynamicSubarrayBudget;\n\
    using U = std::uint64_t;\nconstexpr U top = std::numeric_limits<U>::max();\n\n\
    void verify(const DynamicSubarrayBudget& ds,const std::vector<U>& a,\n       \
    \     std::size_t l,std::size_t r,unsigned k) {\n    std::size_t start = l, best\
    \ = 0;\n    U count = 0;\n    for (auto i = l; i < r; ++i) {\n        U rem =\
    \ k;\n        for (auto j = i; j < r; ++j) {\n            if (a[j] > rem) break;\n\
    \            rem -= a[j];\n            ++count;\n            if (j+1-i > best)\
    \ best = j+1-i, start = i;\n        }\n    }\n    const auto x = ds.query(l,r,k);\n\
    \    assert(x.count == count && bool(x.longest) == bool(best));\n    if (best)\
    \ assert(x.longest->l == start && x.longest->r == start+best);\n}\n\nint main()\
    \ {\n    for (unsigned code = 0; code < 729; ++code) {\n        std::vector<U>\
    \ a(6);\n        auto m = code;\n        for (auto& x : a) x = m%3, m /= 3;\n\
    \        const DynamicSubarrayBudget ds(a,6,1+code%8);\n        for (std::size_t\
    \ l = 0; l <= a.size(); ++l)\n            for (std::size_t r = l; r <= a.size();\
    \ ++r)\n                for (unsigned k = 0; k <= 6; ++k) verify(ds,a,l,r,k);\n\
    \    }\n    std::mt19937 gen(7357857);\n    for (unsigned run = 0; run < 600;\
    \ ++run) {\n        const std::size_t n = gen()%65;\n        const unsigned cap\
    \ = gen()%20;\n        const auto value = [&]() -> U {\n            switch (gen()%5)\
    \ {\n                case 0: return top;\n                case 1: return cap+1;\n\
    \                case 2: return 0;\n                default: return gen()%12;\n\
    \            }\n        };\n        std::vector<U> a(n);\n        for (auto& x\
    \ : a) x = value();\n        DynamicSubarrayBudget ds(a,cap,1+gen()%24);\n   \
    \     for (unsigned iter = 0; iter < 75; ++iter) {\n            if (n && iter%3\
    \ == 0) {\n                const auto i = gen()%n;\n                ds.set(i,a[i]\
    \ = value());\n                assert(ds.get(i) == a[i]);\n            }\n   \
    \         auto l = gen()%(n+1), r = gen()%(n+1);\n            if (l > r) std::swap(l,r);\n\
    \            if (iter%7 == 0) l = 0, r = n;\n            verify(ds,a,l,r,gen()%(cap+1));\n\
    \        }\n    }\n    DynamicSubarrayBudget maximum({top,63,0,1,64,top},64,2);\n\
    \    assert(maximum.query(0,6,64).count == 7);\n    assert(maximum.query(0,6,64).longest->l\
    \ == 1 && maximum.query(0,6,64).longest->r == 4);\n    maximum.set(0,0);\n   \
    \ assert(maximum.query(0,6,64).longest->r == 4);\n    try { maximum.set(6,1);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)maximum.query(0,6,65);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)maximum.query(2,1,0);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)DynamicSubarrayBudget({},65);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    try { (void)DynamicSubarrayBudget({},0,0);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    const std::size_t\
    \ n = 140000;\n    DynamicSubarrayBudget large(std::vector<U>(n,0),4);\n    assert(large.query(0,n,0).count\
    \ == U(n)*(n+1)/2);\n    for (std::size_t i = 0; i < n; i += 5000) large.set(i,top);\n\
    \    const auto result = large.query(0,n,4);\n    assert(result.count == (n/5000)*U(4999)*5000/2);\n\
    \    assert(result.longest->l == 1 && result.longest->r == 5000);\n}\n"
  code: "#include \"../daily/data-structure/DynamicSubarrayBudget.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include\
    \ <random>\n#include <vector>\n\nusing eez::daily::DynamicSubarrayBudget;\nusing\
    \ U = std::uint64_t;\nconstexpr U top = std::numeric_limits<U>::max();\n\nvoid\
    \ verify(const DynamicSubarrayBudget& ds,const std::vector<U>& a,\n          \
    \  std::size_t l,std::size_t r,unsigned k) {\n    std::size_t start = l, best\
    \ = 0;\n    U count = 0;\n    for (auto i = l; i < r; ++i) {\n        U rem =\
    \ k;\n        for (auto j = i; j < r; ++j) {\n            if (a[j] > rem) break;\n\
    \            rem -= a[j];\n            ++count;\n            if (j+1-i > best)\
    \ best = j+1-i, start = i;\n        }\n    }\n    const auto x = ds.query(l,r,k);\n\
    \    assert(x.count == count && bool(x.longest) == bool(best));\n    if (best)\
    \ assert(x.longest->l == start && x.longest->r == start+best);\n}\n\nint main()\
    \ {\n    for (unsigned code = 0; code < 729; ++code) {\n        std::vector<U>\
    \ a(6);\n        auto m = code;\n        for (auto& x : a) x = m%3, m /= 3;\n\
    \        const DynamicSubarrayBudget ds(a,6,1+code%8);\n        for (std::size_t\
    \ l = 0; l <= a.size(); ++l)\n            for (std::size_t r = l; r <= a.size();\
    \ ++r)\n                for (unsigned k = 0; k <= 6; ++k) verify(ds,a,l,r,k);\n\
    \    }\n    std::mt19937 gen(7357857);\n    for (unsigned run = 0; run < 600;\
    \ ++run) {\n        const std::size_t n = gen()%65;\n        const unsigned cap\
    \ = gen()%20;\n        const auto value = [&]() -> U {\n            switch (gen()%5)\
    \ {\n                case 0: return top;\n                case 1: return cap+1;\n\
    \                case 2: return 0;\n                default: return gen()%12;\n\
    \            }\n        };\n        std::vector<U> a(n);\n        for (auto& x\
    \ : a) x = value();\n        DynamicSubarrayBudget ds(a,cap,1+gen()%24);\n   \
    \     for (unsigned iter = 0; iter < 75; ++iter) {\n            if (n && iter%3\
    \ == 0) {\n                const auto i = gen()%n;\n                ds.set(i,a[i]\
    \ = value());\n                assert(ds.get(i) == a[i]);\n            }\n   \
    \         auto l = gen()%(n+1), r = gen()%(n+1);\n            if (l > r) std::swap(l,r);\n\
    \            if (iter%7 == 0) l = 0, r = n;\n            verify(ds,a,l,r,gen()%(cap+1));\n\
    \        }\n    }\n    DynamicSubarrayBudget maximum({top,63,0,1,64,top},64,2);\n\
    \    assert(maximum.query(0,6,64).count == 7);\n    assert(maximum.query(0,6,64).longest->l\
    \ == 1 && maximum.query(0,6,64).longest->r == 4);\n    maximum.set(0,0);\n   \
    \ assert(maximum.query(0,6,64).longest->r == 4);\n    try { maximum.set(6,1);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)maximum.query(0,6,65);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)maximum.query(2,1,0);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n    try { (void)DynamicSubarrayBudget({},65);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    try { (void)DynamicSubarrayBudget({},0,0);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    const std::size_t\
    \ n = 140000;\n    DynamicSubarrayBudget large(std::vector<U>(n,0),4);\n    assert(large.query(0,n,0).count\
    \ == U(n)*(n+1)/2);\n    for (std::size_t i = 0; i < n; i += 5000) large.set(i,top);\n\
    \    const auto result = large.query(0,n,4);\n    assert(result.count == (n/5000)*U(4999)*5000/2);\n\
    \    assert(result.longest->l == 1 && result.longest->r == 5000);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicSubarrayBudget.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_subarray_budget.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_subarray_budget.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_subarray_budget.cpp
- /library/tests/daily_dynamic_subarray_budget.cpp.html
title: tests/daily_dynamic_subarray_budget.cpp
---
