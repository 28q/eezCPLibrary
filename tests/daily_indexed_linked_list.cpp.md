---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/IndexedLinkedList.hpp
    title: "\u6574\u6570\u30CF\u30F3\u30C9\u30EB\u3067\u7DE8\u96C6\u3059\u308B\u53CC\
      \u65B9\u5411\u30EA\u30B9\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/IndexedLinkedList.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/IndexedLinkedList.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// One doubly linked order over reusable integer handles. Links use a\n\
    // circular sentinel, and reversing the logical direction is constant time.\n\
    class IndexedLinkedList {\npublic:\n    using Id=std::uint32_t;\nprivate:\n  \
    \  struct Link { Id prev,next; };\n    Id head_;\n    std::vector<Link> links_;\n\
    \    std::size_t size_=0;\n    bool reversed_=false;\n\n    static Id check_capacity(std::size_t\
    \ n) {\n        if (n>=std::numeric_limits<Id>::max()) throw std::length_error(\"\
    indexed list capacity\");\n        return static_cast<Id>(n);\n    }\n    void\
    \ check(Id i) const {\n        if (i>=head_) throw std::out_of_range(\"indexed\
    \ list handle\");\n    }\n    bool linked(Id i) const { return links_[i].next!=i;\
    \ }\n    Id forward(Id i) const { return reversed_?links_[i].prev:links_[i].next;\
    \ }\n    Id backward(Id i) const { return reversed_?links_[i].next:links_[i].prev;\
    \ }\n    void connect(Id a,Id b) {\n        if (reversed_) { links_[a].prev=b;\
    \ links_[b].next=a; }\n        else { links_[a].next=b; links_[b].prev=a; }\n\
    \    }\n    void unlink(Id i) {\n        connect(backward(i),forward(i));\n  \
    \      links_[i]={i,i};\n    }\n    void link_after(Id pos,Id i) {\n        const\
    \ auto next=forward(pos);\n        connect(pos,i);\n        connect(i,next);\n\
    \    }\n    bool add_after(Id pos,Id i) {\n        if (linked(i)) return false;\n\
    \        link_after(pos,i);\n        ++size_;\n        return true;\n    }\n \
    \   std::optional<Id> item(Id i) const { return i==head_?std::nullopt:std::optional<Id>(i);\
    \ }\npublic:\n    explicit IndexedLinkedList(std::size_t capacity,std::span<const\
    \ Id> initial={})\n        :head_(check_capacity(capacity)),links_(capacity+1)\
    \ {\n        for(Id i=0;i<=head_;++i) links_[i]={i,i};\n        for(Id i:initial)\n\
    \            if(!push_back(i)) throw std::invalid_argument(\"repeated indexed\
    \ list handle\");\n    }\n    std::size_t capacity() const { return head_; }\n\
    \    std::size_t size() const { return size_; }\n    bool empty() const { return\
    \ size_==0; }\n    bool contains(Id i) const { check(i); return linked(i); }\n\
    \    std::optional<Id> first() const { return item(forward(head_)); }\n    std::optional<Id>\
    \ last() const { return item(backward(head_)); }\n    std::optional<Id> next(Id\
    \ i) const { check(i); return linked(i)?item(forward(i)):std::nullopt; }\n   \
    \ std::optional<Id> previous(Id i) const { check(i); return linked(i)?item(backward(i)):std::nullopt;\
    \ }\n    bool push_front(Id i) { check(i); return add_after(head_,i); }\n    bool\
    \ push_back(Id i) { check(i); return add_after(backward(head_),i); }\n    bool\
    \ insert_after(Id pos,Id i) {\n        check(pos); check(i);\n        return linked(pos)\
    \ && add_after(pos,i);\n    }\n    bool insert_before(Id pos,Id i) {\n       \
    \ check(pos); check(i);\n        return linked(pos) && add_after(backward(pos),i);\n\
    \    }\n    bool erase(Id i) {\n        check(i);\n        if (!linked(i)) return\
    \ false;\n        unlink(i);\n        --size_;\n        return true;\n    }\n\
    \    bool move_after(Id pos,Id i) {\n        check(pos); check(i);\n        if\
    \ (pos==i || !linked(pos) || !linked(i) || forward(pos)==i) return false;\n  \
    \      unlink(i);\n        link_after(pos,i);\n        return true;\n    }\n \
    \   bool move_before(Id pos,Id i) {\n        check(pos); check(i);\n        if\
    \ (pos==i || !linked(pos) || !linked(i) || backward(pos)==i) return false;\n \
    \       unlink(i);\n        link_after(backward(pos),i);\n        return true;\n\
    \    }\n    void reverse() { reversed_=!reversed_; }\n    bool rotate_to(Id i)\
    \ {\n        check(i);\n        if (!linked(i) || forward(head_)==i) return false;\n\
    \        unlink(head_);\n        link_after(backward(i),head_);\n        return\
    \ true;\n    }\n    std::vector<Id> materialize() const {\n        std::vector<Id>\
    \ a;\n        a.reserve(size_);\n        for(auto i=forward(head_);i!=head_;i=forward(i))\
    \ a.push_back(i);\n        return a;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"tests/daily_indexed_linked_list.cpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#line 6 \"tests/daily_indexed_linked_list.cpp\"\n#include <numeric>\n\
    #line 8 \"tests/daily_indexed_linked_list.cpp\"\n#include <random>\n#line 11 \"\
    tests/daily_indexed_linked_list.cpp\"\n\nusing L=eez::daily::IndexedLinkedList;\n\
    using Id=L::Id;\nstd::mt19937_64 rng(28173);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\n\nvoid verify(const L& l,const std::vector<Id>& a) {\n    assert(l.materialize()==a\
    \ && l.size()==a.size() && l.empty()==a.empty());\n    assert(l.first()==(a.empty()?std::nullopt:std::optional<Id>(a.front())));\n\
    \    assert(l.last()==(a.empty()?std::nullopt:std::optional<Id>(a.back())));\n\
    \    for(Id i=0;i<l.capacity();++i) {\n        const auto it=std::find(a.begin(),a.end(),i);\n\
    \        const bool in=it!=a.end();\n        assert(l.contains(i)==in);\n    \
    \    const auto prev=in && it!=a.begin()?std::optional<Id>(*(it-1)):std::nullopt;\n\
    \        const auto next=in && it+1!=a.end()?std::optional<Id>(*(it+1)):std::nullopt;\n\
    \        assert(l.previous(i)==prev && l.next(i)==next);\n    }\n}\nvoid edit(L&\
    \ l,std::vector<Id>& a,Id i,Id p,int op) {\n    auto x=std::find(a.begin(),a.end(),i),pos=std::find(a.begin(),a.end(),p);\n\
    \    const bool in=x!=a.end(),found=pos!=a.end();\n    if (op==0 || op==1) {\n\
    \        assert((op==0?l.push_front(i):l.push_back(i))==!in);\n        if(!in)\
    \ a.insert(op==0?a.begin():a.end(),i);\n    } else if(op==2 || op==3) {\n    \
    \    assert((op==2?l.insert_before(p,i):l.insert_after(p,i))==(!in && found));\n\
    \        if(!in && found) a.insert(pos+(op==3),i);\n    } else if(op==4 || op==5)\
    \ {\n        auto old=a;\n        if(in && found && i!=p) {\n            a.erase(x);\n\
    \            pos=std::find(a.begin(),a.end(),p);\n            a.insert(pos+(op==5),i);\n\
    \        }\n        assert((op==4?l.move_before(p,i):l.move_after(p,i))==(old!=a));\n\
    \    } else if(op==6) {\n        assert(l.erase(i)==in);\n        if(in) a.erase(x);\n\
    \    } else if(op==7) {\n        l.reverse();\n        std::reverse(a.begin(),a.end());\n\
    \    } else {\n        assert(l.rotate_to(i)==(in && x!=a.begin()));\n       \
    \ if(in) std::rotate(a.begin(),x,a.end());\n    }\n}\nvoid exhaustive(){\n   \
    \ constexpr int n=5;\n    for(int mask=0;mask<(1<<n);++mask) {\n        std::vector<Id>\
    \ order;\n        for(int i=0;i<n;++i) if((mask>>i)&1) order.push_back(i);\n \
    \       do {\n            for(int reversed=0;reversed<2;++reversed) {\n      \
    \          auto initial=order;\n                if(reversed) std::reverse(initial.begin(),initial.end());\n\
    \                const L fixed(n,initial);\n                for(Id i=0;i<n;++i)\
    \ for(Id p=0;p<n;++p) for(int op=0;op<9;++op) {\n                    auto l=fixed;\n\
    \                    if(reversed) l.reverse();\n                    auto a=order;\n\
    \                    edit(l,a,i,p,op);\n                    verify(l,a);\n   \
    \             }\n            }\n        } while(std::next_permutation(order.begin(),order.end()));\n\
    \    }\n}\nvoid mixed(){\n    for(int t=0;t<430;++t) {\n        int n=1+pick(160);\n\
    \        std::vector<Id> a(n);\n        std::iota(a.begin(),a.end(),Id{});\n \
    \       std::shuffle(a.begin(),a.end(),rng);\n        a.resize(pick(n+1));\n \
    \       L l(n,a);\n        for(int q=0;q<930;++q) {\n            const Id i=pick(n),p=pick(n);\n\
    \            edit(l,a,i,p,pick(9));\n            if(q%7==0) verify(l,a);\n   \
    \     }\n        verify(l,a);\n    }\n}\nvoid stress(){\n    constexpr Id n=400000;\n\
    \    std::vector<Id> a(n);\n    std::iota(a.begin(),a.end(),Id{});\n    L l(n,a);\n\
    \    for(Id k=0;k<300000;++k) {\n        const Id i=(std::uint64_t{k}*7037)%n;\n\
    \        l.rotate_to(i);\n        assert(l.first()==i);\n        l.reverse();\n\
    \        assert(l.last()==i);\n        l.reverse();\n    }\n    const auto i=*l.first();\n\
    \    std::rotate(a.begin(),a.begin()+i,a.end());\n    assert(l.materialize()==a);\n\
    \    L empty(0);\n    empty.reverse();\n    assert(empty.empty() && !empty.first()\
    \ && !empty.last());\n    bool bad=false;\n    try { (void)l.erase(n); } catch(const\
    \ std::out_of_range&) { bad=true; }\n    assert(bad);\n    bad=false;\n    try\
    \ { const std::vector<Id> invalid{0,1,0}; L rejected(4,invalid); } catch(const\
    \ std::invalid_argument&) { bad=true; }\n    assert(bad);\n}\nint main(){ exhaustive();\
    \ mixed(); stress(); }\n"
  code: "#include \"../daily/data-structure/IndexedLinkedList.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <vector>\n\
    \nusing L=eez::daily::IndexedLinkedList;\nusing Id=L::Id;\nstd::mt19937_64 rng(28173);\n\
    int pick(int n) { return static_cast<int>(rng()%n); }\n\nvoid verify(const L&\
    \ l,const std::vector<Id>& a) {\n    assert(l.materialize()==a && l.size()==a.size()\
    \ && l.empty()==a.empty());\n    assert(l.first()==(a.empty()?std::nullopt:std::optional<Id>(a.front())));\n\
    \    assert(l.last()==(a.empty()?std::nullopt:std::optional<Id>(a.back())));\n\
    \    for(Id i=0;i<l.capacity();++i) {\n        const auto it=std::find(a.begin(),a.end(),i);\n\
    \        const bool in=it!=a.end();\n        assert(l.contains(i)==in);\n    \
    \    const auto prev=in && it!=a.begin()?std::optional<Id>(*(it-1)):std::nullopt;\n\
    \        const auto next=in && it+1!=a.end()?std::optional<Id>(*(it+1)):std::nullopt;\n\
    \        assert(l.previous(i)==prev && l.next(i)==next);\n    }\n}\nvoid edit(L&\
    \ l,std::vector<Id>& a,Id i,Id p,int op) {\n    auto x=std::find(a.begin(),a.end(),i),pos=std::find(a.begin(),a.end(),p);\n\
    \    const bool in=x!=a.end(),found=pos!=a.end();\n    if (op==0 || op==1) {\n\
    \        assert((op==0?l.push_front(i):l.push_back(i))==!in);\n        if(!in)\
    \ a.insert(op==0?a.begin():a.end(),i);\n    } else if(op==2 || op==3) {\n    \
    \    assert((op==2?l.insert_before(p,i):l.insert_after(p,i))==(!in && found));\n\
    \        if(!in && found) a.insert(pos+(op==3),i);\n    } else if(op==4 || op==5)\
    \ {\n        auto old=a;\n        if(in && found && i!=p) {\n            a.erase(x);\n\
    \            pos=std::find(a.begin(),a.end(),p);\n            a.insert(pos+(op==5),i);\n\
    \        }\n        assert((op==4?l.move_before(p,i):l.move_after(p,i))==(old!=a));\n\
    \    } else if(op==6) {\n        assert(l.erase(i)==in);\n        if(in) a.erase(x);\n\
    \    } else if(op==7) {\n        l.reverse();\n        std::reverse(a.begin(),a.end());\n\
    \    } else {\n        assert(l.rotate_to(i)==(in && x!=a.begin()));\n       \
    \ if(in) std::rotate(a.begin(),x,a.end());\n    }\n}\nvoid exhaustive(){\n   \
    \ constexpr int n=5;\n    for(int mask=0;mask<(1<<n);++mask) {\n        std::vector<Id>\
    \ order;\n        for(int i=0;i<n;++i) if((mask>>i)&1) order.push_back(i);\n \
    \       do {\n            for(int reversed=0;reversed<2;++reversed) {\n      \
    \          auto initial=order;\n                if(reversed) std::reverse(initial.begin(),initial.end());\n\
    \                const L fixed(n,initial);\n                for(Id i=0;i<n;++i)\
    \ for(Id p=0;p<n;++p) for(int op=0;op<9;++op) {\n                    auto l=fixed;\n\
    \                    if(reversed) l.reverse();\n                    auto a=order;\n\
    \                    edit(l,a,i,p,op);\n                    verify(l,a);\n   \
    \             }\n            }\n        } while(std::next_permutation(order.begin(),order.end()));\n\
    \    }\n}\nvoid mixed(){\n    for(int t=0;t<430;++t) {\n        int n=1+pick(160);\n\
    \        std::vector<Id> a(n);\n        std::iota(a.begin(),a.end(),Id{});\n \
    \       std::shuffle(a.begin(),a.end(),rng);\n        a.resize(pick(n+1));\n \
    \       L l(n,a);\n        for(int q=0;q<930;++q) {\n            const Id i=pick(n),p=pick(n);\n\
    \            edit(l,a,i,p,pick(9));\n            if(q%7==0) verify(l,a);\n   \
    \     }\n        verify(l,a);\n    }\n}\nvoid stress(){\n    constexpr Id n=400000;\n\
    \    std::vector<Id> a(n);\n    std::iota(a.begin(),a.end(),Id{});\n    L l(n,a);\n\
    \    for(Id k=0;k<300000;++k) {\n        const Id i=(std::uint64_t{k}*7037)%n;\n\
    \        l.rotate_to(i);\n        assert(l.first()==i);\n        l.reverse();\n\
    \        assert(l.last()==i);\n        l.reverse();\n    }\n    const auto i=*l.first();\n\
    \    std::rotate(a.begin(),a.begin()+i,a.end());\n    assert(l.materialize()==a);\n\
    \    L empty(0);\n    empty.reverse();\n    assert(empty.empty() && !empty.first()\
    \ && !empty.last());\n    bool bad=false;\n    try { (void)l.erase(n); } catch(const\
    \ std::out_of_range&) { bad=true; }\n    assert(bad);\n    bad=false;\n    try\
    \ { const std::vector<Id> invalid{0,1,0}; L rejected(4,invalid); } catch(const\
    \ std::invalid_argument&) { bad=true; }\n    assert(bad);\n}\nint main(){ exhaustive();\
    \ mixed(); stress(); }\n"
  dependsOn:
  - daily/data-structure/IndexedLinkedList.hpp
  isVerificationFile: false
  path: tests/daily_indexed_linked_list.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_indexed_linked_list.cpp
layout: document
redirect_from:
- /library/tests/daily_indexed_linked_list.cpp
- /library/tests/daily_indexed_linked_list.cpp.html
title: tests/daily_indexed_linked_list.cpp
---
