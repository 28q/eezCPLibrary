---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/MoOrder.hpp
    title: "Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF08\u5DE6\u53F3\u306E\u8FFD\
      \u52A0\u30FB\u524A\u9664\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/FirstFitIntervals.hpp
    title: "\u9023\u7D9A\u3057\u305F\u7A7A\u304D\u9818\u57DF\u306E\u6700\u521D\u306E\
      \u5272\u308A\u5F53\u3066"
  - icon: ':warning:'
    path: daily/data-structure/OfflineRangeMinGap.hpp
    title: "\u533A\u9593\u5185\u306E\u4E8C\u8981\u7D20\u306E\u6700\u5C0F\u5DEE\u3068\
      \u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/data-structure/PersistentMeldableHeap.hpp
    title: "\u5206\u5C90\u3068\u4F75\u5408\u304C\u3067\u304D\u308B\u6C38\u7D9A\u512A\
      \u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
  - icon: ':warning:'
    path: daily/data-structure/RetroactiveStack.hpp
    title: "\u904E\u53BB\u306E\u64CD\u4F5C\u3092\u5909\u66F4\u3067\u304D\u308B\u30B9\
      \u30BF\u30C3\u30AF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/FirstFitIntervals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FirstFitIntervals.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <memory>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\n// Initially\
    \ free universe [0,n). Free components are maximal half-open ranges.\nclass FirstFitIntervals\
    \ {\npublic:\n    using Index=std::uint64_t;\nprivate:\n    struct Node;\n   \
    \ using Ptr=std::unique_ptr<Node>;\n    struct Node {\n        Index l,r,priority,longest;\n\
    \        Ptr left,right;\n        Node(Index a,Index b,Index p):l(a),r(b),priority(p),longest(b-a)\
    \ {}\n    };\n    Index n_,seed_;\n    Ptr root_;\n    static Index best(const\
    \ Ptr& p) { return p?p->longest:0; }\n    static void pull(Node& p) { p.longest=std::max({p.r-p.l,best(p.left),best(p.right)});\
    \ }\n    Index random() {\n        auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n  \
    \      x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    static std::pair<Ptr,Ptr> split(Ptr p,Index\
    \ key) {\n        if (!p) return {};\n        if (p->l<key) {\n            auto\
    \ [a,b]=split(std::move(p->right),key);\n            p->right=std::move(a); pull(*p);\n\
    \            return {std::move(p),std::move(b)};\n        }\n        auto [a,b]=split(std::move(p->left),key);\n\
    \        p->left=std::move(b); pull(*p);\n        return {std::move(a),std::move(p)};\n\
    \    }\n    static Ptr join(Ptr a,Ptr b) {\n        if (!a || !b) return a?std::move(a):std::move(b);\n\
    \        if (a->priority>b->priority) {\n            a->right=join(std::move(a->right),std::move(b));\n\
    \            pull(*a);\n            return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b);\n        return b;\n    }\n    static void erase(Ptr& p,Index\
    \ l) {\n        if (p->l==l) { p=join(std::move(p->left),std::move(p->right));\
    \ return; }\n        erase(l<p->l?p->left:p->right,l);\n        pull(*p);\n  \
    \  }\n    void insert(Index l,Index r) {\n        if (l>=r) return;\n        auto\
    \ next=std::make_unique<Node>(l,r,random());\n        auto [a,b]=split(std::move(root_),l);\n\
    \        root_=join(join(std::move(a),std::move(next)),std::move(b));\n    }\n\
    \    const Node* before(Index l) const {\n        const Node* p=root_.get();\n\
    \        const Node* ans=nullptr;\n        while (p) {\n            if (p->l<l)\
    \ { ans=p; p=p->right.get(); }\n            else p=p->left.get();\n        }\n\
    \        return ans;\n    }\n    const Node* at_or_after(Index l) const {\n  \
    \      const Node* p=root_.get();\n        const Node* ans=nullptr;\n        while\
    \ (p) {\n            if (p->l>=l) { ans=p; p=p->left.get(); }\n            else\
    \ p=p->right.get();\n        }\n        return ans;\n    }\n    static const Node*\
    \ fit(const Ptr& p,Index l,Index len) {\n        if (best(p)<len) return nullptr;\n\
    \        if (p->l<l) return fit(p->right,l,len);\n        if (const auto* x=fit(p->left,l,len))\
    \ return x;\n        if (p->r-p->l>=len) return p.get();\n        return fit(p->right,l,len);\n\
    \    }\n    void check(Index l,Index r) const {\n        if (l>r || r>n_) throw\
    \ std::out_of_range(\"FirstFitIntervals range\");\n    }\npublic:\n    explicit\
    \ FirstFitIntervals(Index n,Index seed=0x7618a702635e8af2ULL):n_(n),seed_(seed)\
    \ { insert(0,n); }\n    Index longest_free() const { return best(root_); }\n \
    \   std::optional<Index> first_fit(Index l,Index len) const {\n        check(l,l);\n\
    \        if (!len) throw std::invalid_argument(\"first fit requires positive length\"\
    );\n        const auto* prev=before(l);\n        if (prev && l<prev->r && prev->r-l>=len)\
    \ return l;\n        if (const auto* p=fit(root_,l,len)) return p->l;\n      \
    \  return std::nullopt;\n    }\n    bool reserve(Index l,Index r) {\n        check(l,r);\n\
    \        if (l==r) return true;\n        const auto* p=at_or_after(l);\n     \
    \   if (!p || p->l!=l) p=before(l);\n        if (!p || r>p->r) return false;\n\
    \        auto a=p->l,b=p->r;\n        erase(root_,a);\n        insert(a,l); insert(r,b);\n\
    \        return true;\n    }\n    bool release(Index l,Index r) {\n        check(l,r);\n\
    \        if (l==r) return true;\n        const auto* prev=before(l);\n       \
    \ const auto* next=at_or_after(l);\n        if ((prev && prev->r>l) || (next &&\
    \ next->l<r)) return false;\n        const bool join_left=prev && prev->r==l,join_right=next\
    \ && next->l==r;\n        if (join_left) { l=prev->l; erase(root_,l); }\n    \
    \    if (join_right) { auto a=next->l; r=next->r; erase(root_,a); }\n        insert(l,r);\n\
    \        return true;\n    }\n    std::optional<Index> allocate(Index l,Index\
    \ len) {\n        auto a=first_fit(l,len);\n        if (a) reserve(*a,*a+len);\n\
    \        return a;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/OfflineRangeMinGap.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMinGap.hpp.html\n\
    #line 2 \"daily/algorithm/MoOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html\n\
    #line 4 \"daily/algorithm/MoOrder.hpp\"\n#include <cassert>\n#include <cmath>\n\
    #include <cstddef>\n#include <numeric>\n#include <span>\n#line 10 \"daily/algorithm/MoOrder.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\ninline std::vector<std::size_t>\
    \ mo_order(int n, std::span<const std::pair<int,int>> ranges) {\n    assert(n\
    \ >= 0);\n    std::vector<std::size_t> order(ranges.size());\n    if (order.empty())\
    \ return order;\n    for (auto [l, r] : ranges) {\n        assert(0 <= l && l\
    \ <= r && r <= n);\n        (void)l; (void)r;\n    }\n    std::iota(order.begin(),\
    \ order.end(), std::size_t{0});\n    const int width = std::max(1, int(n / std::sqrt(static_cast<long\
    \ double>(ranges.size()))));\n    std::sort(order.begin(), order.end(), [&](auto\
    \ a, auto b) {\n        const auto [l, r] = ranges[a];\n        const auto [x,\
    \ y] = ranges[b];\n        const int block = l / width;\n        if (block !=\
    \ x / width) return block < x / width;\n        return block % 2 ? r > y : r <\
    \ y;\n    });\n    return order;\n}\n\ntemplate<class State>\nvoid run_mo(int\
    \ n, std::span<const std::pair<int,int>> ranges, State& state) {\n    int l =\
    \ 0, r = 0;\n    for (auto i : mo_order(n, ranges)) {\n        const auto [ql,\
    \ qr] = ranges[i];\n        while (l > ql) state.add_left(--l);\n        while\
    \ (r < qr) state.add_right(r++);\n        while (l < ql) state.remove_left(l++);\n\
    \        while (r > qr) state.remove_right(--r);\n        state.answer(i);\n \
    \   }\n    while (l < r) state.remove_left(l++);\n}\n\n} // namespace eez::daily\n\
    #line 7 \"daily/data-structure/OfflineRangeMinGap.hpp\"\n#include <iterator>\n\
    #line 9 \"daily/data-structure/OfflineRangeMinGap.hpp\"\n#include <set>\n#line\
    \ 12 \"daily/data-structure/OfflineRangeMinGap.hpp\"\n#include <tuple>\n#line\
    \ 15 \"daily/data-structure/OfflineRangeMinGap.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct RangeMinGapAnswer {\n    std::uint64_t gap;\n    int first,second;\n\
    \    bool operator==(const RangeMinGapAnswer&) const=default;\n};\n\n// Minimum\
    \ absolute difference of two distinct positions in each range.\n// Among optimum\
    \ pairs returns the lexicographically first sorted index pair.\ninline std::vector<std::optional<RangeMinGapAnswer>>\
    \ offline_range_min_gap(\n    std::span<const std::int64_t> a,std::span<const\
    \ std::pair<int,int>> ranges) {\n    if (!std::in_range<int>(a.size())) throw\
    \ std::length_error(\"range min gap length\");\n    const int n=static_cast<int>(a.size());\n\
    \    for (const auto& [l,r]:ranges)\n        if (l<0 || l>r || r>n) throw std::out_of_range(\"\
    range min gap interval\");\n    using Entry=std::pair<std::int64_t,int>;\n   \
    \ using Gap=std::tuple<std::uint64_t,int,int>;\n    auto gap=[](Entry a,Entry\
    \ b) -> Gap {\n        return {std::uint64_t(b.first)-std::uint64_t(a.first),\n\
    \                std::min(a.second,b.second),std::max(a.second,b.second)};\n \
    \   };\n    std::set<Entry> entries;\n    std::set<Gap> gaps;\n    auto insert=[&](int\
    \ i) {\n        auto it=entries.emplace(a[i],i).first,succ=std::next(it);\n  \
    \      if (it!=entries.begin()) {\n            auto prev=std::prev(it);\n    \
    \        if (succ!=entries.end()) gaps.erase(gap(*prev,*succ));\n            gaps.insert(gap(*prev,*it));\n\
    \        }\n        if (succ!=entries.end()) gaps.insert(gap(*it,*succ));\n  \
    \  };\n    auto erase=[&](int i) {\n        auto it=entries.find({a[i],i}),succ=std::next(it);\n\
    \        if (it!=entries.begin()) {\n            auto prev=std::prev(it);\n  \
    \          gaps.erase(gap(*prev,*it));\n            if (succ!=entries.end()) gaps.insert(gap(*prev,*succ));\n\
    \        }\n        if (succ!=entries.end()) gaps.erase(gap(*it,*succ));\n   \
    \     entries.erase(it);\n    };\n    int l=0,r=0;\n    std::vector<std::optional<RangeMinGapAnswer>>\
    \ answers(ranges.size());\n    for (auto i:mo_order(n,ranges)) {\n        auto\
    \ [ql,qr]=ranges[i];\n        while (l>ql) insert(--l);\n        while (r<qr)\
    \ insert(r++);\n        while (l<ql) erase(l++);\n        while (r>qr) erase(--r);\n\
    \        if (!gaps.empty()) {\n            auto [d,x,y]=*gaps.begin();\n     \
    \       answers[i]=RangeMinGapAnswer{d,x,y};\n        }\n    }\n    return answers;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/PersistentMeldableHeap.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentMeldableHeap.hpp.html\n\
    #line 4 \"daily/data-structure/PersistentMeldableHeap.hpp\"\n#include <functional>\n\
    #include <limits>\n#line 10 \"daily/data-structure/PersistentMeldableHeap.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T,class Compare=std::less<T>>\nclass\
    \ PersistentMeldableHeap {\n    using ID=std::size_t;\n    struct Node { T value;\
    \ ID left=0,right=0; unsigned rank=1; };\n    struct Arena {\n        Compare\
    \ cmp;\n        std::vector<Node> nodes;\n        explicit Arena(Compare c):cmp(std::move(c))\
    \ {}\n        unsigned rank(ID id) const { return id?get(id).rank:0; }\n     \
    \   const Node& get(ID id) const { return nodes[id-1]; }\n        ID add(Node\
    \ n) { nodes.push_back(std::move(n)); return nodes.size(); }\n        ID join(ID\
    \ a,ID b) {\n            if (!a || !b) return a?a:b;\n            if (cmp(get(b).value,get(a).value))\
    \ std::swap(a,b);\n            auto copy=get(a);\n            copy.right=join(copy.right,b);\n\
    \            if (rank(copy.left)<rank(copy.right)) std::swap(copy.left,copy.right);\n\
    \            copy.rank=rank(copy.right)+1;\n            return add(std::move(copy));\n\
    \        }\n    };\n    std::shared_ptr<Arena> arena_;\n    ID root_=0;\n    std::size_t\
    \ size_=0;\n    PersistentMeldableHeap(std::shared_ptr<Arena> a,ID root,std::size_t\
    \ n)\n        :arena_(std::move(a)),root_(root),size_(n) {}\npublic:\n    explicit\
    \ PersistentMeldableHeap(Compare cmp=Compare{}):arena_(std::make_shared<Arena>(std::move(cmp)))\
    \ {}\n    bool empty() const { return !size_; }\n    std::size_t size() const\
    \ { return size_; }\n    std::size_t allocated_nodes() const { return arena_->nodes.size();\
    \ }\n    PersistentMeldableHeap empty_version() const { return PersistentMeldableHeap(arena_,0,0);\
    \ }\n    T top() const {\n        if (empty()) throw std::out_of_range(\"empty\
    \ heap\");\n        return arena_->get(root_).value;\n    }\n    PersistentMeldableHeap\
    \ push(const T& value) const {\n        if (size_==std::numeric_limits<std::size_t>::max())\
    \ throw std::overflow_error(\"heap size\");\n        auto p=arena_->add(Node{value});\n\
    \        return PersistentMeldableHeap(arena_,arena_->join(root_,p),size_+1);\n\
    \    }\n    PersistentMeldableHeap pop() const {\n        if (empty()) throw std::out_of_range(\"\
    empty heap\");\n        const auto left=arena_->get(root_).left,right=arena_->get(root_).right;\n\
    \        return PersistentMeldableHeap(arena_,arena_->join(left,right),size_-1);\n\
    \    }\n    // Multiset sum, even when two branches share physical nodes.\n  \
    \  PersistentMeldableHeap meld(const PersistentMeldableHeap& other) const {\n\
    \        if (arena_!=other.arena_) throw std::invalid_argument(\"different heap\
    \ arenas\");\n        if (other.size_>std::numeric_limits<std::size_t>::max()-size_)\
    \ throw std::overflow_error(\"heap size\");\n        return PersistentMeldableHeap(arena_,arena_->join(root_,other.root_),size_+other.size_);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/RetroactiveStack.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactiveStack.hpp.html\n\
    #line 8 \"daily/data-structure/RetroactiveStack.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// One push/pop/no-op per slot. A pop on an empty stack does nothing.\n\
    template<class T>\nclass RetroactiveStack {\n    struct Summary { std::size_t\
    \ pops=0,pushes=0; };\n    std::size_t n_,base_=1;\n    std::vector<std::optional<T>>\
    \ value_;\n    std::vector<Summary> tree_;\n    static Summary join(Summary a,Summary\
    \ b) {\n        auto canceled=std::min(a.pushes,b.pops);\n        return {a.pops+(b.pops-canceled),(a.pushes-canceled)+b.pushes};\n\
    \    }\n    void check_slot(std::size_t i) const {\n        if (i>=n_) throw std::out_of_range(\"\
    stack slot\");\n    }\n    void check_prefix(std::size_t t) const {\n        if\
    \ (t>n_) throw std::out_of_range(\"stack prefix\");\n    }\n    void edit(std::size_t\
    \ i,Summary x) {\n        auto p=base_+i;\n        tree_[p]=x;\n        while\
    \ ((p/=2)!=0) tree_[p]=join(tree_[p*2],tree_[p*2+1]);\n    }\n    // Process right\
    \ to left. 'need' is pops from already visited slots\n    // still looking for\
    \ a push; 'k' skips surviving pushes from the top.\n    std::size_t find(std::size_t\
    \ p,std::size_t l,std::size_t r,std::size_t t,\n                     std::size_t&\
    \ need,std::size_t& k) const {\n        if (l>=t) return n_;\n        if (r<=t)\
    \ {\n            const auto [pops,pushes]=tree_[p];\n            const auto live=pushes-std::min(need,pushes);\n\
    \            if (k>=live) {\n                k-=live;\n                need=pops+(need-std::min(need,pushes));\n\
    \                return n_;\n            }\n            if (r-l==1) return l;\n\
    \        }\n        const auto m=l+(r-l)/2;\n        const auto i=find(p*2+1,m,r,t,need,k);\n\
    \        return i!=n_?i:find(p*2,l,m,t,need,k);\n    }\npublic:\n    explicit\
    \ RetroactiveStack(std::size_t slots):n_(slots),value_(slots) {\n        while\
    \ (base_<n_) {\n            if (base_>tree_.max_size()/2) throw std::length_error(\"\
    stack slots\");\n            base_*=2;\n        }\n        if (base_>tree_.max_size()/2)\
    \ throw std::length_error(\"stack slots\");\n        tree_.resize(base_*2);\n\
    \    }\n    void set_push(std::size_t i,const T& x) {\n        check_slot(i);\n\
    \        value_[i]=x;\n        edit(i,{0,1});\n    }\n    void set_pop(std::size_t\
    \ i) {\n        check_slot(i);\n        value_[i].reset();\n        edit(i,{1,0});\n\
    \    }\n    void clear(std::size_t i) {\n        check_slot(i);\n        value_[i].reset();\n\
    \        edit(i,{});\n    }\n    std::size_t size(std::size_t t) const {\n   \
    \     check_prefix(t);\n        Summary left,right;\n        for (auto l=base_,r=base_+t;l<r;l/=2,r/=2)\
    \ {\n            if (l%2) left=join(left,tree_[l++]);\n            if (r%2) right=join(tree_[--r],right);\n\
    \        }\n        return join(left,right).pushes;\n    }\n    std::optional<std::size_t>\
    \ kth_slot(std::size_t t,std::size_t k) const {\n        check_prefix(t);\n  \
    \      std::size_t need=0;\n        auto i=find(1,0,base_,t,need,k);\n       \
    \ if (i==n_) return std::nullopt;\n        return i;\n    }\n    std::optional<T>\
    \ kth(std::size_t t,std::size_t k=0) const {\n        auto i=kth_slot(t,k);\n\
    \        return i?value_[*i]:std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n\
    #line 11 \"tests/daily_allocation_and_retro.cpp\"\n#include <random>\n#line 13\
    \ \"tests/daily_allocation_and_retro.cpp\"\n#include <string>\n#line 16 \"tests/daily_allocation_and_retro.cpp\"\
    \n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing S=std::int64_t;\n\
    std::mt19937_64 engine(703710);\nint randn(int n) { return static_cast<int>(engine()%n);\
    \ }\nvoid allocator() {\n    for(int t=0;t<240;++t) {\n        int n=randn(130);\n\
    \        FirstFitIntervals ds(n,engine());\n        std::vector<int> occupied(n,0);\n\
    \        for(int q=0;q<600;++q) {\n            int l=randn(n+1),r=randn(n+1);\n\
    \            if (l>r) std::swap(l,r);\n            auto mark=[&](int a,int b,int\
    \ x) { std::fill(occupied.begin()+a,occupied.begin()+b,x); };\n            if\
    \ (q%4<2) {\n                int len=1+randn(n+2);\n                std::optional<U>\
    \ want;\n                for(int a=l;a+len<=n;++a)\n                    if(std::find(occupied.begin()+a,occupied.begin()+a+len,1)==occupied.begin()+a+len)\
    \ {\n                        want=a;\n                        break;\n       \
    \             }\n                assert(ds.first_fit(l,len)==want);\n        \
    \        if (q%4==1) {\n                    assert(ds.allocate(l,len)==want);\n\
    \                    if (want) mark(*want,*want+len,1);\n                }\n \
    \           } else {\n                const bool release=q%4==3;\n           \
    \     const bool allowed=std::all_of(occupied.begin()+l,occupied.begin()+r,[&](int\
    \ x){return x==release;});\n                const bool ok=release?ds.release(l,r):ds.reserve(l,r);\n\
    \                assert(ok==allowed);\n                if(ok) mark(l,r,!release);\n\
    \            }\n            U longest=0,current=0;\n            for (int x:occupied)\
    \ {\n                current=x?0:current+1;\n                longest=std::max(longest,current);\n\
    \            }\n            assert(ds.longest_free()==longest);\n        }\n \
    \   }\n    constexpr auto m=std::numeric_limits<U>::max();\n    FirstFitIntervals\
    \ big(m);\n    assert(big.allocate(m-5,5)==m-5 && big.longest_free()==m-5);\n\
    \    assert(big.allocate(0,m-5)==0 && big.longest_free()==0);\n    assert(big.release(m-8,m)\
    \ && big.release(0,m-8) && big.longest_free()==m);\n    assert(big.allocate(0,m)==0\
    \ && !big.allocate(0,1));\n}\nvoid retro() {\n    for (int t=0;t<250;++t) {\n\
    \        int n=randn(170);\n        RetroactiveStack<int> ds(n);\n        std::vector<int>\
    \ op(n,0);\n        for (int q=0;q<820;++q) {\n            if (n && q%5<3) {\n\
    \                int i=randn(n);\n                if (q%5==0) { op[i]=0; ds.clear(i);\
    \ }\n                if (q%5==1) { op[i]=-1; ds.set_pop(i); }\n              \
    \  if (q%5==2) { op[i]=randn(100)+1; ds.set_push(i,op[i]); }\n            } else\
    \ {\n                int p=randn(n+1);\n                std::vector<int> st;\n\
    \                for(int i=0;i<p;++i)\n                    if(op[i]>0) st.push_back(i);\n\
    \                    else if(op[i]<0 && !st.empty()) st.pop_back();\n        \
    \        assert(ds.size(p)==st.size());\n                for (int k=0;k<=static_cast<int>(st.size());++k)\
    \ {\n                    auto slot=ds.kth_slot(p,k);\n                    auto\
    \ value=ds.kth(p,k);\n                    if (k==static_cast<int>(st.size()))\
    \ assert(!slot && !value);\n                    else {\n                     \
    \   int want=st[st.size()-1-k];\n                        assert(slot==static_cast<std::size_t>(want)\
    \ && value==op[want]);\n                    }\n                }\n           \
    \ }\n        }\n    }\n    RetroactiveStack<std::string> words(4);\n    words.set_pop(1);\
    \ words.set_push(2,\"tail\");\n    assert(words.kth(3)==\"tail\");\n    words.set_push(0,\"\
    head\");\n    assert(words.kth(3)==\"tail\" && !words.kth(2));\n    words.clear(1);\n\
    \    assert(words.kth(4,1)==\"head\");\n}\nvoid gaps() {\n    constexpr auto min=std::numeric_limits<S>::min(),max=std::numeric_limits<S>::max();\n\
    \    for(int t=0;t<370;++t) {\n        int n=randn(150);\n        std::vector<S>\
    \ a(n);\n        for(auto& x:a) {\n            auto k=randn(6);\n            x=k==0?min:k==1?max:k==2?static_cast<S>(engine()):randn(20)-10;\n\
    \        }\n        std::vector<std::pair<int,int>> query;\n        std::vector<std::optional<RangeMinGapAnswer>>\
    \ ref;\n        for(int q=0;q<300;++q) {\n            int l=randn(n+1),r=randn(n+1);\n\
    \            if (l>r) std::swap(l,r);\n            query.emplace_back(l,r);\n\
    \            std::optional<RangeMinGapAnswer> best;\n            for(int i=l;i<r;++i)\
    \ for(int j=i+1;j<r;++j) {\n                U d=U(std::max(a[i],a[j]))-U(std::min(a[i],a[j]));\n\
    \                if(!best || std::tie(d,i,j)<std::tie(best->gap,best->first,best->second))\n\
    \                    best=RangeMinGapAnswer{d,i,j};\n            }\n         \
    \   ref.push_back(best);\n        }\n        assert(offline_range_min_gap(a,query)==ref);\n\
    \    }\n    std::vector<S> a{min,max};\n    const std::vector<std::pair<int,int>>\
    \ all{{0,2}};\n    assert(offline_range_min_gap(a,all).front()->gap==std::numeric_limits<U>::max());\n\
    }\nvoid heap() {\n    using H=PersistentMeldableHeap<int,std::greater<int>>;\n\
    \    for (int t=0;t<160;++t) {\n        H root;\n        std::vector<H> versions{root};\n\
    \        std::vector<std::multiset<int,std::greater<int>>> ref(1);\n        for(int\
    \ q=0;q<600;++q) {\n            int a=randn(versions.size()),b=randn(versions.size());\n\
    \            auto want=ref[a];\n            H next=root;\n            if (q%5==0)\
    \ {\n                next=versions[a].empty_version();\n                want.clear();\n\
    \            } else if (q%5==1 && !want.empty()) {\n                next=versions[a].pop();\n\
    \                want.erase(want.begin());\n            } else if (q%5==2 && want.size()+ref[b].size()<1500)\
    \ {\n                next=versions[a].meld(versions[b]);\n                want.insert(ref[b].begin(),ref[b].end());\n\
    \            } else {\n                int x=randn(21)-10;\n                next=versions[a].push(x);\n\
    \                want.insert(x);\n            }\n            assert(next.size()==want.size()\
    \ && next.empty()==want.empty());\n            if (!next.empty()) assert(next.top()==*want.begin());\n\
    \            if (!ref[a].empty()) assert(versions[a].top()==*ref[a].begin());\n\
    \            if (q%32==0) {\n                auto x=next;\n                for(int\
    \ value:want) { assert(x.top()==value); x=x.pop(); }\n                assert(x.empty());\n\
    \            }\n            versions.push_back(next);\n            ref.push_back(std::move(want));\n\
    \        }\n    }\n    PersistentMeldableHeap<int> a;\n    auto b=a.push(9);\n\
    \    for (int i=0;i<std::numeric_limits<std::size_t>::digits-1;++i) b=b.meld(b);\n\
    \    assert(b.top()==9 && b.size()==(std::size_t{1}<<(std::numeric_limits<std::size_t>::digits-1)));\n\
    \    bool bad=false;\n    try { (void)b.meld(b); } catch (const std::overflow_error&)\
    \ { bad=true; }\n    assert(bad);\n    bad=false;\n    try { (void)a.meld(PersistentMeldableHeap<int>());\
    \ } catch (const std::invalid_argument&) { bad=true; }\n    assert(bad);\n}\n\
    int main() { allocator(); retro(); gaps(); heap(); }\n"
  code: "#include \"../daily/data-structure/FirstFitIntervals.hpp\"\n#include \"../daily/data-structure/OfflineRangeMinGap.hpp\"\
    \n#include \"../daily/data-structure/PersistentMeldableHeap.hpp\"\n#include \"\
    ../daily/data-structure/RetroactiveStack.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstdint>\n#include <functional>\n#include <limits>\n#include\
    \ <optional>\n#include <random>\n#include <set>\n#include <string>\n#include <tuple>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing\
    \ S=std::int64_t;\nstd::mt19937_64 engine(703710);\nint randn(int n) { return\
    \ static_cast<int>(engine()%n); }\nvoid allocator() {\n    for(int t=0;t<240;++t)\
    \ {\n        int n=randn(130);\n        FirstFitIntervals ds(n,engine());\n  \
    \      std::vector<int> occupied(n,0);\n        for(int q=0;q<600;++q) {\n   \
    \         int l=randn(n+1),r=randn(n+1);\n            if (l>r) std::swap(l,r);\n\
    \            auto mark=[&](int a,int b,int x) { std::fill(occupied.begin()+a,occupied.begin()+b,x);\
    \ };\n            if (q%4<2) {\n                int len=1+randn(n+2);\n      \
    \          std::optional<U> want;\n                for(int a=l;a+len<=n;++a)\n\
    \                    if(std::find(occupied.begin()+a,occupied.begin()+a+len,1)==occupied.begin()+a+len)\
    \ {\n                        want=a;\n                        break;\n       \
    \             }\n                assert(ds.first_fit(l,len)==want);\n        \
    \        if (q%4==1) {\n                    assert(ds.allocate(l,len)==want);\n\
    \                    if (want) mark(*want,*want+len,1);\n                }\n \
    \           } else {\n                const bool release=q%4==3;\n           \
    \     const bool allowed=std::all_of(occupied.begin()+l,occupied.begin()+r,[&](int\
    \ x){return x==release;});\n                const bool ok=release?ds.release(l,r):ds.reserve(l,r);\n\
    \                assert(ok==allowed);\n                if(ok) mark(l,r,!release);\n\
    \            }\n            U longest=0,current=0;\n            for (int x:occupied)\
    \ {\n                current=x?0:current+1;\n                longest=std::max(longest,current);\n\
    \            }\n            assert(ds.longest_free()==longest);\n        }\n \
    \   }\n    constexpr auto m=std::numeric_limits<U>::max();\n    FirstFitIntervals\
    \ big(m);\n    assert(big.allocate(m-5,5)==m-5 && big.longest_free()==m-5);\n\
    \    assert(big.allocate(0,m-5)==0 && big.longest_free()==0);\n    assert(big.release(m-8,m)\
    \ && big.release(0,m-8) && big.longest_free()==m);\n    assert(big.allocate(0,m)==0\
    \ && !big.allocate(0,1));\n}\nvoid retro() {\n    for (int t=0;t<250;++t) {\n\
    \        int n=randn(170);\n        RetroactiveStack<int> ds(n);\n        std::vector<int>\
    \ op(n,0);\n        for (int q=0;q<820;++q) {\n            if (n && q%5<3) {\n\
    \                int i=randn(n);\n                if (q%5==0) { op[i]=0; ds.clear(i);\
    \ }\n                if (q%5==1) { op[i]=-1; ds.set_pop(i); }\n              \
    \  if (q%5==2) { op[i]=randn(100)+1; ds.set_push(i,op[i]); }\n            } else\
    \ {\n                int p=randn(n+1);\n                std::vector<int> st;\n\
    \                for(int i=0;i<p;++i)\n                    if(op[i]>0) st.push_back(i);\n\
    \                    else if(op[i]<0 && !st.empty()) st.pop_back();\n        \
    \        assert(ds.size(p)==st.size());\n                for (int k=0;k<=static_cast<int>(st.size());++k)\
    \ {\n                    auto slot=ds.kth_slot(p,k);\n                    auto\
    \ value=ds.kth(p,k);\n                    if (k==static_cast<int>(st.size()))\
    \ assert(!slot && !value);\n                    else {\n                     \
    \   int want=st[st.size()-1-k];\n                        assert(slot==static_cast<std::size_t>(want)\
    \ && value==op[want]);\n                    }\n                }\n           \
    \ }\n        }\n    }\n    RetroactiveStack<std::string> words(4);\n    words.set_pop(1);\
    \ words.set_push(2,\"tail\");\n    assert(words.kth(3)==\"tail\");\n    words.set_push(0,\"\
    head\");\n    assert(words.kth(3)==\"tail\" && !words.kth(2));\n    words.clear(1);\n\
    \    assert(words.kth(4,1)==\"head\");\n}\nvoid gaps() {\n    constexpr auto min=std::numeric_limits<S>::min(),max=std::numeric_limits<S>::max();\n\
    \    for(int t=0;t<370;++t) {\n        int n=randn(150);\n        std::vector<S>\
    \ a(n);\n        for(auto& x:a) {\n            auto k=randn(6);\n            x=k==0?min:k==1?max:k==2?static_cast<S>(engine()):randn(20)-10;\n\
    \        }\n        std::vector<std::pair<int,int>> query;\n        std::vector<std::optional<RangeMinGapAnswer>>\
    \ ref;\n        for(int q=0;q<300;++q) {\n            int l=randn(n+1),r=randn(n+1);\n\
    \            if (l>r) std::swap(l,r);\n            query.emplace_back(l,r);\n\
    \            std::optional<RangeMinGapAnswer> best;\n            for(int i=l;i<r;++i)\
    \ for(int j=i+1;j<r;++j) {\n                U d=U(std::max(a[i],a[j]))-U(std::min(a[i],a[j]));\n\
    \                if(!best || std::tie(d,i,j)<std::tie(best->gap,best->first,best->second))\n\
    \                    best=RangeMinGapAnswer{d,i,j};\n            }\n         \
    \   ref.push_back(best);\n        }\n        assert(offline_range_min_gap(a,query)==ref);\n\
    \    }\n    std::vector<S> a{min,max};\n    const std::vector<std::pair<int,int>>\
    \ all{{0,2}};\n    assert(offline_range_min_gap(a,all).front()->gap==std::numeric_limits<U>::max());\n\
    }\nvoid heap() {\n    using H=PersistentMeldableHeap<int,std::greater<int>>;\n\
    \    for (int t=0;t<160;++t) {\n        H root;\n        std::vector<H> versions{root};\n\
    \        std::vector<std::multiset<int,std::greater<int>>> ref(1);\n        for(int\
    \ q=0;q<600;++q) {\n            int a=randn(versions.size()),b=randn(versions.size());\n\
    \            auto want=ref[a];\n            H next=root;\n            if (q%5==0)\
    \ {\n                next=versions[a].empty_version();\n                want.clear();\n\
    \            } else if (q%5==1 && !want.empty()) {\n                next=versions[a].pop();\n\
    \                want.erase(want.begin());\n            } else if (q%5==2 && want.size()+ref[b].size()<1500)\
    \ {\n                next=versions[a].meld(versions[b]);\n                want.insert(ref[b].begin(),ref[b].end());\n\
    \            } else {\n                int x=randn(21)-10;\n                next=versions[a].push(x);\n\
    \                want.insert(x);\n            }\n            assert(next.size()==want.size()\
    \ && next.empty()==want.empty());\n            if (!next.empty()) assert(next.top()==*want.begin());\n\
    \            if (!ref[a].empty()) assert(versions[a].top()==*ref[a].begin());\n\
    \            if (q%32==0) {\n                auto x=next;\n                for(int\
    \ value:want) { assert(x.top()==value); x=x.pop(); }\n                assert(x.empty());\n\
    \            }\n            versions.push_back(next);\n            ref.push_back(std::move(want));\n\
    \        }\n    }\n    PersistentMeldableHeap<int> a;\n    auto b=a.push(9);\n\
    \    for (int i=0;i<std::numeric_limits<std::size_t>::digits-1;++i) b=b.meld(b);\n\
    \    assert(b.top()==9 && b.size()==(std::size_t{1}<<(std::numeric_limits<std::size_t>::digits-1)));\n\
    \    bool bad=false;\n    try { (void)b.meld(b); } catch (const std::overflow_error&)\
    \ { bad=true; }\n    assert(bad);\n    bad=false;\n    try { (void)a.meld(PersistentMeldableHeap<int>());\
    \ } catch (const std::invalid_argument&) { bad=true; }\n    assert(bad);\n}\n\
    int main() { allocator(); retro(); gaps(); heap(); }\n"
  dependsOn:
  - daily/data-structure/FirstFitIntervals.hpp
  - daily/data-structure/OfflineRangeMinGap.hpp
  - daily/algorithm/MoOrder.hpp
  - daily/data-structure/PersistentMeldableHeap.hpp
  - daily/data-structure/RetroactiveStack.hpp
  isVerificationFile: false
  path: tests/daily_allocation_and_retro.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_allocation_and_retro.cpp
layout: document
redirect_from:
- /library/tests/daily_allocation_and_retro.cpp
- /library/tests/daily_allocation_and_retro.cpp.html
title: tests/daily_allocation_and_retro.cpp
---
