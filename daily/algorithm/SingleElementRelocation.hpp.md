---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/LongestCommonSubsequence.hpp
    title: "\u6700\u9577\u5171\u901A\u90E8\u5206\u5217\uFF08LCS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sequence_judge_samples.cpp
    title: tests/daily_sequence_judge_samples.cpp
  - icon: ':warning:'
    path: tests/single_element_relocation.cpp
    title: tests/single_element_relocation.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleElementRelocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleElementRelocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleElementRelocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleElementRelocation.hpp.html\n\
    #line 2 \"daily/algorithm/LongestCommonSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nnamespace lcs_detail {\nusing Indices\
    \ = std::vector<std::pair<std::size_t,std::size_t>>;\n// Prefix lengths against\
    \ the shorter sequence; backward scans compute suffixes.\ntemplate<class Match>\n\
    std::vector<std::size_t> row(std::size_t l, std::size_t r, std::size_t p, std::size_t\
    \ q,\n                             bool backward, Match& match) {\n    std::vector<std::size_t>\
    \ d(q-p+1);\n    for (std::size_t i=0; i<r-l; ++i) {\n        std::size_t diag=0;\n\
    \        for (std::size_t j=0; j<q-p; ++j) {\n            auto old=d[j+1];\n \
    \           d[j+1] = match(backward?r-1-i:l+i, backward?q-1-j:p+j) ? diag+1 :\
    \ std::max(d[j],old);\n            diag=old;\n        }\n    }\n    return d;\n\
    }\ntemplate<class Match>\nIndices witness(std::size_t n, std::size_t m, Match\
    \ match, bool swap_axes) {\n    Indices out;\n    auto add=[&](auto i, auto j){\
    \ if (swap_axes) out.emplace_back(j,i); else out.emplace_back(i,j); };\n    auto\
    \ rec=[&](auto&& self, std::size_t l, std::size_t r, std::size_t p, std::size_t\
    \ q)->void {\n        if (l==r || p==q) return;\n        if (r-l==1) { for (auto\
    \ j=p;j<q;++j) if (match(l,j)) { add(l,j); break; } return; }\n        if (q-p==1)\
    \ { for (auto i=l;i<r;++i) if (match(i,p)) { add(i,p); break; } return; }\n  \
    \      const auto mid=l+(r-l)/2;\n        std::size_t split=0;\n        {\n  \
    \          auto left=row(l,mid,p,q,false,match), right=row(mid,r,p,q,true,match);\n\
    \            for (std::size_t j=1;j<=q-p;++j)\n                if (left[j]+right[q-p-j]\
    \ > left[split]+right[q-p-split]) split=j;\n        }\n        self(self,l,mid,p,p+split);\
    \ self(self,mid,r,p+split,q);\n    };\n    rec(rec,0,n,0,m);\n    return out;\n\
    }\n} // namespace lcs_detail\n\ntemplate<class A, class B, class Eq=std::equal_to<>>\n\
    std::size_t lcs_length(const A& a, const B& b, Eq eq={}) {\n    const std::size_t\
    \ n=a.size(), m=b.size();\n    if (n==0 || m==0) return 0;\n    bool swap_axes=n<m;\n\
    \    auto match=[&](auto i,auto j){return swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n\
    \    return lcs_detail::row(0,std::max(n,m),0,std::min(n,m),false,match).back();\n\
    }\ntemplate<class A, class B, class Eq=std::equal_to<>>\nstd::vector<std::pair<std::size_t,std::size_t>>\
    \ lcs_indices(const A& a, const B& b, Eq eq={}) {\n    const std::size_t n=a.size(),\
    \ m=b.size();\n    bool swap_axes=n<m;\n    auto match=[&](auto i,auto j){return\
    \ swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n    return lcs_detail::witness(std::max(n,m),std::min(n,m),match,swap_axes);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
    #line 7 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class LisOrder { strict, nondecreasing };\nstruct LisResult {\n  \
    \  std::vector<std::size_t> indices, ending_length;\n};\nnamespace lis_detail\
    \ {\ntemplate<class Seq, class Less, class Visit>\nstd::vector<std::size_t> tails(const\
    \ Seq& a, LisOrder order, Less less, Visit visit) {\n    std::vector<std::size_t>\
    \ t;\n    for (std::size_t i=0; i<a.size(); ++i) {\n        auto before = [&](auto\
    \ x, auto y) { return less(a[x],a[y]); };\n        auto it = order == LisOrder::strict\
    \ ? std::lower_bound(t.begin(),t.end(),i,before)\n                           \
    \                 : std::upper_bound(t.begin(),t.end(),i,before);\n        auto\
    \ k = static_cast<std::size_t>(it-t.begin());\n        visit(i,k,k ? t[k-1] :\
    \ a.size());\n        if (it == t.end()) t.push_back(i); else *it = i;\n    }\n\
    \    return t;\n}\n} // namespace lis_detail\n\ntemplate<class Seq, class Less\
    \ = std::less<>>\nstd::size_t lis_length(const Seq& a, LisOrder order = LisOrder::strict,\
    \ Less less = {}) {\n    return lis_detail::tails(a,order,less,[](auto,auto,auto){}).size();\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nLisResult longest_increasing_subsequence(const\
    \ Seq& a, LisOrder order = LisOrder::strict, Less less = {}) {\n    LisResult\
    \ out;\n    out.ending_length.resize(a.size());\n    std::vector<std::size_t>\
    \ prev(a.size());\n    auto t = lis_detail::tails(a,order,less,[&](auto i, auto\
    \ k, auto p){\n        out.ending_length[i] = k+1;\n        prev[i] = p;\n   \
    \ });\n    if (!t.empty()) {\n        for (auto i=t.back(); i!=a.size(); i=prev[i])\
    \ out.indices.push_back(i);\n        std::reverse(out.indices.begin(),out.indices.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/FenwickTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 5 \"daily/data-structure/FenwickTree.hpp\"\n#include <stdexcept>\n\
    #line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n    static\
    \ std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n); }\n\npublic:\n\
    \    using size_type = std::size_t;\n    explicit FenwickTree(size_type n) : tree_(n,\
    \ T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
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
    \ 8 \"daily/algorithm/SingleElementRelocation.hpp\"\n#include <limits>\n#include\
    \ <map>\n#include <optional>\n#line 13 \"daily/algorithm/SingleElementRelocation.hpp\"\
    \n\nnamespace eez::daily {\n\n// One operation: remove a single occurrence and\
    \ reinsert it at any position.\n// from is before removal; to is the insertion\
    \ index after removal.\nclass SingleElementRelocation {\n    using S = std::size_t;\n\
    \    using Matches = std::vector<std::pair<S,S>>;\n    S n_, lo_ = 0, hi_, kinds_\
    \ = 0;\n    std::vector<S> p_, q_, match_j_, match_i_; // sparse match pairs in\
    \ source order\n    bool ok_ = false;\n\n    Matches middle_kept() const {\n \
    \       if (match_j_.empty()) return lcs_indices(p_,q_);\n        Matches a;\n\
    \        for (S k : longest_increasing_subsequence(match_j_).indices)\n      \
    \      a.emplace_back(match_i_.empty()?k:match_i_[k],match_j_[k]);\n        return\
    \ a;\n    }\npublic:\n    struct Move { S original_index, from, to; };\n    struct\
    \ Plan {\n        Matches kept; // (original index, target index) for unmoved\
    \ occurrences\n        std::vector<Move> moves;\n    };\n\n    template<class\
    \ Seq, class Compare = std::less<>>\n    SingleElementRelocation(const Seq& p,\
    \ const Seq& q, Compare cmp = {}) : n_(p.size()), hi_(n_) {\n        if (n_ !=\
    \ q.size()) return;\n        auto eq = [&](S i) { return !cmp(p[i],q[i]) && !cmp(q[i],p[i]);\
    \ };\n        while (lo_<hi_ && eq(lo_)) ++lo_;\n        while (lo_<hi_ && eq(hi_-1))\
    \ --hi_;\n        const S m=hi_-lo_;\n        if (m==0) { ok_=true; return; }\n\
    \        std::map<typename Seq::value_type,S,Compare> id(cmp);\n        std::vector<S>\
    \ need;\n        for (S i=lo_;i<hi_;++i) {\n            auto [it,fresh]=id.try_emplace(p[i],id.size());\n\
    \            if (fresh) need.push_back(0);\n            S x=it->second; ++need[x];\
    \ p_.push_back(x);\n        }\n        kinds_=id.size();\n        // Only expand\
    \ sparse match sets. Keep worst-case memory linear.\n        const S cap=m>std::numeric_limits<S>::max()/4\
    \ ? std::numeric_limits<S>::max() : 4*m;\n        S pairs=0;\n        bool sparse=true;\n\
    \        for (S f : need) {\n            if (f>(cap-pairs)/f) { sparse=false;\
    \ break; }\n            pairs+=f*f;\n        }\n        for (S i=lo_;i<hi_;++i)\
    \ {\n            auto it=id.find(q[i]);\n            if (it==id.end() || !need[it->second])\
    \ return;\n            --need[it->second]; q_.push_back(it->second);\n       \
    \ }\n        if (kinds_==m) {\n            std::vector<S> pos(m);\n          \
    \  for (S j=0;j<m;++j) pos[q_[j]]=j;\n            match_j_.reserve(m);\n     \
    \       for (S x : p_) match_j_.push_back(pos[x]);\n        } else if (sparse)\
    \ {\n            std::vector<std::vector<S>> pos(kinds_);\n            for (S\
    \ j=0;j<m;++j) pos[q_[j]].push_back(j);\n            match_i_.reserve(pairs);\
    \ match_j_.reserve(pairs);\n            for (S i=0;i<m;++i) {\n              \
    \  const auto& v=pos[p_[i]];\n                // Descending target indices prevent\
    \ an LIS from matching\n                // several target occurrences with one\
    \ source occurrence.\n                for (auto it=v.rbegin();it!=v.rend();++it)\
    \ {\n                    match_i_.push_back(i); match_j_.push_back(*it);\n   \
    \             }\n            }\n        }\n        ok_=true;\n    }\n\n    bool\
    \ reachable() const { return ok_; }\n    std::optional<S> min_moves() const {\n\
    \        if (!ok_) return std::nullopt;\n        return p_.size() - (match_j_.empty()\
    \ ? lcs_length(p_,q_) : lis_length(match_j_));\n    }\n\n    std::optional<Plan>\
    \ plan() const {\n        if (!ok_) return std::nullopt;\n        Plan w;\n  \
    \      const S m=p_.size();\n        auto a=middle_kept();\n        w.kept.reserve(n_-(m-a.size()));\n\
    \        for (S i=0;i<lo_;++i) w.kept.emplace_back(i,i);\n        for (auto [i,j]\
    \ : a) w.kept.emplace_back(i+lo_,j+lo_);\n        for (S i=hi_;i<n_;++i) w.kept.emplace_back(i,i);\n\
    \        if (!m) return w;\n\n        // Merge original slots with as-yet-empty\
    \ target slots. Positions in a\n        // matched pair share a slot. Both coordinate\
    \ sequences are increasing.\n        std::vector<S> src(m), dst(m), who(m,m);\n\
    \        std::vector<char> fixed(m);\n        S i=0,j=0,slots=0;\n        for\
    \ (auto [x,y] : a) {\n            while (i<x) src[i++]=slots++;\n            while\
    \ (j<y) dst[j++]=slots++;\n            fixed[x]=true; who[y]=x;\n            src[i++]=dst[j++]=slots++;\n\
    \        }\n        while (i<m) src[i++]=slots++;\n        while (j<m) dst[j++]=slots++;\n\
    \        std::vector<std::vector<S>> spare(kinds_);\n        std::vector<std::ptrdiff_t>\
    \ occupied(slots);\n        for (S x=0;x<m;++x) {\n            occupied[src[x]]=1;\n\
    \            if (!fixed[x]) spare[p_[x]].push_back(x);\n        }\n        FenwickTree<std::ptrdiff_t>\
    \ live(std::move(occupied));\n        w.moves.reserve(m-a.size());\n        for\
    \ (S y=0;y<m;++y) if (who[y]==m) {\n            auto& pool=spare[q_[y]]; S x=pool.back();\
    \ pool.pop_back();\n            S from=static_cast<S>(live.prefix_sum(src[x]));\n\
    \            live.add(src[x],-1);\n            S to=static_cast<S>(live.prefix_sum(dst[y]));\n\
    \            live.add(dst[y],1);\n            w.moves.push_back({lo_+x,lo_+from,lo_+to});\n\
    \        }\n        return w;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleElementRelocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleElementRelocation.hpp.html\n\
    #include \"LongestCommonSubsequence.hpp\"\n#include \"LongestIncreasingSubsequence.hpp\"\
    \n#include \"../data-structure/FenwickTree.hpp\"\n#include <cstddef>\n#include\
    \ <functional>\n#include <limits>\n#include <map>\n#include <optional>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// One operation:\
    \ remove a single occurrence and reinsert it at any position.\n// from is before\
    \ removal; to is the insertion index after removal.\nclass SingleElementRelocation\
    \ {\n    using S = std::size_t;\n    using Matches = std::vector<std::pair<S,S>>;\n\
    \    S n_, lo_ = 0, hi_, kinds_ = 0;\n    std::vector<S> p_, q_, match_j_, match_i_;\
    \ // sparse match pairs in source order\n    bool ok_ = false;\n\n    Matches\
    \ middle_kept() const {\n        if (match_j_.empty()) return lcs_indices(p_,q_);\n\
    \        Matches a;\n        for (S k : longest_increasing_subsequence(match_j_).indices)\n\
    \            a.emplace_back(match_i_.empty()?k:match_i_[k],match_j_[k]);\n   \
    \     return a;\n    }\npublic:\n    struct Move { S original_index, from, to;\
    \ };\n    struct Plan {\n        Matches kept; // (original index, target index)\
    \ for unmoved occurrences\n        std::vector<Move> moves;\n    };\n\n    template<class\
    \ Seq, class Compare = std::less<>>\n    SingleElementRelocation(const Seq& p,\
    \ const Seq& q, Compare cmp = {}) : n_(p.size()), hi_(n_) {\n        if (n_ !=\
    \ q.size()) return;\n        auto eq = [&](S i) { return !cmp(p[i],q[i]) && !cmp(q[i],p[i]);\
    \ };\n        while (lo_<hi_ && eq(lo_)) ++lo_;\n        while (lo_<hi_ && eq(hi_-1))\
    \ --hi_;\n        const S m=hi_-lo_;\n        if (m==0) { ok_=true; return; }\n\
    \        std::map<typename Seq::value_type,S,Compare> id(cmp);\n        std::vector<S>\
    \ need;\n        for (S i=lo_;i<hi_;++i) {\n            auto [it,fresh]=id.try_emplace(p[i],id.size());\n\
    \            if (fresh) need.push_back(0);\n            S x=it->second; ++need[x];\
    \ p_.push_back(x);\n        }\n        kinds_=id.size();\n        // Only expand\
    \ sparse match sets. Keep worst-case memory linear.\n        const S cap=m>std::numeric_limits<S>::max()/4\
    \ ? std::numeric_limits<S>::max() : 4*m;\n        S pairs=0;\n        bool sparse=true;\n\
    \        for (S f : need) {\n            if (f>(cap-pairs)/f) { sparse=false;\
    \ break; }\n            pairs+=f*f;\n        }\n        for (S i=lo_;i<hi_;++i)\
    \ {\n            auto it=id.find(q[i]);\n            if (it==id.end() || !need[it->second])\
    \ return;\n            --need[it->second]; q_.push_back(it->second);\n       \
    \ }\n        if (kinds_==m) {\n            std::vector<S> pos(m);\n          \
    \  for (S j=0;j<m;++j) pos[q_[j]]=j;\n            match_j_.reserve(m);\n     \
    \       for (S x : p_) match_j_.push_back(pos[x]);\n        } else if (sparse)\
    \ {\n            std::vector<std::vector<S>> pos(kinds_);\n            for (S\
    \ j=0;j<m;++j) pos[q_[j]].push_back(j);\n            match_i_.reserve(pairs);\
    \ match_j_.reserve(pairs);\n            for (S i=0;i<m;++i) {\n              \
    \  const auto& v=pos[p_[i]];\n                // Descending target indices prevent\
    \ an LIS from matching\n                // several target occurrences with one\
    \ source occurrence.\n                for (auto it=v.rbegin();it!=v.rend();++it)\
    \ {\n                    match_i_.push_back(i); match_j_.push_back(*it);\n   \
    \             }\n            }\n        }\n        ok_=true;\n    }\n\n    bool\
    \ reachable() const { return ok_; }\n    std::optional<S> min_moves() const {\n\
    \        if (!ok_) return std::nullopt;\n        return p_.size() - (match_j_.empty()\
    \ ? lcs_length(p_,q_) : lis_length(match_j_));\n    }\n\n    std::optional<Plan>\
    \ plan() const {\n        if (!ok_) return std::nullopt;\n        Plan w;\n  \
    \      const S m=p_.size();\n        auto a=middle_kept();\n        w.kept.reserve(n_-(m-a.size()));\n\
    \        for (S i=0;i<lo_;++i) w.kept.emplace_back(i,i);\n        for (auto [i,j]\
    \ : a) w.kept.emplace_back(i+lo_,j+lo_);\n        for (S i=hi_;i<n_;++i) w.kept.emplace_back(i,i);\n\
    \        if (!m) return w;\n\n        // Merge original slots with as-yet-empty\
    \ target slots. Positions in a\n        // matched pair share a slot. Both coordinate\
    \ sequences are increasing.\n        std::vector<S> src(m), dst(m), who(m,m);\n\
    \        std::vector<char> fixed(m);\n        S i=0,j=0,slots=0;\n        for\
    \ (auto [x,y] : a) {\n            while (i<x) src[i++]=slots++;\n            while\
    \ (j<y) dst[j++]=slots++;\n            fixed[x]=true; who[y]=x;\n            src[i++]=dst[j++]=slots++;\n\
    \        }\n        while (i<m) src[i++]=slots++;\n        while (j<m) dst[j++]=slots++;\n\
    \        std::vector<std::vector<S>> spare(kinds_);\n        std::vector<std::ptrdiff_t>\
    \ occupied(slots);\n        for (S x=0;x<m;++x) {\n            occupied[src[x]]=1;\n\
    \            if (!fixed[x]) spare[p_[x]].push_back(x);\n        }\n        FenwickTree<std::ptrdiff_t>\
    \ live(std::move(occupied));\n        w.moves.reserve(m-a.size());\n        for\
    \ (S y=0;y<m;++y) if (who[y]==m) {\n            auto& pool=spare[q_[y]]; S x=pool.back();\
    \ pool.pop_back();\n            S from=static_cast<S>(live.prefix_sum(src[x]));\n\
    \            live.add(src[x],-1);\n            S to=static_cast<S>(live.prefix_sum(dst[y]));\n\
    \            live.add(dst[y],1);\n            w.moves.push_back({lo_+x,lo_+from,lo_+to});\n\
    \        }\n        return w;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/LongestCommonSubsequence.hpp
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleElementRelocation.hpp
  requiredBy:
  - tests/single_element_relocation.cpp
  - tests/daily_sequence_judge_samples.cpp
  timestamp: '2026-12-24 00:53:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleElementRelocation.hpp
layout: document
title: "1 \u8981\u7D20\u3092\u4EFB\u610F\u306E\u4F4D\u7F6E\u3078\u518D\u633F\u5165\
  \u3059\u308B\u6700\u5C0F\u56DE\u6570"
---

## 問題

列 $P,Q$ が与えられる。1 回の操作で、$P$ から 1 要素を抜き、**任意の位置**（先頭・末尾も可）に挿し直せる。$P$ を $Q$ にできるかを判定し、可能なら最小操作回数と手順を求める。同じ値が複数回現れてよい。

たとえば $[3,1,2,1]$ から $[1,2,3,1]$ へは、先頭の $3$ を抜いて二つ目の $1$ の直前に挿す 1 回でよい。移動距離は数えない。

## 使用例

~~~cpp
#include "daily/algorithm/SingleElementRelocation.hpp"
#include <cassert>
#include <vector>
int main() {
    std::vector<int> p{3,1,2,1}, q{1,2,3,1};
    eez::daily::SingleElementRelocation t(p,q);
    assert(t.min_moves() == 1);
    auto w = t.plan().value();
    for (auto move : w.moves) {
        // from は削除前、to は削除後の添字。そのまま insert に渡す。
        int x = p[move.from];
        p.erase(p.begin()+move.from);
        p.insert(p.begin()+move.to,x);
    }
    assert(p == q);
}
~~~

## API

- `eez::daily::SingleElementRelocation t(p,q[,cmp])`：同一型の 2 列を受け取る。要素はコピー可能、添字アクセスは定数時間。厳密弱順序 `cmp`（既定は昇順）で同値な値は交換可能とみなす。
- `t.reachable() -> bool`：長さと各値の出現回数が一致するか。
- `t.min_moves() -> optional<size_t>`：可能なら最小回数、不可能なら `nullopt`。
- `t.plan() -> optional<Plan>`：最短手順の一例。不可能なら `nullopt`。`moves` は実行順。`kept` は一度も動かさない出現の添字対 `(元のPの位置, Qの位置)` で、両軸で狭義増加。

`Move{original_index, from, to}` の 3 値はすべて 0 始まり。`original_index` は元の $P$ における出現識別子。`from` は**操作直前**の位置、`to` は**抜いた後**の挿入位置で、右への移動でも引き直す必要はない。末尾への挿入は `to == N-1`。

## 根拠

1. 動かさない要素の並びは両方の列の部分列になる。従って、長さ $N$ の列では少なくとも $N-\mathrm{LCS}(P,Q)$ 回必要。
2. 逆に最長共通部分列に対応する出現を固定する。残った元の出現を、値の等しい未割当の目標位置に 1 対 1 で対応させる。固定した出現の間にある各目標位置へ、対応する要素を 1 回ずつ移せばよい。よって下界を達成する。
3. 具体的な添字の復元では、元の各位置に「元スロット」、目標の各位置に「到着スロット」を順序どおり予約し、固定する対応だけを同じスロットにする。この一列の占有数を Fenwick 木に置く。元スロットより前の占有数が `from`、そこを空けて到着スロットより前の占有数を求めたものが `to`。全移動後は目標順のスロットだけが埋まる。

## 計算量と使い分け

$N$ を列長とする。両列の一致する接頭辞・接尾辞はそのまま固定しても LCS を短くしない。取り除いた残りの長さを $M$、その中の異なる値の個数を $D$ とする。比較 1 回は定数時間、対数は 1 以上とする。

| 条件 | `min_moves()` | `plan()` |
|---|---|---|
| $M=0$（既に一致） | $O(1)$ | $O(N)$（固定する全添字を返す） |
| 一致する出現対の数 $R=\sum_x f_x^2\le 4M$ | $O(M\log M)$ | $O(N+M\log M)$ |
| $R>4M$（重複が密） | $O(M^2)$ | $O(N+M^2)$ |

前処理は $O(N+M\log D)$ 時間、保持領域は $O(M)$。`reachable()` は $O(1)$。結果のキャッシュはしない。手順も含む全体の領域は $O(N)$。異なる多重集合を与えた場合には前処理で検出し、以降の問い合わせは定数時間。

値が全て異なれば、$P$ の各値を $Q$ での添字に置き換えた列の LIS が LCS になる。少数の重複があるときは、元の出現ごとに一致する目標位置を**降順**に並べてから LIS をとる。同じ元位置や同じ目標位置は 2 回使われず、任意の共通部分列はこうした増加列に対応する。$R\le 4M$ とするのはメモリを線形に保つための実装上の閾値。密な場合には 1 行 DP と Hirschberg 法に切り替える。

先頭または末尾にしか挿せない問題には、任意位置を許すこの距離は使えない。挿入と削除を別々の操作として数える編集距離とも異なる。

## 検証

小さな 3 値列について、可能な全ての抜き取り・挿入操作で独立に最短距離を求め、最小回数と比較する。手順は通常の vector の erase/insert で実行し、操作時の添字・出現 ID・固定部分・最終列を確認する。20 万要素の逆順・回転・少数重複・長い一致部分でも検証する。

## 対応する問題

[CSES 1162 — Sorting Methods](https://cses.fi/problemset/task/1162/) は、$1,\ldots,N$ の順列 $P$ を昇順 $Q$ にする最小手数を、次の **4 種類それぞれの操作** について求める。挿入位置が自由なのは 3 番目だけ。

| 出力順 | 使える操作 | 対応する API |
|---|---|---|
| 1 | 隣り合う 2 要素を交換 | [`inversion_count(P)`](https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html) |
| 2 | 任意の 2 要素を交換 | [`arbitrary_swap_plan(P,Q)->swaps.size()`](https://28q.github.io/eezCPLibrary/daily/algorithm/SwapRearrangement.hpp.html)（値が相異なるので最短） |
| 3 | 1 要素を任意の位置へ移動 | `SingleElementRelocation(P,Q).min_moves().value()` |
| 4 | 1 要素を先頭に移動 | [`MoveToEndTransform(P,Q).front_count().value()`](https://28q.github.io/eezCPLibrary/daily/algorithm/MoveToEndTransform.hpp.html) |

順列に対する 3 番目の答えは $N-\mathrm{LIS}(P)$（狭義 LIS）に等しい。回数だけなら [`P.size() - lis_length(P)`](https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html) でもよい。4 番目は移動先が先頭に限られるので、3 番目とは別の問題。公式サンプルの 4 個の答えは順に $20,6,5,6$（ローカルで照合。オンライン提出ではない）。
