---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/MoOrder.hpp
    title: "Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF08\u5DE6\u53F3\u306E\u8FFD\
      \u52A0\u30FB\u524A\u9664\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/data-structure/IntervalAssignMap.hpp
    title: "\u533A\u9593\u4EE3\u5165\u3068\u5024\u306E\u5909\u5316\u70B9"
  - icon: ':warning:'
    path: daily/data-structure/MeldableHeap.hpp
    title: "\u4F75\u5408\u3067\u304D\u308B\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\
      \u30FC\uFF08\u5DE6\u504F\u6728\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/OfflinePointRectangleSum.hpp
    title: "\u9759\u7684\u306A\u70B9\u96C6\u5408\u306E\u9577\u65B9\u5F62\u548C"
  - icon: ':warning:'
    path: daily/data-structure/RangeMajorityIndex.hpp
    title: "\u9759\u7684\u533A\u9593\u306E\u904E\u534A\u6570\u8981\u7D20"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/MoOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <numeric>\n#include <span>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\n\ninline std::vector<std::size_t> mo_order(int n, std::span<const\
    \ std::pair<int,int>> ranges) {\n    assert(n >= 0);\n    std::vector<std::size_t>\
    \ order(ranges.size());\n    if (order.empty()) return order;\n    for (auto [l,\
    \ r] : ranges) {\n        assert(0 <= l && l <= r && r <= n);\n        (void)l;\
    \ (void)r;\n    }\n    std::iota(order.begin(), order.end(), std::size_t{0});\n\
    \    const int width = std::max(1, int(n / std::sqrt(static_cast<long double>(ranges.size()))));\n\
    \    std::sort(order.begin(), order.end(), [&](auto a, auto b) {\n        const\
    \ auto [l, r] = ranges[a];\n        const auto [x, y] = ranges[b];\n        const\
    \ int block = l / width;\n        if (block != x / width) return block < x / width;\n\
    \        return block % 2 ? r > y : r < y;\n    });\n    return order;\n}\n\n\
    template<class State>\nvoid run_mo(int n, std::span<const std::pair<int,int>>\
    \ ranges, State& state) {\n    int l = 0, r = 0;\n    for (auto i : mo_order(n,\
    \ ranges)) {\n        const auto [ql, qr] = ranges[i];\n        while (l > ql)\
    \ state.add_left(--l);\n        while (r < qr) state.add_right(r++);\n       \
    \ while (l < ql) state.remove_left(l++);\n        while (r > qr) state.remove_right(--r);\n\
    \        state.answer(i);\n    }\n    while (l < r) state.remove_left(l++);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/IntervalAssignMap.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalAssignMap.hpp.html\n\
    #line 4 \"daily/data-structure/IntervalAssignMap.hpp\"\n#include <concepts>\n\
    #include <functional>\n#include <iterator>\n#include <map>\n#line 9 \"daily/data-structure/IntervalAssignMap.hpp\"\
    \n\nnamespace eez::daily {\n\n// Store only points where the value changes.\n\
    template<std::integral Int, class T, class Equal = std::equal_to<T>>\nclass IntervalAssignMap\
    \ {\n    T initial_;\n    std::map<Int, T> changes_;\n    [[no_unique_address]]\
    \ Equal equal_;\n\n    T before(typename std::map<Int, T>::const_iterator it)\
    \ const {\n        return it == changes_.begin() ? initial_ : std::prev(it)->second;\n\
    \    }\n\npublic:\n    explicit IntervalAssignMap(T initial, Equal eq = Equal{})\n\
    \        : initial_(std::move(initial)), equal_(std::move(eq)) {}\n\n    T get(Int\
    \ x) const { return before(changes_.upper_bound(x)); }\n    const std::map<Int,\
    \ T>& changes() const { return changes_; }\n\n    void assign(Int l, Int r, T\
    \ value) {\n        assert(l <= r);\n        if (l == r) return;\n        auto\
    \ first = changes_.lower_bound(l), last = changes_.upper_bound(r);\n        const\
    \ T left = before(first), right = before(last);\n        auto hint = changes_.erase(first,\
    \ last);\n        if (!equal_(value, right)) hint = changes_.emplace_hint(hint,\
    \ r, right);\n        if (!equal_(left, value)) changes_.emplace_hint(hint, l,\
    \ std::move(value));\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/MeldableHeap.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableHeap.hpp.html\n\
    #line 6 \"daily/data-structure/MeldableHeap.hpp\"\n#include <memory>\n#line 8\
    \ \"daily/data-structure/MeldableHeap.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T, class Compare = std::less<T>>\nclass MeldableHeap {\n    struct Node {\n\
    \        T value;\n        Node *left = nullptr, *right = nullptr;\n        unsigned\
    \ rank = 1;\n    };\n\n    [[no_unique_address]] Compare cmp_;\n    Node* root_\
    \ = nullptr;\n    std::size_t size_ = 0;\n\n    static unsigned rank(Node* n)\
    \ { return n ? n->rank : 0; }\n\n    Node* join(Node* a, Node* b) {\n        if\
    \ (!a) return b;\n        if (!b) return a;\n        if (cmp_(b->value, a->value))\
    \ std::swap(a, b);\n        a->right = join(a->right, b);\n        if (rank(a->left)\
    \ < rank(a->right)) std::swap(a->left, a->right);\n        a->rank = rank(a->right)\
    \ + 1;\n        return a;\n    }\n\npublic:\n    explicit MeldableHeap(Compare\
    \ cmp = Compare{}) : cmp_(std::move(cmp)) {}\n    MeldableHeap(const MeldableHeap&)\
    \ = delete;\n    MeldableHeap& operator=(const MeldableHeap&) = delete;\n    MeldableHeap(MeldableHeap&&\
    \ other)\n        : cmp_(std::move(other.cmp_)), root_(std::exchange(other.root_,\
    \ nullptr)),\n          size_(std::exchange(other.size_, 0)) {}\n    ~MeldableHeap()\
    \ { clear(); }\n\n    bool empty() const { return root_ == nullptr; }\n    std::size_t\
    \ size() const { return size_; }\n    const T& top() const { assert(root_); return\
    \ root_->value; }\n\n    void push(T value) {\n        auto node = std::unique_ptr<Node>(new\
    \ Node{std::move(value)});\n        root_ = join(root_, node.get());\n       \
    \ node.release();\n        ++size_;\n    }\n\n    void meld(MeldableHeap& other)\
    \ {\n        if (this == &other) return;\n        root_ = join(root_, other.root_);\n\
    \        other.root_ = nullptr;\n        size_ += std::exchange(other.size_, 0);\n\
    \    }\n\n    T pop() {\n        assert(root_);\n        Node* old = root_;\n\
    \        T value = std::move(old->value);\n        root_ = join(old->left, old->right);\n\
    \        delete old;\n        --size_;\n        return value;\n    }\n\n    void\
    \ clear() {\n        // Rotate away left links to destroy even a long left spine\
    \ iteratively.\n        while (root_) {\n            Node* next = root_->left;\n\
    \            if (next) {\n                root_->left = next->right;\n       \
    \         next->right = root_;\n            } else {\n                next = root_->right;\n\
    \                delete root_;\n            }\n            root_ = next;\n   \
    \     }\n        size_ = 0;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"\
    daily/data-structure/OfflinePointRectangleSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflinePointRectangleSum.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 5 \"daily/data-structure/FenwickTree.hpp\"\n#include <stdexcept>\n\
    #line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace eez::daily {\n\n\
    template<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n    static\
    \ std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n); }\n\npublic:\n\
    \    using size_type = std::size_t;\n    explicit FenwickTree(size_type n) : tree_(n,\
    \ T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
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
    \ 9 \"daily/data-structure/OfflinePointRectangleSum.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Coord, class Sum>\nstruct WeightedPoint2D { Coord x, y;\
    \ Sum weight; };\n\ntemplate<class Coord>\nstruct QueryRectangle { Coord xl, yl,\
    \ xr, yr; };\n\ntemplate<class Coord, class Sum>\nstd::vector<Sum> offline_point_rectangle_sum(\n\
    \    std::vector<WeightedPoint2D<Coord, Sum>> points,\n    const std::vector<QueryRectangle<Coord>>&\
    \ queries) {\n    struct Event { Coord x; std::size_t id; bool right; };\n   \
    \ std::vector<Event> events;\n    if (queries.size() > events.max_size()/2) throw\
    \ std::length_error(\"too many rectangle queries\");\n    events.reserve(queries.size()*2);\n\
    \    for (std::size_t i = 0; i < queries.size(); ++i) {\n        const auto& q\
    \ = queries[i];\n        assert(!(q.xr < q.xl) && !(q.yr < q.yl));\n        if\
    \ (q.xl < q.xr && q.yl < q.yr) {\n            events.push_back({q.xl, i, false});\n\
    \            events.push_back({q.xr, i, true});\n        }\n    }\n    std::vector<Sum>\
    \ answer(queries.size());\n    if (points.empty() || events.empty()) return answer;\n\
    \n    std::vector<Coord> ys;\n    ys.reserve(points.size());\n    for (const auto&\
    \ p : points) ys.push_back(p.y);\n    std::sort(ys.begin(), ys.end());\n    ys.erase(std::unique(ys.begin(),\
    \ ys.end(),\n                         [](const Coord& a, const Coord& b) { return\
    \ !(a < b) && !(b < a); }),\n             ys.end());\n    auto id = [&](const\
    \ Coord& y) { return std::lower_bound(ys.begin(), ys.end(), y) - ys.begin(); };\n\
    \    std::sort(points.begin(), points.end(), [](const auto& a, const auto& b)\
    \ { return a.x < b.x; });\n    std::sort(events.begin(), events.end(), [](const\
    \ Event& a, const Event& b) { return a.x < b.x; });\n\n    FenwickTree<Sum> fw(ys.size());\n\
    \    std::size_t p = 0;\n    for (const auto& e : events) {\n        for (; p\
    \ < points.size() && points[p].x < e.x; ++p)\n            fw.add(id(points[p].y),\
    \ points[p].weight);\n        const auto& q = queries[e.id];\n        const auto\
    \ value = fw.sum(id(q.yl), id(q.yr));\n        if (e.right) answer[e.id] = value\
    \ - answer[e.id];\n        else answer[e.id] = value; // Every nonempty query\
    \ has xl < xr.\n    }\n    return answer;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/data-structure/RangeMajorityIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RangeMajorityIndex.hpp.html\n\
    #line 6 \"daily/data-structure/RangeMajorityIndex.hpp\"\n#include <optional>\n\
    #line 9 \"daily/data-structure/RangeMajorityIndex.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass RangeMajorityIndex {\n    struct Vote { std::size_t\
    \ id = 0, weight = 0; };\n    std::vector<T> values_;\n    std::vector<Vote> tree_;\n\
    \    std::vector<std::vector<std::size_t>> positions_;\n    std::size_t n_;\n\n\
    \    static Vote combine(Vote a, Vote b) {\n        if (a.id == b.id) return {a.id,\
    \ a.weight + b.weight};\n        if (a.weight >= b.weight) return {a.id, a.weight\
    \ - b.weight};\n        return {b.id, b.weight - a.weight};\n    }\n\n    std::size_t\
    \ id(const T& x) const {\n        return std::lower_bound(values_.begin(), values_.end(),\
    \ x) - values_.begin();\n    }\n    std::size_t frequency(std::size_t l, std::size_t\
    \ r, std::size_t i) const {\n        const auto& p = positions_[i];\n        return\
    \ std::lower_bound(p.begin(), p.end(), r) - std::lower_bound(p.begin(), p.end(),\
    \ l);\n    }\n\npublic:\n    explicit RangeMajorityIndex(const std::vector<T>&\
    \ a) : values_(a), n_(a.size()) {\n        if (n_ > tree_.max_size() / 2) throw\
    \ std::length_error(\"range majority table too large\");\n        std::sort(values_.begin(),\
    \ values_.end());\n        values_.erase(std::unique(values_.begin(), values_.end(),\n\
    \                                  [](const T& x, const T& y) { return !(x < y)\
    \ && !(y < x); }),\n                      values_.end());\n        tree_.resize(2*n_);\n\
    \        positions_.resize(values_.size());\n        for (std::size_t i = 0; i\
    \ < n_; ++i) {\n            const auto p = id(a[i]);\n            positions_[p].push_back(i);\n\
    \            tree_[n_ + i] = {p, 1};\n        }\n        for (auto i = n_; i >\
    \ 1;) {\n            --i;\n            tree_[i] = combine(tree_[2*i], tree_[2*i\
    \ + 1]);\n        }\n    }\n\n    std::size_t size() const { return n_; }\n  \
    \  std::size_t count(std::size_t l, std::size_t r, const T& x) const {\n     \
    \   assert(l <= r && r <= n_);\n        const auto p = id(x);\n        return\
    \ p == values_.size() || x < values_[p] ? 0 : frequency(l, r, p);\n    }\n\n \
    \   std::optional<T> majority(std::size_t l, std::size_t r) const {\n        assert(l\
    \ <= r && r <= n_);\n        Vote a, b;\n        for (auto x = l + n_, y = r +\
    \ n_; x < y; x /= 2, y /= 2) {\n            if (x % 2) a = combine(a, tree_[x++]);\n\
    \            if (y % 2) b = combine(tree_[--y], b);\n        }\n        const\
    \ auto p = combine(a, b);\n        if (p.weight && frequency(l, r, p.id) > (r\
    \ - l)/2) return values_[p.id];\n        return std::nullopt;\n    }\n};\n\n}\
    \ // namespace eez::daily\n#line 7 \"tests/daily_interval_majority_mo.cpp\"\n\
    #include <array>\n#line 9 \"tests/daily_interval_majority_mo.cpp\"\n#include <climits>\n\
    #line 11 \"tests/daily_interval_majority_mo.cpp\"\n#include <deque>\n#line 16\
    \ \"tests/daily_interval_majority_mo.cpp\"\n#include <random>\n#include <set>\n\
    #line 20 \"tests/daily_interval_majority_mo.cpp\"\n\nusing namespace eez::daily;\n\
    \nstatic void intervals_and_heap(std::mt19937& gen) {\n    for (int round=0;round<50;++round)\
    \ {\n        IntervalAssignMap<int,int> s(7);\n        std::vector<int> a(125,7);\n\
    \        std::array<MeldableHeap<int>,6> heaps;\n        std::array<std::multiset<int>,6>\
    \ direct;\n        for (int q=0;q<900;++q) {\n            auto l=gen()%126, r=gen()%126;\n\
    \            if(l>r) std::swap(l,r);\n            int v=int(gen()%19)-9;\n   \
    \         s.assign(int(l)-60,int(r)-60,v);\n            std::fill(a.begin()+l,a.begin()+r,v);\n\
    \            std::map<int,int> want;\n            int last=7;\n            for\
    \ (std::size_t i=0;i<a.size();++i) {\n                if (a[i]!=last) want.emplace(int(i)-60,a[i]);\n\
    \                last=a[i];\n                assert(s.get(int(i)-60)==a[i]);\n\
    \            }\n            if(last!=7) want.emplace(65,7);\n            assert(s.changes()==want\
    \ && s.get(INT_MIN)==7 && s.get(INT_MAX)==7);\n\n            auto i=gen()%heaps.size(),\
    \ j=gen()%heaps.size();\n            if (gen()%4<2) {\n                heaps[i].push(v);\n\
    \                direct[i].insert(v);\n            } else if (gen()%2) {\n   \
    \             heaps[i].meld(heaps[j]);\n                if (i!=j) direct[i].merge(direct[j]);\n\
    \            } else if (!direct[i].empty()) {\n                assert(!heaps[i].empty()\
    \ && heaps[i].pop()==*direct[i].begin());\n                direct[i].erase(direct[i].begin());\n\
    \            }\n            for (std::size_t k=0;k<heaps.size();++k) {\n     \
    \           assert(heaps[k].size()==direct[k].size() && heaps[k].empty()==direct[k].empty());\n\
    \                if (!direct[k].empty()) assert(heaps[k].top()==*direct[k].begin());\n\
    \            }\n        }\n    }\n\n    IntervalAssignMap<long long,int> s(1);\n\
    \    s.assign(LLONG_MIN,LLONG_MAX,8);\n    s.assign(-1,1,9);\n    s.assign(-1,1,8);\n\
    \    assert(s.changes().size()==2 && s.get(LLONG_MIN)==8 && s.get(LLONG_MAX)==1);\n\
    \    MeldableHeap<int> long_spine;\n    for (int i=250000;i>0;--i) long_spine.push(i);\n\
    \    auto moved=std::move(long_spine);\n    assert(long_spine.empty() && moved.size()==250000\
    \ && moved.top()==1);\n    moved.clear(); // Must not recurse down the all-left\
    \ spine.\n    assert(moved.empty());\n    const auto ptr_less=[](const auto& a,const\
    \ auto& b){return *a<*b;};\n    MeldableHeap<std::unique_ptr<int>,decltype(ptr_less)>\
    \ a(ptr_less),b(ptr_less);\n    a.push(std::make_unique<int>(17));\n    b.push(std::make_unique<int>(6));\n\
    \    b.push(std::make_unique<int>(20));\n    a.meld(b);\n    assert(b.empty()\
    \ && *a.pop()==6 && *a.pop()==17 && *a.pop()==20);\n}\n\nstruct Window {\n   \
    \ const std::vector<int>& values;\n    std::deque<int> positions;\n    std::vector<long\
    \ long> answers;\n    void add_left(int i) { if(!positions.empty()) assert(i+1==positions.front());\
    \ positions.push_front(i); }\n    void add_right(int i) { if(!positions.empty())\
    \ assert(i==positions.back()+1); positions.push_back(i); }\n    void remove_left(int\
    \ i) { assert(!positions.empty() && positions.front()==i); positions.pop_front();\
    \ }\n    void remove_right(int i) { assert(!positions.empty() && positions.back()==i);\
    \ positions.pop_back(); }\n    void answer(std::size_t q) {\n        long long\
    \ w=1, sum=0;\n        for (int i:positions) sum+=w++*values[i]; // Position-sensitive\
    \ fold rather than only length.\n        answers[q]=sum;\n    }\n};\nstatic void\
    \ queries(std::mt19937& gen) {\n    for (int round=0;round<900;++round) {\n  \
    \      const int n=round%127;\n        std::vector<int> a(n);\n        for(auto&\
    \ x:a) x=int(gen()%(1+round%51))-20;\n        const RangeMajorityIndex idx(a);\n\
    \        assert(idx.size()==a.size());\n        std::vector<std::pair<int,int>>\
    \ ranges;\n        std::vector<long long> mo_want;\n        std::vector<WeightedPoint2D<int,long\
    \ long>> points;\n        for (int i=0;i<n;++i)\n            points.push_back({int(gen()%35)-17,int(gen()%31)-15,a[i]});\n\
    \        std::vector<QueryRectangle<int>> rects;\n        std::vector<long long>\
    \ rect_want;\n        for (int q=0;q<100;++q) {\n            int l=gen()%(n+1),\
    \ r=gen()%(n+1), x=int(gen()%60)-30;\n            if(l>r) std::swap(l,r);\n  \
    \          ranges.emplace_back(l,r);\n            long long sum=0;\n         \
    \   std::map<int,int> count;\n            for(int i=l;i<r;++i) {\n           \
    \     sum+=static_cast<long long>(i-l+1)*a[i];\n                ++count[a[i]];\n\
    \            }\n            mo_want.push_back(sum);\n            std::optional<int>\
    \ majority;\n            for (const auto& [v,k]:count) if(k>(r-l)/2) majority=v;\n\
    \            assert(idx.majority(l,r)==majority && idx.count(l,r,x)==std::size_t(count[x]));\n\
    \n            int xl=int(gen()%40)-20, xr=int(gen()%40)-20;\n            int yl=int(gen()%40)-20,\
    \ yr=int(gen()%40)-20;\n            if(xl>xr) std::swap(xl,xr);\n            if(yl>yr)\
    \ std::swap(yl,yr);\n            rects.push_back({xl,yl,xr,yr});\n           \
    \ sum=0;\n            for (auto p:points) if(xl<=p.x&&p.x<xr&&yl<=p.y&&p.y<yr)\
    \ sum+=p.weight;\n            rect_want.push_back(sum);\n        }\n        Window\
    \ state{a,{},std::vector<long long>(ranges.size())};\n        run_mo(n,ranges,state);\n\
    \        assert(state.positions.empty() && state.answers==mo_want);\n        assert(offline_point_rectangle_sum(points,rects)==rect_want);\n\
    \    }\n    const std::vector<WeightedPoint2D<long long,long long>> points{{LLONG_MIN,0,LLONG_MIN}};\n\
    \    const std::vector<QueryRectangle<long long>> rects{{-1,-1,1,1},{LLONG_MIN,-1,LLONG_MAX,1}};\n\
    \    assert((offline_point_rectangle_sum(points,rects)==std::vector<long long>{0,LLONG_MIN}));\n\
    \    RangeMajorityIndex tie(std::vector{4,5,4,5});\n    assert(!tie.majority(0,4)\
    \ && tie.majority(0,3)==4 && tie.majority(1,4)==5);\n}\n\nint main() {\n    std::mt19937\
    \ gen(721623);\n    intervals_and_heap(gen);\n    queries(gen);\n}\n"
  code: "#include \"../daily/algorithm/MoOrder.hpp\"\n#include \"../daily/data-structure/IntervalAssignMap.hpp\"\
    \n#include \"../daily/data-structure/MeldableHeap.hpp\"\n#include \"../daily/data-structure/OfflinePointRectangleSum.hpp\"\
    \n#include \"../daily/data-structure/RangeMajorityIndex.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <climits>\n#include <cstddef>\n\
    #include <deque>\n#include <map>\n#include <memory>\n#include <numeric>\n#include\
    \ <optional>\n#include <random>\n#include <set>\n#include <utility>\n#include\
    \ <vector>\n\nusing namespace eez::daily;\n\nstatic void intervals_and_heap(std::mt19937&\
    \ gen) {\n    for (int round=0;round<50;++round) {\n        IntervalAssignMap<int,int>\
    \ s(7);\n        std::vector<int> a(125,7);\n        std::array<MeldableHeap<int>,6>\
    \ heaps;\n        std::array<std::multiset<int>,6> direct;\n        for (int q=0;q<900;++q)\
    \ {\n            auto l=gen()%126, r=gen()%126;\n            if(l>r) std::swap(l,r);\n\
    \            int v=int(gen()%19)-9;\n            s.assign(int(l)-60,int(r)-60,v);\n\
    \            std::fill(a.begin()+l,a.begin()+r,v);\n            std::map<int,int>\
    \ want;\n            int last=7;\n            for (std::size_t i=0;i<a.size();++i)\
    \ {\n                if (a[i]!=last) want.emplace(int(i)-60,a[i]);\n         \
    \       last=a[i];\n                assert(s.get(int(i)-60)==a[i]);\n        \
    \    }\n            if(last!=7) want.emplace(65,7);\n            assert(s.changes()==want\
    \ && s.get(INT_MIN)==7 && s.get(INT_MAX)==7);\n\n            auto i=gen()%heaps.size(),\
    \ j=gen()%heaps.size();\n            if (gen()%4<2) {\n                heaps[i].push(v);\n\
    \                direct[i].insert(v);\n            } else if (gen()%2) {\n   \
    \             heaps[i].meld(heaps[j]);\n                if (i!=j) direct[i].merge(direct[j]);\n\
    \            } else if (!direct[i].empty()) {\n                assert(!heaps[i].empty()\
    \ && heaps[i].pop()==*direct[i].begin());\n                direct[i].erase(direct[i].begin());\n\
    \            }\n            for (std::size_t k=0;k<heaps.size();++k) {\n     \
    \           assert(heaps[k].size()==direct[k].size() && heaps[k].empty()==direct[k].empty());\n\
    \                if (!direct[k].empty()) assert(heaps[k].top()==*direct[k].begin());\n\
    \            }\n        }\n    }\n\n    IntervalAssignMap<long long,int> s(1);\n\
    \    s.assign(LLONG_MIN,LLONG_MAX,8);\n    s.assign(-1,1,9);\n    s.assign(-1,1,8);\n\
    \    assert(s.changes().size()==2 && s.get(LLONG_MIN)==8 && s.get(LLONG_MAX)==1);\n\
    \    MeldableHeap<int> long_spine;\n    for (int i=250000;i>0;--i) long_spine.push(i);\n\
    \    auto moved=std::move(long_spine);\n    assert(long_spine.empty() && moved.size()==250000\
    \ && moved.top()==1);\n    moved.clear(); // Must not recurse down the all-left\
    \ spine.\n    assert(moved.empty());\n    const auto ptr_less=[](const auto& a,const\
    \ auto& b){return *a<*b;};\n    MeldableHeap<std::unique_ptr<int>,decltype(ptr_less)>\
    \ a(ptr_less),b(ptr_less);\n    a.push(std::make_unique<int>(17));\n    b.push(std::make_unique<int>(6));\n\
    \    b.push(std::make_unique<int>(20));\n    a.meld(b);\n    assert(b.empty()\
    \ && *a.pop()==6 && *a.pop()==17 && *a.pop()==20);\n}\n\nstruct Window {\n   \
    \ const std::vector<int>& values;\n    std::deque<int> positions;\n    std::vector<long\
    \ long> answers;\n    void add_left(int i) { if(!positions.empty()) assert(i+1==positions.front());\
    \ positions.push_front(i); }\n    void add_right(int i) { if(!positions.empty())\
    \ assert(i==positions.back()+1); positions.push_back(i); }\n    void remove_left(int\
    \ i) { assert(!positions.empty() && positions.front()==i); positions.pop_front();\
    \ }\n    void remove_right(int i) { assert(!positions.empty() && positions.back()==i);\
    \ positions.pop_back(); }\n    void answer(std::size_t q) {\n        long long\
    \ w=1, sum=0;\n        for (int i:positions) sum+=w++*values[i]; // Position-sensitive\
    \ fold rather than only length.\n        answers[q]=sum;\n    }\n};\nstatic void\
    \ queries(std::mt19937& gen) {\n    for (int round=0;round<900;++round) {\n  \
    \      const int n=round%127;\n        std::vector<int> a(n);\n        for(auto&\
    \ x:a) x=int(gen()%(1+round%51))-20;\n        const RangeMajorityIndex idx(a);\n\
    \        assert(idx.size()==a.size());\n        std::vector<std::pair<int,int>>\
    \ ranges;\n        std::vector<long long> mo_want;\n        std::vector<WeightedPoint2D<int,long\
    \ long>> points;\n        for (int i=0;i<n;++i)\n            points.push_back({int(gen()%35)-17,int(gen()%31)-15,a[i]});\n\
    \        std::vector<QueryRectangle<int>> rects;\n        std::vector<long long>\
    \ rect_want;\n        for (int q=0;q<100;++q) {\n            int l=gen()%(n+1),\
    \ r=gen()%(n+1), x=int(gen()%60)-30;\n            if(l>r) std::swap(l,r);\n  \
    \          ranges.emplace_back(l,r);\n            long long sum=0;\n         \
    \   std::map<int,int> count;\n            for(int i=l;i<r;++i) {\n           \
    \     sum+=static_cast<long long>(i-l+1)*a[i];\n                ++count[a[i]];\n\
    \            }\n            mo_want.push_back(sum);\n            std::optional<int>\
    \ majority;\n            for (const auto& [v,k]:count) if(k>(r-l)/2) majority=v;\n\
    \            assert(idx.majority(l,r)==majority && idx.count(l,r,x)==std::size_t(count[x]));\n\
    \n            int xl=int(gen()%40)-20, xr=int(gen()%40)-20;\n            int yl=int(gen()%40)-20,\
    \ yr=int(gen()%40)-20;\n            if(xl>xr) std::swap(xl,xr);\n            if(yl>yr)\
    \ std::swap(yl,yr);\n            rects.push_back({xl,yl,xr,yr});\n           \
    \ sum=0;\n            for (auto p:points) if(xl<=p.x&&p.x<xr&&yl<=p.y&&p.y<yr)\
    \ sum+=p.weight;\n            rect_want.push_back(sum);\n        }\n        Window\
    \ state{a,{},std::vector<long long>(ranges.size())};\n        run_mo(n,ranges,state);\n\
    \        assert(state.positions.empty() && state.answers==mo_want);\n        assert(offline_point_rectangle_sum(points,rects)==rect_want);\n\
    \    }\n    const std::vector<WeightedPoint2D<long long,long long>> points{{LLONG_MIN,0,LLONG_MIN}};\n\
    \    const std::vector<QueryRectangle<long long>> rects{{-1,-1,1,1},{LLONG_MIN,-1,LLONG_MAX,1}};\n\
    \    assert((offline_point_rectangle_sum(points,rects)==std::vector<long long>{0,LLONG_MIN}));\n\
    \    RangeMajorityIndex tie(std::vector{4,5,4,5});\n    assert(!tie.majority(0,4)\
    \ && tie.majority(0,3)==4 && tie.majority(1,4)==5);\n}\n\nint main() {\n    std::mt19937\
    \ gen(721623);\n    intervals_and_heap(gen);\n    queries(gen);\n}\n"
  dependsOn:
  - daily/algorithm/MoOrder.hpp
  - daily/data-structure/IntervalAssignMap.hpp
  - daily/data-structure/MeldableHeap.hpp
  - daily/data-structure/OfflinePointRectangleSum.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/data-structure/RangeMajorityIndex.hpp
  isVerificationFile: false
  path: tests/daily_interval_majority_mo.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_interval_majority_mo.cpp
layout: document
redirect_from:
- /library/tests/daily_interval_majority_mo.cpp
- /library/tests/daily_interval_majority_mo.cpp.html
title: tests/daily_interval_majority_mo.cpp
---
