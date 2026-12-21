---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicRangeHeavyHitters.hpp
    title: "\u70B9\u7F6E\u63DB\u4ED8\u304D\u533A\u9593\u306E\u91CD\u307F\u4ED8\u304D\
      \u983B\u51FA\u5024"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicRangeHeavyHitters.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicRangeHeavyHitters.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/data-structure/DynamicRangeHeavyHitters.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#line 9 \"daily/data-structure/DynamicRangeHeavyHitters.hpp\"\
    \n#include <stdexcept>\n#line 12 \"daily/data-structure/DynamicRangeHeavyHitters.hpp\"\
    \n\nnamespace eez::daily {\n\nclass DynamicRangeHeavyHitters {\npublic:\n    using\
    \ Key = std::int64_t;\n    using Mass = std::uint64_t;\n    struct Item {\n  \
    \      Key key;\n        Mass weight = 1;\n        friend bool operator==(const\
    \ Item&,const Item&) = default;\n    };\n    using Registration = std::pair<std::size_t,Key>;\n\
    \nprivate:\n    using Pos = RegisteredFenwick2D<Mass>;\n    using Id = Pos::Coord;\n\
    \    using Entry = std::pair<Id,Mass>;\n    struct Summary {\n        Mass total\
    \ = 0;\n        std::vector<Entry> votes;  // sorted by compressed key\n    };\n\
    \    std::vector<Item> items_;\n    std::vector<Key> keys_;\n    std::size_t limit_,\
    \ base_;\n    Pos positions_;\n    std::vector<Summary> tree_;\n\n    static std::size_t\
    \ capacity(std::size_t d) {\n        if (d < 2) throw std::invalid_argument(\"\
    heavy hitter denominator\");\n        return d-1;\n    }\n    static std::size_t\
    \ tree_base(std::size_t n) {\n        constexpr auto id_max = std::numeric_limits<Id>::max();\n\
    \        if (n > id_max) throw std::length_error(\"heavy hitter positions\");\n\
    \        std::size_t base = 1;\n        const auto max_base = std::vector<Summary>().max_size()/2;\n\
    \        while (base < n) {\n            if (base > max_base/2) throw std::length_error(\"\
    heavy hitter tree\");\n            base *= 2;\n        }\n        return base;\n\
    \    }\n    static std::vector<Key> make_keys(std::span<const Item> a,\n     \
    \                                 std::span<const Registration> allowed) {\n \
    \       std::vector<Key> keys;\n        for (const auto& x : a) keys.push_back(x.key);\n\
    \        for (auto [i,k] : allowed) {\n            if (i >= a.size()) throw std::out_of_range(\"\
    heavy hitter registered position\");\n            keys.push_back(k);\n       \
    \ }\n        std::sort(keys.begin(),keys.end());\n        keys.erase(std::unique(keys.begin(),keys.end()),keys.end());\n\
    \        if (keys.size() > std::numeric_limits<Id>::max()) throw std::length_error(\"\
    heavy hitter keys\");\n        return keys;\n    }\n    Id code(Key key) const\
    \ {\n        return Id(std::lower_bound(keys_.begin(),keys_.end(),key)-keys_.begin());\n\
    \    }\n    std::vector<Pos::Point> support(std::span<const Registration> allowed)\
    \ const {\n        std::vector<Pos::Point> p;\n        for (std::size_t i = 0;\
    \ i < items_.size(); ++i) p.emplace_back(Id(i),code(items_[i].key));\n       \
    \ for (auto [i,k] : allowed) p.emplace_back(Id(i),code(k));\n        return p;\n\
    \    }\n    void bounds(std::size_t l,std::size_t r) const {\n        if (l >\
    \ r || r > size()) throw std::out_of_range(\"heavy hitter range\");\n    }\n \
    \   Mass frequency_id(std::size_t l,std::size_t r,Id key) const {\n        return\
    \ positions_.rectangle(Id(l),Id(r),key,key+1);\n    }\n    static Summary single(Id\
    \ key,Mass weight) {\n        if (!weight) return {};\n        return {weight,{{key,weight}}};\n\
    \    }\n    Summary combine(const Summary& a,const Summary& b) const {\n     \
    \   Summary s{a.total+b.total,{}};\n        s.votes.reserve(a.votes.size()+b.votes.size());\n\
    \        auto i = a.votes.begin(), j = b.votes.begin();\n        while (i != a.votes.end()\
    \ || j != b.votes.end()) {\n            if (j == b.votes.end() || (i != a.votes.end()\
    \ && i->first < j->first)) {\n                s.votes.push_back(*i++);\n     \
    \       } else if (i == a.votes.end() || j->first < i->first) {\n            \
    \    s.votes.push_back(*j++);\n            } else {\n                s.votes.emplace_back(i->first,i->second+j->second);\n\
    \                ++i; ++j;\n            }\n        }\n        if (s.votes.size()\
    \ > limit_) {\n            std::vector<Mass> sorted;\n            sorted.reserve(s.votes.size());\n\
    \            for (auto x : s.votes) sorted.push_back(x.second);\n            std::sort(sorted.begin(),sorted.end());\n\
    \            const auto cut = sorted[sorted.size()-limit_-1];\n            for\
    \ (auto& [k,w] : s.votes) w -= std::min(w,cut);\n            std::erase_if(s.votes,[](Entry\
    \ x) { return x.second == 0; });\n        }\n        return s;\n    }\n\npublic:\n\
    \    explicit DynamicRangeHeavyHitters(std::vector<Item> a,std::size_t max_denominator\
    \ = 2,\n                                      std::span<const Registration> allowed\
    \ = {})\n        : items_(std::move(a)), keys_(make_keys(items_,allowed)), limit_(capacity(max_denominator)),\n\
    \          base_(tree_base(items_.size())), positions_(support(allowed)), tree_(2*base_)\
    \ {\n        Mass total = 0;\n        for (std::size_t i = 0; i < items_.size();\
    \ ++i) {\n            const auto [key,w] = items_[i];\n            if (w > std::numeric_limits<Mass>::max()-total)\n\
    \                throw std::overflow_error(\"heavy hitter total mass\");\n   \
    \         total += w;\n            const auto k = code(key);\n            tree_[base_+i]\
    \ = single(k,w);\n            (void)positions_.add(Id(i),k,w);\n        }\n  \
    \      for (auto i = base_; i > 1;) { --i; tree_[i] = combine(tree_[2*i],tree_[2*i+1]);\
    \ }\n    }\n    std::size_t size() const { return items_.size(); }\n    Item get(std::size_t\
    \ i) const { return items_.at(i); }\n    Mass total(std::size_t l,std::size_t\
    \ r) const {\n        bounds(l,r);\n        return positions_.rectangle(Id(l),Id(r),0,Id(keys_.size()));\n\
    \    }\n    Mass frequency(std::size_t l,std::size_t r,Key key) const {\n    \
    \    bounds(l,r);\n        const auto k = code(key);\n        return k == Id(keys_.size())\
    \ || keys_[k] != key ? 0 : frequency_id(l,r,k);\n    }\n    bool set(std::size_t\
    \ i,Item item) {\n        const auto old = items_.at(i);\n        if (old == item)\
    \ return true;\n        if (item.weight > std::numeric_limits<Mass>::max()-(tree_[1].total-old.weight))\
    \ return false;\n        const auto k = code(item.key), j = code(old.key);\n \
    \       if (k == Id(keys_.size()) || keys_[k] != item.key) return false;\n   \
    \     if (!positions_.add(Id(i),k,0)) return false;\n\n        // Build the replacement\
    \ path before changing either index.\n        std::vector<std::pair<std::size_t,Summary>>\
    \ edits;\n        edits.emplace_back(base_+i,single(k,item.weight));\n       \
    \ for (auto p = (base_+i); p > 1; p /= 2) {\n            auto s = p%2 == 0 ? combine(edits.back().second,tree_[p+1])\n\
    \                               : combine(tree_[p-1],edits.back().second);\n \
    \           edits.emplace_back(p/2,std::move(s));\n        }\n        (void)positions_.add(Id(i),j,Mass{0}-old.weight);\n\
    \        (void)positions_.add(Id(i),k,item.weight);\n        for (auto& [p,s]\
    \ : edits) tree_[p] = std::move(s);\n        items_[i] = item;\n        return\
    \ true;\n    }\n    // Return keys with weight strictly greater than total(l,r)\
    \ / denominator.\n    std::vector<Item> frequent(std::size_t l,std::size_t r,std::size_t\
    \ denominator = 2) const {\n        bounds(l,r);\n        if (denominator < 2\
    \ || denominator-1 > limit_)\n            throw std::invalid_argument(\"heavy\
    \ hitter query denominator\");\n        const auto a = l,b = r;\n        Summary\
    \ s;\n        for (l += base_,r += base_; l < r; l /= 2,r /= 2) {\n          \
    \  if (l%2) s = combine(s,tree_[l++]);\n            if (r%2) s = combine(s,tree_[--r]);\n\
    \        }\n        std::vector<Item> ans;\n        const auto floor = s.total/denominator;\n\
    \        for (auto [key,_] : s.votes) {\n            const auto actual = frequency_id(a,b,key);\n\
    \            if (actual > floor) ans.push_back({keys_[key],actual});\n       \
    \ }\n        return ans;\n    }\n};\n\n}  // namespace eez::daily\n#line 2 \"\
    tests/daily_dynamic_range_heavy_hitters.cpp\"\n\n#line 4 \"tests/daily_dynamic_range_heavy_hitters.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_dynamic_range_heavy_hitters.cpp\"\n\
    #include <map>\n#include <random>\n#line 9 \"tests/daily_dynamic_range_heavy_hitters.cpp\"\
    \n\nusing H = eez::daily::DynamicRangeHeavyHitters;\nusing M = H::Mass;\nusing\
    \ K = H::Key;\nusing Item = H::Item;\nstatic constexpr auto low = std::numeric_limits<K>::min(),\
    \ high = std::numeric_limits<K>::max();\nstatic constexpr auto max_m = std::numeric_limits<M>::max();\n\
    \nstatic void check(const H& h,const std::vector<Item>& a,std::size_t l,std::size_t\
    \ r,std::size_t d) {\n    std::map<K,M> f;\n    M total = 0;\n    for (auto i\
    \ = l; i < r; ++i) { f[a[i].key] += a[i].weight; total += a[i].weight; }\n   \
    \ std::vector<Item> want;\n    for (auto [k,m] : f) {\n        assert(h.frequency(l,r,k)\
    \ == m);\n        if (m > total/d) want.push_back({k,m});\n    }\n    assert(h.frequency(l,r,8174)\
    \ == 0 && h.total(l,r) == total);\n    assert(h.frequent(l,r,d) == want);\n}\n\
    int main() {\n    const H empty({});\n    assert(empty.frequent(0,0).empty() &&\
    \ empty.total(0,0) == 0);\n\n    const std::vector<H::Registration> allow{{0,3},{1,3},{2,3}};\n\
    \    H extreme({{low,max_m-10},{high,5},{high,5}},5,allow);\n    assert(extreme.total(0,3)\
    \ == max_m);\n    const std::vector<Item> original{{low,max_m-10},{high,5},{high,5}};\n\
    \    check(extreme,original,0,3,5);\n    assert(!extreme.set(1,{3,6}) && !extreme.set(1,{7,0})\
    \ && extreme.get(1) == original[1]);\n    assert(extreme.set(0,{low,0}) && extreme.set(1,{3,max_m-5}));\n\
    \    check(extreme,{{low,0},{3,max_m-5},{high,5}},0,3,5);\n    bool bad = false;\n\
    \    try { (void)H({{0,max_m},{1,1}}); } catch (const std::overflow_error&) {\
    \ bad = true; }\n    assert(bad);\n    bad = false;\n    try { (void)extreme.frequent(0,3,6);\
    \ } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n \
    \   bad = false;\n    try { (void)extreme.total(0,4); } catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n\n    std::vector<H::Registration> all;\n\
    \    for (std::size_t i = 0; i < 5; ++i) for (K k : {low,K{0},high}) all.emplace_back(i,k);\n\
    \    for (int code = 0; code < 1024; ++code) {\n        int x = code;\n      \
    \  std::vector<Item> a(5);\n        for (auto& v : a) {\n            v = x%4 ==\
    \ 0 ? Item{low,0} : x%4 == 1 ? Item{low,1} :\n                x%4 == 2 ? Item{0,1}\
    \ : Item{high,2};\n            x /= 4;\n        }\n        H h(a,4,all);\n   \
    \     for (std::size_t l = 0; l <= a.size(); ++l)\n            for (auto r = l;\
    \ r <= a.size(); ++r)\n                for (std::size_t d = 2; d <= 4; ++d) check(h,a,l,r,d);\n\
    \    }\n\n    std::mt19937_64 rng(49128);\n    const K keys[] = {low,low+1,-17,-2,0,0,1,2,8,16,high-1,high};\n\
    \    for (int t = 0; t < 420; ++t) {\n        const auto n = 1+rng()%105, dmax\
    \ = 2+rng()%14;\n        std::vector<Item> a(n);\n        for (auto& v : a) v\
    \ = {keys[rng()%12],rng()%111};\n        std::vector<H::Registration> registered;\n\
    \        for (int i = 0; i < 190; ++i) registered.emplace_back(rng()%n,keys[rng()%12]);\n\
    \        H h(a,dmax,registered);\n        assert(!h.set(0,{8174,2}));\n      \
    \  for (auto [p,k] : registered) {\n            const Item x{k,rng()%114};\n \
    \           assert(h.set(p,x));\n            a[p] = x;\n            for (int j\
    \ = 0; j < 3; ++j) {\n                auto l = rng()%(n+1),r = rng()%(n+1);\n\
    \                if (r < l) std::swap(l,r);\n                check(h,a,l,r,2+rng()%(dmax-1));\n\
    \            }\n        }\n    }\n\n    const H sample({{1},{1},{2},{2},{1},{1}});\n\
    \    const auto major = [&](std::size_t l,std::size_t r,M threshold) {\n     \
    \   const auto v = sample.frequent(l,r);\n        return !v.empty() && v[0].weight\
    \ >= threshold ? v[0].key : -1;\n    };\n    assert(major(0,6,4) == 1 && major(0,4,3)\
    \ == -1 && major(2,4,2) == 2);\n\n    const std::size_t n = 100001;\n    std::vector<Item>\
    \ a(n);\n    for (std::size_t i = 0; i < n; ++i) a[i] = {i%2 ? 2 : 1,M(1+(i%3==0))};\n\
    \    H h(a,5);\n    assert(h.frequent(0,n,5).size() == 2);\n    for (std::size_t\
    \ i = 0; i < n; i += 1000) assert(h.set(i,{1,50000}));\n    assert(h.frequent(1,n-1,5).size()\
    \ == 1 && h.frequent(1,n-1,5)[0].key == 1);\n}\n"
  code: "#include \"../daily/data-structure/DynamicRangeHeavyHitters.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <limits>\n#include <map>\n#include\
    \ <random>\n#include <vector>\n\nusing H = eez::daily::DynamicRangeHeavyHitters;\n\
    using M = H::Mass;\nusing K = H::Key;\nusing Item = H::Item;\nstatic constexpr\
    \ auto low = std::numeric_limits<K>::min(), high = std::numeric_limits<K>::max();\n\
    static constexpr auto max_m = std::numeric_limits<M>::max();\n\nstatic void check(const\
    \ H& h,const std::vector<Item>& a,std::size_t l,std::size_t r,std::size_t d) {\n\
    \    std::map<K,M> f;\n    M total = 0;\n    for (auto i = l; i < r; ++i) { f[a[i].key]\
    \ += a[i].weight; total += a[i].weight; }\n    std::vector<Item> want;\n    for\
    \ (auto [k,m] : f) {\n        assert(h.frequency(l,r,k) == m);\n        if (m\
    \ > total/d) want.push_back({k,m});\n    }\n    assert(h.frequency(l,r,8174) ==\
    \ 0 && h.total(l,r) == total);\n    assert(h.frequent(l,r,d) == want);\n}\nint\
    \ main() {\n    const H empty({});\n    assert(empty.frequent(0,0).empty() &&\
    \ empty.total(0,0) == 0);\n\n    const std::vector<H::Registration> allow{{0,3},{1,3},{2,3}};\n\
    \    H extreme({{low,max_m-10},{high,5},{high,5}},5,allow);\n    assert(extreme.total(0,3)\
    \ == max_m);\n    const std::vector<Item> original{{low,max_m-10},{high,5},{high,5}};\n\
    \    check(extreme,original,0,3,5);\n    assert(!extreme.set(1,{3,6}) && !extreme.set(1,{7,0})\
    \ && extreme.get(1) == original[1]);\n    assert(extreme.set(0,{low,0}) && extreme.set(1,{3,max_m-5}));\n\
    \    check(extreme,{{low,0},{3,max_m-5},{high,5}},0,3,5);\n    bool bad = false;\n\
    \    try { (void)H({{0,max_m},{1,1}}); } catch (const std::overflow_error&) {\
    \ bad = true; }\n    assert(bad);\n    bad = false;\n    try { (void)extreme.frequent(0,3,6);\
    \ } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n \
    \   bad = false;\n    try { (void)extreme.total(0,4); } catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n\n    std::vector<H::Registration> all;\n\
    \    for (std::size_t i = 0; i < 5; ++i) for (K k : {low,K{0},high}) all.emplace_back(i,k);\n\
    \    for (int code = 0; code < 1024; ++code) {\n        int x = code;\n      \
    \  std::vector<Item> a(5);\n        for (auto& v : a) {\n            v = x%4 ==\
    \ 0 ? Item{low,0} : x%4 == 1 ? Item{low,1} :\n                x%4 == 2 ? Item{0,1}\
    \ : Item{high,2};\n            x /= 4;\n        }\n        H h(a,4,all);\n   \
    \     for (std::size_t l = 0; l <= a.size(); ++l)\n            for (auto r = l;\
    \ r <= a.size(); ++r)\n                for (std::size_t d = 2; d <= 4; ++d) check(h,a,l,r,d);\n\
    \    }\n\n    std::mt19937_64 rng(49128);\n    const K keys[] = {low,low+1,-17,-2,0,0,1,2,8,16,high-1,high};\n\
    \    for (int t = 0; t < 420; ++t) {\n        const auto n = 1+rng()%105, dmax\
    \ = 2+rng()%14;\n        std::vector<Item> a(n);\n        for (auto& v : a) v\
    \ = {keys[rng()%12],rng()%111};\n        std::vector<H::Registration> registered;\n\
    \        for (int i = 0; i < 190; ++i) registered.emplace_back(rng()%n,keys[rng()%12]);\n\
    \        H h(a,dmax,registered);\n        assert(!h.set(0,{8174,2}));\n      \
    \  for (auto [p,k] : registered) {\n            const Item x{k,rng()%114};\n \
    \           assert(h.set(p,x));\n            a[p] = x;\n            for (int j\
    \ = 0; j < 3; ++j) {\n                auto l = rng()%(n+1),r = rng()%(n+1);\n\
    \                if (r < l) std::swap(l,r);\n                check(h,a,l,r,2+rng()%(dmax-1));\n\
    \            }\n        }\n    }\n\n    const H sample({{1},{1},{2},{2},{1},{1}});\n\
    \    const auto major = [&](std::size_t l,std::size_t r,M threshold) {\n     \
    \   const auto v = sample.frequent(l,r);\n        return !v.empty() && v[0].weight\
    \ >= threshold ? v[0].key : -1;\n    };\n    assert(major(0,6,4) == 1 && major(0,4,3)\
    \ == -1 && major(2,4,2) == 2);\n\n    const std::size_t n = 100001;\n    std::vector<Item>\
    \ a(n);\n    for (std::size_t i = 0; i < n; ++i) a[i] = {i%2 ? 2 : 1,M(1+(i%3==0))};\n\
    \    H h(a,5);\n    assert(h.frequent(0,n,5).size() == 2);\n    for (std::size_t\
    \ i = 0; i < n; i += 1000) assert(h.set(i,{1,50000}));\n    assert(h.frequent(1,n-1,5).size()\
    \ == 1 && h.frequent(1,n-1,5)[0].key == 1);\n}\n"
  dependsOn:
  - daily/data-structure/DynamicRangeHeavyHitters.hpp
  - daily/data-structure/RegisteredFenwick2D.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_range_heavy_hitters.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_range_heavy_hitters.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_range_heavy_hitters.cpp
- /library/tests/daily_dynamic_range_heavy_hitters.cpp.html
title: tests/daily_dynamic_range_heavy_hitters.cpp
---
