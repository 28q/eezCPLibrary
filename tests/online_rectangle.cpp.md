---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/data-structure/OnlineRectangle.hpp
    title: "\u30AA\u30F3\u30E9\u30A4\u30F3\u4E8C\u6B21\u5143\u70B9\u4EE3\u5165\u30FB\
      \u70B9\u524A\u9664\u30FB\u9577\u65B9\u5F62\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/data-structure/OnlineRectangle.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/OnlineRectangle.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\nnamespace online_rectangle_detail\
    \ {\nusing Id = std::uint32_t;\n\ntemplate<class Cell>\nclass Pool {\n    // Power-of-two\
    \ pages preserve references across growth without doubling\n    // the entire\
    \ pool. Index zero is reserved for null.\n    static constexpr unsigned bits =\
    \ 12;\n    static constexpr Id page = Id(1) << bits;\n    std::vector<std::vector<Cell>>\
    \ pages_;\n    Cell empty_;\n    Id next_ = 1, free_ = 0, unused_ = 0;\n\npublic:\n\
    \    explicit Pool(Cell empty) : empty_(std::move(empty)) {}\n    Cell& operator[](Id\
    \ i) { return pages_[i >> bits][i & (page - 1)]; }\n    const Cell& operator[](Id\
    \ i) const { return pages_[i >> bits][i & (page - 1)]; }\n\n    void prepare(Id\
    \ count) {\n        if (count <= unused_) return;\n        const Id add = count\
    \ - unused_;\n        if (add > std::numeric_limits<Id>::max() - next_)\n    \
    \        throw std::length_error(\"online rectangle pool index exhausted\");\n\
    \        const std::size_t last = (next_ + add - 1) >> bits;\n        while (pages_.size()\
    \ <= last) pages_.emplace_back(page, empty_);\n    }\n\n    Id make(Cell value)\
    \ {\n        Id i;\n        if (free_) {\n            i = free_;\n           \
    \ free_ = (*this)[i].free_link();\n            --unused_;\n        } else i =\
    \ next_++;\n        (*this)[i] = std::move(value);\n        return i;\n    }\n\
    \n    void drop(Id i) {\n        (*this)[i] = empty_;\n        (*this)[i].free_link()\
    \ = free_;\n        free_ = i;\n        ++unused_;\n    }\n};\n} // namespace\
    \ online_rectangle_detail\n\n// Point assignments and closed rectangle folds over\
    \ a commutative monoid.\n// Coordinates need no registration, compression, or\
    \ arithmetic increments.\ntemplate<class Monoid>\nclass OnlineRectangle {\npublic:\n\
    \    using value_type = typename Monoid::value_type;\n    using coordinate_type\
    \ = std::int64_t;\n\nprivate:\n    using T = value_type;\n    using I = coordinate_type;\n\
    \    using U = std::uint64_t;\n    using Id = online_rectangle_detail::Id;\n \
    \   // Split the upper 16 bits into 8 radix-4 digits, and the rest into\n    //\
    \ 12 radix-16 digits. This trades a few cells for fewer query fragments.\n   \
    \ static constexpr int depth = 20;\n    struct Point {\n        U x;\n       \
    \ I y;\n        T value;\n        U priority;\n        Id free = 0;\n        Id&\
    \ free_link() { return free; }\n    };\n    struct Inner {\n        T aggregate;\n\
    \        Id point, left = 0, right = 0;\n        Id& free_link() { return left;\
    \ }\n    };\n    struct Outer {\n        Id child = 0, sibling = 0, tree = 0;\n\
    \        unsigned char digit = 0;\n        Id& free_link() { return child; }\n\
    \    };\n    struct Prefixes {\n        std::array<Id, depth + 1> node{};\n  \
    \      std::array<Id, depth> previous{};\n        int last = 0;\n    };\n    enum\
    \ class Edit { insert, replace, erase };\n    static constexpr bool prune = []\
    \ {\n        if constexpr (requires { Monoid::idempotent; }) return bool(Monoid::idempotent);\n\
    \        else return false;\n    }();\n\n    Monoid op_;\n    T identity_;\n \
    \   U random_;\n    online_rectangle_detail::Pool<Point> points_;\n    online_rectangle_detail::Pool<Inner>\
    \ inner_;\n    online_rectangle_detail::Pool<Outer> outer_;\n    Id root_;\n \
    \   std::size_t count_ = 0;\n\n    static U encode(I x) { return static_cast<U>(x)\
    \ ^ (U(1) << 63); }\n    static int width(int bits) { return bits > 48 ? 2 : 4;\
    \ }\n\n    static U random_seed() {\n        std::random_device entropy;\n   \
    \     return (U(entropy()) << 32) ^ entropy();\n    }\n\n    U next_priority()\
    \ {\n        U z = (random_ += 0x9e3779b97f4a7c15ULL);\n        z = (z ^ (z >>\
    \ 30)) * 0xbf58476d1ce4e5b9ULL;\n        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n\
    \        return z ^ (z >> 31);\n    }\n\n    static bool before(U x, I y, const\
    \ Point& q) {\n        return y != q.y ? y < q.y : x < q.x;\n    }\n\n    bool\
    \ higher(Id i, Id j) const {\n        return points_[inner_[i].point].priority\
    \ > points_[inner_[j].point].priority;\n    }\n\n    const T& aggregate(Id i)\
    \ const { return i ? inner_[i].aggregate : identity_; }\n\n    void pull(Id i)\
    \ {\n        auto& z = inner_[i];\n        z.aggregate = op_.combine(op_.combine(aggregate(z.left),\
    \ points_[z.point].value),\n                                  aggregate(z.right));\n\
    \    }\n\n    Id join(Id a, Id b) {\n        if (!a || !b) return a ? a : b;\n\
    \        if (higher(a, b)) {\n            inner_[a].right = join(inner_[a].right,\
    \ b);\n            pull(a);\n            return a;\n        }\n        inner_[b].left\
    \ = join(a, inner_[b].left);\n        pull(b);\n        return b;\n    }\n\n \
    \   Id edit(Id i, Id k, Edit mode) {\n        if (!i) return inner_.make({points_[k].value,\
    \ k});\n        auto& z = inner_[i];\n        if (z.point == k) {\n          \
    \  if (mode == Edit::erase) {\n                const Id replacement = join(z.left,\
    \ z.right);\n                inner_.drop(i);\n                return replacement;\n\
    \            }\n            pull(i);\n            return i;\n        }\n     \
    \   const auto& p = points_[k];\n        if (before(p.x, p.y, points_[z.point]))\
    \ {\n            const Id h = z.left = edit(z.left, k, mode);\n            if\
    \ (h && higher(h, i)) {\n                z.left = inner_[h].right;\n         \
    \       inner_[h].right = i;\n                pull(i);\n                pull(h);\n\
    \                return h;\n            }\n        } else {\n            const\
    \ Id h = z.right = edit(z.right, k, mode);\n            if (h && higher(h, i))\
    \ {\n                z.right = inner_[h].left;\n                inner_[h].left\
    \ = i;\n                pull(i);\n                pull(h);\n                return\
    \ h;\n            }\n        }\n        pull(i);\n        return i;\n    }\n\n\
    \    Id find(Id i, U x, I y) const {\n        while (i) {\n            const auto&\
    \ z = inner_[i];\n            const auto& p = points_[z.point];\n            if\
    \ (p.x == x && p.y == y) return z.point;\n            i = before(x, y, p) ? z.left\
    \ : z.right;\n        }\n        return 0;\n    }\n\n    T bound(Id i, I limit,\
    \ bool upper) const {\n        T result = identity_;\n        while (i) {\n  \
    \          const auto& z = inner_[i];\n            const auto& p = points_[z.point];\n\
    \            if (upper ? p.y > limit : p.y < limit) i = upper ? z.left : z.right;\n\
    \            else {\n                result = op_.combine(result, op_.combine(p.value,\
    \ aggregate(upper ? z.left : z.right)));\n                i = upper ? z.right\
    \ : z.left;\n            }\n        }\n        return result;\n    }\n\n    T\
    \ by_y(Id i, I lo, I hi) const {\n        while (i) {\n            const auto&\
    \ z = inner_[i];\n            const auto& p = points_[z.point];\n            if\
    \ (p.y < lo) i = z.right;\n            else if (p.y > hi) i = z.left;\n      \
    \      else return op_.combine(p.value, op_.combine(bound(z.left, lo, false),\n\
    \                                                          bound(z.right, hi,\
    \ true)));\n        }\n        return identity_;\n    }\n\n    Prefixes locate(U\
    \ x) const {\n        Prefixes path;\n        path.node[0] = root_;\n        int\
    \ bits = 64;\n        for (int d = 0; d < depth; ++d) {\n            const int\
    \ w = width(bits);\n            bits -= w;\n            const auto digit = static_cast<unsigned\
    \ char>((x >> bits) & ((U(1) << w) - 1));\n            Id at = outer_[path.node[d]].child,\
    \ prev = 0;\n            while (at && outer_[at].digit < digit) {\n          \
    \      prev = at;\n                at = outer_[at].sibling;\n            }\n \
    \           path.previous[d] = prev;\n            if (!at || outer_[at].digit\
    \ != digit) break;\n            path.node[++path.last] = at;\n        }\n    \
    \    return path;\n    }\n\n    void complete(Prefixes& path, U x) {\n       \
    \ for (int d = path.last; d < depth; ++d) {\n            const int w = d < 8 ?\
    \ 2 : 4;\n            const int remaining = d < 8 ? 62 - 2*d : 44 - 4*(d-8);\n\
    \            const auto digit = static_cast<unsigned char>((x >> remaining) &\
    \ ((U(1) << w) - 1));\n            // Only the first missing digit can have existing\
    \ siblings.\n            const Id prev = d == path.last ? path.previous[d] : 0;\n\
    \            Id& link = prev ? outer_[prev].sibling : outer_[path.node[d]].child;\n\
    \            const Id fresh = outer_.make({0, link, 0, digit});\n            link\
    \ = fresh;\n            path.node[d+1] = fresh;\n        }\n    }\n\n    void\
    \ rect(Id i, U from, int bits, U lo, U hi, I yl, I yr, T& result) const {\n  \
    \      const U to = from | (bits == 64 ? ~U(0) : (U(1) << bits) - 1);\n      \
    \  if (to < lo || hi < from) return;\n        const Id tree = outer_[i].tree;\n\
    \        if (!tree) return;\n        // In a commutative idempotent monoid every\
    \ subset aggregate is\n        // absorbed whenever the full aggregate is absorbed.\n\
    \        if constexpr (prune) if (op_.combine(result, aggregate(tree)) == result)\
    \ return;\n        if (lo <= from && to <= hi) {\n            result = op_.combine(result,\
    \ by_y(tree, yl, yr));\n            return;\n        }\n        const int below\
    \ = bits - width(bits);\n        for (Id c = outer_[i].child; c; c = outer_[c].sibling)\
    \ {\n            const U first = from | (U(outer_[c].digit) << below);\n     \
    \       if (first > hi) break;\n            rect(c, first, below, lo, hi, yl,\
    \ yr, result);\n        }\n    }\n\npublic:\n    explicit OnlineRectangle(Monoid\
    \ op) : OnlineRectangle(std::move(op), random_seed()) {}\n\n    // Explicit seeds\
    \ allow reproducible runs. Use an unknown seed for inputs\n    // that could intentionally\
    \ try to make treaps skew.\n    OnlineRectangle(Monoid op, std::uint64_t seed)\n\
    \        : op_(std::move(op)), identity_(op_.identity()), random_(seed),\n   \
    \       points_(Point{0, 0, identity_, 0}), inner_(Inner{identity_, 0}), outer_(Outer{})\
    \ {\n        outer_.prepare(1);\n        root_ = outer_.make({});\n    }\n\n \
    \   std::size_t size() const { return count_; }\n\n    std::optional<T> get(I\
    \ x, I y) const {\n        const auto path = locate(encode(x));\n        if (path.last\
    \ != depth) return std::nullopt;\n        const Id point = find(outer_[path.node.back()].tree,\
    \ encode(x), y);\n        if (!point) return std::nullopt;\n        return points_[point].value;\n\
    \    }\n\n    void assign(I x, I y, T value) {\n        const U key = encode(x);\n\
    \        auto path = locate(key);\n        Id point = path.last == depth ? find(outer_[path.node.back()].tree,\
    \ key, y) : 0;\n        Edit mode = Edit::replace;\n        if (point) points_[point].value\
    \ = std::move(value);\n        else {\n            // Grow all cell pools before\
    \ changing the data structure.\n            points_.prepare(1);\n            inner_.prepare(depth\
    \ + 1);\n            outer_.prepare(depth - path.last);\n            complete(path,\
    \ key);\n            point = points_.make({key, y, std::move(value), next_priority()});\n\
    \            mode = Edit::insert;\n            ++count_;\n        }\n        for\
    \ (Id i : path.node) outer_[i].tree = edit(outer_[i].tree, point, mode);\n   \
    \ }\n\n    bool erase(I x, I y) {\n        const U key = encode(x);\n        const\
    \ auto path = locate(key);\n        if (path.last != depth) return false;\n  \
    \      const Id point = find(outer_[path.node.back()].tree, key, y);\n       \
    \ if (!point) return false;\n        for (Id i : path.node) outer_[i].tree = edit(outer_[i].tree,\
    \ point, Edit::erase);\n        points_.drop(point);\n        --count_;\n    \
    \    for (int d = depth; d > 0 && !outer_[path.node[d]].tree; --d) {\n       \
    \     const Id i = path.node[d], prev = path.previous[d - 1];\n            Id&\
    \ link = prev ? outer_[prev].sibling : outer_[path.node[d - 1]].child;\n     \
    \       link = outer_[i].sibling;\n            outer_.drop(i);\n        }\n  \
    \      return true;\n    }\n\n    // Both endpoints are inclusive. Reversed ranges\
    \ return identity.\n    T fold(I xl, I xr, I yl, I yr) const {\n        T result\
    \ = identity_;\n        if (xl <= xr && yl <= yr) rect(root_, 0, 64, encode(xl),\
    \ encode(xr), yl, yr, result);\n        return result;\n    }\n};\n} // namespace\
    \ eez::fast\n#line 2 \"tests/online_rectangle.cpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#line 5 \"tests/online_rectangle.cpp\"\n#include <map>\n\nusing I\
    \ = std::int64_t;\nconstexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ntemplate<bool Prune>\nstruct Min {\n    using value_type = I;\n    static constexpr\
    \ bool idempotent = Prune;\n    I identity() const { return hi; }\n    I combine(I\
    \ a, I b) const { return std::min(a, b); }\n};\n\nstruct BitOr {\n    using value_type\
    \ = std::uint64_t;\n    static constexpr bool idempotent = true;\n    value_type\
    \ identity() const { return 0; }\n    value_type combine(value_type a, value_type\
    \ b) const { return a | b; }\n};\n\nstruct Small { // non-default-constructible\
    \ and deliberately not equality-comparable\n    I value;\n    explicit Small(I\
    \ v) : value(v) {}\n};\nstruct Sum {\n    using value_type = Small;\n    I mod;\n\
    \    Small identity() const { return Small(0); }\n    Small combine(Small a, Small\
    \ b) const { return Small((a.value + b.value) % mod); }\n};\n\nI scalar(I x) {\
    \ return x; }\nI scalar(std::uint64_t x) { return static_cast<I>(x); }\nI scalar(Small\
    \ x) { return x.value; }\n\ntemplate<class M>\nvoid check(M monoid) {\n    using\
    \ T = typename M::value_type;\n    std::mt19937_64 rng(23572);\n    for (int rep\
    \ = 0; rep < 100; ++rep) {\n        eez::fast::OnlineRectangle d(monoid, rng());\n\
    \        std::map<std::pair<I,I>, T> oracle;\n        for (int k = 0; k < 800;\
    \ ++k) {\n            I x = I(rng()%33)-16, y = I(rng()%33)-16;\n            if\
    \ (k % 7 == 0) x = lo;\n            if (k % 11 == 0) x = hi;\n            if (k\
    \ % 13 == 0) y = lo;\n            if (k % 17 == 0) y = hi;\n            if (rng()%3)\
    \ {\n                const T value = k%5 ? T(I(rng()%101)) : monoid.identity();\n\
    \                d.assign(x,y,value);\n                oracle.insert_or_assign(std::pair{x,y},value);\n\
    \                const auto got = d.get(x,y);\n                assert(got && scalar(*got)\
    \ == scalar(value));\n            } else {\n                const bool erased\
    \ = oracle.erase({x,y}) != 0;\n                assert(d.erase(x,y) == erased);\n\
    \                assert(!d.get(x,y));\n                assert(!d.erase(x,y));\n\
    \            }\n            if (k % 12 == 0 && !oracle.empty()) {\n          \
    \      auto it = oracle.begin();\n                auto [u,v] = it->first;\n  \
    \              d.assign(u,v,T(11));\n                it->second = T(11);\n   \
    \         }\n            I xl = I(rng()%50)-25, xr = I(rng()%50)-25, yl = I(rng()%50)-25,\
    \ yr = I(rng()%50)-25;\n            if (k % 3 == 0) xl = lo;\n            if (k\
    \ % 4 == 0) xr = hi;\n            if (k % 5 == 0) yl = lo;\n            if (k\
    \ % 6 == 0) yr = hi;\n            T expect = monoid.identity();\n            for\
    \ (auto [p,w] : oracle) if (xl <= p.first && p.first <= xr && yl <= p.second &&\
    \ p.second <= yr)\n                expect = monoid.combine(expect,w);\n      \
    \      assert(scalar(d.fold(xl,xr,yl,yr)) == scalar(expect));\n            assert(d.size()\
    \ == oracle.size());\n        }\n        for (auto [p,w] : oracle) assert(d.erase(p.first,p.second));\n\
    \        assert(d.size() == 0);\n        assert(scalar(d.fold(lo,hi,lo,hi)) ==\
    \ scalar(monoid.identity()));\n        for (auto [p,w] : oracle) d.assign(p.first,p.second,w);\n\
    \        assert(d.size() == oracle.size());\n        for (auto [p,w] : oracle)\
    \ {\n            const auto got = d.get(p.first,p.second);\n            assert(got\
    \ && scalar(*got) == scalar(w));\n        }\n    }\n}\n\nint main() {\n    check(Min<true>());\n\
    \    check(Min<false>());\n    check(Sum{103});\n    check(BitOr{});\n\n    //\
    \ An identity aggregate does not justify pruning in a general monoid:\n    //\
    \ (+4) + (-4) is zero, but the y subset {1} still has a nonzero sum.\n    const\
    \ auto sum = Sum{11};\n    eez::fast::OnlineRectangle d(sum, 16);\n    d.assign(0,1,Small(4));\n\
    \    d.assign(0,2,Small(7));\n    assert(d.fold(lo,hi,lo,hi).value == 0);\n  \
    \  assert(d.fold(lo,hi,1,1).value == 4);\n    d.assign(0,1,Small(0));\n    assert(d.size()==2\
    \ && d.get(0,1)->value==0);\n\n    eez::fast::OnlineRectangle zeros(Min<true>{});\n\
    \    zeros.assign(lo,hi,hi);\n    assert(zeros.get(lo,hi)==hi && !zeros.get(hi,lo));\n\
    \    assert(zeros.fold(lo,lo,hi,hi)==hi);\n    zeros.assign(hi,lo,23);\n    assert(zeros.fold(hi,hi,lo,lo)==23\
    \ && zeros.fold(hi,lo,lo,hi)==hi);\n    assert(zeros.erase(lo,hi));\n    assert(!zeros.get(lo,hi));\n\
    \n    // Dense x clusters, same y, and widely different signed branches.\n   \
    \ for (I x=-512;x<512;++x) zeros.assign(x,42,2*x);\n    for (I x=-512;x<512;++x)\
    \ assert(zeros.fold(x,x+1,42,42)==2*x);\n    for (I x=-512;x<512;++x) assert(zeros.erase(x,42));\n\
    \    assert(zeros.size()==1 && zeros.get(hi,lo)==23);\n}\n"
  code: "#include \"../fast/data-structure/OnlineRectangle.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <limits>\n#include <map>\n\nusing I = std::int64_t;\n\
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ntemplate<bool Prune>\nstruct Min {\n    using value_type = I;\n    static constexpr\
    \ bool idempotent = Prune;\n    I identity() const { return hi; }\n    I combine(I\
    \ a, I b) const { return std::min(a, b); }\n};\n\nstruct BitOr {\n    using value_type\
    \ = std::uint64_t;\n    static constexpr bool idempotent = true;\n    value_type\
    \ identity() const { return 0; }\n    value_type combine(value_type a, value_type\
    \ b) const { return a | b; }\n};\n\nstruct Small { // non-default-constructible\
    \ and deliberately not equality-comparable\n    I value;\n    explicit Small(I\
    \ v) : value(v) {}\n};\nstruct Sum {\n    using value_type = Small;\n    I mod;\n\
    \    Small identity() const { return Small(0); }\n    Small combine(Small a, Small\
    \ b) const { return Small((a.value + b.value) % mod); }\n};\n\nI scalar(I x) {\
    \ return x; }\nI scalar(std::uint64_t x) { return static_cast<I>(x); }\nI scalar(Small\
    \ x) { return x.value; }\n\ntemplate<class M>\nvoid check(M monoid) {\n    using\
    \ T = typename M::value_type;\n    std::mt19937_64 rng(23572);\n    for (int rep\
    \ = 0; rep < 100; ++rep) {\n        eez::fast::OnlineRectangle d(monoid, rng());\n\
    \        std::map<std::pair<I,I>, T> oracle;\n        for (int k = 0; k < 800;\
    \ ++k) {\n            I x = I(rng()%33)-16, y = I(rng()%33)-16;\n            if\
    \ (k % 7 == 0) x = lo;\n            if (k % 11 == 0) x = hi;\n            if (k\
    \ % 13 == 0) y = lo;\n            if (k % 17 == 0) y = hi;\n            if (rng()%3)\
    \ {\n                const T value = k%5 ? T(I(rng()%101)) : monoid.identity();\n\
    \                d.assign(x,y,value);\n                oracle.insert_or_assign(std::pair{x,y},value);\n\
    \                const auto got = d.get(x,y);\n                assert(got && scalar(*got)\
    \ == scalar(value));\n            } else {\n                const bool erased\
    \ = oracle.erase({x,y}) != 0;\n                assert(d.erase(x,y) == erased);\n\
    \                assert(!d.get(x,y));\n                assert(!d.erase(x,y));\n\
    \            }\n            if (k % 12 == 0 && !oracle.empty()) {\n          \
    \      auto it = oracle.begin();\n                auto [u,v] = it->first;\n  \
    \              d.assign(u,v,T(11));\n                it->second = T(11);\n   \
    \         }\n            I xl = I(rng()%50)-25, xr = I(rng()%50)-25, yl = I(rng()%50)-25,\
    \ yr = I(rng()%50)-25;\n            if (k % 3 == 0) xl = lo;\n            if (k\
    \ % 4 == 0) xr = hi;\n            if (k % 5 == 0) yl = lo;\n            if (k\
    \ % 6 == 0) yr = hi;\n            T expect = monoid.identity();\n            for\
    \ (auto [p,w] : oracle) if (xl <= p.first && p.first <= xr && yl <= p.second &&\
    \ p.second <= yr)\n                expect = monoid.combine(expect,w);\n      \
    \      assert(scalar(d.fold(xl,xr,yl,yr)) == scalar(expect));\n            assert(d.size()\
    \ == oracle.size());\n        }\n        for (auto [p,w] : oracle) assert(d.erase(p.first,p.second));\n\
    \        assert(d.size() == 0);\n        assert(scalar(d.fold(lo,hi,lo,hi)) ==\
    \ scalar(monoid.identity()));\n        for (auto [p,w] : oracle) d.assign(p.first,p.second,w);\n\
    \        assert(d.size() == oracle.size());\n        for (auto [p,w] : oracle)\
    \ {\n            const auto got = d.get(p.first,p.second);\n            assert(got\
    \ && scalar(*got) == scalar(w));\n        }\n    }\n}\n\nint main() {\n    check(Min<true>());\n\
    \    check(Min<false>());\n    check(Sum{103});\n    check(BitOr{});\n\n    //\
    \ An identity aggregate does not justify pruning in a general monoid:\n    //\
    \ (+4) + (-4) is zero, but the y subset {1} still has a nonzero sum.\n    const\
    \ auto sum = Sum{11};\n    eez::fast::OnlineRectangle d(sum, 16);\n    d.assign(0,1,Small(4));\n\
    \    d.assign(0,2,Small(7));\n    assert(d.fold(lo,hi,lo,hi).value == 0);\n  \
    \  assert(d.fold(lo,hi,1,1).value == 4);\n    d.assign(0,1,Small(0));\n    assert(d.size()==2\
    \ && d.get(0,1)->value==0);\n\n    eez::fast::OnlineRectangle zeros(Min<true>{});\n\
    \    zeros.assign(lo,hi,hi);\n    assert(zeros.get(lo,hi)==hi && !zeros.get(hi,lo));\n\
    \    assert(zeros.fold(lo,lo,hi,hi)==hi);\n    zeros.assign(hi,lo,23);\n    assert(zeros.fold(hi,hi,lo,lo)==23\
    \ && zeros.fold(hi,lo,lo,hi)==hi);\n    assert(zeros.erase(lo,hi));\n    assert(!zeros.get(lo,hi));\n\
    \n    // Dense x clusters, same y, and widely different signed branches.\n   \
    \ for (I x=-512;x<512;++x) zeros.assign(x,42,2*x);\n    for (I x=-512;x<512;++x)\
    \ assert(zeros.fold(x,x+1,42,42)==2*x);\n    for (I x=-512;x<512;++x) assert(zeros.erase(x,42));\n\
    \    assert(zeros.size()==1 && zeros.get(hi,lo)==23);\n}\n"
  dependsOn:
  - fast/data-structure/OnlineRectangle.hpp
  isVerificationFile: false
  path: tests/online_rectangle.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/online_rectangle.cpp
layout: document
redirect_from:
- /library/tests/online_rectangle.cpp
- /library/tests/online_rectangle.cpp.html
title: tests/online_rectangle.cpp
---
