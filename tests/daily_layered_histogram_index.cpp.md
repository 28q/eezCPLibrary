---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/LayeredHistogramIndex.hpp
    title: "\u5C11\u6570\u306E\u9AD8\u3055\u3067\u306E\u52D5\u7684\u30D2\u30B9\u30C8\
      \u30B0\u30E9\u30E0\u6700\u5927\u9577\u65B9\u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/LayeredHistogramIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LayeredHistogramIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass LayeredHistogramIndex {\n\
    \    using U = std::uint64_t;\n    using Height = std::uint32_t;\n    using Len\
    \ = std::uint32_t;\n\n    struct Run {\n        U count = 0;\n        Len prefix\
    \ = 0, suffix = 0, length = 0, begin = 0;\n        void offer(Len candidate,Len\
    \ start) {\n            if (candidate > length || (candidate == length && start\
    \ < begin)) {\n                length = candidate;\n                begin = start;\n\
    \            }\n        }\n    };\n    struct Summary {\n        Len length =\
    \ 0;\n        std::vector<Run> runs;\n        explicit Summary(unsigned k) : runs(k)\
    \ {}\n        void append(const Summary& b) {\n            for (std::size_t i\
    \ = 0; i < runs.size(); ++i) {\n                auto& x = runs[i];\n         \
    \       const auto& y = b.runs[i];\n                x.count += y.count+U(x.suffix)*y.prefix;\n\
    \                x.offer(y.length,length+y.begin);\n                x.offer(x.suffix+y.prefix,length-x.suffix);\n\
    \                x.prefix = x.prefix == length ? length+y.prefix : x.prefix;\n\
    \                x.suffix = y.suffix == b.length ? b.length+x.suffix : y.suffix;\n\
    \            }\n            length += b.length;\n        }\n    };\n\npublic:\n\
    \    struct Interval { std::size_t l,r; };\n    struct ThresholdResult { U count;\
    \ std::optional<Interval> longest; };\n    struct Rectangle { U area; std::size_t\
    \ l,r; Height height; };\n\n    explicit LayeredHistogramIndex(const std::vector<Height>&\
    \ values,\n            const std::vector<Height>& extra_heights = {},std::size_t\
    \ block_size = 32) {\n        if (!block_size) throw std::invalid_argument(\"\
    LayeredHistogramIndex block size\");\n        if (values.size() > std::numeric_limits<Len>::max())\n\
    \            throw std::length_error(\"LayeredHistogramIndex length\");\n    \
    \    std::set<Height> registered{0};\n        for (const auto* initial : {&values,&extra_heights})\n\
    \            for (const auto h : *initial) {\n                registered.insert(h);\n\
    \                if (registered.size() > 65) throw std::invalid_argument(\"LayeredHistogramIndex\
    \ levels\");\n            }\n        levels_.assign(registered.begin(),registered.end());\n\
    \        k_ = static_cast<unsigned>(levels_.size()-1);\n        a_.reserve(values.size());\n\
    \        for (const auto h : values) a_.push_back(code(h));\n        width_ =\
    \ std::min(block_size,std::max<std::size_t>(1,size()));\n        const std::size_t\
    \ blocks = size()/width_+(size()%width_ != 0);\n        while (base_ < blocks)\
    \ {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"LayeredHistogramIndex\
    \ tree\");\n            base_ *= 2;\n        }\n        tree_.reserve(2*base_);\n\
    \        for (std::size_t i = 0; i < 2*base_; ++i) tree_.emplace_back(k_);\n \
    \       for (std::size_t b = 0; b < blocks; ++b)\n            tree_[base_+b].sum\
    \ = build(edge(b),edge(b+1));\n        for (auto p = base_-1; p; --p) pull(p);\n\
    \    }\n\n    std::size_t size() const { return a_.size(); }\n\n    void clamp(std::size_t\
    \ l,std::size_t r,Height low,Height high) {\n        check(l,r);\n        const\
    \ auto a = code(low), b = code(high);\n        if (low > high) throw std::invalid_argument(\"\
    LayeredHistogramIndex clamp\");\n        if (l != r && (a != 0 || b != k_)) update(1,0,base_,l,r,a,b);\n\
    \    }\n    void chmin(std::size_t l,std::size_t r,Height high) { clamp(l,r,0,high);\
    \ }\n    void chmax(std::size_t l,std::size_t r,Height low) { clamp(l,r,low,levels_.back());\
    \ }\n    void assign(std::size_t l,std::size_t r,Height h) { clamp(l,r,h,h); }\n\
    \n    ThresholdResult at_least(std::size_t l,std::size_t r,Height threshold) {\n\
    \        check(l,r);\n        if (l == r || threshold > levels_.back()) return\
    \ {0,std::nullopt};\n        if (!threshold) return {all_count(static_cast<Len>(r-l)),Interval{l,r}};\n\
    \        const auto t = static_cast<std::size_t>(\n            std::lower_bound(levels_.begin(),levels_.end(),threshold)-levels_.begin()-1);\n\
    \        const auto s = query(l,r);\n        const auto& x = s.runs[t];\n    \
    \    if (!x.length) return {0,std::nullopt};\n        return {x.count,Interval{l+x.begin,l+x.begin+x.length}};\n\
    \    }\n\n    std::optional<Rectangle> largest_rectangle(std::size_t l,std::size_t\
    \ r) {\n        check(l,r);\n        if (l == r) return std::nullopt;\n      \
    \  const auto s = query(l,r);\n        std::optional<Rectangle> result;\n    \
    \    for (unsigned i = 0; i < k_; ++i) {\n            const auto& x = s.runs[i];\n\
    \            if (!x.length) continue;\n            const auto height = levels_[i+1];\n\
    \            const Rectangle candidate{U(height)*x.length,l+x.begin,l+x.begin+x.length,height};\n\
    \            if (!result || candidate.area > result->area ||\n               \
    \ (candidate.area == result->area &&\n                 std::tie(candidate.l,candidate.r,candidate.height)\
    \ <\n                 std::tie(result->l,result->r,result->height))) result =\
    \ candidate;\n        }\n        return result;\n    }\n\nprivate:\n    struct\
    \ Node {\n        explicit Node(unsigned k) : sum(k), high(k) {}\n        Summary\
    \ sum;\n        unsigned low = 0,high;\n    };\n    std::vector<Height> levels_;\n\
    \    std::vector<unsigned> a_;\n    unsigned k_ = 0;\n    std::size_t width_ =\
    \ 1,base_ = 1;\n    std::vector<Node> tree_;\n\n    static U all_count(Len n)\
    \ { return U(n)*(U(n)+1)/2; }\n\n    void check(std::size_t l,std::size_t r) const\
    \ {\n        if (l > r || r > size()) throw std::out_of_range(\"LayeredHistogramIndex\
    \ range\");\n    }\n    unsigned code(Height h) const {\n        const auto it\
    \ = std::lower_bound(levels_.begin(),levels_.end(),h);\n        if (it == levels_.end()\
    \ || *it != h) throw std::out_of_range(\"LayeredHistogramIndex unregistered height\"\
    );\n        return static_cast<unsigned>(it-levels_.begin());\n    }\n    std::size_t\
    \ edge(std::size_t block) const {\n        return block > size()/width_ ? size()\
    \ : block*width_;\n    }\n\n    Summary build(std::size_t start,std::size_t stop)\
    \ const {\n        Summary out(k_);\n        out.length = static_cast<Len>(stop-start);\n\
    \        for (unsigned t = 1; t <= k_; ++t) {\n            auto& run = out.runs[t-1];\n\
    \            for (auto i = start; i < stop; ++i) {\n                if (a_[i]\
    \ >= t) {\n                    ++run.suffix;\n                    const auto used\
    \ = static_cast<Len>(i-start+1);\n                    if (run.suffix == used)\
    \ ++run.prefix;\n                    run.count += run.suffix;\n              \
    \      run.offer(run.suffix,used-run.suffix);\n                } else run.suffix\
    \ = 0;\n            }\n        }\n        return out;\n    }\n    void pull(std::size_t\
    \ p) {\n        tree_[p].sum = tree_[2*p].sum;\n        tree_[p].sum.append(tree_[2*p+1].sum);\n\
    \    }\n    void apply(std::size_t p,unsigned low,unsigned high) {\n        auto&\
    \ node = tree_[p];\n        const auto len = node.sum.length;\n        for (unsigned\
    \ t = 0; t < low; ++t)\n            node.sum.runs[t] = Run{all_count(len),len,len,len,0};\n\
    \        for (unsigned t = high; t < k_; ++t) node.sum.runs[t] = {};\n       \
    \ node.low = std::clamp(node.low,low,high);\n        node.high = std::clamp(node.high,low,high);\n\
    \    }\n    void push(std::size_t p,std::size_t start,std::size_t stop) {\n  \
    \      auto& node = tree_[p];\n        if (node.low == 0 && node.high == k_) return;\n\
    \        if (p < base_) {\n            apply(2*p,node.low,node.high);\n      \
    \      apply(2*p+1,node.low,node.high);\n        } else {\n            for (auto\
    \ i = start; i < stop; ++i)\n                a_[i] = std::clamp(a_[i],node.low,node.high);\n\
    \        }\n        node.low = 0;\n        node.high = k_;\n    }\n    void update(std::size_t\
    \ p,std::size_t a,std::size_t b,std::size_t l,std::size_t r,\n               \
    \ unsigned low,unsigned high) {\n        const auto start = edge(a),stop = edge(b);\n\
    \        if (r <= start || stop <= l) return;\n        if (l <= start && stop\
    \ <= r) {\n            apply(p,low,high);\n            return;\n        }\n  \
    \      push(p,start,stop);\n        if (p >= base_) {\n            for (auto i\
    \ = std::max(l,start); i < std::min(r,stop); ++i)\n                a_[i] = std::clamp(a_[i],low,high);\n\
    \            tree_[p].sum = build(start,stop);\n        } else {\n           \
    \ const auto m = a+(b-a)/2;\n            update(2*p,a,m,l,r,low,high);\n     \
    \       update(2*p+1,m,b,l,r,low,high);\n            pull(p);\n        }\n   \
    \ }\n    void visit(std::size_t p,std::size_t a,std::size_t b,std::size_t l,std::size_t\
    \ r,Summary& out) {\n        const auto start = edge(a),stop = edge(b);\n    \
    \    if (r <= start || stop <= l) return;\n        if (l <= start && stop <= r)\
    \ {\n            out.append(tree_[p].sum);\n            return;\n        }\n \
    \       push(p,start,stop);\n        if (p >= base_) out.append(build(std::max(l,start),std::min(r,stop)));\n\
    \        else {\n            const auto m = a+(b-a)/2;\n            visit(2*p,a,m,l,r,out);\n\
    \            visit(2*p+1,m,b,l,r,out);\n        }\n    }\n    Summary query(std::size_t\
    \ l,std::size_t r) {\n        Summary out(k_);\n        visit(1,0,base_,l,r,out);\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_layered_histogram_index.cpp\"\
    \n#include <cassert>\n#line 7 \"tests/daily_layered_histogram_index.cpp\"\n#include\
    \ <random>\n#line 10 \"tests/daily_layered_histogram_index.cpp\"\n\nusing eez::daily::LayeredHistogramIndex;\n\
    using H = std::uint32_t;\nusing U = std::uint64_t;\nconstexpr H top = std::numeric_limits<H>::max();\n\
    \nvoid verify(LayeredHistogramIndex& ds,const std::vector<H>& a,std::size_t l,std::size_t\
    \ r,H h) {\n    std::optional<std::tuple<std::size_t,std::size_t,H>> best;\n \
    \   U area = 0, count = 0;\n    std::size_t longest = 0, start = l;\n    for (auto\
    \ i = l; i < r; ++i) {\n        H low = top;\n        for (auto j = i; j < r;\
    \ ++j) {\n            low = std::min(low,a[j]);\n            const auto len =\
    \ j+1-i;\n            if (low >= h) {\n                ++count;\n            \
    \    if (len > longest) longest = len,start = i;\n            }\n            const\
    \ U candidate = U(low)*len;\n            const auto witness = std::tuple{i,j+1,low};\n\
    \            if (candidate && (!best || area < candidate || (area == candidate\
    \ && witness < *best)))\n                area = candidate,best = witness;\n  \
    \      }\n    }\n    const auto got = ds.at_least(l,r,h);\n    assert(got.count\
    \ == count && bool(got.longest) == bool(longest));\n    if (longest) assert(got.longest->l\
    \ == start && got.longest->r == start+longest);\n    const auto rect = ds.largest_rectangle(l,r);\n\
    \    assert(bool(rect) == bool(best));\n    if (rect) {\n        assert(rect->area\
    \ == area);\n        assert((std::tuple{rect->l,rect->r,rect->height} == *best));\n\
    \    }\n}\n\nint main() {\n    for (unsigned code = 0; code < 729; ++code) {\n\
    \        std::vector<H> a(6);\n        auto m = code;\n        for (auto& h :\
    \ a) h = m%3, m /= 3;\n        LayeredHistogramIndex ds(a,{1,2},1+code%7);\n \
    \       for (std::size_t l = 0; l <= a.size(); ++l)\n            for (std::size_t\
    \ r = l; r <= a.size(); ++r)\n                for (H threshold = 0; threshold\
    \ < 4; ++threshold) verify(ds,a,l,r,threshold);\n    }\n    const std::vector<H>\
    \ levels{0,1,3,7,8,10,900,top-2,top};\n    std::mt19937 gen(64333889);\n    for\
    \ (unsigned t = 0; t < 510; ++t) {\n        const std::size_t n = gen()%80;\n\
    \        std::vector<H> a(n);\n        for (auto& h : a) h = levels[gen()%levels.size()];\n\
    \        LayeredHistogramIndex ds(a,levels,1+gen()%23);\n        for (unsigned\
    \ i = 0; i < 110; ++i) {\n            auto l = gen()%(n+1), r = gen()%(n+1);\n\
    \            if (l > r) std::swap(l,r);\n            if (i%9 == 0) l = 0, r =\
    \ n;\n            H x = levels[gen()%levels.size()],y = levels[gen()%levels.size()];\n\
    \            if (y < x) std::swap(x,y);\n            if (i%4 == 0) ds.clamp(l,r,x,y);\n\
    \            if (i%4 == 1) ds.chmin(l,r,y), x = 0;\n            if (i%4 == 2)\
    \ ds.chmax(l,r,x), y = top;\n            if (i%4 == 3) ds.assign(l,r,x), y = x;\n\
    \            for (auto j = l; j < r; ++j) a[j] = std::clamp(a[j],x,y);\n     \
    \       if (i%2 == 0) {\n                l = gen()%(n+1); r = gen()%(n+1);\n \
    \               if (l > r) std::swap(l,r);\n            }\n            verify(ds,a,l,r,i%3\
    \ == 0 ? gen()%20 : levels[gen()%levels.size()]);\n        }\n    }\n    LayeredHistogramIndex\
    \ zero({0,0,0});\n    assert(!zero.largest_rectangle(0,3));\n    assert(zero.at_least(0,3,0).count\
    \ == 6);\n    try { zero.chmax(0,3,4); assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n    try { (void)zero.at_least(3,4,0); assert(false); }\n    catch (const\
    \ std::out_of_range&) {}\n\n    std::vector<H> levels64;\n    for (H k = 1; k\
    \ <= 64; ++k) levels64.push_back(k);\n    LayeredHistogramIndex many_levels(levels64,{},7);\n\
    \    verify(many_levels,levels64,0,64,33);\n    many_levels.clamp(4,60,32,48);\n\
    \    for (std::size_t i = 4; i < 60; ++i) levels64[i] = std::clamp(levels64[i],H{32},H{48});\n\
    \    verify(many_levels,levels64,0,64,64);\n    std::vector<H> too_many;\n   \
    \ for (H k = 1; k <= 65; ++k) too_many.push_back(k);\n    try { (void)LayeredHistogramIndex(too_many);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    const std::size_t\
    \ n = 155000;\n    LayeredHistogramIndex high(std::vector<H>(n,top), {1,2}, 32);\n\
    \    assert(high.largest_rectangle(0,n)->area == U(top)*n);\n    high.chmin(0,n,2);\n\
    \    high.assign(2000,n-3000,1);\n    high.chmax(5000,n-4000,2);\n    auto left\
    \ = high.at_least(0,n,2);\n    const auto triangle = [](U p) { return p*(p+1)/2;\
    \ };\n    assert(left.count == triangle(2000)+triangle(n-9000)+triangle(3000));\n\
    \    assert(left.longest->l == 5000 && left.longest->r == n-4000);\n    auto rect\
    \ = high.largest_rectangle(0,n);\n    assert(rect->area == 2*(n-9000));\n    assert(rect->l\
    \ == 5000 && rect->r == n-4000);\n}\n"
  code: "#include \"../daily/data-structure/LayeredHistogramIndex.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <random>\n#include <tuple>\n#include <vector>\n\nusing\
    \ eez::daily::LayeredHistogramIndex;\nusing H = std::uint32_t;\nusing U = std::uint64_t;\n\
    constexpr H top = std::numeric_limits<H>::max();\n\nvoid verify(LayeredHistogramIndex&\
    \ ds,const std::vector<H>& a,std::size_t l,std::size_t r,H h) {\n    std::optional<std::tuple<std::size_t,std::size_t,H>>\
    \ best;\n    U area = 0, count = 0;\n    std::size_t longest = 0, start = l;\n\
    \    for (auto i = l; i < r; ++i) {\n        H low = top;\n        for (auto j\
    \ = i; j < r; ++j) {\n            low = std::min(low,a[j]);\n            const\
    \ auto len = j+1-i;\n            if (low >= h) {\n                ++count;\n \
    \               if (len > longest) longest = len,start = i;\n            }\n \
    \           const U candidate = U(low)*len;\n            const auto witness =\
    \ std::tuple{i,j+1,low};\n            if (candidate && (!best || area < candidate\
    \ || (area == candidate && witness < *best)))\n                area = candidate,best\
    \ = witness;\n        }\n    }\n    const auto got = ds.at_least(l,r,h);\n   \
    \ assert(got.count == count && bool(got.longest) == bool(longest));\n    if (longest)\
    \ assert(got.longest->l == start && got.longest->r == start+longest);\n    const\
    \ auto rect = ds.largest_rectangle(l,r);\n    assert(bool(rect) == bool(best));\n\
    \    if (rect) {\n        assert(rect->area == area);\n        assert((std::tuple{rect->l,rect->r,rect->height}\
    \ == *best));\n    }\n}\n\nint main() {\n    for (unsigned code = 0; code < 729;\
    \ ++code) {\n        std::vector<H> a(6);\n        auto m = code;\n        for\
    \ (auto& h : a) h = m%3, m /= 3;\n        LayeredHistogramIndex ds(a,{1,2},1+code%7);\n\
    \        for (std::size_t l = 0; l <= a.size(); ++l)\n            for (std::size_t\
    \ r = l; r <= a.size(); ++r)\n                for (H threshold = 0; threshold\
    \ < 4; ++threshold) verify(ds,a,l,r,threshold);\n    }\n    const std::vector<H>\
    \ levels{0,1,3,7,8,10,900,top-2,top};\n    std::mt19937 gen(64333889);\n    for\
    \ (unsigned t = 0; t < 510; ++t) {\n        const std::size_t n = gen()%80;\n\
    \        std::vector<H> a(n);\n        for (auto& h : a) h = levels[gen()%levels.size()];\n\
    \        LayeredHistogramIndex ds(a,levels,1+gen()%23);\n        for (unsigned\
    \ i = 0; i < 110; ++i) {\n            auto l = gen()%(n+1), r = gen()%(n+1);\n\
    \            if (l > r) std::swap(l,r);\n            if (i%9 == 0) l = 0, r =\
    \ n;\n            H x = levels[gen()%levels.size()],y = levels[gen()%levels.size()];\n\
    \            if (y < x) std::swap(x,y);\n            if (i%4 == 0) ds.clamp(l,r,x,y);\n\
    \            if (i%4 == 1) ds.chmin(l,r,y), x = 0;\n            if (i%4 == 2)\
    \ ds.chmax(l,r,x), y = top;\n            if (i%4 == 3) ds.assign(l,r,x), y = x;\n\
    \            for (auto j = l; j < r; ++j) a[j] = std::clamp(a[j],x,y);\n     \
    \       if (i%2 == 0) {\n                l = gen()%(n+1); r = gen()%(n+1);\n \
    \               if (l > r) std::swap(l,r);\n            }\n            verify(ds,a,l,r,i%3\
    \ == 0 ? gen()%20 : levels[gen()%levels.size()]);\n        }\n    }\n    LayeredHistogramIndex\
    \ zero({0,0,0});\n    assert(!zero.largest_rectangle(0,3));\n    assert(zero.at_least(0,3,0).count\
    \ == 6);\n    try { zero.chmax(0,3,4); assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n    try { (void)zero.at_least(3,4,0); assert(false); }\n    catch (const\
    \ std::out_of_range&) {}\n\n    std::vector<H> levels64;\n    for (H k = 1; k\
    \ <= 64; ++k) levels64.push_back(k);\n    LayeredHistogramIndex many_levels(levels64,{},7);\n\
    \    verify(many_levels,levels64,0,64,33);\n    many_levels.clamp(4,60,32,48);\n\
    \    for (std::size_t i = 4; i < 60; ++i) levels64[i] = std::clamp(levels64[i],H{32},H{48});\n\
    \    verify(many_levels,levels64,0,64,64);\n    std::vector<H> too_many;\n   \
    \ for (H k = 1; k <= 65; ++k) too_many.push_back(k);\n    try { (void)LayeredHistogramIndex(too_many);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n\n    const std::size_t\
    \ n = 155000;\n    LayeredHistogramIndex high(std::vector<H>(n,top), {1,2}, 32);\n\
    \    assert(high.largest_rectangle(0,n)->area == U(top)*n);\n    high.chmin(0,n,2);\n\
    \    high.assign(2000,n-3000,1);\n    high.chmax(5000,n-4000,2);\n    auto left\
    \ = high.at_least(0,n,2);\n    const auto triangle = [](U p) { return p*(p+1)/2;\
    \ };\n    assert(left.count == triangle(2000)+triangle(n-9000)+triangle(3000));\n\
    \    assert(left.longest->l == 5000 && left.longest->r == n-4000);\n    auto rect\
    \ = high.largest_rectangle(0,n);\n    assert(rect->area == 2*(n-9000));\n    assert(rect->l\
    \ == 5000 && rect->r == n-4000);\n}\n"
  dependsOn:
  - daily/data-structure/LayeredHistogramIndex.hpp
  isVerificationFile: false
  path: tests/daily_layered_histogram_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_layered_histogram_index.cpp
layout: document
redirect_from:
- /library/tests/daily_layered_histogram_index.cpp
- /library/tests/daily_layered_histogram_index.cpp.html
title: tests/daily_layered_histogram_index.cpp
---
