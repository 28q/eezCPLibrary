---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/string/WordSubsequences.hpp
    title: "DFA \u304C\u53D7\u7406\u3059\u308B\u7570\u306A\u308B\u90E8\u5206\u5217\
      \u306E\u500B\u6570\u3068\u8F9E\u66F8\u9806\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/number_of_subsequences
    links:
    - https://judge.yosupo.jp/problem/number_of_subsequences
  bundledCode: "#line 1 \"verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/number_of_subsequences\"\n\
    #line 2 \"fast/string/WordSubsequences.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/WordSubsequences.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Distinct nonempty subsequence\
    \ words accepted by a weighted deterministic\n// automaton. The representative\
    \ of each word is its greedy embedding.\ntemplate<class S>\nclass WordSubsequences\
    \ {\npublic:\n    using T = std::remove_cvref_t<decltype(std::declval<const S&>().zero())>;\n\
    \    using Count = __uint128_t;\n    struct Profile { Count count; T total; };\n\
    \    struct Step { int to; T weight; }; // -1 means no transition\nprivate:\n\
    \    static constexpr Count cap = Count(1)<<64;\n    struct Node {\n        std::uint64_t\
    \ count;\n        int left, right; // negative left encodes saturation; leaf right\
    \ is pos+1\n    };\n    S op_;\n    int n_, q_, sigma_;\n    std::vector<int>\
    \ letters_, root_;\n    std::vector<Step> step_;\n    std::vector<std::optional<T>>\
    \ final_;\n    std::vector<Node> tree_;\n    std::vector<T> sum_;\n\n    void\
    \ check(int pos,int q) const {\n        if (pos < 0 || pos > n_ || q < 0 || q\
    \ >= q_)\n            throw std::out_of_range(\"WordSubsequences: position or\
    \ state\");\n    }\n    int root(int pos,int q) const { return root_[pos*q_+q];\
    \ }\n    const Step& edge(int q,int a) const { return step_[q*sigma_+a]; }\n \
    \   int left(int v) const { return tree_[v].left < 0 ? ~tree_[v].left : tree_[v].left;\
    \ }\n    Count count(int v) const { return tree_[v].left < 0 ? cap : tree_[v].count;\
    \ }\n    int save(int a,int b,Count c,T value) {\n        int v = int(tree_.size());\n\
    \        tree_.push_back({std::uint64_t(c),c >= cap ? ~a : a,b});\n        sum_.push_back(std::move(value));\n\
    \        return v;\n    }\n    int update(int v,int l,int r,int x,int end,Count\
    \ c,const T& value) {\n        if (r-l == 1) return save(0,end,c,value);\n   \
    \     int m = l+(r-l)/2, a = left(v), b = tree_[v].right;\n        if (x < m)\
    \ a = update(a,l,m,x,end,c,value);\n        else b = update(b,m,r,x,end,c,value);\n\
    \        return save(a,b,count(a)+count(b),op_.add(sum_[a],sum_[b]));\n    }\n\
    \    // Return leaf of coordinate x, adding the number of words beginning\n  \
    \  // with a smaller letter to rank.\n    int locate(int v,int x,Count& rank)\
    \ const {\n        if (x == sigma_) {\n            rank = std::min(cap,rank+count(v));\n\
    \            return 0;\n        }\n        int l = 0, r = sigma_;\n        while\
    \ (r-l > 1) {\n            int m = l+(r-l)/2;\n            if (x < m) v = left(v),\
    \ r = m;\n            else {\n                rank = std::min(cap,rank+count(left(v)));\n\
    \                v = tree_[v].right;\n                l = m;\n            }\n\
    \        }\n        return v;\n    }\n    int code(int c) const {\n        return\
    \ int(std::lower_bound(letters_.begin(),letters_.end(),c)-letters_.begin());\n\
    \    }\n\npublic:\n    // limit separately bounds root slots and tree nodes (including\
    \ node 0).\n    // next(state,symbol) is evaluated once per state and distinct\
    \ symbol.\n    template<class Next>\n    WordSubsequences(const std::vector<int>&\
    \ text,const std::vector<std::optional<T>>& final,\n                     Next\
    \ next,std::size_t limit = 16'000'000,S op = {})\n        : op_(std::move(op))\
    \ {\n        if (final.empty()) throw std::invalid_argument(\"WordSubsequences:\
    \ no states\");\n        limit = std::min(limit,std::size_t(INT_MAX));\n     \
    \   if (text.size() >= limit || final.size() > limit/(text.size()+1))\n      \
    \      throw std::length_error(\"WordSubsequences: root slots\");\n        q_\
    \ = int(final.size());\n        n_ = int(text.size());\n        final_ = final;\n\
    \        letters_ = text;\n        std::sort(letters_.begin(),letters_.end());\n\
    \        letters_.erase(std::unique(letters_.begin(),letters_.end()),letters_.end());\n\
    \        sigma_ = int(letters_.size());\n        std::vector<int> encoded(n_),\
    \ freq(sigma_);\n        for (int i = 0; i < n_; ++i) ++freq[encoded[i] = code(text[i])];\n\
    \        std::vector<int> depth(sigma_,1);\n        for (int x = 0; x < sigma_;\
    \ ++x) {\n            int l = 0, r = sigma_;\n            while (r-l > 1) {\n\
    \                int m = l+(r-l)/2;\n                if (x < m) r = m;\n     \
    \           else l = m;\n                ++depth[x];\n            }\n        }\n\
    \        std::size_t nodes = 1;\n        step_.reserve(sigma_*q_);\n        for\
    \ (int q = 0; q < q_; ++q) for (int x = 0; x < sigma_; ++x) {\n            Step\
    \ e = next(q,letters_[x]);\n            if (e.to < -1 || e.to >= q_) throw std::out_of_range(\"\
    WordSubsequences: transition\");\n            if (e.to >= 0) {\n             \
    \   if (std::size_t(freq[x]) > (limit-nodes)/depth[x])\n                    throw\
    \ std::length_error(\"WordSubsequences: nodes\");\n                nodes += std::size_t(freq[x])*depth[x];\n\
    \            }\n            step_.push_back(std::move(e));\n        }\n      \
    \  tree_.reserve(nodes);\n        sum_.reserve(nodes);\n        root_.resize((n_+1)*q_);\n\
    \        save(0,0,0,op_.zero());\n        for (int i = n_; i-- > 0;) for (int\
    \ q = 0; q < q_; ++q) {\n            int v = root(i+1,q), x = encoded[i];\n  \
    \          const Step& e = edge(q,x);\n            if (e.to >= 0) {\n        \
    \        int u = root(i+1,e.to);\n                const auto& f = final_[e.to];\n\
    \                T tail = f ? op_.add(*f,sum_[u]) : T(sum_[u]);\n            \
    \    v = update(v,0,sigma_,x,i+1,count(u)+int(bool(f)),op_.mul(e.weight,tail));\n\
    \            }\n            root_[i*q_+q] = v;\n        }\n    }\n    Profile\
    \ all(int pos,int q) const {\n        check(pos,q);\n        int v = root(pos,q);\n\
    \        return {count(v),sum_[v]};\n    }\n    Profile prefix(int pos,int q,const\
    \ std::vector<int>& pattern) const {\n        check(pos,q);\n        if (pattern.empty())\
    \ return all(pos,q);\n        T factor = op_.one();\n        Count unused = 0;\n\
    \        for (int c : pattern) {\n            int x = code(c);\n            if\
    \ (x == sigma_ || letters_[x] != c) return {0,op_.zero()};\n            int v\
    \ = locate(root(pos,q),x,unused);\n            if (!v) return {0,op_.zero()};\n\
    \            const Step& e = edge(q,x);\n            factor = op_.mul(factor,e.weight);\n\
    \            q = e.to;\n            pos = tree_[v].right;\n        }\n       \
    \ auto p = all(pos,q);\n        if (final_[q]) {\n            p.count = std::min(cap,p.count+1);\n\
    \            p.total = op_.add(*final_[q],p.total);\n        }\n        p.total\
    \ = op_.mul(factor,p.total);\n        return p;\n    }\n    Count less(int pos,int\
    \ q,const std::vector<int>& pattern) const {\n        check(pos,q);\n        Count\
    \ rank = 0;\n        bool nonempty = false;\n        for (int c : pattern) {\n\
    \            if (nonempty && final_[q]) rank = std::min(cap,rank+1);\n       \
    \     int x = code(c), v = locate(root(pos,q),x,rank);\n            if (!v ||\
    \ letters_[x] != c) break;\n            q = edge(q,x).to;\n            pos = tree_[v].right;\n\
    \            nonempty = true;\n        }\n        return rank;\n    }\n    std::optional<std::vector<int>>\
    \ kth(int pos,int q,std::uint64_t k) const {\n        check(pos,q);\n        Count\
    \ rank = k;\n        int v = root(pos,q);\n        if (count(v) <= rank) return\
    \ std::nullopt;\n        std::vector<int> indices;\n        for (;;) {\n     \
    \       int l = 0, r = sigma_;\n            while (r-l > 1) {\n              \
    \  int m = l+(r-l)/2;\n                Count a = count(left(v));\n           \
    \     if (rank < a) v = left(v), r = m;\n                else rank -= a, v = tree_[v].right,\
    \ l = m;\n            }\n            q = edge(q,l).to;\n            pos = tree_[v].right;\n\
    \            indices.push_back(pos-1);\n            if (final_[q]) {\n       \
    \         if (!rank) return indices;\n                --rank;\n            }\n\
    \            v = root(pos,q);\n        }\n    }\n};\n} // namespace eez::fast\n\
    #line 3 \"verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp\"\
    \nstruct M{static constexpr unsigned p=998244353;unsigned zero()const{return 0;}unsigned\
    \ one()const{return 1;}unsigned add(unsigned a,unsigned b)const{return a+b>=p?a+b-p:a+b;}unsigned\
    \ mul(unsigned a,unsigned b)const{return uint64_t(a)*b%p;}};\nint main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int\
    \ n;std::cin>>n;std::vector<int>a(n);for(int&x:a)std::cin>>x;using W=eez::fast::WordSubsequences<M>;W\
    \ w(a,std::vector<std::optional<unsigned>>{1},[](int,int){return W::Step{0,1};});std::cout<<w.all(0,0).total<<'\\\
    n';}\n"
  code: '#define PROBLEM "https://judge.yosupo.jp/problem/number_of_subsequences"

    #include "../../fast/string/WordSubsequences.hpp"

    #include <iostream>

    #include <optional>

    #include <vector>

    struct M{static constexpr unsigned p=998244353;unsigned zero()const{return 0;}unsigned
    one()const{return 1;}unsigned add(unsigned a,unsigned b)const{return a+b>=p?a+b-p:a+b;}unsigned
    mul(unsigned a,unsigned b)const{return uint64_t(a)*b%p;}};

    int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n;std::cin>>n;std::vector<int>a(n);for(int&x:a)std::cin>>x;using
    W=eez::fast::WordSubsequences<M>;W w(a,std::vector<std::optional<unsigned>>{1},[](int,int){return
    W::Step{0,1};});std::cout<<w.all(0,0).total<<''\n'';}

    '
  dependsOn:
  - fast/string/WordSubsequences.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp
- /verify/verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp.html
title: verify/verify-yosupo-other/yosupo-number-of-subsequences-word.test.cpp
---
