---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/DynamicSequenceFold.hpp
    title: "\u9577\u3055\u304C\u5909\u308F\u308B\u5217\u306E\u533A\u9593\u96C6\u7D04\
      \u30FB\u4F5C\u7528\u30FB\u53CD\u8EE2 (DynamicSequenceFold)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicSequenceFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSequenceFold.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Implicit treap with ordered aggregates. Map(action,aggregate,length)\n\
    // distributes over concatenation; Compose(newer,older) is newer after older.\n\
    template<class T,class Action,class Combine,class Map,class Compose>\nclass DynamicSequenceFold\
    \ {\n    struct Node {\n        T value,forward,backward;\n        std::optional<Action>\
    \ lazy;\n        std::uint64_t priority;\n        int left=0,right=0,size=1;\n\
    \        bool flip=false;\n    };\n    T id;\n    [[no_unique_address]] Combine\
    \ combine;\n    [[no_unique_address]] Map map;\n    [[no_unique_address]] Compose\
    \ compose;\n    std::uint64_t state;\n    std::vector<Node> arena;\n    std::vector<int>\
    \ free;\n    int root=0;\n\n    std::uint64_t priority() {\n        std::uint64_t\
    \ x=(state+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x=(x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n   \
    \ }\n    int make_node(const T& value) {\n        Node x{value,value,value,std::nullopt,priority()};\n\
    \        if(!free.empty()) {\n            const int i=free.back();\n         \
    \   free.pop_back();\n            arena[i]=std::move(x);\n            return i;\n\
    \        }\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sequence treap indices exhausted\");\n\
    \        int i=int(arena.size());\n        arena.push_back(std::move(x));\n  \
    \      return i;\n    }\n    void pull(int i) {\n        auto& x=arena[i];\n \
    \       const auto& a=arena[x.left];\n        const auto& b=arena[x.right];\n\
    \        x.size=1+a.size+b.size;\n        x.forward=combine(combine(a.forward,x.value),b.forward);\n\
    \        x.backward=combine(combine(b.backward,x.value),a.backward);\n    }\n\
    \    void flip(int i) {\n        if(!i) return;\n        auto& x=arena[i];\n \
    \       std::swap(x.left,x.right);\n        std::swap(x.forward,x.backward);\n\
    \        x.flip=!x.flip;\n    }\n    void mark(int i,const Action& a) {\n    \
    \    if(!i) return;\n        auto& x=arena[i];\n        x.value=map(a,x.value,1);\n\
    \        x.forward=map(a,x.forward,x.size);\n        x.backward=map(a,x.backward,x.size);\n\
    \        if(x.left || x.right) {\n            if(x.lazy) x.lazy=compose(a,*x.lazy);\n\
    \            else x.lazy=a;\n        }\n    }\n    void push(int i) {\n      \
    \  auto& x=arena[i];\n        if(x.flip) {\n            flip(x.left); flip(x.right);\n\
    \            x.flip=false;\n        }\n        if(x.lazy) {\n            mark(x.left,*x.lazy);\
    \ mark(x.right,*x.lazy);\n            x.lazy.reset();\n        }\n    }\n    std::pair<int,int>\
    \ split(int i,int k) {\n        if(k==0) return {0,i};\n        if(k==arena[i].size)\
    \ return {i,0};\n        push(i);\n        auto& x=arena[i];\n        const int\
    \ l=arena[x.left].size;\n        if(k<=l) {\n            auto [a,b]=split(x.left,k);\n\
    \            x.left=b; pull(i);\n            return {a,i};\n        }\n      \
    \  auto [a,b]=split(x.right,k-l-1);\n        x.right=a; pull(i);\n        return\
    \ {i,b};\n    }\n    int merge(int a,int b) {\n        if(!a || !b) return a?a:b;\n\
    \        if(arena[a].priority>arena[b].priority) {\n            push(a); arena[a].right=merge(arena[a].right,b);\
    \ pull(a);\n            return a;\n        }\n        push(b); arena[b].left=merge(a,arena[b].left);\
    \ pull(b);\n        return b;\n    }\n    void check(int l,int r) const {\n  \
    \      if(l<0 || l>r || r>size()) throw std::out_of_range(\"invalid sequence range\"\
    );\n    }\n\npublic:\n    DynamicSequenceFold(std::span<const T> initial,T identity,Combine\
    \ combine_op,\n                        Map mapping,Compose composition,std::uint64_t\
    \ seed=0xc3495ef6748fea33ULL)\n        : id(std::move(identity)),combine(std::move(combine_op)),map(std::move(mapping)),\n\
    \          compose(std::move(composition)),state(seed) {\n        if(initial.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"initial sequence too large\");\n      \
    \  arena.reserve(initial.size()+1);\n        arena.push_back({id,id,id,std::nullopt,0,0,0,0,false});\n\
    \        std::vector<int> stack;\n        for(const T& v:initial) {\n        \
    \    int i=make_node(v),last=0;\n            while(!stack.empty() && arena[stack.back()].priority<arena[i].priority)\
    \ {\n                last=stack.back(); stack.pop_back();\n            }\n   \
    \         arena[i].left=last;\n            if(!stack.empty()) arena[stack.back()].right=i;\n\
    \            stack.push_back(i);\n        }\n        if(stack.empty()) return;\n\
    \        root=stack.front();\n        stack.assign(1,root);\n        for(std::size_t\
    \ i=0;i<stack.size();++i) {\n            const auto& x=arena[stack[i]];\n    \
    \        if(x.left) stack.push_back(x.left);\n            if(x.right) stack.push_back(x.right);\n\
    \        }\n        for(auto tail=stack.rbegin();tail!=stack.rend();++tail) pull(*tail);\n\
    \    }\n\n    int size() const { return arena[root].size; }\n    std::size_t storage_nodes()\
    \ const { return arena.size()-1; }\n\n    void insert(int k,const T& value) {\n\
    \        check(k,k);\n        int node=make_node(value);\n        auto [a,b]=split(root,k);\n\
    \        root=merge(merge(a,node),b);\n    }\n    T erase(int k) {\n        if(k<0\
    \ || k>=size()) throw std::out_of_range(\"sequence index\");\n        auto [a,rest]=split(root,k);\n\
    \        auto [mid,b]=split(rest,1);\n        T value=arena[mid].value;\n    \
    \    free.push_back(mid);\n        root=merge(a,b);\n        return value;\n \
    \   }\n\n    void reverse(int l,int r) {\n        check(l,r);\n        if(l==r)\
    \ return;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        flip(mid);\n        root=merge(merge(a,mid),b);\n    }\n    void apply(int\
    \ l,int r,const Action& action) {\n        check(l,r);\n        if(l==r) return;\n\
    \        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        mark(mid,action);\n        root=merge(merge(a,mid),b);\n    }\n    T\
    \ fold(int l,int r,bool reversed=false) {\n        check(l,r);\n        if(l==r)\
    \ return id;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        T answer=reversed?arena[mid].backward:arena[mid].forward;\n        root=merge(merge(a,mid),b);\n\
    \        return answer;\n    }\n    // k is indexed in the sequence after removing\
    \ [l,r).\n    void move(int l,int r,int k) {\n        check(l,r);\n        if(k<0\
    \ || k>size()-(r-l)) throw std::out_of_range(\"sequence move destination\");\n\
    \        if(l==r || k==l) return;\n        auto [a,rest]=split(root,l);\n    \
    \    auto [mid,b]=split(rest,r-l);\n        auto [head,tail]=split(merge(a,b),k);\n\
    \        root=merge(merge(head,mid),tail);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/dynamic_sequence_fold.cpp\"\n\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#include <random>\n#include <string>\n\nusing eez::daily::DynamicSequenceFold;\n\
    using Action=std::array<char,3>;\nusing Value=std::string;\nstatic Value join(const\
    \ Value& a,const Value& b){return a+b;}\nstatic Value map(const Action& a,Value\
    \ v,int) {\n    for(char& c:v) c=a[c-'a'];\n    return v;\n}\nstatic Action compose(const\
    \ Action& newer,Action older) {\n    for(char& c:older)c=newer[c-'a'];\n    return\
    \ older;\n}\nusing Tree=DynamicSequenceFold<Value,Action,decltype(&join),decltype(&map),decltype(&compose)>;\n\
    int main() {\n    std::mt19937 rng(9928103);\n    for(int t=0;t<1100;++t) {\n\
    \        std::string s(rng()%45,'a');\n        std::vector<Value> initial;\n \
    \       for(char& c:s) {c=char('a'+rng()%3);initial.emplace_back(1,c);}\n    \
    \    Tree tree(initial,Value{},join,map,compose,std::uint64_t(t));\n        auto\
    \ step=[&](Tree& x,std::string& a,int q) {\n            int n=int(a.size()),l=rng()%(n+1),r=rng()%(n+1);\n\
    \            if(l>r) std::swap(l,r);\n            switch(rng()%7) {\n        \
    \        case 0: {\n                    char c=char('a'+rng()%3);\n          \
    \          x.insert(l,Value(1,c)); a.insert(a.begin()+l,c);\n                \
    \    break;\n                }\n                case 1:\n                    if(n)\
    \ { int i=rng()%n; assert(x.erase(i)==Value(1,a[i])); a.erase(i,1); }\n      \
    \              break;\n                case 2:\n                    x.reverse(l,r);\
    \ std::reverse(a.begin()+l,a.begin()+r);\n                    break;\n       \
    \         case 3: {\n                    Action act;\n                    for(char&\
    \ c:act)c=char('a'+rng()%3);\n                    x.apply(l,r,act); a.replace(l,r-l,map(act,a.substr(l,r-l),r-l));\n\
    \                    break;\n                }\n                case 4: {\n  \
    \                  int k=rng()%(n-(r-l)+1);\n                    x.move(l,r,k);\n\
    \                    auto s=a.substr(l,r-l); a.erase(l,r-l); a.insert(k,s);\n\
    \                    break;\n                }\n                default: {\n \
    \                   bool rev=q%2;\n                    auto expected=a.substr(l,r-l);\n\
    \                    if(rev)std::reverse(expected.begin(),expected.end());\n \
    \                   assert(x.fold(l,r,rev)==expected);\n                }\n  \
    \          }\n            assert(x.size()==int(a.size()));\n            assert(x.fold(0,x.size())==a);\n\
    \            assert(x.fold(0,x.size(),true)==Value(a.rbegin(),a.rend()));\n  \
    \      };\n        for(int q=0;q<250;++q) {\n            step(tree,s,q);\n   \
    \         if(q==125) {\n                auto copy=tree; auto oracle=s;\n     \
    \           for(int j=0;j<25;++j) step(copy,oracle,j);\n                assert(tree.fold(0,tree.size())==s);\n\
    \            }\n        }\n    }\n    auto sum=[](int x,int y){return x+y;};\n\
    \    auto addition=[](int d,int x,int len){return x+d*len;};\n    using IntSeq=DynamicSequenceFold<int,int,decltype(sum),decltype(addition),decltype(sum)>;\n\
    \    const int n=500000;\n    const std::vector<int> ones(n,1);\n    IntSeq big(ones,0,sum,addition,sum,45);\n\
    \    for(int i=0;i<10000;++i) {\n        assert(big.erase(0)==1);\n        big.insert(big.size(),1);\n\
    \        big.move(n/2,n,n/8);\n        big.reverse(n/5,n-1);\n    }\n    assert(big.size()==n\
    \ && big.fold(0,n)==n && big.storage_nodes()==std::size_t(n));\n    Tree empty({},Value{},join,map,compose,1);\n\
    \    assert(empty.fold(0,0).empty());\n    bool threw=false;\n    try {empty.erase(0);}\
    \ catch(const std::out_of_range&) {threw=true;}\n    assert(threw);\n    threw=false;\n\
    \    try {big.move(1,2,n);} catch(const std::out_of_range&) {threw=true;}\n  \
    \  assert(threw && big.fold(0,n)==n);\n}\n"
  code: "#include \"../daily/data-structure/DynamicSequenceFold.hpp\"\n\n#include\
    \ <algorithm>\n#include <array>\n#include <cassert>\n#include <random>\n#include\
    \ <string>\n\nusing eez::daily::DynamicSequenceFold;\nusing Action=std::array<char,3>;\n\
    using Value=std::string;\nstatic Value join(const Value& a,const Value& b){return\
    \ a+b;}\nstatic Value map(const Action& a,Value v,int) {\n    for(char& c:v) c=a[c-'a'];\n\
    \    return v;\n}\nstatic Action compose(const Action& newer,Action older) {\n\
    \    for(char& c:older)c=newer[c-'a'];\n    return older;\n}\nusing Tree=DynamicSequenceFold<Value,Action,decltype(&join),decltype(&map),decltype(&compose)>;\n\
    int main() {\n    std::mt19937 rng(9928103);\n    for(int t=0;t<1100;++t) {\n\
    \        std::string s(rng()%45,'a');\n        std::vector<Value> initial;\n \
    \       for(char& c:s) {c=char('a'+rng()%3);initial.emplace_back(1,c);}\n    \
    \    Tree tree(initial,Value{},join,map,compose,std::uint64_t(t));\n        auto\
    \ step=[&](Tree& x,std::string& a,int q) {\n            int n=int(a.size()),l=rng()%(n+1),r=rng()%(n+1);\n\
    \            if(l>r) std::swap(l,r);\n            switch(rng()%7) {\n        \
    \        case 0: {\n                    char c=char('a'+rng()%3);\n          \
    \          x.insert(l,Value(1,c)); a.insert(a.begin()+l,c);\n                \
    \    break;\n                }\n                case 1:\n                    if(n)\
    \ { int i=rng()%n; assert(x.erase(i)==Value(1,a[i])); a.erase(i,1); }\n      \
    \              break;\n                case 2:\n                    x.reverse(l,r);\
    \ std::reverse(a.begin()+l,a.begin()+r);\n                    break;\n       \
    \         case 3: {\n                    Action act;\n                    for(char&\
    \ c:act)c=char('a'+rng()%3);\n                    x.apply(l,r,act); a.replace(l,r-l,map(act,a.substr(l,r-l),r-l));\n\
    \                    break;\n                }\n                case 4: {\n  \
    \                  int k=rng()%(n-(r-l)+1);\n                    x.move(l,r,k);\n\
    \                    auto s=a.substr(l,r-l); a.erase(l,r-l); a.insert(k,s);\n\
    \                    break;\n                }\n                default: {\n \
    \                   bool rev=q%2;\n                    auto expected=a.substr(l,r-l);\n\
    \                    if(rev)std::reverse(expected.begin(),expected.end());\n \
    \                   assert(x.fold(l,r,rev)==expected);\n                }\n  \
    \          }\n            assert(x.size()==int(a.size()));\n            assert(x.fold(0,x.size())==a);\n\
    \            assert(x.fold(0,x.size(),true)==Value(a.rbegin(),a.rend()));\n  \
    \      };\n        for(int q=0;q<250;++q) {\n            step(tree,s,q);\n   \
    \         if(q==125) {\n                auto copy=tree; auto oracle=s;\n     \
    \           for(int j=0;j<25;++j) step(copy,oracle,j);\n                assert(tree.fold(0,tree.size())==s);\n\
    \            }\n        }\n    }\n    auto sum=[](int x,int y){return x+y;};\n\
    \    auto addition=[](int d,int x,int len){return x+d*len;};\n    using IntSeq=DynamicSequenceFold<int,int,decltype(sum),decltype(addition),decltype(sum)>;\n\
    \    const int n=500000;\n    const std::vector<int> ones(n,1);\n    IntSeq big(ones,0,sum,addition,sum,45);\n\
    \    for(int i=0;i<10000;++i) {\n        assert(big.erase(0)==1);\n        big.insert(big.size(),1);\n\
    \        big.move(n/2,n,n/8);\n        big.reverse(n/5,n-1);\n    }\n    assert(big.size()==n\
    \ && big.fold(0,n)==n && big.storage_nodes()==std::size_t(n));\n    Tree empty({},Value{},join,map,compose,1);\n\
    \    assert(empty.fold(0,0).empty());\n    bool threw=false;\n    try {empty.erase(0);}\
    \ catch(const std::out_of_range&) {threw=true;}\n    assert(threw);\n    threw=false;\n\
    \    try {big.move(1,2,n);} catch(const std::out_of_range&) {threw=true;}\n  \
    \  assert(threw && big.fold(0,n)==n);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicSequenceFold.hpp
  isVerificationFile: false
  path: tests/dynamic_sequence_fold.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dynamic_sequence_fold.cpp
layout: document
redirect_from:
- /library/tests/dynamic_sequence_fold.cpp
- /library/tests/dynamic_sequence_fold.cpp.html
title: tests/dynamic_sequence_fold.cpp
---
