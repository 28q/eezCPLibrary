---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/DualSegmentTree.hpp
    title: "\u53CC\u5BFE\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u9806\u5E8F\u4ED8\
      \u304D\u533A\u9593\u4F5C\u7528\u3068\u4E00\u70B9\u53D6\u5F97\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/range_affine_point_get
    links:
    - https://judge.yosupo.jp/problem/range_affine_point_get
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_affine_point_get\"\n\
    #line 2 \"daily/data-structure/DualSegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DualSegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/data-structure/DualSegmentTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n\n// Range actions without an\
    \ aggregate; compose(newer, older) means newer after older.\ntemplate<class S,\
    \ class F, class Mapping, class Compose>\nclass DualSegmentTree {\n    using I\
    \ = std::size_t;\n    I base_;\n    std::vector<S> values_;\n    [[no_unique_address]]\
    \ Mapping map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<std::optional<F>>\
    \ tags_;\n\n    void cover(I k, const F& f) {\n        if (tags_[k]) tags_[k]\
    \ = compose_(f, *tags_[k]);\n        else tags_[k] = f;\n    }\n    void push(I\
    \ k) {\n        if (!tags_[k]) return;\n        cover(2 * k, *tags_[k]);\n   \
    \     cover(2 * k + 1, *tags_[k]);\n        tags_[k].reset();\n    }\n    void\
    \ edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <= a || b <= l) return;\n\
    \        if (l <= a && b <= r) { cover(k, f); return; }\n        push(k);\n  \
    \      const I m = a + (b - a) / 2;\n        edit(2 * k, a, m, l, r, f);\n   \
    \     edit(2 * k + 1, m, b, l, r, f);\n    }\n\npublic:\n    DualSegmentTree(std::vector<S>\
    \ a, Mapping mapping, Compose compose)\n        : base_(segment_tree_detail::leaves(a.size())),\
    \ values_(std::move(a)),\n          map_(std::move(mapping)), compose_(std::move(compose)),\
    \ tags_(2 * base_) {}\n\n    I size() const noexcept { return values_.size();\
    \ }\n    void apply(I l, I r, const F& f) {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"dual segment tree range\");\n        if (l != r) edit(1,\
    \ 0, base_, l, r, f);\n    }\n    S get(I i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"dual segment tree index\");\n        S value = values_[i];\n\
    \        for (I k = base_ + i; k; k >>= 1)\n            if (tags_[k]) value =\
    \ map_(*tags_[k], value);\n        return value;\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= size()) throw std::out_of_range(\"dual segment tree index\"\
    );\n        const I k = base_ + i;\n        for (auto depth = std::bit_width(base_)\
    \ - 1; depth; --depth) push(k >> depth);\n        tags_[k].reset();\n        values_[i]\
    \ = std::move(value);\n    }\n};\n\n\ntemplate<class F, class S, class Mapping,\
    \ class Compose>\nauto make_dual_segment_tree(std::vector<S> a, Mapping mapping,\
    \ Compose compose) {\n    return DualSegmentTree<S, F, Mapping, Compose>(std::move(a),\
    \ std::move(mapping), std::move(compose));\n}\n\n} // namespace eez::daily\n#line\
    \ 3 \"verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp\"\n\
    #include <iostream>\nconstexpr long long mod=998244353;\nstruct F{long long a,b;};\n\
    int main(){\n    std::cin.tie(nullptr)->sync_with_stdio(false);\n    auto map=[](F\
    \ f,long long x){return (f.a*x+f.b)%mod;};\n    auto compose=[](F f,F g){return\
    \ F{f.a*g.a%mod,(f.a*g.b+f.b)%mod};};\n    int n,q;std::cin>>n>>q;\n    std::vector<long\
    \ long> a(n);for(auto& x:a)std::cin>>x;\n    auto tree=eez::daily::make_dual_segment_tree<F>(std::move(a),map,compose);\n\
    \    for(;q--;){\n        int t,l;std::cin>>t>>l;\n        if(t==0){int r;F f;std::cin>>r>>f.a>>f.b;tree.apply(l,r,f);}\n\
    \        else std::cout<<tree.get(l)<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_affine_point_get\"\
    \n#include \"../../daily/data-structure/DualSegmentTree.hpp\"\n#include <iostream>\n\
    constexpr long long mod=998244353;\nstruct F{long long a,b;};\nint main(){\n \
    \   std::cin.tie(nullptr)->sync_with_stdio(false);\n    auto map=[](F f,long long\
    \ x){return (f.a*x+f.b)%mod;};\n    auto compose=[](F f,F g){return F{f.a*g.a%mod,(f.a*g.b+f.b)%mod};};\n\
    \    int n,q;std::cin>>n>>q;\n    std::vector<long long> a(n);for(auto& x:a)std::cin>>x;\n\
    \    auto tree=eez::daily::make_dual_segment_tree<F>(std::move(a),map,compose);\n\
    \    for(;q--;){\n        int t,l;std::cin>>t>>l;\n        if(t==0){int r;F f;std::cin>>r>>f.a>>f.b;tree.apply(l,r,f);}\n\
    \        else std::cout<<tree.get(l)<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/DualSegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-daily-range-affine-point-get.test.cpp
---
