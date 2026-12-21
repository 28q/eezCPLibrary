---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/AlphabeticPrefixTree.hpp
    title: "\u8A18\u53F7\u9806\u3092\u4FDD\u3064\u6700\u5C0F\u8CBB\u7528\u306E\u4E8C\
      \u9032\u63A5\u982D\u8F9E\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/AlphabeticPrefixTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass AlphabeticPrefixTree {\n\
    public:\n    static constexpr auto npos=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::size_t left=npos,right=npos,parent=npos; };\n\n    explicit\
    \ AlphabeticPrefixTree(std::span<const std::uint64_t> weights) {\n        const\
    \ Id n=weights.size();\n        if (!n) return;\n        if (n>nodes_.max_size()/2+1)\
    \ throw std::length_error(\"alphabetic prefix tree size\");\n        depths_.resize(n);\n\
    \        nodes_.resize(n);\n        nodes_.reserve(n+(n-1));\n        if (n==1)\
    \ {root_=0;return;}\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        U total=0;\n        struct Item { U weight; Id id; };\n        std::vector<Item>\
    \ items;\n        items.reserve(n);\n        for (Id i=0;i<n;++i) {\n        \
    \    if (weights[i]>max-total) throw std::overflow_error(\"alphabetic prefix tree\
    \ cost overflow\");\n            total+=weights[i];\n            items.push_back({weights[i],i});\n\
    \        }\n        std::vector<std::pair<Id,Id>> aux;\n        aux.reserve(n-1);\n\
    \        // Garsia\u2013Wachs first phase, with implicit +infinity sentinels.\n\
    \        while (items.size()>1) {\n            Id i=0;\n            while (i+2<items.size()\
    \ && items[i].weight>items[i+2].weight) ++i;\n            const auto x=items[i],y=items[i+1];\n\
    \            const U combined=x.weight+y.weight; // <= total input weight\n  \
    \          if (combined>max-cost_) throw std::overflow_error(\"alphabetic prefix\
    \ tree cost overflow\");\n            cost_+=combined;\n            const Id id=n+aux.size();\n\
    \            aux.emplace_back(x.id,y.id);\n            items.erase(items.begin()+i,items.begin()+i+2);\n\
    \            while (i && items[i-1].weight<combined) --i;\n            items.insert(items.begin()+i,{combined,id});\n\
    \        }\n\n        std::vector<std::pair<Id,Id>> stack{ {items.front().id,0}\
    \ };\n        while (!stack.empty()) {\n            const auto [id,depth]=stack.back();\n\
    \            stack.pop_back();\n            if (id<n) depths_[id]=depth;\n   \
    \         else {\n                const auto [l,r]=aux[id-n];\n              \
    \  stack.emplace_back(l,depth+1);\n                stack.emplace_back(r,depth+1);\n\
    \            }\n        }\n        // The depths can be realized in the original\
    \ leaf order.\n        for (Id i=0;i<n;++i) {\n            stack.emplace_back(i,depths_[i]);\n\
    \            while (stack.size()>1 && stack.back().second==stack[stack.size()-2].second)\
    \ {\n                const auto [r,d]=stack.back();\n                stack.pop_back();\n\
    \                const auto l=stack.back().first;\n                const Id parent=nodes_.size();\n\
    \                nodes_.push_back({l,r,npos});\n                nodes_[l].parent=nodes_[r].parent=parent;\n\
    \                stack.back()={parent,d-1};\n            }\n        }\n      \
    \  root_=stack.front().first;\n    }\n\n    std::size_t root() const { return\
    \ root_; }\n    std::uint64_t cost() const { return cost_; }\n    const std::vector<Node>&\
    \ nodes() const { return nodes_; }\n    const std::vector<std::size_t>& depths()\
    \ const { return depths_; }\n\n    std::vector<std::uint8_t> code(std::size_t\
    \ symbol) const {\n        std::vector<std::uint8_t> out;\n        out.reserve(depths_.at(symbol));\n\
    \        for (Id s=symbol,p=nodes_[s].parent; p!=npos; s=p,p=nodes_[s].parent)\n\
    \            out.push_back(nodes_[p].right==s);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n\n    // Decodes exactly one complete codeword (one\
    \ 0/1 byte per input position).\n    std::optional<std::size_t> decode_code(std::span<const\
    \ std::uint8_t> bits) const {\n        auto v=root_;\n        if (v==npos) return\
    \ std::nullopt;\n        for (const auto bit:bits) {\n            if (v<depths_.size()\
    \ || bit>1) return std::nullopt;\n            v=bit ? nodes_[v].right : nodes_[v].left;\n\
    \        }\n        return v<depths_.size() ? std::optional<Id>(v) : std::nullopt;\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  Id root_=npos;\n    U cost_=0;\n    std::vector<Node> nodes_;\n    std::vector<Id>\
    \ depths_;\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_alphabetic_prefix_tree.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ U=std::uint64_t;\nusing Id=std::size_t;\nusing Weights=std::vector<U>;\n\nstatic\
    \ U brute(const Weights& w) {\n    const auto n=w.size();\n    if (!n) return\
    \ 0;\n    std::vector<U> pref(n+1);\n    for (Id i=0;i<n;++i) pref[i+1]=pref[i]+w[i];\n\
    \    std::vector<std::vector<U>> dp(n,std::vector<U>(n+1));\n    for (Id len=2;len<=n;++len)\n\
    \        for (Id l=0;l+len<=n;++l) {\n            const Id r=l+len;\n        \
    \    U best=~U(0);\n            for (Id m=l+1;m<r;++m) best=std::min(best,dp[l][m]+dp[m][r]);\n\
    \            dp[l][r]=best+pref[r]-pref[l];\n        }\n    return dp.front().back();\n\
    }\n\nstatic void check(const Weights& w,U cost) {\n    const AlphabeticPrefixTree\
    \ tree(w);\n    assert(tree.cost()==cost);\n    if (w.empty()) {\n        assert(tree.root()==tree.npos\
    \ && tree.depths().empty() && !tree.decode_code({}));\n        return;\n    }\n\
    \    assert(tree.root()<tree.nodes().size() && tree.nodes().size()==2*w.size()-1);\n\
    \    std::vector<Id> stack{tree.root()},leaf;\n    while (!stack.empty()) {\n\
    \        const auto v=stack.back();\n        stack.pop_back();\n        const\
    \ auto n=tree.nodes()[v];\n        if (v<w.size()) {\n            leaf.push_back(v);\n\
    \            assert(n.left==tree.npos && n.right==tree.npos);\n        } else\
    \ {\n            assert(tree.nodes()[n.left].parent==v && tree.nodes()[n.right].parent==v);\n\
    \            stack.push_back(n.right);\n            stack.push_back(n.left);\n\
    \        }\n    }\n    assert(leaf.size()==w.size());\n    U got=0;\n    std::vector<std::uint8_t>\
    \ prev;\n    for (Id i=0;i<w.size();++i) {\n        assert(leaf[i]==i);\n    \
    \    const auto code=tree.code(i);\n        assert(code.size()==tree.depths()[i]\
    \ && tree.decode_code(code)==i);\n        if (i) {\n            assert(std::lexicographical_compare(prev.begin(),prev.end(),code.begin(),code.end()));\n\
    \            assert(prev.size()>code.size() || !std::equal(prev.begin(),prev.end(),code.begin()));\n\
    \        }\n        prev=code;\n        got+=w[i]*code.size();\n        auto over=code;\n\
    \        over.push_back(0);\n        assert(!tree.decode_code(over));\n    }\n\
    \    assert(got==cost && tree.nodes()[tree.root()].parent==tree.npos);\n}\n\n\
    int main() {\n    check({},0);\n    constexpr U max=~U(0);\n    check({max},0);\n\
    \    check({max-1,1},max);\n    check({max,0,0},max);\n    check({max-10,1,1},max-6);\n\
    \    bool caught=false;\n    try { (void) AlphabeticPrefixTree(Weights{max,1});\
    \ } catch (const std::overflow_error&) {caught=true;}\n    assert(caught);\n \
    \   caught=false;\n    try { (void) AlphabeticPrefixTree(Weights{max-1,0,1});\
    \ } catch (const std::overflow_error&) {caught=true;}\n    assert(caught);\n \
    \   check({10,20,30,40},190);\n    check({10,10,10,10,10},120);\n    check({1000000000,1000000000,1000000000},5000000000ULL);\n\
    \    check({7,6,8,6,1,1},68);\n\n    for (unsigned n=1,pow3=3;n<=8;++n,pow3*=3)\n\
    \        for (unsigned m=0;m<pow3;++m) {\n            auto x=m;\n            Weights\
    \ w(n);\n            for (auto& v:w) {v=x%3;x/=3;}\n            check(w,brute(w));\n\
    \        }\n    std::mt19937 rng(69277);\n    for (int t=0;t<11900;++t) {\n  \
    \      Weights w(rng()%39);\n        for (auto& a:w) a=t%3==0 ? rng()%10 : rng()%1000000001;\n\
    \        check(w,brute(w));\n    }\n    check(Weights(4096,1),4096*12);\n}\n"
  code: "#include \"../daily/string/AlphabeticPrefixTree.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing\
    \ Id=std::size_t;\nusing Weights=std::vector<U>;\n\nstatic U brute(const Weights&\
    \ w) {\n    const auto n=w.size();\n    if (!n) return 0;\n    std::vector<U>\
    \ pref(n+1);\n    for (Id i=0;i<n;++i) pref[i+1]=pref[i]+w[i];\n    std::vector<std::vector<U>>\
    \ dp(n,std::vector<U>(n+1));\n    for (Id len=2;len<=n;++len)\n        for (Id\
    \ l=0;l+len<=n;++l) {\n            const Id r=l+len;\n            U best=~U(0);\n\
    \            for (Id m=l+1;m<r;++m) best=std::min(best,dp[l][m]+dp[m][r]);\n \
    \           dp[l][r]=best+pref[r]-pref[l];\n        }\n    return dp.front().back();\n\
    }\n\nstatic void check(const Weights& w,U cost) {\n    const AlphabeticPrefixTree\
    \ tree(w);\n    assert(tree.cost()==cost);\n    if (w.empty()) {\n        assert(tree.root()==tree.npos\
    \ && tree.depths().empty() && !tree.decode_code({}));\n        return;\n    }\n\
    \    assert(tree.root()<tree.nodes().size() && tree.nodes().size()==2*w.size()-1);\n\
    \    std::vector<Id> stack{tree.root()},leaf;\n    while (!stack.empty()) {\n\
    \        const auto v=stack.back();\n        stack.pop_back();\n        const\
    \ auto n=tree.nodes()[v];\n        if (v<w.size()) {\n            leaf.push_back(v);\n\
    \            assert(n.left==tree.npos && n.right==tree.npos);\n        } else\
    \ {\n            assert(tree.nodes()[n.left].parent==v && tree.nodes()[n.right].parent==v);\n\
    \            stack.push_back(n.right);\n            stack.push_back(n.left);\n\
    \        }\n    }\n    assert(leaf.size()==w.size());\n    U got=0;\n    std::vector<std::uint8_t>\
    \ prev;\n    for (Id i=0;i<w.size();++i) {\n        assert(leaf[i]==i);\n    \
    \    const auto code=tree.code(i);\n        assert(code.size()==tree.depths()[i]\
    \ && tree.decode_code(code)==i);\n        if (i) {\n            assert(std::lexicographical_compare(prev.begin(),prev.end(),code.begin(),code.end()));\n\
    \            assert(prev.size()>code.size() || !std::equal(prev.begin(),prev.end(),code.begin()));\n\
    \        }\n        prev=code;\n        got+=w[i]*code.size();\n        auto over=code;\n\
    \        over.push_back(0);\n        assert(!tree.decode_code(over));\n    }\n\
    \    assert(got==cost && tree.nodes()[tree.root()].parent==tree.npos);\n}\n\n\
    int main() {\n    check({},0);\n    constexpr U max=~U(0);\n    check({max},0);\n\
    \    check({max-1,1},max);\n    check({max,0,0},max);\n    check({max-10,1,1},max-6);\n\
    \    bool caught=false;\n    try { (void) AlphabeticPrefixTree(Weights{max,1});\
    \ } catch (const std::overflow_error&) {caught=true;}\n    assert(caught);\n \
    \   caught=false;\n    try { (void) AlphabeticPrefixTree(Weights{max-1,0,1});\
    \ } catch (const std::overflow_error&) {caught=true;}\n    assert(caught);\n \
    \   check({10,20,30,40},190);\n    check({10,10,10,10,10},120);\n    check({1000000000,1000000000,1000000000},5000000000ULL);\n\
    \    check({7,6,8,6,1,1},68);\n\n    for (unsigned n=1,pow3=3;n<=8;++n,pow3*=3)\n\
    \        for (unsigned m=0;m<pow3;++m) {\n            auto x=m;\n            Weights\
    \ w(n);\n            for (auto& v:w) {v=x%3;x/=3;}\n            check(w,brute(w));\n\
    \        }\n    std::mt19937 rng(69277);\n    for (int t=0;t<11900;++t) {\n  \
    \      Weights w(rng()%39);\n        for (auto& a:w) a=t%3==0 ? rng()%10 : rng()%1000000001;\n\
    \        check(w,brute(w));\n    }\n    check(Weights(4096,1),4096*12);\n}\n"
  dependsOn:
  - daily/string/AlphabeticPrefixTree.hpp
  isVerificationFile: false
  path: tests/daily_alphabetic_prefix_tree.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_alphabetic_prefix_tree.cpp
layout: document
redirect_from:
- /library/tests/daily_alphabetic_prefix_tree.cpp
- /library/tests/daily_alphabetic_prefix_tree.cpp.html
title: tests/daily_alphabetic_prefix_tree.cpp
---
