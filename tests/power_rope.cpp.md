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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/PowerRope.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/PowerRope.hpp.html\n\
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
    #line 3 \"tests/power_rope.cpp\"\nstruct Aff {\n static constexpr std::uint64_t\
    \ p=998244353;\n struct T{std::uint64_t a,b;T()=delete;T(std::uint64_t x,std::uint64_t\
    \ y):a(x),b(y){}bool operator==(const T&)const=default;};\n static T id(){return\
    \ {1,0};}\n static T op(const T& x,const T& y){return {x.a*y.a%p,(x.b*y.a+y.b)%p};}\n\
    };\n#line 10 \"tests/power_rope.cpp\"\n#include <cassert>\n#include <iostream>\n\
    #include <random>\n#line 14 \"tests/power_rope.cpp\"\nusing R=eez::fast::PowerRope<Aff>;using\
    \ T=Aff::T;\nusing V=std::vector<T>;using U=std::uint64_t;\nT naive(const V& a,int\
    \ l,int r){T t=Aff::id();for(int i=l;i<r;++i)t=Aff::op(t,a[i]);return t;}\nint\
    \ main(){\n std::mt19937_64 g(9876421);\n for(int q=0;q<950;++q){\n  struct H{R\
    \ r;V v;};std::vector<H> hs(1);\n  for(int it=0;it<260;++it){\n   const auto&\
    \ old=hs[g()%hs.size()]; R r=old.r;V v=old.v;\n   int l=g()%(v.size()+1),t=g()%(v.size()+1);if(l>t)std::swap(l,t);\n\
    \   T x{g()%Aff::p,g()%Aff::p};const auto& o=hs[g()%hs.size()];\n   int cmd=g()%9;\n\
    \   if(cmd==0){V y(g()%35,x);for(T& e:y)e=T(g()%13,g()%13);r=R(y);v=y;}\n   if(cmd==1){int\
    \ k=g()%60;r=R::run(x,k);v.assign(k,x);}\n   if(cmd==2&&v.size()+o.v.size()<210){r=r.concat(o.r);v.insert(v.end(),o.v.begin(),o.v.end());}\n\
    \   if(cmd==3){r=r.slice(l,t);v=V(v.begin()+l,v.begin()+t);}\n   if(cmd==4){r=r.reversed();std::reverse(v.begin(),v.end());}\n\
    \   if(cmd==5){int k=g()%8;while(k*v.size()>=210)--k;r=r.repeat(k);V src=v;v.clear();while(k--)v.insert(v.end(),src.begin(),src.end());}\n\
    \   if(cmd==6&&v.size()-t+l+o.v.size()<210){r=r.replace(l,t,o.r);v.erase(v.begin()+l,v.begin()+t);v.insert(v.begin()+l,o.v.begin(),o.v.end());}\n\
    \   if(cmd==7){r=r.assign(l,t,x);std::fill(v.begin()+l,v.begin()+t,x);}\n   if(cmd==8){assert(r.fold(l,t)==naive(v,l,t));r=r.replace(l,t,r.slice(l,t));}\n\
    \   assert(r.size()==v.size()&&r.fold(0,r.size())==naive(v,0,v.size()));\n   for(int\
    \ j=0;j<4;++j){int a=g()%(v.size()+1),b=g()%(v.size()+1);if(a>b)std::swap(a,b);assert(r.fold(a,b)==naive(v,a,b));}\n\
    \   assert(old.r.fold(0,old.r.size())==naive(old.v,0,old.v.size()));\n   hs.push_back({std::move(r),std::move(v)});\n\
    \  }\n }\n const U M=UINT64_MAX;\n auto a=R::run({1,1},M);\n assert(a.size()==M&&a.fold(0,M)==T(1,M%Aff::p)&&a.fold(M-19,M)==T(1,19));\n\
    \ assert(a.repeat(0).size()==0&&a.repeat(1).size()==M);\n auto b=a.assign(M-20,M,{3,2}).reversed().slice(0,22);\n\
    \ V v(20,T(3,2));v.push_back(T(1,1));v.push_back(T(1,1));\n assert(b.size()==22&&b.fold(0,22)==naive(v,0,22));\n\
    \ auto c=R(V{{2,3},{1,5}}).repeat(M/2);\n assert(c.size()==M-1&&c.fold(M-5,M-1)==naive(V{{2,3},{1,5},{2,3},{1,5}},0,4));\n\
    \ assert(c.reversed().fold(0,2)==naive(V{{1,5},{2,3}},0,2));\n auto d=c.concat(R::run({0,7},1));assert(d.size()==M&&d.fold(0,M)==T(0,7));\n\
    \ auto e=d.replace(3,M-1,d.slice(M-2,M));assert(e.size()==6);\n assert(e.fold(0,6)==naive(V{{2,3},{1,5},{2,3},{1,5},{0,7},{0,7}},0,6));\n\
    \ auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<std::length_error>([&]{a.concat(R::run({1,0},1));});\n\
    \ fail.operator()<std::length_error>([&]{a.repeat(2);});\n fail.operator()<std::length_error>([&]{a.replace(3,4,R::run({1,0},2));});\n\
    \ fail.operator()<std::out_of_range>([&]{a.slice(M,0);});\n fail.operator()<std::out_of_range>([&]{R().assign(0,1,{1,0});});\n\
    \ std::cout<<\"passed\\n\";\n}\n"
  code: "#include \"../fast/data-structure/PowerRope.hpp\"\n#include <cstdint>\nstruct\
    \ Aff {\n static constexpr std::uint64_t p=998244353;\n struct T{std::uint64_t\
    \ a,b;T()=delete;T(std::uint64_t x,std::uint64_t y):a(x),b(y){}bool operator==(const\
    \ T&)const=default;};\n static T id(){return {1,0};}\n static T op(const T& x,const\
    \ T& y){return {x.a*y.a%p,(x.b*y.a+y.b)%p};}\n};\n#include <algorithm>\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <vector>\nusing\
    \ R=eez::fast::PowerRope<Aff>;using T=Aff::T;\nusing V=std::vector<T>;using U=std::uint64_t;\n\
    T naive(const V& a,int l,int r){T t=Aff::id();for(int i=l;i<r;++i)t=Aff::op(t,a[i]);return\
    \ t;}\nint main(){\n std::mt19937_64 g(9876421);\n for(int q=0;q<950;++q){\n \
    \ struct H{R r;V v;};std::vector<H> hs(1);\n  for(int it=0;it<260;++it){\n   const\
    \ auto& old=hs[g()%hs.size()]; R r=old.r;V v=old.v;\n   int l=g()%(v.size()+1),t=g()%(v.size()+1);if(l>t)std::swap(l,t);\n\
    \   T x{g()%Aff::p,g()%Aff::p};const auto& o=hs[g()%hs.size()];\n   int cmd=g()%9;\n\
    \   if(cmd==0){V y(g()%35,x);for(T& e:y)e=T(g()%13,g()%13);r=R(y);v=y;}\n   if(cmd==1){int\
    \ k=g()%60;r=R::run(x,k);v.assign(k,x);}\n   if(cmd==2&&v.size()+o.v.size()<210){r=r.concat(o.r);v.insert(v.end(),o.v.begin(),o.v.end());}\n\
    \   if(cmd==3){r=r.slice(l,t);v=V(v.begin()+l,v.begin()+t);}\n   if(cmd==4){r=r.reversed();std::reverse(v.begin(),v.end());}\n\
    \   if(cmd==5){int k=g()%8;while(k*v.size()>=210)--k;r=r.repeat(k);V src=v;v.clear();while(k--)v.insert(v.end(),src.begin(),src.end());}\n\
    \   if(cmd==6&&v.size()-t+l+o.v.size()<210){r=r.replace(l,t,o.r);v.erase(v.begin()+l,v.begin()+t);v.insert(v.begin()+l,o.v.begin(),o.v.end());}\n\
    \   if(cmd==7){r=r.assign(l,t,x);std::fill(v.begin()+l,v.begin()+t,x);}\n   if(cmd==8){assert(r.fold(l,t)==naive(v,l,t));r=r.replace(l,t,r.slice(l,t));}\n\
    \   assert(r.size()==v.size()&&r.fold(0,r.size())==naive(v,0,v.size()));\n   for(int\
    \ j=0;j<4;++j){int a=g()%(v.size()+1),b=g()%(v.size()+1);if(a>b)std::swap(a,b);assert(r.fold(a,b)==naive(v,a,b));}\n\
    \   assert(old.r.fold(0,old.r.size())==naive(old.v,0,old.v.size()));\n   hs.push_back({std::move(r),std::move(v)});\n\
    \  }\n }\n const U M=UINT64_MAX;\n auto a=R::run({1,1},M);\n assert(a.size()==M&&a.fold(0,M)==T(1,M%Aff::p)&&a.fold(M-19,M)==T(1,19));\n\
    \ assert(a.repeat(0).size()==0&&a.repeat(1).size()==M);\n auto b=a.assign(M-20,M,{3,2}).reversed().slice(0,22);\n\
    \ V v(20,T(3,2));v.push_back(T(1,1));v.push_back(T(1,1));\n assert(b.size()==22&&b.fold(0,22)==naive(v,0,22));\n\
    \ auto c=R(V{{2,3},{1,5}}).repeat(M/2);\n assert(c.size()==M-1&&c.fold(M-5,M-1)==naive(V{{2,3},{1,5},{2,3},{1,5}},0,4));\n\
    \ assert(c.reversed().fold(0,2)==naive(V{{1,5},{2,3}},0,2));\n auto d=c.concat(R::run({0,7},1));assert(d.size()==M&&d.fold(0,M)==T(0,7));\n\
    \ auto e=d.replace(3,M-1,d.slice(M-2,M));assert(e.size()==6);\n assert(e.fold(0,6)==naive(V{{2,3},{1,5},{2,3},{1,5},{0,7},{0,7}},0,6));\n\
    \ auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};\n fail.operator()<std::length_error>([&]{a.concat(R::run({1,0},1));});\n\
    \ fail.operator()<std::length_error>([&]{a.repeat(2);});\n fail.operator()<std::length_error>([&]{a.replace(3,4,R::run({1,0},2));});\n\
    \ fail.operator()<std::out_of_range>([&]{a.slice(M,0);});\n fail.operator()<std::out_of_range>([&]{R().assign(0,1,{1,0});});\n\
    \ std::cout<<\"passed\\n\";\n}\n"
  dependsOn:
  - fast/data-structure/PowerRope.hpp
  isVerificationFile: false
  path: tests/power_rope.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/power_rope.cpp
layout: document
redirect_from:
- /library/tests/power_rope.cpp
- /library/tests/power_rope.cpp.html
title: tests/power_rope.cpp
---
