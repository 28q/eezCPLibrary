---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/OfflineDynamicDistinctCount.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u533A\u9593\u5185\u7570\u306A\u308B\
      \u5024\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/data-structure/PersistentArray.hpp
    title: "\u7248\u7BA1\u7406\u30FB\u533A\u9593\u30B3\u30D4\u30FC\u304C\u3067\u304D\
      \u308B\u6C38\u7D9A\u914D\u5217"
  - icon: ':warning:'
    path: daily/data-structure/RangeModuloSum.hpp
    title: "\u533A\u9593\u5270\u4F59\u66F4\u65B0\u3068\u533A\u9593\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  - icon: ':warning:'
    path: daily/data-structure/StaticRangeXorBasis.hpp
    title: "\u9759\u7684\u533A\u9593\u306E\u90E8\u5206\u96C6\u5408 XOR \u57FA\u5E95"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/OfflineDynamicDistinctCount.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDynamicDistinctCount.hpp.html\n\
    #line 2 \"daily/data-structure/RegisteredFenwick2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredFenwick2D.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// T is an additive abelian group\
    \ with identity T{}.\ntemplate<class T>\nclass RegisteredFenwick2D {\npublic:\n\
    \    using Coord = long long;\n    using Point = std::pair<Coord,Coord>;\n\nprivate:\n\
    \    struct Node {\n        std::vector<Coord> ys;\n        std::vector<T> tree;\n\
    \    };\n    std::vector<Point> points;\n    std::vector<Coord> xs;\n    std::vector<Node>\
    \ nodes;\n\n    static std::size_t lowbit(std::size_t i) { return i & (0-i); }\n\
    \npublic:\n    explicit RegisteredFenwick2D(std::span<const Point> registered)\
    \ {\n        points.assign(registered.begin(),registered.end());\n        std::sort(points.begin(),points.end());\n\
    \        points.erase(std::unique(points.begin(),points.end()),points.end());\n\
    \        // Release input-duplicate capacity before keeping this table.\n    \
    \    std::vector<Point>(points).swap(points);\n        for (auto [x,y] : points)\n\
    \            if (xs.empty() || xs.back()!=x) xs.push_back(x);\n        nodes.resize(xs.size()+1);\n\
    \        auto by_y = points;\n        std::sort(by_y.begin(),by_y.end(),[](Point\
    \ a,Point b) {\n            return a.second<b.second;\n        });\n        for\
    \ (auto [x,y] : by_y) {\n            auto i = std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \            for (; i<nodes.size(); i+=lowbit(i)) {\n                auto& ys=nodes[i].ys;\n\
    \                if (ys.empty() || ys.back()!=y) ys.push_back(y);\n          \
    \  }\n        }\n        for (auto& node : nodes) node.tree.resize(node.ys.size()+1);\n\
    \    }\n\n    // Returns false without changing anything if this exact pair is\
    \ absent.\n    bool add(Coord x,Coord y,const T& delta) {\n        if (!std::binary_search(points.begin(),points.end(),Point{x,y}))\
    \ return false;\n        auto i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin())+1;\n\
    \        for (; i<nodes.size(); i+=lowbit(i)) {\n            auto& [ys,bit]=nodes[i];\n\
    \            auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin())+1;\n\
    \            for (; j<bit.size(); j+=lowbit(j)) bit[j]=bit[j]+delta;\n       \
    \ }\n        return true;\n    }\n\n    // Coordinates strictly below x and strictly\
    \ below y.\n    T prefix(Coord x,Coord y) const {\n        T sum{};\n        auto\
    \ i=std::size_t(std::lower_bound(xs.begin(),xs.end(),x)-xs.begin());\n       \
    \ for (; i; i-=lowbit(i)) {\n            const auto& [ys,bit]=nodes[i];\n    \
    \        auto j=std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \            for (; j; j-=lowbit(j)) sum=sum+bit[j];\n        }\n        return\
    \ sum;\n    }\n\n    T rectangle(Coord l,Coord r,Coord d,Coord u) const {\n  \
    \      if (l>=r || d>=u) return T{};\n        return (prefix(r,u)-prefix(l,u))-(prefix(r,d)-prefix(l,d));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/data-structure/OfflineDynamicDistinctCount.hpp\"\
    \n#include <iterator>\n#include <map>\n#include <set>\n#include <stdexcept>\n\
    #line 10 \"daily/data-structure/OfflineDynamicDistinctCount.hpp\"\n#include <variant>\n\
    #line 12 \"daily/data-structure/OfflineDynamicDistinctCount.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Replace array cells and count different values in half-open\
    \ ranges.\ntemplate<class T>\nclass OfflineDynamicDistinctCount {\n    using Index=long\
    \ long;\n    struct Set { Index i; T value; };\n    struct Query { Index l,r;\
    \ };\n    struct Change { Index i,prev; int delta; };\n    using Point=std::pair<Index,Index>;\n\
    \    std::vector<T> initial_;\n    std::vector<std::variant<Set,Query>> events_;\n\
    \    Index n_;\n    std::size_t queries_=0;\n    void check(Index l,Index r) const\
    \ {\n        if (l<0 || l>r || r>n_) throw std::out_of_range(\"OfflineDynamicDistinctCount\
    \ range\");\n    }\npublic:\n    explicit OfflineDynamicDistinctCount(std::vector<T>\
    \ values):initial_(std::move(values)),n_(0) {\n        if (!std::in_range<Index>(initial_.size()))\
    \ throw std::length_error(\"array length\");\n        n_=static_cast<Index>(initial_.size());\n\
    \    }\n    void set(Index i,const T& value) {\n        if (i<0 || i>=n_) throw\
    \ std::out_of_range(\"OfflineDynamicDistinctCount index\");\n        events_.emplace_back(Set{i,value});\n\
    \    }\n    std::size_t query(Index l,Index r) {\n        check(l,r);\n      \
    \  events_.emplace_back(Query{l,r});\n        return queries_++;\n    }\n    std::vector<Index>\
    \ solve() const {\n        if (!queries_) return {};\n        std::vector<Point>\
    \ points;\n        std::vector<std::variant<Change,Query>> timeline;\n       \
    \ auto change=[&](Index i,Index prev,int d) {\n            if (d>0) points.emplace_back(i,prev);\n\
    \            timeline.emplace_back(Change{i,prev,d});\n        };\n        {\n\
    \            std::map<T,std::set<Index>> positions;\n            std::vector<typename\
    \ decltype(positions)::iterator> group;\n            group.reserve(initial_.size());\n\
    \            for (Index i=0;i<n_;++i) {\n                auto g=positions.try_emplace(initial_[i]).first;\n\
    \                auto& p=g->second;\n                change(i,p.empty()?-1:*p.rbegin(),1);\n\
    \                p.emplace_hint(p.end(),i);\n                group.push_back(g);\n\
    \            }\n            for (const auto& e:events_) {\n                if\
    \ (const auto* q=std::get_if<Query>(&e)) { timeline.emplace_back(*q); continue;\
    \ }\n                const auto& [i,value]=std::get<Set>(e);\n               \
    \ auto from=group[i];\n                auto to=positions.try_emplace(value).first;\n\
    \                if (from==to) continue;\n                auto& old=from->second;\n\
    \                auto it=old.find(i),next=std::next(it);\n                Index\
    \ prev=it==old.begin()?-1:*std::prev(it);\n                change(i,prev,-1);\n\
    \                if (next!=old.end()) { change(*next,i,-1); change(*next,prev,1);\
    \ }\n                old.erase(it);\n                if (old.empty()) positions.erase(from);\n\
    \                auto& dst=to->second;\n                next=dst.lower_bound(i);\n\
    \                prev=next==dst.begin()?-1:*std::prev(next);\n               \
    \ if (next!=dst.end()) { change(*next,prev,-1); change(*next,i,1); }\n       \
    \         change(i,prev,1);\n                dst.emplace_hint(next,i);\n     \
    \           group[i]=to;\n            }\n        }\n        RegisteredFenwick2D<Index>\
    \ bit(points);\n        std::vector<Point>().swap(points);\n        std::vector<Index>\
    \ ans;\n        ans.reserve(queries_);\n        for (const auto& e:timeline)\n\
    \            if (const auto* p=std::get_if<Change>(&e)) bit.add(p->i,p->prev,p->delta);\n\
    \            else {\n                const auto [l,r]=std::get<Query>(e);\n  \
    \              ans.push_back(bit.rectangle(l,r,-1,l));\n            }\n      \
    \  return ans;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/PersistentArray.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentArray.hpp.html\n\
    #include <cstdint>\n#include <memory>\n#include <optional>\n#line 8 \"daily/data-structure/PersistentArray.hpp\"\
    \n\nnamespace eez::daily {\n\n// Immutable array; copying a handle does not copy\
    \ elements.\ntemplate<class T>\nclass PersistentArray {\npublic:\n    using Index=std::uint64_t;\n\
    private:\n    struct Node;\n    using Ptr=std::shared_ptr<const Node>;\n    struct\
    \ Node {\n        std::optional<T> uniform;\n        Ptr left,right;\n       \
    \ explicit Node(const T& x):uniform(x) {}\n        Node(Ptr a,Ptr b):left(std::move(a)),right(std::move(b))\
    \ {}\n    };\n    Index n_;\n    Ptr root_;\n    PersistentArray(Index n,Ptr root):n_(n),root_(std::move(root))\
    \ {}\n    static const Ptr& child(const Ptr& p,bool right) {\n        return p->uniform\
    \ ? p : (right?p->right:p->left);\n    }\n    static Ptr overlay(const Ptr& dst,const\
    \ Ptr& src,Index a,Index b,Index l,Index r) {\n        if (dst==src || r<=a ||\
    \ b<=l) return dst;\n        if (l<=a && b<=r) return src;\n        auto m=a+(b-a)/2;\n\
    \        auto x=overlay(child(dst,false),child(src,false),a,m,l,r);\n        auto\
    \ y=overlay(child(dst,true),child(src,true),m,b,l,r);\n        if (x==y && x->uniform)\
    \ return x;\n        return std::make_shared<Node>(std::move(x),std::move(y));\n\
    \    }\n    template<class Emit>\n    static void diff(const Ptr& p,const Ptr&\
    \ q,Index a,Index b,Index l,Index r,Emit& emit) {\n        if (p==q || r<=a ||\
    \ b<=l) return;\n        if (p->uniform && q->uniform) {\n            if (!(*p->uniform==*q->uniform))\
    \ emit(l>a?l:a,r<b?r:b);\n            return;\n        }\n        auto m=a+(b-a)/2;\n\
    \        diff(child(p,false),child(q,false),a,m,l,r,emit);\n        diff(child(p,true),child(q,true),m,b,l,r,emit);\n\
    \    }\n    void check(Index l,Index r) const {\n        if (l>r || r>n_) throw\
    \ std::out_of_range(\"PersistentArray range\");\n    }\npublic:\n    PersistentArray(Index\
    \ n,const T& initial):PersistentArray(n,std::make_shared<Node>(initial)) {}\n\
    \    Index size() const { return n_; }\n    // Returned by value: it can outlive\
    \ this version.\n    T get(Index i) const {\n        if (i>=n_) throw std::out_of_range(\"\
    PersistentArray index\");\n        Index a=0,b=n_;\n        auto* p=&root_;\n\
    \        while (!(*p)->uniform) {\n            auto m=a+(b-a)/2;\n           \
    \ if (i<m) { p=&(*p)->left; b=m; }\n            else { p=&(*p)->right; a=m; }\n\
    \        }\n        return *(*p)->uniform;\n    }\n    PersistentArray fill(Index\
    \ l,Index r,const T& value) const {\n        check(l,r);\n        if (l==r) return\
    \ *this;\n        return PersistentArray(n_,overlay(root_,std::make_shared<Node>(value),0,n_,l,r));\n\
    \    }\n    PersistentArray set(Index i,const T& value) const {\n        if (i>=n_)\
    \ throw std::out_of_range(\"PersistentArray index\");\n        return fill(i,i+1,value);\n\
    \    }\n    PersistentArray copy(Index l,Index r,const PersistentArray& source)\
    \ const {\n        check(l,r);\n        if (n_!=source.n_) throw std::invalid_argument(\"\
    PersistentArray length\");\n        if (l==r) return *this;\n        return PersistentArray(n_,overlay(root_,source.root_,0,n_,l,r));\n\
    \    }\n    // Emits disjoint increasing (not necessarily maximal) differing ranges.\n\
    \    template<class Emit>\n    void differences(Index l,Index r,const PersistentArray&\
    \ other,Emit emit) const {\n        check(l,r);\n        if (n_!=other.n_) throw\
    \ std::invalid_argument(\"PersistentArray length\");\n        if (l<r) diff(root_,other.root_,0,n_,l,r,emit);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/RangeModuloSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeModuloSum.hpp.html\n\
    #line 4 \"daily/data-structure/RangeModuloSum.hpp\"\n#include <concepts>\n#line\
    \ 7 \"daily/data-structure/RangeModuloSum.hpp\"\n#include <limits>\n#line 10 \"\
    daily/data-structure/RangeModuloSum.hpp\"\n#include <type_traits>\n#line 12 \"\
    daily/data-structure/RangeModuloSum.hpp\"\n\nnamespace eez::daily {\n\n// Nonnegative\
    \ unsigned cells and positive divisors. Sum is computed\n// in the chosen unsigned\
    \ accumulator's modular arithmetic.\ntemplate<std::unsigned_integral UInt=std::uint64_t,std::unsigned_integral\
    \ Sum=std::uint64_t>\nrequires (!std::same_as<UInt,bool> && !std::same_as<Sum,bool>\
    \ &&\n          std::numeric_limits<Sum>::digits>=std::numeric_limits<UInt>::digits)\n\
    class RangeModuloSum {\n    struct Node { UInt max{}; Sum sum{}; };\n    std::size_t\
    \ n_,base_=1;\n    std::vector<Node> tree_;\n    void pull(std::size_t p) {\n\
    \        const auto& a=tree_[p*2]; const auto& b=tree_[p*2+1];\n        tree_[p]={std::max(a.max,b.max),static_cast<Sum>(a.sum+b.sum)};\n\
    \    }\n    void reduce(std::size_t p,std::size_t a,std::size_t b,std::size_t\
    \ l,std::size_t r,UInt d) {\n        if (r<=a || b<=l || tree_[p].max<d) return;\n\
    \        if (b-a==1) {\n            auto v=static_cast<UInt>(tree_[p].max%d);\n\
    \            tree_[p]={v,v};\n            return;\n        }\n        auto m=(a+b)/2;\n\
    \        reduce(p*2,a,m,l,r,d);\n        reduce(p*2+1,m,b,l,r,d);\n        pull(p);\n\
    \    }\n    void check(std::size_t l,std::size_t r) const {\n        if (l>r ||\
    \ r>n_) throw std::out_of_range(\"RangeModuloSum range\");\n    }\npublic:\n \
    \   explicit RangeModuloSum(std::span<const UInt> a):n_(a.size()) {\n        while\
    \ (base_<n_) {\n            if (base_>std::numeric_limits<std::size_t>::max()/2)\n\
    \                throw std::length_error(\"RangeModuloSum capacity\");\n     \
    \       base_*=2;\n        }\n        if (base_>tree_.max_size()/2) throw std::length_error(\"\
    RangeModuloSum capacity\");\n        tree_.resize(base_*2);\n        for (std::size_t\
    \ i=0;i<n_;++i) tree_[base_+i]={a[i],a[i]};\n        for (auto i=base_;--i;) pull(i);\n\
    \    }\n    void set(std::size_t i,UInt v) {\n        if (i>=n_) throw std::out_of_range(\"\
    RangeModuloSum index\");\n        auto p=base_+i;\n        tree_[p]={v,v};\n \
    \       while ((p/=2)!=0) pull(p);\n    }\n    void modulo(std::size_t l,std::size_t\
    \ r,UInt d) {\n        check(l,r);\n        if (!d) throw std::invalid_argument(\"\
    RangeModuloSum divisor\");\n        if (l<r) reduce(1,0,base_,l,r,d);\n    }\n\
    \    Sum sum(std::size_t l,std::size_t r) const {\n        check(l,r);\n     \
    \   Sum result=0;\n        for (l+=base_,r+=base_;l<r;l/=2,r/=2) {\n         \
    \   if (l%2) result+=tree_[l++].sum;\n            if (r%2) result+=tree_[--r].sum;\n\
    \        }\n        return result;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/data-structure/StaticRangeXorBasis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticRangeXorBasis.hpp.html\n\
    #include <array>\n#include <bit>\n#line 11 \"daily/data-structure/StaticRangeXorBasis.hpp\"\
    \n\nnamespace eez::daily {\n\n// Position-prioritized elimination; every suffix\
    \ of an indexed prefix\n// keeps a spanning basis by discarding pivots earlier\
    \ than its left end.\ntemplate<std::unsigned_integral UInt>\nrequires (!std::same_as<UInt,bool>)\n\
    class StaticRangeXorBasis {\n    static constexpr int B=std::numeric_limits<UInt>::digits;\n\
    \    struct State {\n        std::array<UInt,B> v{};\n        std::array<std::size_t,B>\
    \ pos{};\n        void insert(UInt x,std::size_t i) {\n            while (x) {\n\
    \                int j=std::bit_width(x)-1;\n                if (!v[j]) { v[j]=x;\
    \ pos[j]=i; return; }\n                if (pos[j]<i) { std::swap(v[j],x); std::swap(pos[j],i);\
    \ }\n                x^=v[j];\n            }\n        }\n    };\npublic:\n   \
    \ class Basis {\n        friend class StaticRangeXorBasis;\n        std::array<UInt,B>\
    \ v_{};\n    public:\n        int rank() const {\n            int k=0;\n     \
    \       for (UInt v:v_) k+=(v!=0);\n            return k;\n        }\n       \
    \ bool contains(UInt x) const {\n            while (x) {\n                int\
    \ j=std::bit_width(x)-1;\n                if (!v_[j]) return false;\n        \
    \        x^=v_[j];\n            }\n            return true;\n        }\n     \
    \   UInt maximum(UInt seed=0) const {\n            for (int j=B-1;j>=0;--j)\n\
    \                if ((seed^v_[j])>seed) seed^=v_[j];\n            return seed;\n\
    \        }\n        UInt minimum(UInt seed=0) const {\n            for (int j=B-1;j>=0;--j)\n\
    \                if ((seed^v_[j])<seed) seed^=v_[j];\n            return seed;\n\
    \        }\n    };\n\n    explicit StaticRangeXorBasis(std::vector<UInt> data,std::size_t\
    \ stride=16)\n        :a_(std::move(data)),stride_(stride) {\n        if (!stride_)\
    \ throw std::invalid_argument(\"StaticRangeXorBasis stride\");\n        checkpoints_.reserve(a_.size()/stride_+1);\n\
    \        checkpoints_.emplace_back();\n        State state;\n        for (std::size_t\
    \ i=0;i<a_.size();++i) {\n            state.insert(a_[i],i);\n            if ((i+1)%stride_==0)\
    \ checkpoints_.push_back(state);\n        }\n    }\n    Basis query(std::size_t\
    \ l,std::size_t r) const {\n        if (l>r || r>a_.size()) throw std::out_of_range(\"\
    StaticRangeXorBasis range\");\n        if (l==r) return {};\n        auto k=r/stride_;\n\
    \        auto state=checkpoints_[k];\n        for (std::size_t i=k*stride_;i<r;++i)\
    \ state.insert(a_[i],i);\n        Basis result;\n        for (int j=0;j<B;++j)\n\
    \            if (state.pos[j]>=l) result.v_[j]=state.v[j];\n        return result;\n\
    \    }\nprivate:\n    std::vector<UInt> a_;\n    std::size_t stride_;\n    std::vector<State>\
    \ checkpoints_;\n};\n\n} // namespace eez::daily\n#line 6 \"tests/daily_distinct_modulo_snapshots.cpp\"\
    \n#include <cassert>\n#line 9 \"tests/daily_distinct_modulo_snapshots.cpp\"\n\
    #include <numeric>\n#include <random>\n#line 12 \"tests/daily_distinct_modulo_snapshots.cpp\"\
    \n#include <string>\n#line 14 \"tests/daily_distinct_modulo_snapshots.cpp\"\n\n\
    using namespace eez::daily;\nusing U=std::uint64_t;\nstd::mt19937_64 rng(867223);\n\
    int pick(int n) { return static_cast<int>(rng()%n); }\nstd::pair<int,int> range(int\
    \ n) {\n    int l=pick(n+1),r=pick(n+1);\n    return {std::min(l,r),std::max(l,r)};\n\
    }\nvoid arrays() {\n    for (int trial=0;trial<140;++trial) {\n        int n=pick(70);\n\
    \        std::vector<PersistentArray<std::string>> versions{PersistentArray<std::string>(n,\"\
    A\")};\n        std::vector<std::vector<std::string>> ref(1,std::vector<std::string>(n,\"\
    A\"));\n        for (int q=0;q<480;++q) {\n            int a=pick(versions.size()),\
    \ b=pick(versions.size());\n            auto [l,r]=range(n);\n            if (q%3==0)\
    \ {\n                auto s=std::to_string(pick(4));\n                auto nxt=ref[a];\n\
    \                if (n && q%2==0) {\n                    l=pick(n);\n        \
    \            nxt[l]=s;\n                    versions.push_back(versions[a].set(l,s));\n\
    \                } else {\n                    std::fill(nxt.begin()+l,nxt.begin()+r,s);\n\
    \                    versions.push_back(versions[a].fill(l,r,s));\n          \
    \      }\n                ref.push_back(nxt);\n            } else if (q%3==1)\
    \ {\n                auto nxt=ref[a];\n                std::copy(ref[b].begin()+l,ref[b].begin()+r,nxt.begin()+l);\n\
    \                versions.push_back(versions[a].copy(l,r,versions[b]));\n    \
    \            ref.push_back(nxt);\n            } else {\n                std::vector<int>\
    \ seen(n);\n                U last=l;\n                versions[a].differences(l,r,versions[b],[&](U\
    \ x,U y) {\n                    assert(last<=x && x<y && y<=static_cast<U>(r));\n\
    \                    last=y;\n                    for (auto i=x;i<y;++i) seen[i]=1;\n\
    \                });\n                for (int i=0;i<n;++i) {\n              \
    \      assert(versions[a].get(i)==ref[a][i]);\n                    assert(seen[i]==(l<=i\
    \ && i<r && ref[a][i]!=ref[b][i]));\n                }\n            }\n      \
    \  }\n    }\n    constexpr U m=std::numeric_limits<U>::max();\n    PersistentArray<int>\
    \ a(m,13);\n    auto b=a.set(m-1,9).fill(0,m/2,5);\n    auto c=a.copy(m/2,m,b);\n\
    \    assert(c.get(m-1)==9 && c.get(0)==13 && b.get(m/2-1)==5);\n    U delta=0;\n\
    \    a.differences(0,m,b,[&](U l,U r) { delta+=r-l; });\n    assert(delta==m/2+1);\n\
    \    assert(a.fill(0,m,11).get(m-1)==11);\n    bool bad=false;\n    try { (void)a.set(m,1);\
    \ } catch (const std::out_of_range&) { bad=true; }\n    assert(bad);\n}\nvoid\
    \ xor_ranges() {\n    for (int t=0;t<1600;++t) {\n        int n=pick(16);\n  \
    \      std::vector<U> a(n);\n        for (auto& x:a) x=(t%2?rng()%1024:rng());\n\
    \        StaticRangeXorBasis<U> ds(a,1+pick(20));\n        for (int q=0;q<30;++q)\
    \ {\n            auto [l,r]=range(n);\n            std::set<U> span{0};\n    \
    \        for (int i=l;i<r;++i) {\n                std::vector<U> old(span.begin(),span.end());\n\
    \                for (U x:old) span.insert(x^a[i]);\n            }\n         \
    \   auto b=ds.query(l,r);\n            U seed=rng(),mn=seed,mx=seed;\n       \
    \     for (U x:span) {\n                mn=std::min(mn,x^seed); mx=std::max(mx,x^seed);\n\
    \                assert(b.contains(x));\n            }\n            assert(b.minimum(seed)==mn\
    \ && b.maximum(seed)==mx);\n            assert(span.size()==(1u<<b.rank()));\n\
    \            assert(b.contains(seed)==span.contains(seed));\n        }\n    }\n\
    \    std::vector<U> unit(128);\n    for (int j=0;j<128;++j) unit[j]=U{1}<<(j%64);\n\
    \    StaticRangeXorBasis<U> ds(unit);\n    assert(ds.query(27,91).rank()==64 &&\
    \ ds.query(27,91).maximum()==~U{0});\n    assert(ds.query(64,65).maximum()==1\
    \ && ds.query(65,65).rank()==0);\n    StaticRangeXorBasis<unsigned char> tiny({3,7,1},2);\n\
    \    assert(tiny.query(0,3).rank()==3);\n}\nvoid modulo() {\n    for (int t=0;t<450;++t)\
    \ {\n        int n=pick(220);\n        std::vector<U> a(n);\n        for (auto&\
    \ x:a) x=rng();\n        RangeModuloSum<> ds(a);\n        for (int q=0;q<600;++q)\
    \ {\n            auto [l,r]=range(n);\n            if (q%5<2) {\n            \
    \    U d=q%3==0?1:rng()|1;\n                ds.modulo(l,r,d);\n              \
    \  for (int i=l;i<r;++i) a[i]%=d;\n            } else if (n && q%5==2) {\n   \
    \             int i=pick(n);\n                ds.set(i,a[i]=rng());\n        \
    \    } else assert(ds.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,U{}));\n\
    \        }\n    }\n    std::vector<std::uint8_t> a{255,255,10};\n    RangeModuloSum<std::uint8_t,std::uint16_t>\
    \ ds(a);\n    assert(ds.sum(0,3)==520);\n    ds.modulo(0,1,255);\n    assert(ds.sum(0,3)==265);\n\
    \    bool bad=false;\n    try { ds.modulo(0,1,0); } catch (const std::invalid_argument&)\
    \ { bad=true; }\n    assert(bad && ds.sum(0,3)==265);\n}\nvoid distinct() {\n\
    \    constexpr long long lo=std::numeric_limits<long long>::min(),hi=std::numeric_limits<long\
    \ long>::max();\n    for (int t=0;t<390;++t) {\n        int n=pick(130);\n   \
    \     std::vector<long long> a(n);\n        for (auto& x:a) x=pick(13);\n    \
    \    OfflineDynamicDistinctCount<long long> ds(a);\n        std::vector<long long>\
    \ answers;\n        for (int q=0;q<450;++q) {\n            if (n && q%2==0) {\n\
    \                int i=pick(n);\n                auto x=q%7==0?lo:q%5==0?hi:pick(13);\n\
    \                ds.set(i,a[i]=x);\n            } else {\n                auto\
    \ [l,r]=range(n);\n                assert(ds.query(l,r)==answers.size());\n  \
    \              answers.push_back(std::set<long long>(a.begin()+l,a.begin()+r).size());\n\
    \            }\n        }\n        assert(ds.solve()==answers);\n        if (t%16==0)\
    \ assert(ds.solve()==answers);\n    }\n    std::vector<std::string> a{\"same\"\
    ,\"same\",\"t\",\"same\"};\n    OfflineDynamicDistinctCount<std::string> ds(a);\n\
    \    assert(ds.solve().empty());\n    ds.query(1,3);\n    ds.set(2,\"same\");\
    \ ds.query(1,3);\n    ds.set(1,\"third\"); ds.query(0,4);\n    assert((ds.solve()==std::vector<long\
    \ long>{2,1,2}));\n}\nint main() { arrays(); xor_ranges(); modulo(); distinct();\
    \ }\n"
  code: "#include \"../daily/data-structure/OfflineDynamicDistinctCount.hpp\"\n#include\
    \ \"../daily/data-structure/PersistentArray.hpp\"\n#include \"../daily/data-structure/RangeModuloSum.hpp\"\
    \n#include \"../daily/data-structure/StaticRangeXorBasis.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <set>\n#include <string>\n#include <vector>\n\nusing\
    \ namespace eez::daily;\nusing U=std::uint64_t;\nstd::mt19937_64 rng(867223);\n\
    int pick(int n) { return static_cast<int>(rng()%n); }\nstd::pair<int,int> range(int\
    \ n) {\n    int l=pick(n+1),r=pick(n+1);\n    return {std::min(l,r),std::max(l,r)};\n\
    }\nvoid arrays() {\n    for (int trial=0;trial<140;++trial) {\n        int n=pick(70);\n\
    \        std::vector<PersistentArray<std::string>> versions{PersistentArray<std::string>(n,\"\
    A\")};\n        std::vector<std::vector<std::string>> ref(1,std::vector<std::string>(n,\"\
    A\"));\n        for (int q=0;q<480;++q) {\n            int a=pick(versions.size()),\
    \ b=pick(versions.size());\n            auto [l,r]=range(n);\n            if (q%3==0)\
    \ {\n                auto s=std::to_string(pick(4));\n                auto nxt=ref[a];\n\
    \                if (n && q%2==0) {\n                    l=pick(n);\n        \
    \            nxt[l]=s;\n                    versions.push_back(versions[a].set(l,s));\n\
    \                } else {\n                    std::fill(nxt.begin()+l,nxt.begin()+r,s);\n\
    \                    versions.push_back(versions[a].fill(l,r,s));\n          \
    \      }\n                ref.push_back(nxt);\n            } else if (q%3==1)\
    \ {\n                auto nxt=ref[a];\n                std::copy(ref[b].begin()+l,ref[b].begin()+r,nxt.begin()+l);\n\
    \                versions.push_back(versions[a].copy(l,r,versions[b]));\n    \
    \            ref.push_back(nxt);\n            } else {\n                std::vector<int>\
    \ seen(n);\n                U last=l;\n                versions[a].differences(l,r,versions[b],[&](U\
    \ x,U y) {\n                    assert(last<=x && x<y && y<=static_cast<U>(r));\n\
    \                    last=y;\n                    for (auto i=x;i<y;++i) seen[i]=1;\n\
    \                });\n                for (int i=0;i<n;++i) {\n              \
    \      assert(versions[a].get(i)==ref[a][i]);\n                    assert(seen[i]==(l<=i\
    \ && i<r && ref[a][i]!=ref[b][i]));\n                }\n            }\n      \
    \  }\n    }\n    constexpr U m=std::numeric_limits<U>::max();\n    PersistentArray<int>\
    \ a(m,13);\n    auto b=a.set(m-1,9).fill(0,m/2,5);\n    auto c=a.copy(m/2,m,b);\n\
    \    assert(c.get(m-1)==9 && c.get(0)==13 && b.get(m/2-1)==5);\n    U delta=0;\n\
    \    a.differences(0,m,b,[&](U l,U r) { delta+=r-l; });\n    assert(delta==m/2+1);\n\
    \    assert(a.fill(0,m,11).get(m-1)==11);\n    bool bad=false;\n    try { (void)a.set(m,1);\
    \ } catch (const std::out_of_range&) { bad=true; }\n    assert(bad);\n}\nvoid\
    \ xor_ranges() {\n    for (int t=0;t<1600;++t) {\n        int n=pick(16);\n  \
    \      std::vector<U> a(n);\n        for (auto& x:a) x=(t%2?rng()%1024:rng());\n\
    \        StaticRangeXorBasis<U> ds(a,1+pick(20));\n        for (int q=0;q<30;++q)\
    \ {\n            auto [l,r]=range(n);\n            std::set<U> span{0};\n    \
    \        for (int i=l;i<r;++i) {\n                std::vector<U> old(span.begin(),span.end());\n\
    \                for (U x:old) span.insert(x^a[i]);\n            }\n         \
    \   auto b=ds.query(l,r);\n            U seed=rng(),mn=seed,mx=seed;\n       \
    \     for (U x:span) {\n                mn=std::min(mn,x^seed); mx=std::max(mx,x^seed);\n\
    \                assert(b.contains(x));\n            }\n            assert(b.minimum(seed)==mn\
    \ && b.maximum(seed)==mx);\n            assert(span.size()==(1u<<b.rank()));\n\
    \            assert(b.contains(seed)==span.contains(seed));\n        }\n    }\n\
    \    std::vector<U> unit(128);\n    for (int j=0;j<128;++j) unit[j]=U{1}<<(j%64);\n\
    \    StaticRangeXorBasis<U> ds(unit);\n    assert(ds.query(27,91).rank()==64 &&\
    \ ds.query(27,91).maximum()==~U{0});\n    assert(ds.query(64,65).maximum()==1\
    \ && ds.query(65,65).rank()==0);\n    StaticRangeXorBasis<unsigned char> tiny({3,7,1},2);\n\
    \    assert(tiny.query(0,3).rank()==3);\n}\nvoid modulo() {\n    for (int t=0;t<450;++t)\
    \ {\n        int n=pick(220);\n        std::vector<U> a(n);\n        for (auto&\
    \ x:a) x=rng();\n        RangeModuloSum<> ds(a);\n        for (int q=0;q<600;++q)\
    \ {\n            auto [l,r]=range(n);\n            if (q%5<2) {\n            \
    \    U d=q%3==0?1:rng()|1;\n                ds.modulo(l,r,d);\n              \
    \  for (int i=l;i<r;++i) a[i]%=d;\n            } else if (n && q%5==2) {\n   \
    \             int i=pick(n);\n                ds.set(i,a[i]=rng());\n        \
    \    } else assert(ds.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,U{}));\n\
    \        }\n    }\n    std::vector<std::uint8_t> a{255,255,10};\n    RangeModuloSum<std::uint8_t,std::uint16_t>\
    \ ds(a);\n    assert(ds.sum(0,3)==520);\n    ds.modulo(0,1,255);\n    assert(ds.sum(0,3)==265);\n\
    \    bool bad=false;\n    try { ds.modulo(0,1,0); } catch (const std::invalid_argument&)\
    \ { bad=true; }\n    assert(bad && ds.sum(0,3)==265);\n}\nvoid distinct() {\n\
    \    constexpr long long lo=std::numeric_limits<long long>::min(),hi=std::numeric_limits<long\
    \ long>::max();\n    for (int t=0;t<390;++t) {\n        int n=pick(130);\n   \
    \     std::vector<long long> a(n);\n        for (auto& x:a) x=pick(13);\n    \
    \    OfflineDynamicDistinctCount<long long> ds(a);\n        std::vector<long long>\
    \ answers;\n        for (int q=0;q<450;++q) {\n            if (n && q%2==0) {\n\
    \                int i=pick(n);\n                auto x=q%7==0?lo:q%5==0?hi:pick(13);\n\
    \                ds.set(i,a[i]=x);\n            } else {\n                auto\
    \ [l,r]=range(n);\n                assert(ds.query(l,r)==answers.size());\n  \
    \              answers.push_back(std::set<long long>(a.begin()+l,a.begin()+r).size());\n\
    \            }\n        }\n        assert(ds.solve()==answers);\n        if (t%16==0)\
    \ assert(ds.solve()==answers);\n    }\n    std::vector<std::string> a{\"same\"\
    ,\"same\",\"t\",\"same\"};\n    OfflineDynamicDistinctCount<std::string> ds(a);\n\
    \    assert(ds.solve().empty());\n    ds.query(1,3);\n    ds.set(2,\"same\");\
    \ ds.query(1,3);\n    ds.set(1,\"third\"); ds.query(0,4);\n    assert((ds.solve()==std::vector<long\
    \ long>{2,1,2}));\n}\nint main() { arrays(); xor_ranges(); modulo(); distinct();\
    \ }\n"
  dependsOn:
  - daily/data-structure/OfflineDynamicDistinctCount.hpp
  - daily/data-structure/RegisteredFenwick2D.hpp
  - daily/data-structure/PersistentArray.hpp
  - daily/data-structure/RangeModuloSum.hpp
  - daily/data-structure/StaticRangeXorBasis.hpp
  isVerificationFile: false
  path: tests/daily_distinct_modulo_snapshots.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_distinct_modulo_snapshots.cpp
layout: document
redirect_from:
- /library/tests/daily_distinct_modulo_snapshots.cpp
- /library/tests/daily_distinct_modulo_snapshots.cpp.html
title: tests/daily_distinct_modulo_snapshots.cpp
---
