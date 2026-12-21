---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/OfflineSubarrayAggregateBands.hpp
    title: "\u533A\u9593\u9577\u3068\u96C6\u7D04\u5024\u3067\u9023\u7D9A\u533A\u9593\
      \u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SubarrayFoldRuns.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E GCD\u30FB\u30D3\u30C3\u30C8\u6F14\u7B97\
      \u306A\u3069\u3092\u7B49\u5024\u533A\u9593\u306B\u5727\u7E2E"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/OfflineSubarrayAggregateBands.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineSubarrayAggregateBands.hpp.html\n\
    #line 2 \"daily/algorithm/SubarrayFoldRuns.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayFoldRuns.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Each Run covers consecutive starting indices of suffixes ending at\n\
    // the current right boundary. Op is applied in left-to-right order.\ntemplate<class\
    \ T,class Op,class Equal=std::equal_to<T>>\nclass SubarrayFoldRuns {\npublic:\n\
    \    struct Run { std::size_t first,last; T value; };\nprivate:\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Equal equal_;\n    std::size_t n_=0;\n  \
    \  std::vector<Run> runs_,scratch_;\npublic:\n    explicit SubarrayFoldRuns(Op\
    \ op,Equal equal=Equal{}):op_(std::move(op)),equal_(std::move(equal)) {}\n   \
    \ std::size_t size() const { return n_; }\n    std::span<const Run> runs() const\
    \ & { return runs_; }\n    std::span<const Run> runs() const &&=delete;\n    void\
    \ append(T value) {\n        if (n_==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"subarray fold length\");\n        scratch_.clear();\n\
    \        auto push=[&](std::size_t l,std::size_t r,T x) {\n            if (!scratch_.empty()\
    \ && equal_(scratch_.back().value,x)) scratch_.back().last=r;\n            else\
    \ scratch_.push_back({l,r,std::move(x)});\n        };\n        for (const auto&\
    \ run:runs_) push(run.first,run.last,op_(run.value,value));\n        push(n_,n_+1,std::move(value));\n\
    \        runs_.swap(scratch_);\n        ++n_;\n    }\n    void clear() {\n   \
    \     n_=0;\n        runs_.clear();\n        scratch_.clear();\n    }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"daily/data-structure/FenwickTree.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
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
    \ 5 \"daily/algorithm/OfflineSubarrayAggregateBands.hpp\"\n#include <algorithm>\n\
    #line 7 \"daily/algorithm/OfflineSubarrayAggregateBands.hpp\"\n#include <cstdint>\n\
    #line 14 \"daily/algorithm/OfflineSubarrayAggregateBands.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct SubarrayAggregateBand {\n    std::size_t min_length,max_length;\n\
    \    T low,high;  // inclusive, in Less order\n};\n\ntemplate<class T,class Op,class\
    \ Less = std::less<>,class Equal = std::equal_to<>>\nstd::vector<std::uint64_t>\
    \ offline_subarray_aggregate_bands(\n    std::span<const T> values,Op op,std::span<const\
    \ SubarrayAggregateBand<T>> queries,\n    Less less = {},Equal equal = {}) {\n\
    \    using Count = std::uint64_t;\n    const auto n = values.size();\n    if (n\
    \ > std::numeric_limits<std::uint32_t>::max())\n        throw std::length_error(\"\
    subarray aggregate bands size\");\n    struct Event { std::size_t i; bool inclusive;\
    \ };\n    std::vector<Count> answer(queries.size());\n    std::vector<Event> events;\n\
    \    std::size_t min_len = n,max_len = 0;\n    for (std::size_t i = 0; i < queries.size();\
    \ ++i) {\n        const auto& q = queries[i];\n        if (q.min_length == 0 ||\
    \ q.max_length < q.min_length)\n            throw std::invalid_argument(\"subarray\
    \ aggregate band lengths\");\n        if (q.min_length > n || less(q.high,q.low))\
    \ continue;\n        min_len = std::min(min_len,q.min_length);\n        max_len\
    \ = std::max(max_len,std::min(n,q.max_length));\n        events.push_back({i,false});\n\
    \        events.push_back({i,true});\n    }\n    if (events.empty()) return answer;\n\
    \    const auto bound = [&](Event e) -> const T& {\n        return e.inclusive\
    \ ? queries[e.i].high : queries[e.i].low;\n    };\n    std::sort(events.begin(),events.end(),[&](Event\
    \ a,Event b) {\n        if (less(bound(a),bound(b))) return true;\n        if\
    \ (less(bound(b),bound(a))) return false;\n        return a.inclusive < b.inclusive;\
    \  // strict lower event must precede inclusive upper\n    });\n\n    struct Band\
    \ { std::size_t l,r; T value; };\n    std::vector<Band> bands;\n    SubarrayFoldRuns<T,Op,Equal>\
    \ suffix(std::move(op),std::move(equal));\n    for (const auto& value : values)\
    \ {\n        suffix.append(value);\n        const auto end = suffix.size();\n\
    \        for (const auto& run : suffix.runs()) {\n            // Positions of\
    \ the left endpoint map to 0-based indices of lengths.\n            const auto\
    \ l = std::max(min_len-1,end-run.last);\n            const auto r = std::min(max_len,end-run.first);\n\
    \            if (l < r) bands.push_back({l,r,run.value});\n        }\n    }\n\
    \    std::sort(bands.begin(),bands.end(),[&](const Band& a,const Band& b) {\n\
    \        return less(a.value,b.value);\n    });\n\n    RangeFenwickTree<Count>\
    \ lengths(max_len-min_len+1);\n    std::size_t i = 0;\n    for (const auto e :\
    \ events) {\n        const auto& cut = bound(e);\n        while (i < bands.size()\
    \ &&\n                (e.inclusive ? !less(cut,bands[i].value) : less(bands[i].value,cut)))\
    \ {\n            const auto& b = bands[i++];\n            lengths.add(b.l-(min_len-1),b.r-(min_len-1),1);\n\
    \        }\n        const auto& q = queries[e.i];\n        const auto count =\
    \ lengths.sum(q.min_length-min_len,std::min(max_len,q.max_length)-(min_len-1));\n\
    \        // Unsigned differences allow the lower event to precede its upper event.\n\
    \        if (e.inclusive) answer[e.i] += count;\n        else answer[e.i] -= count;\n\
    \    }\n    return answer;\n}\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_offline_subarray_aggregate_bands.cpp\"\
    \n\n#line 4 \"tests/daily_offline_subarray_aggregate_bands.cpp\"\n#include <cassert>\n\
    #line 8 \"tests/daily_offline_subarray_aggregate_bands.cpp\"\n#include <numeric>\n\
    #include <random>\n#line 12 \"tests/daily_offline_subarray_aggregate_bands.cpp\"\
    \n\nusing namespace eez::daily;\nusing U = std::uint64_t;\nusing Query = SubarrayAggregateBand<U>;\n\
    static constexpr U max_u = std::numeric_limits<U>::max();\n\ntemplate<class Op,class\
    \ Less = std::less<>>\nstatic void check(const std::vector<U>& a,Op op,const std::vector<Query>&\
    \ q,Less less = {}) {\n    const auto ans = offline_subarray_aggregate_bands<U>(a,op,q,less);\n\
    \    std::vector<U> expected(q.size());\n    for (std::size_t l = 0; l < a.size();\
    \ ++l) {\n        auto v = a[l];\n        for (std::size_t r = l+1; r <= a.size();\
    \ ++r) {\n            if (r > l+1) v = op(v,a[r-1]);\n            for (std::size_t\
    \ i = 0; i < q.size(); ++i)\n                expected[i] += q[i].min_length <=\
    \ r-l && r-l <= q[i].max_length &&\n                    !less(v,q[i].low) && !less(q[i].high,v);\n\
    \        }\n    }\n    assert(ans == expected);\n}\nint main() {\n    const auto\
    \ bit_or = [](U a,U b){return a|b;};\n    const auto bit_and = [](U a,U b){return\
    \ a&b;};\n    const auto gcd = [](U a,U b){return std::gcd(a,b);};\n    const\
    \ auto compose = [](U a,U b) {\n        const auto f = [=](U x,U y) { for (;y;--y)\
    \ x /= 3; return x%3; };\n        return f(b,f(a,0))+3*f(b,f(a,1))+9*f(b,f(a,2));\n\
    \    };\n    check({},bit_or,{{1,1,0,max_u}});\n    bool bad = false;\n    try\
    \ { (void)offline_subarray_aggregate_bands<U>({},bit_or,std::vector<Query>{{0,9,0,3}});\
    \ }\n    catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \    std::vector<Query> all;\n    for (std::size_t lo = 1; lo <= 6; ++lo)\n  \
    \      for (auto hi = lo; hi <= 6; ++hi)\n            for (U x = 0; x <= 4; ++x)\n\
    \                for (U y = 0; y <= 4; ++y) all.push_back({lo,hi,x,y});\n    for\
    \ (int code = 0; code < 243; ++code) {\n        int x = code;\n        std::vector<U>\
    \ a(5);\n        for (auto& v : a) { v = x%3; x /= 3; }\n        check(a,bit_or,all);\n\
    \        check(a,bit_and,all);\n        check(a,gcd,all);\n        check(a,compose,all,std::greater<>{});\n\
    \    }\n    std::mt19937_64 rng(94538);\n    const U special[]{0,0,1,2,3,4,7,U(1)<<63,max_u-1,max_u};\n\
    \    for (int test = 0; test < 1200; ++test) {\n        std::vector<U> a(rng()%42);\n\
    \        for (auto& x : a) x = test%3 ? special[rng()%10] : rng()%27;\n      \
    \  std::vector<Query> q;\n        for (int j = 0; j < 50; ++j) {\n           \
    \ const auto len = 1+rng()%(a.size()+1);\n            q.push_back({len,len+rng()%(a.size()+1),special[rng()%10],special[rng()%10]});\n\
    \        }\n        if (test%4 == 0) check(a,bit_or,q);\n        if (test%4 ==\
    \ 1) check(a,bit_and,q);\n        if (test%4 == 2) check(a,gcd,q);\n        if\
    \ (test%4 == 3) {\n            for (auto& x : a) x %= 27;\n            check(a,compose,q,std::greater<>{});\n\
    \        }\n    }\n    const auto sample = [](const auto& a,auto op,const std::vector<U>&\
    \ target,const std::vector<U>& answer) {\n        std::vector<Query> q;\n    \
    \    for (auto x : target) q.push_back({1,a.size(),x,x});\n        assert(offline_subarray_aggregate_bands<U>(a,op,q)\
    \ == answer);\n    };\n    sample(std::vector<U>{2,6,3},gcd,{1,2,3,4,6},{1,2,2,0,1});\n\
    \    sample(std::vector<U>{10,20,3,15,1000,60,16},gcd,{1,2,3,4,5,6,10,20,60,1000},\n\
    \        {14,0,2,2,2,0,2,2,1,1});\n    sample(std::vector<U>{1,1,1},bit_and,{1},{6});\n\
    \    sample(std::vector<U>{1,1,2},bit_and,{1},{3});\n    sample(std::vector<U>{1,2,3},bit_and,{2},{2});\n\
    \n    constexpr U n = 200000;\n    std::vector<U> full(n,max_u);\n    const std::vector<Query>\
    \ q{{1,n,max_u,max_u},{444,444,max_u,max_u},\n                              {5,200,0,max_u-1},{n+1,n+5,0,max_u}};\n\
    \    const auto a = offline_subarray_aggregate_bands<U>(full,bit_or,q);\n    assert((a\
    \ == std::vector<U>{n*(n+1)/2,n-443,0,0}));\n}\n"
  code: "#include \"../daily/algorithm/OfflineSubarrayAggregateBands.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <random>\n#include <stdexcept>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing U = std::uint64_t;\nusing\
    \ Query = SubarrayAggregateBand<U>;\nstatic constexpr U max_u = std::numeric_limits<U>::max();\n\
    \ntemplate<class Op,class Less = std::less<>>\nstatic void check(const std::vector<U>&\
    \ a,Op op,const std::vector<Query>& q,Less less = {}) {\n    const auto ans =\
    \ offline_subarray_aggregate_bands<U>(a,op,q,less);\n    std::vector<U> expected(q.size());\n\
    \    for (std::size_t l = 0; l < a.size(); ++l) {\n        auto v = a[l];\n  \
    \      for (std::size_t r = l+1; r <= a.size(); ++r) {\n            if (r > l+1)\
    \ v = op(v,a[r-1]);\n            for (std::size_t i = 0; i < q.size(); ++i)\n\
    \                expected[i] += q[i].min_length <= r-l && r-l <= q[i].max_length\
    \ &&\n                    !less(v,q[i].low) && !less(q[i].high,v);\n        }\n\
    \    }\n    assert(ans == expected);\n}\nint main() {\n    const auto bit_or =\
    \ [](U a,U b){return a|b;};\n    const auto bit_and = [](U a,U b){return a&b;};\n\
    \    const auto gcd = [](U a,U b){return std::gcd(a,b);};\n    const auto compose\
    \ = [](U a,U b) {\n        const auto f = [=](U x,U y) { for (;y;--y) x /= 3;\
    \ return x%3; };\n        return f(b,f(a,0))+3*f(b,f(a,1))+9*f(b,f(a,2));\n  \
    \  };\n    check({},bit_or,{{1,1,0,max_u}});\n    bool bad = false;\n    try {\
    \ (void)offline_subarray_aggregate_bands<U>({},bit_or,std::vector<Query>{{0,9,0,3}});\
    \ }\n    catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \    std::vector<Query> all;\n    for (std::size_t lo = 1; lo <= 6; ++lo)\n  \
    \      for (auto hi = lo; hi <= 6; ++hi)\n            for (U x = 0; x <= 4; ++x)\n\
    \                for (U y = 0; y <= 4; ++y) all.push_back({lo,hi,x,y});\n    for\
    \ (int code = 0; code < 243; ++code) {\n        int x = code;\n        std::vector<U>\
    \ a(5);\n        for (auto& v : a) { v = x%3; x /= 3; }\n        check(a,bit_or,all);\n\
    \        check(a,bit_and,all);\n        check(a,gcd,all);\n        check(a,compose,all,std::greater<>{});\n\
    \    }\n    std::mt19937_64 rng(94538);\n    const U special[]{0,0,1,2,3,4,7,U(1)<<63,max_u-1,max_u};\n\
    \    for (int test = 0; test < 1200; ++test) {\n        std::vector<U> a(rng()%42);\n\
    \        for (auto& x : a) x = test%3 ? special[rng()%10] : rng()%27;\n      \
    \  std::vector<Query> q;\n        for (int j = 0; j < 50; ++j) {\n           \
    \ const auto len = 1+rng()%(a.size()+1);\n            q.push_back({len,len+rng()%(a.size()+1),special[rng()%10],special[rng()%10]});\n\
    \        }\n        if (test%4 == 0) check(a,bit_or,q);\n        if (test%4 ==\
    \ 1) check(a,bit_and,q);\n        if (test%4 == 2) check(a,gcd,q);\n        if\
    \ (test%4 == 3) {\n            for (auto& x : a) x %= 27;\n            check(a,compose,q,std::greater<>{});\n\
    \        }\n    }\n    const auto sample = [](const auto& a,auto op,const std::vector<U>&\
    \ target,const std::vector<U>& answer) {\n        std::vector<Query> q;\n    \
    \    for (auto x : target) q.push_back({1,a.size(),x,x});\n        assert(offline_subarray_aggregate_bands<U>(a,op,q)\
    \ == answer);\n    };\n    sample(std::vector<U>{2,6,3},gcd,{1,2,3,4,6},{1,2,2,0,1});\n\
    \    sample(std::vector<U>{10,20,3,15,1000,60,16},gcd,{1,2,3,4,5,6,10,20,60,1000},\n\
    \        {14,0,2,2,2,0,2,2,1,1});\n    sample(std::vector<U>{1,1,1},bit_and,{1},{6});\n\
    \    sample(std::vector<U>{1,1,2},bit_and,{1},{3});\n    sample(std::vector<U>{1,2,3},bit_and,{2},{2});\n\
    \n    constexpr U n = 200000;\n    std::vector<U> full(n,max_u);\n    const std::vector<Query>\
    \ q{{1,n,max_u,max_u},{444,444,max_u,max_u},\n                              {5,200,0,max_u-1},{n+1,n+5,0,max_u}};\n\
    \    const auto a = offline_subarray_aggregate_bands<U>(full,bit_or,q);\n    assert((a\
    \ == std::vector<U>{n*(n+1)/2,n-443,0,0}));\n}\n"
  dependsOn:
  - daily/algorithm/OfflineSubarrayAggregateBands.hpp
  - daily/algorithm/SubarrayFoldRuns.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/daily_offline_subarray_aggregate_bands.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_offline_subarray_aggregate_bands.cpp
layout: document
redirect_from:
- /library/tests/daily_offline_subarray_aggregate_bands.cpp
- /library/tests/daily_offline_subarray_aggregate_bands.cpp.html
title: tests/daily_offline_subarray_aggregate_bands.cpp
---
