---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/CyclicGapIndex.hpp
    title: "\u5186\u74B0\u4E0A\u306E\u96A3\u63A5\u70B9\u9593\u8DDD\u96E2\u306E\u9806\
      \u4F4D"
  - icon: ':warning:'
    path: daily/data-structure/RangeOccurrenceIndex.hpp
    title: "\u6307\u5B9A\u5024\u304C\u73FE\u308C\u308B\u4F4D\u7F6E\u306E\u533A\u9593\
      \u7167\u4F1A"
  - icon: ':warning:'
    path: daily/data-structure/RankedIntervalSet.hpp
    title: "\u52D5\u7684\u306A\u533A\u9593\u88AB\u8986\u306E\u9577\u3055\u30FB\u9806\
      \u4F4D\u30FB\u9078\u629E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/CyclicGapIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/CyclicGapIndex.hpp.html\n\
    #include <compare>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <memory>\n#include <optional>\n#include <set>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\nclass CyclicGapIndex {\npublic:\n\
    \    using Index=std::uint64_t;\n    struct Gap {\n        Index length,from,to;\n\
    \        auto operator<=>(const Gap&) const=default;\n    };\nprivate:\n    struct\
    \ Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n        Gap\
    \ gap;\n        Index priority;\n        std::size_t size=1;\n        Ptr left,right;\n\
    \        Node(Gap x,Index p):gap(x),priority(p) {}\n    };\n    Index period_,rng_;\n\
    \    std::set<Index> points_;\n    Ptr root_;\n    static std::size_t size(const\
    \ Ptr& p) { return p?p->size:0; }\n    static void pull(Node& p) { p.size=1+size(p.left)+size(p.right);\
    \ }\n    Index random() {\n        auto x=(rng_+=0x9e3779b97f4a7c15ULL);\n   \
    \     x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    Gap gap(Index a,Index b) const { return\
    \ {a<b?b-a:period_-(a-b),a,b}; }\n    static void rotate(Ptr& p,bool right) {\n\
    \        auto x=std::move(right?p->left:p->right);\n        if (right) { p->left=std::move(x->right);\
    \ pull(*p); x->right=std::move(p); }\n        else { p->right=std::move(x->left);\
    \ pull(*p); x->left=std::move(p); }\n        pull(*x); p=std::move(x);\n    }\n\
    \    static void add(Ptr& p,Ptr x) {\n        if (!p) { p=std::move(x); return;\
    \ }\n        const bool left=x->gap<p->gap;\n        auto& q=left?p->left:p->right;\n\
    \        add(q,std::move(x));\n        if (q->priority>p->priority) rotate(p,left);\n\
    \        else pull(*p);\n    }\n    static Ptr join(Ptr a,Ptr b) {\n        if\
    \ (!a || !b) return a?std::move(a):std::move(b);\n        if (a->priority>b->priority)\
    \ {\n            a->right=join(std::move(a->right),std::move(b));\n          \
    \  pull(*a);\n            return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b);\n        return b;\n    }\n    static void remove(Ptr& p,Gap\
    \ x) {\n        if (p->gap==x) { p=join(std::move(p->left),std::move(p->right));\
    \ return; }\n        remove(x<p->gap?p->left:p->right,x);\n        pull(*p);\n\
    \    }\n    void check(Index x) const { if (x>=period_) throw std::out_of_range(\"\
    cyclic point\"); }\n    void add_gap(Index a,Index b) { add(root_,std::make_unique<Node>(gap(a,b),random()));\
    \ }\npublic:\n    explicit CyclicGapIndex(Index period,Index seed=0xbbf1b17dcd033750ULL):period_(period),rng_(seed)\
    \ {\n        if (!period_) throw std::invalid_argument(\"cyclic period\");\n \
    \   }\n    std::size_t size() const { return points_.size(); }\n    bool contains(Index\
    \ x) const { check(x); return points_.contains(x); }\n    bool insert(Index x)\
    \ {\n        check(x);\n        auto b=points_.lower_bound(x);\n        if (b!=points_.end()\
    \ && *b==x) return false;\n        if (points_.empty()) add_gap(x,x);\n      \
    \  else {\n            auto a=b==points_.begin()?*points_.rbegin():*std::prev(b);\n\
    \            auto z=b==points_.end()?*points_.begin():*b;\n            remove(root_,gap(a,z));\n\
    \            add_gap(a,x); add_gap(x,z);\n        }\n        points_.emplace_hint(b,x);\n\
    \        return true;\n    }\n    bool erase(Index x) {\n        check(x);\n \
    \       auto i=points_.find(x);\n        if (i==points_.end()) return false;\n\
    \        if (points_.size()==1) remove(root_,gap(x,x));\n        else {\n    \
    \        auto a=i==points_.begin()?*points_.rbegin():*std::prev(i);\n        \
    \    auto b=std::next(i);\n            auto z=b==points_.end()?*points_.begin():*b;\n\
    \            remove(root_,gap(a,x)); remove(root_,gap(x,z));\n            add_gap(a,z);\n\
    \        }\n        points_.erase(i);\n        return true;\n    }\n    std::optional<Gap>\
    \ kth(std::size_t k) const {\n        if (k>=size()) return std::nullopt;\n  \
    \      const auto* p=root_.get();\n        while (p) {\n            auto a=size(p->left);\n\
    \            if (k==a) return p->gap;\n            if (k<a) p=p->left.get();\n\
    \            else { k-=a+1; p=p->right.get(); }\n        }\n        return std::nullopt;\n\
    \    }\n    std::optional<Gap> minimum() const { return kth(0); }\n    // Both\
    \ extrema use the same lexicographic (length,from,to) order.\n    std::optional<Gap>\
    \ maximum() const { return size()?kth(size()-1):std::nullopt; }\n    std::size_t\
    \ count_shorter(Index len) const {\n        std::size_t total=0;\n        const\
    \ auto* p=root_.get();\n        while (p) {\n            if (p->gap.length>=len)\
    \ p=p->left.get();\n            else { total+=size(p->left)+1; p=p->right.get();\
    \ }\n        }\n        return total;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/data-structure/RangeOccurrenceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeOccurrenceIndex.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/data-structure/RangeOccurrenceIndex.hpp\"\
    \n#include <functional>\n#include <numeric>\n#line 8 \"daily/data-structure/RangeOccurrenceIndex.hpp\"\
    \n#include <span>\n#line 11 \"daily/data-structure/RangeOccurrenceIndex.hpp\"\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// One flat posting list per comparator-equivalence\
    \ class.\ntemplate<class T,class Compare=std::less<T>>\nclass RangeOccurrenceIndex\
    \ {\npublic:\n    using Index=std::size_t;\nprivate:\n    struct Entry { T key;\
    \ Index start; };\n    [[no_unique_address]] Compare compare_;\n    std::vector<Entry>\
    \ classes_;\n    std::vector<Index> positions_;\n    bool same(const T& a,const\
    \ T& b) const { return !compare_(a,b) && !compare_(b,a); }\n    std::span<const\
    \ Index> list(const T& key) const {\n        auto it=std::lower_bound(classes_.begin(),classes_.end(),key,\n\
    \                                 [&](const auto& e,const T& x){ return compare_(e.key,x);\
    \ });\n        if (it==classes_.end() || compare_(key,it->key)) return {};\n \
    \       auto next=it+1;\n        auto end=next==classes_.end()?positions_.size():next->start;\n\
    \        return std::span<const Index>(positions_).subspan(it->start,end-it->start);\n\
    \    }\npublic:\n    explicit RangeOccurrenceIndex(std::span<const T> a,Compare\
    \ cmp=Compare{}):compare_(std::move(cmp)) {\n        if (!std::in_range<std::ptrdiff_t>(a.size()))\
    \ throw std::length_error(\"occurrence array length\");\n        positions_.resize(a.size());\n\
    \        std::iota(positions_.begin(),positions_.end(),Index{0});\n        std::sort(positions_.begin(),positions_.end(),[&](Index\
    \ i,Index j) {\n            if (compare_(a[i],a[j])) return true;\n          \
    \  if (compare_(a[j],a[i])) return false;\n            return i<j;\n        });\n\
    \        for (Index i=0;i<positions_.size();++i) {\n            const auto& x=a[positions_[i]];\n\
    \            if (classes_.empty() || !same(classes_.back().key,x)) classes_.push_back({x,i});\n\
    \        }\n    }\n    Index size() const { return positions_.size(); }\n    Index\
    \ distinct() const { return classes_.size(); }\n    // View references this object\
    \ and remains valid until it is destroyed or moved.\n    std::span<const Index>\
    \ positions(Index l,Index r,const T& key) const & {\n        if (l>r || r>size())\
    \ throw std::out_of_range(\"occurrence interval\");\n        auto p=list(key);\n\
    \        if (p.empty()) return {};\n        auto a=std::lower_bound(p.begin(),p.end(),l);\n\
    \        auto b=std::lower_bound(a,p.end(),r);\n        return {a,b};\n    }\n\
    \    std::span<const Index> positions(Index,Index,const T&) const &&=delete;\n\
    \    Index count(Index l,Index r,const T& key) const { return positions(l,r,key).size();\
    \ }\n    std::optional<Index> kth(Index l,Index r,const T& key,Index k) const\
    \ {\n        auto p=positions(l,r,key);\n        return k<p.size()?std::optional<Index>(p[k]):std::nullopt;\n\
    \    }\n    std::optional<Index> next(Index l,const T& key) const { return kth(l,size(),key,0);\
    \ }\n    std::optional<Index> previous(Index r,const T& key) const {\n       \
    \ auto p=positions(0,r,key);\n        return p.empty()?std::nullopt:std::optional<Index>(p.back());\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/RankedIntervalSet.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RankedIntervalSet.hpp.html\n\
    #line 5 \"daily/data-structure/RankedIntervalSet.hpp\"\n#include <limits>\n#line\
    \ 10 \"daily/data-structure/RankedIntervalSet.hpp\"\n\nnamespace eez::daily {\n\
    \n// Dynamic set of integer cells in [0,n); coordinates and counts are exact.\n\
    class RankedIntervalSet {\npublic:\n    using Index=std::uint64_t;\nprivate:\n\
    \    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node {\n \
    \       Index l,r,priority,total;\n        Ptr left,right;\n        Node(Index\
    \ a,Index b,Index p):l(a),r(b),priority(p),total(b-a) {}\n    };\n    Index n_,rng_;\n\
    \    Ptr root_;\n    static Index weight(const Ptr& p) { return p?p->total:0;\
    \ }\n    static void pull(Node& p) { p.total=(p.r-p.l)+weight(p.left)+weight(p.right);\
    \ }\n    Index random() {\n        auto x=(rng_+=0x9e3779b97f4a7c15ULL);\n   \
    \     x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    static const Node* last(const Ptr& p) {\n\
    \        const auto* x=p.get();\n        if (x) while (x->right) x=x->right.get();\n\
    \        return x;\n    }\n    static std::pair<Ptr,Ptr> split(Ptr p,Index x)\
    \ {\n        if (!p) return {};\n        if (p->l<x) {\n            auto [a,b]=split(std::move(p->right),x);\n\
    \            p->right=std::move(a); pull(*p);\n            return {std::move(p),std::move(b)};\n\
    \        }\n        auto [a,b]=split(std::move(p->left),x);\n        p->left=std::move(b);\
    \ pull(*p);\n        return {std::move(a),std::move(p)};\n    }\n    static Ptr\
    \ join(Ptr a,Ptr b) {\n        if (!a || !b) return a?std::move(a):std::move(b);\n\
    \        if (a->priority>b->priority) {\n            a->right=join(std::move(a->right),std::move(b));\n\
    \            pull(*a);\n            return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b);\n        return b;\n    }\n    Ptr node(Index a,Index b) {\
    \ return std::make_unique<Node>(a,b,random()); }\n    void check(Index l,Index\
    \ r) const {\n        if (l>r || r>n_) throw std::out_of_range(\"RankedIntervalSet\
    \ range\");\n    }\npublic:\n    explicit RankedIntervalSet(Index n,Index seed=0x757110cd22f9356aULL):n_(n),rng_(seed)\
    \ {}\n    void add(Index l,Index r) {\n        check(l,r);\n        if (l==r)\
    \ return;\n        auto [a,b]=split(std::move(root_),l);\n        const auto*\
    \ p=last(a);\n        if (p && p->r>=l) {\n            l=p->l; r=std::max(r,p->r);\n\
    \            a=split(std::move(a),l).first;\n        }\n        const Index u=r==std::numeric_limits<Index>::max()?r:r+1;\n\
    \        auto [middle,c]=split(std::move(b),u);\n        if (const auto* q=last(middle))\
    \ r=std::max(r,q->r);\n        root_=join(join(std::move(a),node(l,r)),std::move(c));\n\
    \    }\n    void erase(Index l,Index r) {\n        check(l,r);\n        if (l==r)\
    \ return;\n        auto [a,b]=split(std::move(root_),l);\n        Index tail=r;\n\
    \        const auto* p=last(a);\n        if (p && p->r>l) {\n            const\
    \ auto left=p->l;\n            tail=std::max(tail,p->r);\n            a=split(std::move(a),left).first;\n\
    \            a=join(std::move(a),node(left,l));\n        }\n        auto [middle,c]=split(std::move(b),r);\n\
    \        if (const auto* q=last(middle)) tail=std::max(tail,q->r);\n        if\
    \ (tail>r) c=join(node(r,tail),std::move(c));\n        root_=join(std::move(a),std::move(c));\n\
    \    }\n    Index size() const { return weight(root_); }\n    Index rank(Index\
    \ x) const {\n        check(x,x);\n        Index result=0;\n        const auto*\
    \ p=root_.get();\n        while (p) {\n            if (x<=p->l) p=p->left.get();\n\
    \            else {\n                result+=weight(p->left)+(std::min(x,p->r)-p->l);\n\
    \                if (x<=p->r) break;\n                p=p->right.get();\n    \
    \        }\n        }\n        return result;\n    }\n    Index count(Index l,Index\
    \ r) const { check(l,r); return rank(r)-rank(l); }\n    std::optional<Index> kth(Index\
    \ k) const {\n        if (k>=size()) return std::nullopt;\n        const auto*\
    \ p=root_.get();\n        while (p) {\n            if (k<weight(p->left)) { p=p->left.get();\
    \ continue; }\n            k-=weight(p->left);\n            if (k<p->r-p->l) return\
    \ p->l+k;\n            k-=p->r-p->l;\n            p=p->right.get();\n        }\n\
    \        return std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n#line 5\
    \ \"tests/daily_ranked_coverage_and_gaps.cpp\"\n#include <cassert>\n#line 9 \"\
    tests/daily_ranked_coverage_and_gaps.cpp\"\n#include <random>\n#include <string>\n\
    #line 12 \"tests/daily_ranked_coverage_and_gaps.cpp\"\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nstd::mt19937_64 rng(116283);\nint pick(int n) { return\
    \ static_cast<int>(rng()%n); }\nvoid coverage() {\n    for (int t=0;t<230;++t)\
    \ {\n        int n=pick(200);\n        RankedIntervalSet s(n,rng());\n       \
    \ std::vector<int> occupied(n);\n        for (int q=0;q<850;++q) {\n         \
    \   int l=pick(n+1),r=pick(n+1);\n            if (l>r) std::swap(l,r);\n     \
    \       if (q%5<2) {\n                s.add(l,r); std::fill(occupied.begin()+l,occupied.begin()+r,1);\n\
    \            } else if (q%5<4) {\n                s.erase(l,r); std::fill(occupied.begin()+l,occupied.begin()+r,0);\n\
    \            }\n            U pos=0;\n            for (int i=0;i<n;++i) if (occupied[i])\
    \ assert(s.kth(pos++)==U(i));\n            assert(s.size()==pos && !s.kth(pos));\n\
    \            assert(s.rank(r)==static_cast<U>(std::accumulate(occupied.begin(),occupied.begin()+r,0)));\n\
    \            assert(s.count(l,r)==static_cast<U>(std::accumulate(occupied.begin()+l,occupied.begin()+r,0)));\n\
    \        }\n    }\n    constexpr U m=std::numeric_limits<U>::max();\n    RankedIntervalSet\
    \ big(m);\n    big.add(0,4); big.add(m-8,m); big.add(4,m-8);\n    assert(big.size()==m\
    \ && big.kth(m-1)==m-1 && !big.kth(m));\n    big.erase(3,m-3);\n    assert(big.size()==6\
    \ && big.kth(3)==m-3 && big.count(m-3,m)==3);\n    big.add(m-4,m-3); big.add(3,9);\n\
    \    assert(big.size()==13 && big.kth(9)==m-4);\n    big.erase(0,m);\n    assert(!big.size());\n\
    \    RankedIntervalSet dense(200000);\n    for (int i=0;i<100000;++i) dense.add(2*i,2*i+1);\n\
    \    assert(dense.size()==100000 && dense.kth(50000)==100000);\n    dense.add(1,199999);\n\
    \    assert(dense.size()==199999);\n    dense.erase(10000,190000);\n    assert(dense.count(0,200000)==19999);\n\
    }\nvoid gaps() {\n    for (int t=0;t<260;++t) {\n        U period=1+pick(80);\n\
    \        CyclicGapIndex index(period,rng());\n        std::vector<int> active(period);\n\
    \        for (int q=0;q<720;++q) {\n            int x=pick(period);\n        \
    \    bool add=pick(2);\n            assert(index.contains(x)==bool(active[x]));\n\
    \            if (add) assert(index.insert(x)==!active[x]);\n            else assert(index.erase(x)==bool(active[x]));\n\
    \            active[x]=add;\n            std::vector<U> sorted;\n            for(U\
    \ j=0;j<period;++j) if(active[j]) sorted.push_back(j);\n            std::vector<CyclicGapIndex::Gap>\
    \ want;\n            for(std::size_t j=0;j<sorted.size();++j) {\n            \
    \    U a=sorted[j],b=sorted[(j+1)%sorted.size()];\n                want.push_back({j+1<sorted.size()?b-a:period-(a-b),a,b});\n\
    \            }\n            std::sort(want.begin(),want.end());\n            assert(index.size()==want.size()\
    \ && !index.kth(want.size()));\n            for (std::size_t i=0;i<want.size();++i)\
    \ assert(index.kth(i)==want[i]);\n            U k=pick(period+2);\n          \
    \  assert(index.count_shorter(k)==static_cast<std::size_t>(std::count_if(want.begin(),want.end(),\n\
    \                        [&](auto d){return d.length<k;})));\n            if (want.empty())\
    \ assert(!index.minimum() && !index.maximum());\n            else assert(index.minimum()==want.front()\
    \ && index.maximum()==want.back());\n        }\n    }\n    constexpr U m=std::numeric_limits<U>::max();\n\
    \    CyclicGapIndex ring(m);\n    assert(ring.insert(m-1) && ring.maximum()->length==m);\n\
    \    assert(ring.insert(0) && ring.maximum()->length==m-1 && ring.minimum()->length==1);\n\
    \    assert(ring.erase(m-1) && ring.maximum()->from==0 && ring.maximum()->to==0);\n\
    }\nvoid postings() {\n    for (int t=0;t<280;++t) {\n        int n=pick(180);\n\
    \        std::vector<int> a(n);\n        for (auto& x:a) x=pick(20)-10;\n    \
    \    RangeOccurrenceIndex<int,std::greater<int>> idx(a);\n        auto temp=a;\n\
    \        std::sort(temp.begin(),temp.end());\n        assert(idx.distinct()==static_cast<std::size_t>(std::unique(temp.begin(),temp.end())-temp.begin()));\n\
    \        for (int q=0;q<500;++q) {\n            int l=pick(n+1),r=pick(n+1),target=pick(26)-13;\n\
    \            if (l>r) std::swap(l,r);\n            std::vector<std::size_t> want;\n\
    \            for(int i=l;i<r;++i) if(a[i]==target) want.push_back(i);\n      \
    \      auto view=idx.positions(l,r,target);\n            assert(std::equal(view.begin(),view.end(),want.begin(),want.end()));\n\
    \            assert(idx.count(l,r,target)==want.size());\n            for(std::size_t\
    \ k=0;k<want.size();++k) assert(idx.kth(l,r,target,k)==want[k]);\n           \
    \ assert(!idx.kth(l,r,target,want.size()));\n            if (want.empty()) continue;\n\
    \            assert(idx.next(l,target)==want.front());\n            assert(idx.previous(r,target)==want.back());\n\
    \        }\n    }\n    struct Cmp {\n        bool operator()(const std::string&\
    \ a,const std::string& b) const { return a.size()<b.size(); }\n    };\n    std::vector<std::string>\
    \ names{\"a\",\"long\",\"hi\",\"b\",\"qq\"};\n    RangeOccurrenceIndex<std::string,Cmp>\
    \ idx(names);\n    assert(idx.distinct()==3 && idx.count(0,5,\"x\")==2 && idx.kth(0,5,\"\
    xx\",1)==4);\n}\nint main() { coverage(); gaps(); postings(); }\n"
  code: "#include \"../daily/data-structure/CyclicGapIndex.hpp\"\n#include \"../daily/data-structure/RangeOccurrenceIndex.hpp\"\
    \n#include \"../daily/data-structure/RankedIntervalSet.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <string>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\nstd::mt19937_64 rng(116283);\nint pick(int n) { return\
    \ static_cast<int>(rng()%n); }\nvoid coverage() {\n    for (int t=0;t<230;++t)\
    \ {\n        int n=pick(200);\n        RankedIntervalSet s(n,rng());\n       \
    \ std::vector<int> occupied(n);\n        for (int q=0;q<850;++q) {\n         \
    \   int l=pick(n+1),r=pick(n+1);\n            if (l>r) std::swap(l,r);\n     \
    \       if (q%5<2) {\n                s.add(l,r); std::fill(occupied.begin()+l,occupied.begin()+r,1);\n\
    \            } else if (q%5<4) {\n                s.erase(l,r); std::fill(occupied.begin()+l,occupied.begin()+r,0);\n\
    \            }\n            U pos=0;\n            for (int i=0;i<n;++i) if (occupied[i])\
    \ assert(s.kth(pos++)==U(i));\n            assert(s.size()==pos && !s.kth(pos));\n\
    \            assert(s.rank(r)==static_cast<U>(std::accumulate(occupied.begin(),occupied.begin()+r,0)));\n\
    \            assert(s.count(l,r)==static_cast<U>(std::accumulate(occupied.begin()+l,occupied.begin()+r,0)));\n\
    \        }\n    }\n    constexpr U m=std::numeric_limits<U>::max();\n    RankedIntervalSet\
    \ big(m);\n    big.add(0,4); big.add(m-8,m); big.add(4,m-8);\n    assert(big.size()==m\
    \ && big.kth(m-1)==m-1 && !big.kth(m));\n    big.erase(3,m-3);\n    assert(big.size()==6\
    \ && big.kth(3)==m-3 && big.count(m-3,m)==3);\n    big.add(m-4,m-3); big.add(3,9);\n\
    \    assert(big.size()==13 && big.kth(9)==m-4);\n    big.erase(0,m);\n    assert(!big.size());\n\
    \    RankedIntervalSet dense(200000);\n    for (int i=0;i<100000;++i) dense.add(2*i,2*i+1);\n\
    \    assert(dense.size()==100000 && dense.kth(50000)==100000);\n    dense.add(1,199999);\n\
    \    assert(dense.size()==199999);\n    dense.erase(10000,190000);\n    assert(dense.count(0,200000)==19999);\n\
    }\nvoid gaps() {\n    for (int t=0;t<260;++t) {\n        U period=1+pick(80);\n\
    \        CyclicGapIndex index(period,rng());\n        std::vector<int> active(period);\n\
    \        for (int q=0;q<720;++q) {\n            int x=pick(period);\n        \
    \    bool add=pick(2);\n            assert(index.contains(x)==bool(active[x]));\n\
    \            if (add) assert(index.insert(x)==!active[x]);\n            else assert(index.erase(x)==bool(active[x]));\n\
    \            active[x]=add;\n            std::vector<U> sorted;\n            for(U\
    \ j=0;j<period;++j) if(active[j]) sorted.push_back(j);\n            std::vector<CyclicGapIndex::Gap>\
    \ want;\n            for(std::size_t j=0;j<sorted.size();++j) {\n            \
    \    U a=sorted[j],b=sorted[(j+1)%sorted.size()];\n                want.push_back({j+1<sorted.size()?b-a:period-(a-b),a,b});\n\
    \            }\n            std::sort(want.begin(),want.end());\n            assert(index.size()==want.size()\
    \ && !index.kth(want.size()));\n            for (std::size_t i=0;i<want.size();++i)\
    \ assert(index.kth(i)==want[i]);\n            U k=pick(period+2);\n          \
    \  assert(index.count_shorter(k)==static_cast<std::size_t>(std::count_if(want.begin(),want.end(),\n\
    \                        [&](auto d){return d.length<k;})));\n            if (want.empty())\
    \ assert(!index.minimum() && !index.maximum());\n            else assert(index.minimum()==want.front()\
    \ && index.maximum()==want.back());\n        }\n    }\n    constexpr U m=std::numeric_limits<U>::max();\n\
    \    CyclicGapIndex ring(m);\n    assert(ring.insert(m-1) && ring.maximum()->length==m);\n\
    \    assert(ring.insert(0) && ring.maximum()->length==m-1 && ring.minimum()->length==1);\n\
    \    assert(ring.erase(m-1) && ring.maximum()->from==0 && ring.maximum()->to==0);\n\
    }\nvoid postings() {\n    for (int t=0;t<280;++t) {\n        int n=pick(180);\n\
    \        std::vector<int> a(n);\n        for (auto& x:a) x=pick(20)-10;\n    \
    \    RangeOccurrenceIndex<int,std::greater<int>> idx(a);\n        auto temp=a;\n\
    \        std::sort(temp.begin(),temp.end());\n        assert(idx.distinct()==static_cast<std::size_t>(std::unique(temp.begin(),temp.end())-temp.begin()));\n\
    \        for (int q=0;q<500;++q) {\n            int l=pick(n+1),r=pick(n+1),target=pick(26)-13;\n\
    \            if (l>r) std::swap(l,r);\n            std::vector<std::size_t> want;\n\
    \            for(int i=l;i<r;++i) if(a[i]==target) want.push_back(i);\n      \
    \      auto view=idx.positions(l,r,target);\n            assert(std::equal(view.begin(),view.end(),want.begin(),want.end()));\n\
    \            assert(idx.count(l,r,target)==want.size());\n            for(std::size_t\
    \ k=0;k<want.size();++k) assert(idx.kth(l,r,target,k)==want[k]);\n           \
    \ assert(!idx.kth(l,r,target,want.size()));\n            if (want.empty()) continue;\n\
    \            assert(idx.next(l,target)==want.front());\n            assert(idx.previous(r,target)==want.back());\n\
    \        }\n    }\n    struct Cmp {\n        bool operator()(const std::string&\
    \ a,const std::string& b) const { return a.size()<b.size(); }\n    };\n    std::vector<std::string>\
    \ names{\"a\",\"long\",\"hi\",\"b\",\"qq\"};\n    RangeOccurrenceIndex<std::string,Cmp>\
    \ idx(names);\n    assert(idx.distinct()==3 && idx.count(0,5,\"x\")==2 && idx.kth(0,5,\"\
    xx\",1)==4);\n}\nint main() { coverage(); gaps(); postings(); }\n"
  dependsOn:
  - daily/data-structure/CyclicGapIndex.hpp
  - daily/data-structure/RangeOccurrenceIndex.hpp
  - daily/data-structure/RankedIntervalSet.hpp
  isVerificationFile: false
  path: tests/daily_ranked_coverage_and_gaps.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_ranked_coverage_and_gaps.cpp
layout: document
redirect_from:
- /library/tests/daily_ranked_coverage_and_gaps.cpp
- /library/tests/daily_ranked_coverage_and_gaps.cpp.html
title: tests/daily_ranked_coverage_and_gaps.cpp
---
