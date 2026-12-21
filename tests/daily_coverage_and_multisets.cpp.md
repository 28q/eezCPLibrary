---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/BinaryXorMultiset.hpp
    title: "\u52D5\u7684 XOR \u6700\u5C0F\u30FB\u6700\u5927\uFF08\u591A\u91CD\u96C6\
      \u5408\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/IntervalCoverage.hpp
    title: "\u52D5\u7684\u533A\u9593\u88AB\u8986\uFF08\u9577\u3055\u30FB\u6700\u5927\
      \u91CD\u306A\u308A\u30FB\u70B9\u88AB\u8986\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/RankedMultiset.hpp
    title: "\u9806\u4F4D\u7167\u4F1A\u3064\u304D\u591A\u91CD\u96C6\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/BinaryXorMultiset.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/BinaryXorMultiset.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<unsigned\
    \ Width = 64>\nclass BinaryXorMultiset {\n    static_assert(1 <= Width && Width\
    \ <= 64);\n    using Key = std::uint64_t;\n    using Count = std::uint64_t;\n\
    \    struct Node { std::size_t child[2]{}; Count count=0; };\n    std::vector<Node>\
    \ nodes_{2}; // zero is missing, one is the root\n    std::size_t free_ = 0;\n\
    \    static constexpr Key max_key = std::numeric_limits<Key>::max() >> (64-Width);\n\
    \n    static unsigned bit(Key x,int i) { return (x>>i)&1; }\n    static void check(Key\
    \ x) {\n        if (x>max_key) throw std::out_of_range(\"key exceeds binary trie\
    \ width\");\n    }\n\n    std::size_t allocate() {\n        if (free_) {\n   \
    \         auto i=free_;\n            free_=nodes_[i].child[0];\n            nodes_[i]=Node{};\n\
    \            return i;\n        }\n        nodes_.emplace_back();\n        return\
    \ nodes_.size()-1;\n    }\n\n    bool remove(std::size_t i,Key x,int b) { // known\
    \ to exist\n        if (b>=0) {\n            auto k=bit(x,b);\n            if\
    \ (remove(nodes_[i].child[k],x,b-1)) nodes_[i].child[k]=0;\n        }\n      \
    \  if (--nodes_[i].count || i==1) return false;\n        nodes_[i].child[0]=free_;\n\
    \        free_=i;\n        return true;\n    }\n\n    std::optional<Key> best(Key\
    \ x,bool maximize) const {\n        check(x);\n        if (!size()) return std::nullopt;\n\
    \        Key answer=0;\n        std::size_t i=1;\n        for (int b=Width-1;b>=0;--b)\
    \ {\n            auto k=bit(x,b)^unsigned(maximize);\n            if (!nodes_[nodes_[i].child[k]].count)\
    \ k^=1;\n            answer|=Key(k)<<b;\n            i=nodes_[i].child[k];\n \
    \       }\n        return answer;\n    }\n\npublic:\n    Count size() const {\
    \ return nodes_[1].count; }\n    std::size_t storage_nodes() const { return nodes_.size()-1;\
    \ }\n    Count count(Key x) const {\n        check(x);\n        std::size_t i=1;\n\
    \        for (int b=Width-1;b>=0 && i;--b) i=nodes_[i].child[bit(x,b)];\n    \
    \    return nodes_[i].count;\n    }\n\n    void insert(Key x) {\n        check(x);\n\
    \        if (size()==std::numeric_limits<Count>::max()) throw std::overflow_error(\"\
    too many trie keys\");\n        // Build the path before adjusting counts. Ordinary\
    \ growth remains amortized.\n        std::size_t path[Width+1]{1};\n        std::size_t\
    \ i=1;\n        for (int b=Width-1;b>=0;--b) {\n            auto k=bit(x,b);\n\
    \            if (!nodes_[i].child[k]) nodes_[i].child[k]=allocate();\n       \
    \     i=nodes_[i].child[k];\n            path[Width-b]=i;\n        }\n       \
    \ for (auto v:path) ++nodes_[v].count;\n    }\n\n    bool erase_one(Key x) {\n\
    \        if (!count(x)) return false;\n        remove(1,x,Width-1);\n        return\
    \ true;\n    }\n\n    std::optional<Key> min_xor_key(Key x) const { return best(x,false);\
    \ }\n    std::optional<Key> max_xor_key(Key x) const { return best(x,true); }\n\
    };\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/IntervalCoverage.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalCoverage.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#line 8 \"daily/data-structure/IntervalCoverage.hpp\"\
    \n#include <map>\n#line 10 \"daily/data-structure/IntervalCoverage.hpp\"\n#include\
    \ <type_traits>\n#include <utility>\n#line 13 \"daily/data-structure/IntervalCoverage.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<std::integral Int>\nrequires (!std::is_same_v<Int,\
    \ bool> && std::is_same_v<Int, std::remove_cv_t<Int>> && sizeof(Int) <= sizeof(std::uint64_t))\n\
    class IntervalCoverage {\n    using Count = std::uint64_t;\n    struct Node {\
    \ Count cover = 0, peak = 0, length = 0; };\n    std::vector<Int> xs_;\n    std::vector<Node>\
    \ tree_;\n    std::map<std::pair<std::size_t,std::size_t>,Count> intervals_;\n\
    \    Count size_ = 0;\n\n    std::size_t segments() const { return xs_.empty()\
    \ ? 0 : xs_.size()-1; }\n    std::size_t id(Int x) const {\n        auto it =\
    \ std::lower_bound(xs_.begin(),xs_.end(),x);\n        if (it == xs_.end() || *it\
    \ != x) throw std::out_of_range(\"unregistered interval endpoint\");\n       \
    \ return it-xs_.begin();\n    }\n\n    void update(std::size_t i,std::size_t l,std::size_t\
    \ r,std::size_t ql,std::size_t qr,bool add) {\n        auto& here = tree_[i];\n\
    \        if (ql <= l && r <= qr) {\n            if (add) ++here.cover; else --here.cover;\n\
    \        } else {\n            auto m = l+(r-l)/2;\n            if (ql < m) update(2*i,l,m,ql,qr,add);\n\
    \            if (m < qr) update(2*i+1,m,r,ql,qr,add);\n        }\n        here.peak\
    \ = here.cover;\n        if (r-l > 1) here.peak += std::max(tree_[2*i].peak,tree_[2*i+1].peak);\n\
    \        here.length = here.cover ? Count(xs_[r])-Count(xs_[l]) : 0;\n       \
    \ if (!here.cover && r-l > 1) here.length = tree_[2*i].length+tree_[2*i+1].length;\n\
    \    }\n\npublic:\n    explicit IntervalCoverage(std::vector<Int> endpoints) :\
    \ xs_(std::move(endpoints)) {\n        std::sort(xs_.begin(),xs_.end());\n   \
    \     xs_.erase(std::unique(xs_.begin(),xs_.end()),xs_.end());\n        if (segments()\
    \ > tree_.max_size()/4) throw std::length_error(\"too many intervals\");\n   \
    \     tree_.resize(segments() ? 4*segments() : 2);\n    }\n\n    Count size()\
    \ const { return size_; }\n    Count union_length() const { return tree_[1].length;\
    \ }\n    Count max_overlap() const { return tree_[1].peak; }\n\n    void insert(Int\
    \ l,Int r) {\n        if (r < l) throw std::invalid_argument(\"reversed interval\"\
    );\n        if (l == r) return;\n        if (size_ == std::numeric_limits<Count>::max())\
    \ throw std::overflow_error(\"too many intervals\");\n        auto a=id(l), b=id(r);\n\
    \        ++intervals_[{a,b}]; ++size_;\n        update(1,0,segments(),a,b,true);\n\
    \    }\n\n    bool erase_one(Int l,Int r) {\n        if (r < l) throw std::invalid_argument(\"\
    reversed interval\");\n        if (l == r) return false;\n        auto a=id(l),\
    \ b=id(r);\n        auto it=intervals_.find({a,b});\n        if (it==intervals_.end())\
    \ return false;\n        if (--it->second==0) intervals_.erase(it);\n        --size_;\n\
    \        update(1,0,segments(),a,b,false);\n        return true;\n    }\n\n  \
    \  Count coverage(Int x) const {\n        if (xs_.empty() || x<xs_.front() ||\
    \ x>=xs_.back()) return 0;\n        const auto p=std::size_t(std::upper_bound(xs_.begin(),xs_.end(),x)-xs_.begin()-1);\n\
    \        std::size_t i=1,l=0,r=segments();\n        Count count=0;\n        for\
    \ (;;) {\n            count+=tree_[i].cover;\n            if (r-l==1) return count;\n\
    \            const auto m=l+(r-l)/2;\n            if (p<m) { i*=2; r=m; }\n  \
    \          else { i=2*i+1; l=m; }\n        }\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/data-structure/RankedMultiset.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RankedMultiset.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 12 \"daily/data-structure/RankedMultiset.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nclass RankedMultiset {\n    using Count = std::uint64_t;\n\
    \    static std::vector<T> keys(std::vector<T> a) {\n        std::sort(a.begin(),a.end());\n\
    \        a.erase(std::unique(a.begin(),a.end(),[](const T& x,const T& y){return\
    \ !(x<y)&&!(y<x);}),a.end());\n        return a;\n    }\n\n    std::vector<T>\
    \ values_;\n    FenwickTree<Count> freq_;\n    Count size_ = 0;\n\n    std::size_t\
    \ id(const T& x) const {\n        return std::lower_bound(values_.begin(),values_.end(),x)-values_.begin();\n\
    \    }\n    bool equal_at(const T& x,std::size_t i) const {\n        return i<values_.size()\
    \ && !(x<values_[i]);\n    }\n\npublic:\n    explicit RankedMultiset(std::vector<T>\
    \ universe) : values_(keys(std::move(universe))),freq_(values_.size()) {}\n  \
    \  Count size() const { return size_; }\n    Count order_of_key(const T& x) const\
    \ { return freq_.prefix_sum(id(x)); }\n\n    Count count(const T& x) const {\n\
    \        auto i=id(x);\n        return equal_at(x,i) ? freq_.get(i) : 0;\n   \
    \ }\n\n    void insert(const T& x) {\n        auto i=id(x);\n        if (!equal_at(x,i))\
    \ throw std::out_of_range(\"unregistered multiset key\");\n        if (size_==std::numeric_limits<Count>::max())\
    \ throw std::overflow_error(\"too many multiset keys\");\n        freq_.add(i,1);\n\
    \        ++size_;\n    }\n\n    bool erase_one(const T& x) {\n        auto i=id(x);\n\
    \        if (!equal_at(x,i)) return false;\n        auto c=freq_.get(i);\n   \
    \     if (!c) return false;\n        freq_.set(i,c-1);\n        --size_;\n   \
    \     return true;\n    }\n\n    std::optional<T> kth(Count k) const {\n     \
    \   if (k>=size_) return std::nullopt;\n        return values_[freq_.lower_bound(k+1)];\n\
    \    }\n\n    std::optional<T> predecessor(const T& x) const {\n        auto k=order_of_key(x);\n\
    \        return k ? kth(k-1) : std::nullopt;\n    }\n\n    std::optional<T> successor(const\
    \ T& x) const { return kth(order_of_key(x)); }\n};\n\n} // namespace eez::daily\n\
    #line 5 \"tests/daily_coverage_and_multisets.cpp\"\n#include <cassert>\n#include\
    \ <climits>\n#line 9 \"tests/daily_coverage_and_multisets.cpp\"\n#include <iterator>\n\
    #line 13 \"tests/daily_coverage_and_multisets.cpp\"\n#include <random>\n#include\
    \ <set>\n#line 16 \"tests/daily_coverage_and_multisets.cpp\"\n#include <string>\n\
    #line 19 \"tests/daily_coverage_and_multisets.cpp\"\n\nusing namespace eez::daily;\n\
    \nstatic void check_coverage(std::mt19937_64& gen) {\n    for(int z=0;z<70;++z)\
    \ {\n        std::vector<int> bounds;\n        for(int i=0;i<27;++i) bounds.push_back(int(gen()%211)-105);\n\
    \        std::sort(bounds.begin(),bounds.end());\n        bounds.erase(std::unique(bounds.begin(),bounds.end()),bounds.end());\n\
    \        IntervalCoverage s(bounds);\n        std::map<std::pair<int,int>,int>\
    \ active;\n        for(int q=0;q<700;++q) {\n            auto a=bounds[gen()%bounds.size()],b=bounds[gen()%bounds.size()];\n\
    \            if(a>b)std::swap(a,b);\n            if(gen()%5<3) {\n           \
    \     s.insert(a,b);\n                if(a!=b)++active[{a,b}];\n            }\
    \ else {\n                auto it=active.find({a,b});\n                assert(s.erase_one(a,b)==(it!=active.end()));\n\
    \                if(it!=active.end()&&--it->second==0)active.erase(it);\n    \
    \        }\n            auto total=0u, peak=0u;\n            std::uint64_t length=0;\n\
    \            for(const auto& [pair,k]:active) { (void)pair; total+=k; }\n    \
    \        for(std::size_t i=1;i<bounds.size();++i) {\n                unsigned\
    \ c=0;\n                for(const auto& [p,k]:active) if(p.first<=bounds[i-1]&&bounds[i-1]<p.second)c+=k;\n\
    \                peak=std::max(peak,c);\n                if(c)length+=bounds[i]-bounds[i-1];\n\
    \                assert(s.coverage(bounds[i-1])==c);\n                assert(s.coverage(bounds[i]-1)==c);\n\
    \            }\n            assert(s.size()==total&&s.max_overlap()==peak&&s.union_length()==length);\n\
    \            assert(s.coverage(bounds.back())==0&&s.coverage(bounds.front()-1)==0);\n\
    \        }\n    }\n    IntervalCoverage<long long> full({LLONG_MIN,-1,0,LLONG_MAX});\n\
    \    full.insert(LLONG_MIN,LLONG_MAX);\n    full.insert(LLONG_MIN,0);\n    full.insert(0,LLONG_MAX);\n\
    \    assert(full.union_length()==std::numeric_limits<std::uint64_t>::max()&&full.max_overlap()==2);\n\
    \    assert(full.coverage(LLONG_MIN)==2&&full.coverage(0)==2&&full.coverage(LLONG_MAX)==0);\n\
    \    assert(full.erase_one(LLONG_MIN,LLONG_MAX)&&full.max_overlap()==1);\n   \
    \ assert(full.erase_one(0,LLONG_MAX)&&full.union_length()==(std::uint64_t{1}<<63));\n\
    \    assert(full.erase_one(LLONG_MIN,0)&&full.union_length()==0);\n    bool rejected=false;\n\
    \    try { full.insert(-2,0); } catch(const std::out_of_range&) { rejected=true;\
    \ }\n    assert(rejected);\n    IntervalCoverage<std::int8_t> tiny({-128,127});\n\
    \    tiny.insert(-128,127);\n    assert(tiny.union_length()==255);\n    assert(IntervalCoverage<int>({}).coverage(0)==0);\n\
    }\n\nstatic void xor_sets(std::mt19937_64& gen) {\n    using U=std::uint64_t;\n\
    \    for(int z=0;z<80;++z) {\n        BinaryXorMultiset t;\n        std::vector<U>\
    \ pool(30);\n        for(auto& x:pool)x=gen();\n        pool[0]=0;pool[1]=~U{0};\n\
    \        std::multiset<U> direct;\n        for(int q=0;q<600;++q) {\n        \
    \    U x=pool[gen()%pool.size()];\n            if(gen()%2) { direct.insert(x);\
    \ t.insert(x); }\n            else {\n                auto it=direct.find(x);\n\
    \                assert(t.erase_one(x)==(it!=direct.end()));\n               \
    \ if(it!=direct.end())direct.erase(it);\n            }\n            assert(t.size()==direct.size()&&t.count(x)==direct.count(x));\n\
    \            x=gen();\n            std::optional<U> mn,mx;\n            for(auto\
    \ v:direct) {\n                if(!mn||(v^x)<(*mn^x))mn=v;\n                if(!mx||(v^x)>(*mx^x))mx=v;\n\
    \            }\n            assert(t.min_xor_key(x)==mn&&t.max_xor_key(x)==mx);\n\
    \        }\n    }\n    BinaryXorMultiset<> recycle;\n    for(unsigned i=0;i<20000;++i)\
    \ {\n        auto x=gen();\n        recycle.insert(x);\n        assert(recycle.min_xor_key(5)==x&&recycle.erase_one(x));\n\
    \        assert(!recycle.min_xor_key(0)&&recycle.storage_nodes()==65);\n    }\n\
    \    BinaryXorMultiset<1> small;\n    small.insert(0);small.insert(1);small.insert(1);\n\
    \    assert(small.max_xor_key(0)==1&&small.count(1)==2);\n    bool rejected=false;\n\
    \    try { small.insert(2); } catch(const std::out_of_range&) { rejected=true;\
    \ }\n    assert(rejected&&small.size()==3);\n}\n\nstatic void ranked(std::mt19937_64&\
    \ gen) {\n    for(int z=0;z<70;++z) {\n        std::vector<int> base(90);\n  \
    \      for(auto& x:base)x=int(gen()%101)-50;\n        RankedMultiset s(base);\n\
    \        std::multiset<int> direct;\n        for(int q=0;q<700;++q) {\n      \
    \      int x=base[gen()%base.size()];\n            if(gen()%5<3) { direct.insert(x);\
    \ s.insert(x); }\n            else {\n                auto it=direct.find(x);\n\
    \                assert(s.erase_one(x)==(it!=direct.end()));\n               \
    \ if(it!=direct.end())direct.erase(it);\n            }\n            x=int(gen()%121)-60;\n\
    \            auto l=direct.lower_bound(x);\n            assert(s.order_of_key(x)==std::size_t(std::distance(direct.begin(),l)));\n\
    \            assert(s.count(x)==direct.count(x)&&s.size()==direct.size());\n \
    \           assert(s.predecessor(x)==(l==direct.begin()?std::nullopt:std::optional<int>(*std::prev(l))));\n\
    \            assert(s.successor(x)==(l==direct.end()?std::nullopt:std::optional<int>(*l)));\n\
    \            auto k=gen()%(direct.size()+1);\n            assert(s.kth(k)==(k==direct.size()?std::nullopt:std::optional<int>(*std::next(direct.begin(),k))));\n\
    \        }\n    }\n    RankedMultiset s(std::vector<std::string>{\"b\",\"\",\"\
    a\",\"b\"});\n    s.insert(\"b\");s.insert(\"b\");s.insert(\"\");\n    assert(s.kth(0)==\"\
    \");\n    assert(s.order_of_key(\"a\")==1&&s.successor(\"a\")==\"b\"&&s.count(\"\
    b\")==2);\n    bool rejected=false;\n    try { s.insert(\"missing\"); } catch(const\
    \ std::out_of_range&) { rejected=true; }\n    assert(rejected&&!s.erase_one(\"\
    missing\")&&s.size()==3);\n}\n\nint main() {\n    std::mt19937_64 gen(7911597);\n\
    \    check_coverage(gen);\n    xor_sets(gen);\n    ranked(gen);\n}\n"
  code: "#include \"../daily/data-structure/BinaryXorMultiset.hpp\"\n#include \"../daily/data-structure/IntervalCoverage.hpp\"\
    \n#include \"../daily/data-structure/RankedMultiset.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <iterator>\n#include <limits>\n#include <map>\n#include <optional>\n\
    #include <random>\n#include <set>\n#include <stdexcept>\n#include <string>\n#include\
    \ <utility>\n#include <vector>\n\nusing namespace eez::daily;\n\nstatic void check_coverage(std::mt19937_64&\
    \ gen) {\n    for(int z=0;z<70;++z) {\n        std::vector<int> bounds;\n    \
    \    for(int i=0;i<27;++i) bounds.push_back(int(gen()%211)-105);\n        std::sort(bounds.begin(),bounds.end());\n\
    \        bounds.erase(std::unique(bounds.begin(),bounds.end()),bounds.end());\n\
    \        IntervalCoverage s(bounds);\n        std::map<std::pair<int,int>,int>\
    \ active;\n        for(int q=0;q<700;++q) {\n            auto a=bounds[gen()%bounds.size()],b=bounds[gen()%bounds.size()];\n\
    \            if(a>b)std::swap(a,b);\n            if(gen()%5<3) {\n           \
    \     s.insert(a,b);\n                if(a!=b)++active[{a,b}];\n            }\
    \ else {\n                auto it=active.find({a,b});\n                assert(s.erase_one(a,b)==(it!=active.end()));\n\
    \                if(it!=active.end()&&--it->second==0)active.erase(it);\n    \
    \        }\n            auto total=0u, peak=0u;\n            std::uint64_t length=0;\n\
    \            for(const auto& [pair,k]:active) { (void)pair; total+=k; }\n    \
    \        for(std::size_t i=1;i<bounds.size();++i) {\n                unsigned\
    \ c=0;\n                for(const auto& [p,k]:active) if(p.first<=bounds[i-1]&&bounds[i-1]<p.second)c+=k;\n\
    \                peak=std::max(peak,c);\n                if(c)length+=bounds[i]-bounds[i-1];\n\
    \                assert(s.coverage(bounds[i-1])==c);\n                assert(s.coverage(bounds[i]-1)==c);\n\
    \            }\n            assert(s.size()==total&&s.max_overlap()==peak&&s.union_length()==length);\n\
    \            assert(s.coverage(bounds.back())==0&&s.coverage(bounds.front()-1)==0);\n\
    \        }\n    }\n    IntervalCoverage<long long> full({LLONG_MIN,-1,0,LLONG_MAX});\n\
    \    full.insert(LLONG_MIN,LLONG_MAX);\n    full.insert(LLONG_MIN,0);\n    full.insert(0,LLONG_MAX);\n\
    \    assert(full.union_length()==std::numeric_limits<std::uint64_t>::max()&&full.max_overlap()==2);\n\
    \    assert(full.coverage(LLONG_MIN)==2&&full.coverage(0)==2&&full.coverage(LLONG_MAX)==0);\n\
    \    assert(full.erase_one(LLONG_MIN,LLONG_MAX)&&full.max_overlap()==1);\n   \
    \ assert(full.erase_one(0,LLONG_MAX)&&full.union_length()==(std::uint64_t{1}<<63));\n\
    \    assert(full.erase_one(LLONG_MIN,0)&&full.union_length()==0);\n    bool rejected=false;\n\
    \    try { full.insert(-2,0); } catch(const std::out_of_range&) { rejected=true;\
    \ }\n    assert(rejected);\n    IntervalCoverage<std::int8_t> tiny({-128,127});\n\
    \    tiny.insert(-128,127);\n    assert(tiny.union_length()==255);\n    assert(IntervalCoverage<int>({}).coverage(0)==0);\n\
    }\n\nstatic void xor_sets(std::mt19937_64& gen) {\n    using U=std::uint64_t;\n\
    \    for(int z=0;z<80;++z) {\n        BinaryXorMultiset t;\n        std::vector<U>\
    \ pool(30);\n        for(auto& x:pool)x=gen();\n        pool[0]=0;pool[1]=~U{0};\n\
    \        std::multiset<U> direct;\n        for(int q=0;q<600;++q) {\n        \
    \    U x=pool[gen()%pool.size()];\n            if(gen()%2) { direct.insert(x);\
    \ t.insert(x); }\n            else {\n                auto it=direct.find(x);\n\
    \                assert(t.erase_one(x)==(it!=direct.end()));\n               \
    \ if(it!=direct.end())direct.erase(it);\n            }\n            assert(t.size()==direct.size()&&t.count(x)==direct.count(x));\n\
    \            x=gen();\n            std::optional<U> mn,mx;\n            for(auto\
    \ v:direct) {\n                if(!mn||(v^x)<(*mn^x))mn=v;\n                if(!mx||(v^x)>(*mx^x))mx=v;\n\
    \            }\n            assert(t.min_xor_key(x)==mn&&t.max_xor_key(x)==mx);\n\
    \        }\n    }\n    BinaryXorMultiset<> recycle;\n    for(unsigned i=0;i<20000;++i)\
    \ {\n        auto x=gen();\n        recycle.insert(x);\n        assert(recycle.min_xor_key(5)==x&&recycle.erase_one(x));\n\
    \        assert(!recycle.min_xor_key(0)&&recycle.storage_nodes()==65);\n    }\n\
    \    BinaryXorMultiset<1> small;\n    small.insert(0);small.insert(1);small.insert(1);\n\
    \    assert(small.max_xor_key(0)==1&&small.count(1)==2);\n    bool rejected=false;\n\
    \    try { small.insert(2); } catch(const std::out_of_range&) { rejected=true;\
    \ }\n    assert(rejected&&small.size()==3);\n}\n\nstatic void ranked(std::mt19937_64&\
    \ gen) {\n    for(int z=0;z<70;++z) {\n        std::vector<int> base(90);\n  \
    \      for(auto& x:base)x=int(gen()%101)-50;\n        RankedMultiset s(base);\n\
    \        std::multiset<int> direct;\n        for(int q=0;q<700;++q) {\n      \
    \      int x=base[gen()%base.size()];\n            if(gen()%5<3) { direct.insert(x);\
    \ s.insert(x); }\n            else {\n                auto it=direct.find(x);\n\
    \                assert(s.erase_one(x)==(it!=direct.end()));\n               \
    \ if(it!=direct.end())direct.erase(it);\n            }\n            x=int(gen()%121)-60;\n\
    \            auto l=direct.lower_bound(x);\n            assert(s.order_of_key(x)==std::size_t(std::distance(direct.begin(),l)));\n\
    \            assert(s.count(x)==direct.count(x)&&s.size()==direct.size());\n \
    \           assert(s.predecessor(x)==(l==direct.begin()?std::nullopt:std::optional<int>(*std::prev(l))));\n\
    \            assert(s.successor(x)==(l==direct.end()?std::nullopt:std::optional<int>(*l)));\n\
    \            auto k=gen()%(direct.size()+1);\n            assert(s.kth(k)==(k==direct.size()?std::nullopt:std::optional<int>(*std::next(direct.begin(),k))));\n\
    \        }\n    }\n    RankedMultiset s(std::vector<std::string>{\"b\",\"\",\"\
    a\",\"b\"});\n    s.insert(\"b\");s.insert(\"b\");s.insert(\"\");\n    assert(s.kth(0)==\"\
    \");\n    assert(s.order_of_key(\"a\")==1&&s.successor(\"a\")==\"b\"&&s.count(\"\
    b\")==2);\n    bool rejected=false;\n    try { s.insert(\"missing\"); } catch(const\
    \ std::out_of_range&) { rejected=true; }\n    assert(rejected&&!s.erase_one(\"\
    missing\")&&s.size()==3);\n}\n\nint main() {\n    std::mt19937_64 gen(7911597);\n\
    \    check_coverage(gen);\n    xor_sets(gen);\n    ranked(gen);\n}\n"
  dependsOn:
  - daily/data-structure/BinaryXorMultiset.hpp
  - daily/data-structure/IntervalCoverage.hpp
  - daily/data-structure/RankedMultiset.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/daily_coverage_and_multisets.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_coverage_and_multisets.cpp
layout: document
redirect_from:
- /library/tests/daily_coverage_and_multisets.cpp
- /library/tests/daily_coverage_and_multisets.cpp.html
title: tests/daily_coverage_and_multisets.cpp
---
