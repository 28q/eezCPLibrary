---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/PowerRope.hpp
    title: "\u6C38\u7D9A\u5217\u306E\u9023\u7D50\u30FB\u53CD\u5FA9\u5727\u7E2E\u30FB\
      \u533A\u9593\u53CD\u8EE2\u30FB\u533A\u9593\u7A4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/point_set_range_composite_large_array
    links:
    - https://judge.yosupo.jp/problem/point_set_range_composite_large_array
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_composite_large_array\"\
    \n#define LARGE\n#line 2 \"fast/data-structure/PowerRope.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/PowerRope.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Immutable compressed words. M::op(a,b) means a followed by b.\n// Every\
    \ copy owns its root; the DAG can share both equal and reversed words.\ntemplate<class\
    \ M>\nclass PowerRope {\n    using U = std::uint64_t;\n    using T = typename\
    \ M::T;\n    static constexpr U limit = std::numeric_limits<U>::max();\n    struct\
    \ Node;\n    struct Ref {\n        std::shared_ptr<const Node> ptr;\n        bool\
    \ rev = false;\n        U size() const { return ptr ? ptr->n : 0; }\n        int\
    \ height() const { return ptr ? ptr->h : 0; }\n        const T& value() const\
    \ {\n            return rev && ptr->h != 1 ? ptr->back : ptr->front;\n       \
    \ }\n        const T& backward() const {\n            return rev || ptr->h ==\
    \ 1 ? ptr->front : ptr->back;\n        }\n        Ref flip() const { return {ptr,!rev};\
    \ }\n        Ref left() const { return rev ? Ref{ptr->b,!ptr->rb} : Ref{ptr->a,ptr->ra};\
    \ }\n        Ref right() const { return rev ? Ref{ptr->a,!ptr->ra} : Ref{ptr->b,ptr->rb};\
    \ }\n    };\n    struct Node {\n        std::shared_ptr<const Node> a, b;\n  \
    \      U n;\n        int h;\n        bool ra = false, rb = false;\n        //\
    \ Leaf back stores one symbol; its front stores the entire run.\n        T front,\
    \ back;\n        Node(const T& x, U length) : n(length), h(1), front(power(x,n)),\
    \ back(x) {}\n        Node(const Ref& x, const Ref& y)\n            : a(x.ptr),\
    \ b(y.ptr), n(x.size()+y.size()), h(1+std::max(x.height(),y.height())),\n    \
    \          ra(x.rev), rb(y.rev),\n              front(M::op(x.value(),y.value())),\
    \ back(M::op(y.backward(),x.backward())) {}\n    };\n    Ref root_;\n    explicit\
    \ PowerRope(Ref root) : root_(std::move(root)) {}\n\n    static T power(T x, U\
    \ count) {\n        if (count == 1) return x;\n        T ans = M::id();\n    \
    \    while (count) {\n            if (count & 1) ans = M::op(ans,x);\n       \
    \     count >>= 1;\n            if (count) x = M::op(x,x);\n        }\n      \
    \  return ans;\n    }\n    static Ref leaf(const T& x, U n) {\n        if (!n)\
    \ return {};\n        return {std::make_shared<Node>(x,n)};\n    }\n    static\
    \ Ref branch(const Ref& x, const Ref& y) {\n        return {std::make_shared<Node>(x,y)};\n\
    \    }\n    static Ref build(const std::vector<T>& v, U l, U r) {\n        if\
    \ (r == l) return {};\n        if (r-l == 1) return leaf(v[l],1);\n        U mid\
    \ = l + (r-l)/2;\n        return branch(build(v,l,mid),build(v,mid,r));\n    }\n\
    \n    // Inputs nonempty; the recursive join changed the taller spine by <=1.\n\
    \    static Ref balance(const Ref& x, const Ref& y) {\n        if (x.height()\
    \ > y.height()+1) {\n            Ref a = x.left(), b = x.right();\n          \
    \  if (a.height() >= b.height()) return branch(a,branch(b,y));\n            return\
    \ branch(branch(a,b.left()),branch(b.right(),y));\n        }\n        if (y.height()\
    \ > x.height()+1) {\n            Ref a = y.left(), b = y.right();\n          \
    \  if (b.height() >= a.height()) return branch(branch(x,a),b);\n            return\
    \ branch(branch(x,a.left()),branch(a.right(),b));\n        }\n        return branch(x,y);\n\
    \    }\n    static Ref join(const Ref& x, const Ref& y) {\n        if (!x.ptr)\
    \ return y;\n        if (!y.ptr) return x;\n        if (x.height() > y.height()+1)\
    \ return balance(x.left(),join(x.right(),y));\n        if (y.height() > x.height()+1)\
    \ return balance(join(x,y.left()),y.right());\n        return branch(x,y);\n \
    \   }\n\n    static Ref cut(const Ref& x, U l, U r) {\n        if (l == r) return\
    \ {};\n        if (!l && r == x.size()) return x;\n        if (x.height() == 1)\
    \ return leaf(x.ptr->back, r-l);\n        Ref a = x.left(), b = x.right();\n \
    \       U k = a.size();\n        if (r <= k) return cut(a,l,r);\n        if (l\
    \ >= k) return cut(b,l-k,r-k);\n        return join(cut(a,l,k),cut(b,0,r-k));\n\
    \    }\n    // Single descent through the common prefix of the two boundary paths.\n\
    \    static Ref splice(const Ref& x, U l, U r, const Ref& word) {\n        if\
    \ (!l && r == x.size()) return word;\n        if (!l && !r) return join(word,x);\n\
    \        if (l == x.size()) return join(x,word);\n        if (x.height() == 1)\n\
    \            return join(join(leaf(x.ptr->back,l),word),leaf(x.ptr->back,x.size()-r));\n\
    \        Ref a = x.left(), b = x.right();\n        U k = a.size();\n        if\
    \ (r <= k) return join(splice(a,l,r,word),b);\n        if (l >= k) return join(a,splice(b,l-k,r-k,word));\n\
    \        return join(join(cut(a,0,l),word),cut(b,r-k,b.size()));\n    }\n\n  \
    \  // Borrow the nodes for reads: no reference counting on the search path.\n\
    \    static T product(const Node* x, bool rev, U l, U r) {\n        if (l == r)\
    \ return M::id();\n        if (!l && r == x->n) return rev && x->h != 1 ? x->back\
    \ : x->front;\n        if (x->h == 1) return power(x->back,r-l);\n        const\
    \ Node* a = (rev ? x->b : x->a).get();\n        const Node* b = (rev ? x->a :\
    \ x->b).get();\n        bool ra = rev ? !x->rb : x->ra, rb = rev ? !x->ra : x->rb;\n\
    \        U k = a->n;\n        if (r <= k) return product(a,ra,l,r);\n        if\
    \ (l >= k) return product(b,rb,l-k,r-k);\n        return M::op(product(a,ra,l,k),product(b,rb,0,r-k));\n\
    \    }\n    void check(U l, U r) const {\n        if (l > r || r > size()) throw\
    \ std::out_of_range(\"PowerRope: interval\");\n    }\npublic:\n    PowerRope()\
    \ = default;\n    explicit PowerRope(const std::vector<T>& v) : root_(build(v,0,v.size()))\
    \ {}\n    static PowerRope run(const T& x, U count) { return PowerRope(leaf(x,count));\
    \ }\n    U size() const { return root_.size(); }\n    T fold(U l, U r) const {\n\
    \        check(l,r);\n        return product(root_.ptr.get(),root_.rev,l,r);\n\
    \    }\n    PowerRope reversed() const { return PowerRope(root_.flip()); }\n \
    \   PowerRope concat(const PowerRope& other) const {\n        if (other.size()\
    \ > limit - size()) throw std::length_error(\"PowerRope: concat\");\n        return\
    \ PowerRope(join(root_,other.root_));\n    }\n    PowerRope slice(U l, U r) const\
    \ {\n        check(l,r);\n        return PowerRope(cut(root_,l,r));\n    }\n \
    \   PowerRope repeat(U count) const {\n        if (!count || !size()) return {};\n\
    \        if (count > limit / size()) throw std::length_error(\"PowerRope: repeat\"\
    );\n        if (root_.height() == 1) return run(root_.ptr->back,count*size());\n\
    \        Ref a = root_, ans;\n        while (count) {\n            if (count &\
    \ 1) ans = join(ans,a);\n            count >>= 1;\n            if (count) a =\
    \ branch(a,a);\n        }\n        return PowerRope(std::move(ans));\n    }\n\
    \    // Replace the half-open interval, allowing the result to change length.\n\
    \    PowerRope replace(U l, U r, const PowerRope& other) const {\n        check(l,r);\n\
    \        if (other.size() > limit - (size()-(r-l)))\n            throw std::length_error(\"\
    PowerRope: replace\");\n        return PowerRope(splice(root_,l,r,other.root_));\n\
    \    }\n    PowerRope assign(U l, U r, const T& x) const {\n        check(l,r);\n\
    \        return replace(l,r,run(x,r-l));\n    }\n};\n} // namespace eez::fast\n\
    #line 5 \"verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp\"\
    \nstruct Aff {\n static constexpr std::uint64_t p=998244353;\n struct T{std::uint64_t\
    \ a,b;T()=delete;T(std::uint64_t x,std::uint64_t y):a(x),b(y){}bool operator==(const\
    \ T&)const=default;};\n static T id(){return {1,0};}\n static T op(const T& x,const\
    \ T& y){return {x.a*y.a%p,(x.b*y.a+y.b)%p};}\n};\n#include <iostream>\n#line 13\
    \ \"verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp\"\
    \nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n using\
    \ R=eez::fast::PowerRope<Aff>;using U=std::uint64_t;\n U n,q;std::cin>>n>>q;\n\
    #ifdef LARGE\n auto r=R::run(Aff::id(),n);\n#else\n std::vector<Aff::T> a; a.reserve(n);\n\
    \ for(U i=0;i<n;++i){U x,y;std::cin>>x>>y;a.emplace_back(x,y);}\n R r(a);\n#endif\n\
    \ while(q--){int cmd;U l,h,x,y;std::cin>>cmd>>l;\n  if(cmd==0){\n#ifdef LARGE\n\
    \   h=l+1;\n#else\n   std::cin>>h;\n#endif\n   std::cin>>x>>y;r=r.assign(l,h,{x,y});\n\
    \  }else{std::cin>>h>>x;auto z=r.fold(l,h);std::cout<<(z.a*x+z.b)%Aff::p<<'\\\
    n';}\n }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_composite_large_array\"\
    \n#define LARGE\n#include \"../../fast/data-structure/PowerRope.hpp\"\n#include\
    \ <cstdint>\nstruct Aff {\n static constexpr std::uint64_t p=998244353;\n struct\
    \ T{std::uint64_t a,b;T()=delete;T(std::uint64_t x,std::uint64_t y):a(x),b(y){}bool\
    \ operator==(const T&)const=default;};\n static T id(){return {1,0};}\n static\
    \ T op(const T& x,const T& y){return {x.a*y.a%p,(x.b*y.a+y.b)%p};}\n};\n#include\
    \ <iostream>\n#include <vector>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ using R=eez::fast::PowerRope<Aff>;using U=std::uint64_t;\n U n,q;std::cin>>n>>q;\n\
    #ifdef LARGE\n auto r=R::run(Aff::id(),n);\n#else\n std::vector<Aff::T> a; a.reserve(n);\n\
    \ for(U i=0;i<n;++i){U x,y;std::cin>>x>>y;a.emplace_back(x,y);}\n R r(a);\n#endif\n\
    \ while(q--){int cmd;U l,h,x,y;std::cin>>cmd>>l;\n  if(cmd==0){\n#ifdef LARGE\n\
    \   h=l+1;\n#else\n   std::cin>>h;\n#endif\n   std::cin>>x>>y;r=r.assign(l,h,{x,y});\n\
    \  }else{std::cin>>h>>x;auto z=r.fold(l,h);std::cout<<(z.a*x+z.b)%Aff::p<<'\\\
    n';}\n }\n}\n"
  dependsOn:
  - fast/data-structure/PowerRope.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp
---
