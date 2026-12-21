---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/PersistentRangeValueOrder.hpp
    title: "\u6C38\u7D9A\u914D\u5217\u306E\u533A\u9593\u9806\u4F4D\u30FB\u5024\u57DF\
      \u5185\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/PersistentRangeValueOrder.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeValueOrder.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PersistentRangeValueOrder {\n    using I = std::uint32_t;\n\
    public:\n    using Key = std::int64_t;\n    class Version {\n        friend PersistentRangeValueOrder;\n\
    \        const PersistentRangeValueOrder* owner_ = nullptr;\n        I root_ =\
    \ 0;\n        Version(const PersistentRangeValueOrder* owner,I root) : owner_(owner),root_(root)\
    \ {}\n    public:\n        Version() = default;\n        friend bool operator==(const\
    \ Version&,const Version&) = default;\n    };\n    struct Hit {\n        Key value;\n\
    \        std::size_t first;\n        friend bool operator==(const Hit&,const Hit&)\
    \ = default;\n    };\n\nprivate:\n    struct Pos { I left=0,right=0,count=0; };\n\
    \    struct Value { I left=0,right=0,positions=0; };\n    struct Record { I key,position;\
    \ };\n    std::size_t n_;\n    std::vector<Key> keys_;\n    std::vector<Pos> pos_{Pos{},Pos{}};\
    \ // 0 = empty, 1 = whole segment is occupied\n    std::vector<Value> val_{Value{}};\n\
    \    I initial_=0;\n\n    template<class Node>\n    static I save(std::vector<Node>&\
    \ arena,Node node) {\n        if (arena.size() >= std::numeric_limits<I>::max())\n\
    \            throw std::length_error(\"persistent order arena\");\n        const\
    \ auto i = I(arena.size());\n        arena.push_back(node);\n        return i;\n\
    \    }\n    I pcount(I v,std::size_t l,std::size_t r) const {\n        return\
    \ v == 1 ? I(r-l) : pos_[v].count;\n    }\n    I combine_pos(I x,I y,std::size_t\
    \ l,std::size_t m,std::size_t r) {\n        if (x == y && x < 2) return x;\n \
    \       return save(pos_,{x,y,I(pcount(x,l,m)+pcount(y,m,r))});\n    }\n    I\
    \ build_pos(std::span<const Record> a,std::size_t l,std::size_t r) {\n       \
    \ if (a.empty()) return 0;\n        if (a.size() == r-l) return 1;\n        const\
    \ auto m = l+(r-l)/2;\n        const auto it = std::partition_point(a.begin(),a.end(),[&](Record\
    \ x) { return x.position < m; });\n        const auto s = std::size_t(it-a.begin());\n\
    \        const auto x = build_pos(a.first(s),l,m),y = build_pos(a.subspan(s),m,r);\n\
    \        return combine_pos(x,y,l,m,r);\n    }\n    I build(std::span<Record>\
    \ a,std::span<Record> scratch,std::size_t l,std::size_t r) {\n        if (a.empty())\
    \ return 0;\n        const auto p = build_pos(a,0,n_);\n        if (r-l == 1)\
    \ return save(val_,{0,0,p});\n        const auto m = l+(r-l)/2;\n        std::size_t\
    \ s = 0;\n        for (auto x : a) s += x.key < m;\n        std::size_t i = 0,j\
    \ = s;\n        for (auto x : a) scratch[x.key < m ? i++ : j++] = x;\n       \
    \ std::copy(scratch.begin(),scratch.end(),a.begin());\n        const auto x =\
    \ build(a.first(s),scratch.first(s),l,m);\n        const auto y = build(a.subspan(s),scratch.subspan(s),m,r);\n\
    \        return save(val_,{x,y,p});\n    }\n    I set_pos(I v,std::size_t l,std::size_t\
    \ r,std::size_t i,bool on) {\n        if (v < 2 && (v == 1) == on) return v;\n\
    \        if (r-l == 1) return on ? 1 : 0;\n        auto x = v < 2 ? v : pos_[v].left;\n\
    \        auto y = v < 2 ? v : pos_[v].right;\n        const auto m = l+(r-l)/2;\n\
    \        if (i < m) x = set_pos(x,l,m,i,on);\n        else y = set_pos(y,m,r,i,on);\n\
    \        return combine_pos(x,y,l,m,r);\n    }\n    I write(I v,std::size_t l,std::size_t\
    \ r,I k,std::size_t i,bool on) {\n        auto node = val_[v];\n        node.positions\
    \ = set_pos(node.positions,0,n_,i,on);\n        if (!node.positions) return 0;\n\
    \        if (r-l != 1) {\n            const auto m = l+(r-l)/2;\n            if\
    \ (k < m) node.left = write(node.left,l,m,k,i,on);\n            else node.right\
    \ = write(node.right,m,r,k,i,on);\n        }\n        return save(val_,node);\n\
    \    }\n    I replace(I v,std::size_t l,std::size_t r,I before,I after,std::size_t\
    \ i) {\n        auto node = val_[v];\n        const auto m = l+(r-l)/2;\n    \
    \    if (before < m && after < m) node.left = replace(node.left,l,m,before,after,i);\n\
    \        else if (before >= m && after >= m) node.right = replace(node.right,m,r,before,after,i);\n\
    \        else if (before < m) {\n            node.left = write(node.left,l,m,before,i,false);\n\
    \            node.right = write(node.right,m,r,after,i,true);\n        } else\
    \ {\n            node.left = write(node.left,l,m,after,i,true);\n            node.right\
    \ = write(node.right,m,r,before,i,false);\n        }\n        // The position\
    \ still belongs to this common ancestor, so its position root is unchanged.\n\
    \        return save(val_,node);\n    }\n    std::size_t query_pos(I v,std::size_t\
    \ l,std::size_t r,std::size_t x,std::size_t y) const {\n        if (!v || y <=\
    \ l || r <= x) return 0;\n        if (v == 1) return std::min(r,y)-std::max(l,x);\n\
    \        if (x <= l && r <= y) return pos_[v].count;\n        const auto m = l+(r-l)/2;\n\
    \        return query_pos(pos_[v].left,l,m,x,y)+query_pos(pos_[v].right,m,r,x,y);\n\
    \    }\n    std::size_t first_pos(I v,std::size_t l,std::size_t r,std::size_t\
    \ x,std::size_t y) const {\n        if (!v || y <= l || r <= x) return n_;\n \
    \       if (v == 1) return std::max(l,x);\n        const auto m = l+(r-l)/2;\n\
    \        const auto a = first_pos(pos_[v].left,l,m,x,y);\n        return a ==\
    \ n_ ? first_pos(pos_[v].right,m,r,x,y) : a;\n    }\n    std::size_t below(I p,std::size_t\
    \ x,std::size_t y,std::size_t bound) const {\n        if (bound == keys_.size())\
    \ return y-x;\n        std::size_t ans = 0,l = 0,r = keys_.size();\n        while\
    \ (p && bound > l) {\n            if (bound >= r) return ans+query_pos(val_[p].positions,0,n_,x,y);\n\
    \            const auto m = l+(r-l)/2;\n            if (bound <= m) { p = val_[p].left;\
    \ r = m; }\n            else {\n                ans += query_pos(val_[val_[p].left].positions,0,n_,x,y);\n\
    \                p = val_[p].right;\n                l = m;\n            }\n \
    \       }\n        return ans;\n    }\n    std::pair<I,I> select(I p,std::size_t\
    \ x,std::size_t y,std::size_t k) const {\n        std::size_t l = 0,r = keys_.size();\n\
    \        while (r-l > 1) {\n            const auto m = l+(r-l)/2;\n          \
    \  const auto left = val_[p].left;\n            const auto n = query_pos(val_[left].positions,0,n_,x,y);\n\
    \            if (k < n) { p = left; r = m; }\n            else { k -= n; p = val_[p].right;\
    \ l = m; }\n        }\n        return {I(l),val_[p].positions};\n    }\n    void\
    \ check(Version v,std::size_t x,std::size_t y) const {\n        if (v.owner_ !=\
    \ this) throw std::invalid_argument(\"foreign persistent order version\");\n \
    \       if (x > y || y > n_) throw std::out_of_range(\"persistent order range\"\
    );\n    }\n    std::size_t id(Key x) const {\n        return std::size_t(std::lower_bound(keys_.begin(),keys_.end(),x)-keys_.begin());\n\
    \    }\n\npublic:\n    explicit PersistentRangeValueOrder(std::span<const Key>\
    \ a,std::span<const Key> allowed = {})\n        : n_(a.size()) {\n        if (n_\
    \ > std::numeric_limits<I>::max()) throw std::length_error(\"persistent order\
    \ array\");\n        keys_.assign(a.begin(),a.end());\n        keys_.insert(keys_.end(),allowed.begin(),allowed.end());\n\
    \        std::sort(keys_.begin(),keys_.end());\n        keys_.erase(std::unique(keys_.begin(),keys_.end()),keys_.end());\n\
    \        if (keys_.size() > std::numeric_limits<I>::max()) throw std::length_error(\"\
    persistent order keys\");\n        std::vector<Record> data;\n        data.reserve(n_);\n\
    \        for (std::size_t i = 0; i < n_; ++i) data.push_back({I(id(a[i])),I(i)});\n\
    \        std::vector<Record> scratch(n_);\n        initial_ = build(data,scratch,0,keys_.size());\n\
    \    }\n    PersistentRangeValueOrder(const PersistentRangeValueOrder&) = delete;\n\
    \    PersistentRangeValueOrder& operator=(const PersistentRangeValueOrder&) =\
    \ delete;\n\n    std::size_t size() const { return n_; }\n    std::size_t nodes()\
    \ const { return pos_.size()+val_.size()-3; }\n    Version initial() const { return\
    \ Version(this,initial_); }\n    Key get(Version v,std::size_t i) const {\n  \
    \      if (i >= n_) throw std::out_of_range(\"persistent order position\");\n\
    \        check(v,i,i+1);\n        return keys_[select(v.root_,i,i+1,0).first];\n\
    \    }\n    Version set(Version v,std::size_t i,Key x) {\n        if (i >= n_)\
    \ throw std::out_of_range(\"persistent order position\");\n        check(v,i,i+1);\n\
    \        const auto k = id(x);\n        if (k == keys_.size() || keys_[k] != x)\
    \ throw std::invalid_argument(\"unregistered persistent order key\");\n      \
    \  const auto old = select(v.root_,i,i+1,0).first;\n        return old == k ?\
    \ v : Version(this,replace(v.root_,0,keys_.size(),old,I(k),i));\n    }\n    std::size_t\
    \ count_less(Version v,std::size_t l,std::size_t r,Key x) const {\n        check(v,l,r);\n\
    \        return l == r ? 0 : below(v.root_,l,r,id(x));\n    }\n    std::size_t\
    \ count_band(Version v,std::size_t l,std::size_t r,Key lo,Key hi) const {\n  \
    \      check(v,l,r);\n        if (l == r || lo > hi) return 0;\n        const\
    \ auto y = std::size_t(std::upper_bound(keys_.begin(),keys_.end(),hi)-keys_.begin());\n\
    \        return below(v.root_,l,r,y)-below(v.root_,l,r,id(lo));\n    }\n    //\
    \ The witness is the earliest occurrence of the selected value in [l,r).\n   \
    \ std::optional<Hit> kth(Version v,std::size_t l,std::size_t r,std::size_t k)\
    \ const {\n        check(v,l,r);\n        if (k >= r-l) return std::nullopt;\n\
    \        const auto [id,p] = select(v.root_,l,r,k);\n        return Hit{keys_[id],first_pos(p,0,n_,l,r)};\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"tests/daily_persistent_range_value_order.cpp\"\
    \n\n#line 4 \"tests/daily_persistent_range_value_order.cpp\"\n#include <cassert>\n\
    #line 7 \"tests/daily_persistent_range_value_order.cpp\"\n#include <random>\n\
    #line 9 \"tests/daily_persistent_range_value_order.cpp\"\n#include <utility>\n\
    #line 11 \"tests/daily_persistent_range_value_order.cpp\"\n\nusing Index = eez::daily::PersistentRangeValueOrder;\n\
    using Key = Index::Key;\nusing V = Index::Version;\nconstexpr auto low = std::numeric_limits<Key>::min(),\
    \ high = std::numeric_limits<Key>::max();\nstruct State { V version; std::vector<Key>\
    \ flat; };\n\nstatic void check(const Index& d,const State& state,std::size_t\
    \ l,std::size_t r,Key x,Key y,bool ranks) {\n    const auto& a = state.flat;\n\
    \    std::vector<Key> s(a.begin()+l,a.begin()+r);\n    std::sort(s.begin(),s.end());\n\
    \    const auto v = state.version;\n    assert(d.count_less(v,l,r,x) == std::size_t(std::lower_bound(s.begin(),s.end(),x)-s.begin()));\n\
    \    const auto band = x > y ? 0 : (std::upper_bound(s.begin(),s.end(),y)-std::lower_bound(s.begin(),s.end(),x));\n\
    \    assert(d.count_band(v,l,r,x,y) == std::size_t(band));\n    for (std::size_t\
    \ k = 0; k < s.size(); ++k) if (ranks || k == s.size()/2) {\n        const auto\
    \ pos = std::size_t(std::find(a.begin()+l,a.begin()+r,s[k])-a.begin());\n    \
    \    assert((d.kth(v,l,r,k) == Index::Hit{s[k],pos}));\n    }\n    assert(!d.kth(v,l,r,s.size()));\n\
    }\nint main() {\n    const std::vector<Key> allowed{low,-1,0,1,high};\n    Index\
    \ empty({},allowed);\n    check(empty,{empty.initial(),{}},0,0,low,high,true);\n\
    \    bool bad = false;\n    const Index foreign({});\n    try { (void)empty.kth(foreign.initial(),0,0,0);\
    \ }\n    catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \n    for (int code = 0; code < 729; ++code) {\n        std::vector<Key> a(6);\n\
    \        auto x=code;\n        for (auto& v : a) { v = x%3==0 ? low : x%3==1 ?\
    \ 0 : high; x/=3; }\n        Index d(a,allowed);\n        const auto orig = d.initial();\n\
    \        for (std::size_t p = 0; p < a.size(); ++p) for (auto key : allowed) {\n\
    \            const auto used = d.nodes();\n            State next{d.set(orig,p,key),a};\n\
    \            next.flat[p] = key;\n            if (key == a[p]) assert(next.version\
    \ == orig && d.nodes() == used);\n            for (std::size_t l = 0; l <= a.size();\
    \ ++l) for (auto r = l; r <= a.size(); ++r) {\n                check(d,next,l,r,low,0,true);\n\
    \                check(d,{orig,a},l,r,0,high,false);\n            }\n        }\n\
    \    }\n\n    std::mt19937_64 rng(109814);\n    for (int t = 0; t < 350; ++t)\
    \ {\n        const auto n = 1+rng()%100;\n        std::vector<Key> keys{low,high};\n\
    \        for (int i = 0; i < 50; ++i) keys.push_back(Key(rng()%169)-60);\n   \
    \     std::vector<Key> a(n);\n        for (auto& v : a) v = keys[rng()%keys.size()];\n\
    \        Index d(a,keys);\n        std::vector<State> states{{d.initial(),a}};\n\
    \        for (int j = 0; j < 150; ++j) {\n            auto next = states[rng()%states.size()];\n\
    \            const auto pos = rng()%n;\n            const auto k = keys[rng()%keys.size()];\n\
    \            next.version = d.set(next.version,pos,k);\n            next.flat[pos]\
    \ = k;\n            auto l = rng()%(n+1),r = rng()%(n+1);\n            if (l >\
    \ r) std::swap(l,r);\n            auto x = keys[rng()%keys.size()],y = keys[rng()%keys.size()];\n\
    \            check(d,next,l,r,x,y,j%13==0);\n            check(d,states[rng()%states.size()],l,r,x,y,false);\n\
    \            assert(d.get(next.version,pos) == k);\n            states.push_back(std::move(next));\n\
    \        }\n    }\n\n    const std::vector<Key> sample{1,4,0,1,3};\n    const\
    \ Index s(sample);\n    assert(s.kth(s.initial(),0,5,2)->value==1);\n    assert(s.kth(s.initial(),1,3,1)->value==4);\n\
    \    assert(s.kth(s.initial(),3,4,0)->value==1);\n    Index two(sample);\n   \
    \ bad = false;\n    try { (void)two.set(two.initial(),0,7); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n    constexpr std::size_t n=32000;\n    std::vector<Key>\
    \ active(n);\n    for (std::size_t i=0;i<n;++i) active[i]=n-i;\n    Index big(active,allowed);\n\
    \    auto old = big.initial(), modified = old;\n    for (std::size_t i=0;i<1100;++i)\
    \ modified=big.set(modified,i,low);\n    assert(big.count_band(old,0,n,low,low)==0\
    \ && big.count_band(modified,0,n,low,low)==1100);\n    assert((big.kth(modified,700,1400,300)==Index::Hit{low,700}));\n\
    \    assert((big.kth(old,0,n,300)==Index::Hit{301,n-301}));\n}\n"
  code: "#include \"../daily/data-structure/PersistentRangeValueOrder.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <limits>\n#include <optional>\n#include\
    \ <random>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nusing\
    \ Index = eez::daily::PersistentRangeValueOrder;\nusing Key = Index::Key;\nusing\
    \ V = Index::Version;\nconstexpr auto low = std::numeric_limits<Key>::min(), high\
    \ = std::numeric_limits<Key>::max();\nstruct State { V version; std::vector<Key>\
    \ flat; };\n\nstatic void check(const Index& d,const State& state,std::size_t\
    \ l,std::size_t r,Key x,Key y,bool ranks) {\n    const auto& a = state.flat;\n\
    \    std::vector<Key> s(a.begin()+l,a.begin()+r);\n    std::sort(s.begin(),s.end());\n\
    \    const auto v = state.version;\n    assert(d.count_less(v,l,r,x) == std::size_t(std::lower_bound(s.begin(),s.end(),x)-s.begin()));\n\
    \    const auto band = x > y ? 0 : (std::upper_bound(s.begin(),s.end(),y)-std::lower_bound(s.begin(),s.end(),x));\n\
    \    assert(d.count_band(v,l,r,x,y) == std::size_t(band));\n    for (std::size_t\
    \ k = 0; k < s.size(); ++k) if (ranks || k == s.size()/2) {\n        const auto\
    \ pos = std::size_t(std::find(a.begin()+l,a.begin()+r,s[k])-a.begin());\n    \
    \    assert((d.kth(v,l,r,k) == Index::Hit{s[k],pos}));\n    }\n    assert(!d.kth(v,l,r,s.size()));\n\
    }\nint main() {\n    const std::vector<Key> allowed{low,-1,0,1,high};\n    Index\
    \ empty({},allowed);\n    check(empty,{empty.initial(),{}},0,0,low,high,true);\n\
    \    bool bad = false;\n    const Index foreign({});\n    try { (void)empty.kth(foreign.initial(),0,0,0);\
    \ }\n    catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n\
    \n    for (int code = 0; code < 729; ++code) {\n        std::vector<Key> a(6);\n\
    \        auto x=code;\n        for (auto& v : a) { v = x%3==0 ? low : x%3==1 ?\
    \ 0 : high; x/=3; }\n        Index d(a,allowed);\n        const auto orig = d.initial();\n\
    \        for (std::size_t p = 0; p < a.size(); ++p) for (auto key : allowed) {\n\
    \            const auto used = d.nodes();\n            State next{d.set(orig,p,key),a};\n\
    \            next.flat[p] = key;\n            if (key == a[p]) assert(next.version\
    \ == orig && d.nodes() == used);\n            for (std::size_t l = 0; l <= a.size();\
    \ ++l) for (auto r = l; r <= a.size(); ++r) {\n                check(d,next,l,r,low,0,true);\n\
    \                check(d,{orig,a},l,r,0,high,false);\n            }\n        }\n\
    \    }\n\n    std::mt19937_64 rng(109814);\n    for (int t = 0; t < 350; ++t)\
    \ {\n        const auto n = 1+rng()%100;\n        std::vector<Key> keys{low,high};\n\
    \        for (int i = 0; i < 50; ++i) keys.push_back(Key(rng()%169)-60);\n   \
    \     std::vector<Key> a(n);\n        for (auto& v : a) v = keys[rng()%keys.size()];\n\
    \        Index d(a,keys);\n        std::vector<State> states{{d.initial(),a}};\n\
    \        for (int j = 0; j < 150; ++j) {\n            auto next = states[rng()%states.size()];\n\
    \            const auto pos = rng()%n;\n            const auto k = keys[rng()%keys.size()];\n\
    \            next.version = d.set(next.version,pos,k);\n            next.flat[pos]\
    \ = k;\n            auto l = rng()%(n+1),r = rng()%(n+1);\n            if (l >\
    \ r) std::swap(l,r);\n            auto x = keys[rng()%keys.size()],y = keys[rng()%keys.size()];\n\
    \            check(d,next,l,r,x,y,j%13==0);\n            check(d,states[rng()%states.size()],l,r,x,y,false);\n\
    \            assert(d.get(next.version,pos) == k);\n            states.push_back(std::move(next));\n\
    \        }\n    }\n\n    const std::vector<Key> sample{1,4,0,1,3};\n    const\
    \ Index s(sample);\n    assert(s.kth(s.initial(),0,5,2)->value==1);\n    assert(s.kth(s.initial(),1,3,1)->value==4);\n\
    \    assert(s.kth(s.initial(),3,4,0)->value==1);\n    Index two(sample);\n   \
    \ bad = false;\n    try { (void)two.set(two.initial(),0,7); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n    constexpr std::size_t n=32000;\n    std::vector<Key>\
    \ active(n);\n    for (std::size_t i=0;i<n;++i) active[i]=n-i;\n    Index big(active,allowed);\n\
    \    auto old = big.initial(), modified = old;\n    for (std::size_t i=0;i<1100;++i)\
    \ modified=big.set(modified,i,low);\n    assert(big.count_band(old,0,n,low,low)==0\
    \ && big.count_band(modified,0,n,low,low)==1100);\n    assert((big.kth(modified,700,1400,300)==Index::Hit{low,700}));\n\
    \    assert((big.kth(old,0,n,300)==Index::Hit{301,n-301}));\n}\n"
  dependsOn:
  - daily/data-structure/PersistentRangeValueOrder.hpp
  isVerificationFile: false
  path: tests/daily_persistent_range_value_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_persistent_range_value_order.cpp
layout: document
redirect_from:
- /library/tests/daily_persistent_range_value_order.cpp
- /library/tests/daily_persistent_range_value_order.cpp.html
title: tests/daily_persistent_range_value_order.cpp
---
