---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':warning:'
    path: fast/optimization/DominanceDownset.hpp
    title: "\u4E8C\u6B21\u5143\u5EA7\u6A19\u306E\u534A\u9806\u5E8F\u306B\u304A\u3051\
      \u308B\u6700\u5927\u91CD\u307F\u4E0B\u65B9\u9589\u96C6\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/DominanceDownset.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/DominanceDownset.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/data-structure/LazySegmentTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n\n// compose(newer, older) applies\
    \ older first, then newer.\ntemplate<class S, class F, class Op, class Mapping,\
    \ class Compose>\nclass LazySegmentTree {\n    using I = std::size_t;\n    I n_,\
    \ base_;\n    S identity_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Mapping map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<S>\
    \ tree_;\n    std::vector<std::optional<F>> lazy_;\n\n    void pull(I k) { tree_[k]\
    \ = op_(tree_[2 * k], tree_[2 * k + 1]); }\n    void cover(I k, const F& f) {\n\
    \        tree_[k] = map_(f, tree_[k]);\n        if (k < base_) {\n           \
    \ if (lazy_[k]) lazy_[k] = compose_(f, *lazy_[k]);\n            else lazy_[k]\
    \ = f;\n        }\n    }\n    void push(I k) {\n        if (!lazy_[k]) return;\n\
    \        cover(2 * k, *lazy_[k]);\n        cover(2 * k + 1, *lazy_[k]);\n    \
    \    lazy_[k].reset();\n    }\n    void check(I l, I r) const {\n        if (l\
    \ > r || r > n_) throw std::out_of_range(\"lazy segment tree range\");\n    }\n\
    \    void edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <= a || b\
    \ <= l) return;\n        if (l <= a && b <= r) { cover(k, f); return; }\n    \
    \    push(k);\n        const I m = a + (b - a) / 2;\n        edit(2 * k, a, m,\
    \ l, r, f);\n        edit(2 * k + 1, m, b, l, r, f);\n        pull(k);\n    }\n\
    \    S query(I k, I a, I b, I l, I r) {\n        if (r <= a || b <= l) return\
    \ identity_;\n        if (l <= a && b <= r) return tree_[k];\n        push(k);\n\
    \        const I m = a + (b - a) / 2;\n        S left = query(2 * k, a, m, l,\
    \ r);\n        return op_(left, query(2 * k + 1, m, b, l, r));\n    }\n    I leaf(I\
    \ i) {\n        for (I k = 1, a = 0, b = base_; k < base_;) {\n            push(k);\n\
    \            const I m = a + (b - a) / 2;\n            if (i < m) { k *= 2; b\
    \ = m; }\n            else { k = 2 * k + 1; a = m; }\n        }\n        return\
    \ base_ + i;\n    }\n    template<bool Forward, class Pred>\n    std::optional<I>\
    \ search(I k, I a, I b, I cut, S& acc, const Pred& ok) {\n        if constexpr\
    \ (Forward) { if (b <= cut || a >= n_) return std::nullopt; }\n        else {\
    \ if (a >= cut) return std::nullopt; }\n        if ((Forward && cut <= a && b\
    \ <= n_) || (!Forward && b <= cut)) {\n            S next = Forward ? op_(acc,\
    \ tree_[k]) : op_(tree_[k], acc);\n            if (ok(next)) { acc = std::move(next);\
    \ return std::nullopt; }\n            if (b - a == 1) return Forward ? a : b;\n\
    \        }\n        push(k);\n        const I m = a + (b - a) / 2;\n        if\
    \ constexpr (Forward) {\n            if (auto z = search<true>(2 * k, a, m, cut,\
    \ acc, ok)) return z;\n            return search<true>(2 * k + 1, m, b, cut, acc,\
    \ ok);\n        } else {\n            if (auto z = search<false>(2 * k + 1, m,\
    \ b, cut, acc, ok)) return z;\n            return search<false>(2 * k, a, m, cut,\
    \ acc, ok);\n        }\n    }\n\npublic:\n    LazySegmentTree(I n, S identity,\
    \ Op op, Mapping mapping, Compose compose)\n        : n_(n), base_(segment_tree_detail::leaves(n)),\
    \ identity_(std::move(identity)),\n          op_(std::move(op)), map_(std::move(mapping)),\
    \ compose_(std::move(compose)),\n          tree_(2 * base_, identity_), lazy_(base_)\
    \ {}\n    LazySegmentTree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose)\n        : LazySegmentTree(a.size(), std::move(identity), std::move(op),\n\
    \                          std::move(mapping), std::move(compose)) {\n       \
    \ for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n        for\
    \ (I k = base_; --k;) pull(k);\n    }\n    I size() const noexcept { return n_;\
    \ }\n    S get(I i) {\n        if (i >= n_) throw std::out_of_range(\"lazy segment\
    \ tree index\");\n        return tree_[leaf(i)];\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\"\
    );\n        I k = leaf(i);\n        tree_[k] = std::move(value);\n        while\
    \ (k >>= 1) pull(k);\n    }\n    void apply(I l, I r, const F& f) { check(l, r);\
    \ if (l != r) edit(1, 0, base_, l, r, f); }\n    void apply(I i, const F& f) {\n\
    \        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\");\n\
    \        apply(i, i + 1, f);\n    }\n    S fold(I l, I r) { check(l, r); return\
    \ l == r ? identity_ : query(1, 0, base_, l, r); }\n    S all_fold() const { return\
    \ tree_[1]; }\n    template<class Pred>\n    I max_right(I l, Pred ok) {\n   \
    \     check(l, n_);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    lazy segment tree predicate\");\n        S acc = identity_;\n        return search<true>(1,\
    \ 0, base_, l, acc, ok).value_or(n_);\n    }\n    template<class Pred>\n    I\
    \ min_left(I r, Pred ok) {\n        check(0, r);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"lazy segment tree predicate\");\n        S acc\
    \ = identity_;\n        return search<false>(1, 0, base_, r, acc, ok).value_or(0);\n\
    \    }\n};\n\n\ntemplate<class F, class S, class Op, class Mapping, class Compose>\n\
    auto make_lazy_segment_tree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose) {\n    return LazySegmentTree<S, F, Op, Mapping, Compose>(std::move(a),\
    \ std::move(identity),\n        std::move(op), std::move(mapping), std::move(compose));\n\
    }\n\n} // namespace eez::daily\n#line 4 \"fast/optimization/DominanceDownset.hpp\"\
    \n#include <algorithm>\n#line 6 \"fast/optimization/DominanceDownset.hpp\"\n#include\
    \ <cstdint>\n#line 8 \"fast/optimization/DominanceDownset.hpp\"\n#include <numeric>\n\
    #line 10 \"fast/optimization/DominanceDownset.hpp\"\n#include <span>\n#line 12\
    \ \"fast/optimization/DominanceDownset.hpp\"\n#include <tuple>\n#line 14 \"fast/optimization/DominanceDownset.hpp\"\
    \n\nnamespace eez::fast {\n\nclass DominanceDownset {\npublic:\n    using I=std::int64_t;\n\
    \    using Wide=__int128_t;\n    enum class Requirement { free,include,exclude\
    \ };\n    struct Point { I x,y,weight; Requirement rule=Requirement::free; };\n\
    \    struct Step { I x; std::optional<I> max_y; };\n    struct Result {\n    \
    \    Wide weight=0;\n        std::vector<int> included;\n        std::vector<Step>\
    \ staircase;\n    };\n\nprivate:\n    using W=Wide;\n    struct Tag { bool assign;\
    \ W value; };\n    struct Block { int l,r; W value; };\n    struct Clip { int\
    \ l,r,to; };\n    struct Column { int l,r; std::size_t first,last; };\n\npublic:\n\
    \    // If a point is included, every point weakly southwest of it is included.\n\
    \    // Among optimal sets, return the unique inclusion-minimal one.\n    static\
    \ std::optional<Result> solve(std::span<const Point> points) {\n        if(points.size()>=std::size_t(std::numeric_limits<int>::max())/2)\n\
    \            throw std::length_error(\"dominance downset size\");\n        if(points.empty())return\
    \ Result{};\n        const int n=static_cast<int>(points.size());\n        std::vector<int>\
    \ order(n);\n        std::iota(order.begin(),order.end(),0);\n        std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){\n            return std::tuple{points[a].x,points[a].y,a}<std::tuple{points[b].x,points[b].y,b};\n\
    \        });\n        std::vector<I> ys;\n        ys.reserve(points.size());\n\
    \        for(auto p:points){\n            if(p.rule!=Requirement::free&&p.rule!=Requirement::include&&p.rule!=Requirement::exclude)\n\
    \                throw std::invalid_argument(\"invalid dominance downset requirement\"\
    );\n            ys.push_back(p.y);\n        }\n        std::sort(ys.begin(),ys.end());\n\
    \        ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n        int cap=static_cast<int>(ys.size());\n\
    \        constexpr W inf=W(1)<<120;\n        auto state=eez::daily::make_lazy_segment_tree<Tag>(std::vector<W>(ys.size()+1),inf,\n\
    \            [](W a,W b){return std::min(a,b);},\n            [](Tag t,W z){return\
    \ z==inf?inf:t.assign?t.value:z+t.value;},\n            [](Tag newer,Tag older){\n\
    \                if(newer.assign)return newer;\n                older.value+=newer.value;\n\
    \                return older;\n            });\n        std::vector<Block> row;\n\
    \        std::vector<Clip> clipped;\n        std::vector<Column> columns;\n  \
    \      for(int l=0;l<n;){\n            const I x=points[order[l]].x;\n       \
    \     int r=l,prev=0,low=0;\n            W sum=0;\n            row.clear();\n\
    \            while(r<n&&points[order[r]].x==x){\n                const I y=points[order[r]].y;\n\
    \                const int h=1+static_cast<int>(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \                row.push_back({prev,h,sum});\n                do{\n         \
    \           const auto p=points[order[r++]];\n                    sum+=p.weight;\n\
    \                    if(p.rule==Requirement::include)low=std::max(low,h);\n  \
    \                  else if(p.rule==Requirement::exclude)cap=std::min(cap,h-1);\n\
    \                }while(r<n&&points[order[r]].x==x&&points[order[r]].y==y);\n\
    \                prev=h;\n            }\n            row.push_back({prev,static_cast<int>(ys.size())+1,sum});\n\
    \            if(low>cap)return std::nullopt;\n            const auto first=clipped.size();\n\
    \            bool has_right=false;\n            int source=low;\n            W\
    \ right=0;\n            for(std::size_t j=row.size();j--;){\n                const\
    \ int a=std::max(low,row[j].l),b=std::min(cap+1,row[j].r);\n                if(a>=b)continue;\n\
    \                if(row[j].value)state.apply(a,b,{false,row[j].value});\n    \
    \            if(has_right&&state.get(b-1)<right){\n                    const int\
    \ t=static_cast<int>(state.max_right(a,[&](W z){return z>=right;}));\n       \
    \             state.apply(t,b,{true,right});\n                    clipped.push_back({t,b,source});\n\
    \                    if(t==a)continue;\n                }\n                //\
    \ Equal values keep the earlier cutoff, not the one to the right.\n          \
    \      right=state.get(a);\n                source=a;\n                has_right=true;\n\
    \            }\n            if(low){\n                state.apply(0,low,{true,right});\n\
    \                clipped.push_back({0,low,source});\n            }\n         \
    \   std::reverse(clipped.begin()+first,clipped.end());\n            columns.push_back({l,r,first,clipped.size()});\n\
    \            l=r;\n        }\n\n        Result out;\n        out.weight=state.get(0);\n\
    \        out.staircase.resize(columns.size());\n        std::vector<bool> take(n);\n\
    \        int t=0;\n        for(std::size_t j=columns.size();j--;){\n         \
    \   const auto c=columns[j];\n            const auto a=clipped.begin()+c.first,b=clipped.begin()+c.last;\n\
    \            auto z=std::upper_bound(a,b,t,[](int x,Clip v){return x<v.l;});\n\
    \            if(z!=a&&t<(z-1)->r)t=(z-1)->to;\n            auto& step=out.staircase[j];\n\
    \            step.x=points[order[c.l]].x;\n            if(t){\n              \
    \  step.max_y=ys[t-1];\n                for(int i=c.l;i<c.r&&points[order[i]].y<=*step.max_y;++i)take[order[i]]=true;\n\
    \            }\n        }\n        for(int i=0;i<n;++i)if(take[i])out.included.push_back(i);\n\
    \        return out;\n    }\n};\n\n} // namespace eez::fast\n#line 3 \"benchmarks/dominance_downset.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <chrono>\n#line 7 \"benchmarks/dominance_downset.cpp\"\
    \n#include <cstdlib>\n#include <iostream>\n#line 11 \"benchmarks/dominance_downset.cpp\"\
    \n#include <random>\n#line 14 \"benchmarks/dominance_downset.cpp\"\nusing S=eez::fast::DominanceDownset;\n\
    using P=S::Point;\nusing R=S::Requirement;\nusing I=S::I;\nusing C=std::chrono::steady_clock;\n\
    \nstatic std::optional<I> dense(const std::vector<P>& p){\n    constexpr I impossible=std::numeric_limits<I>::min()/4;\n\
    \    struct Row {I x;int y;I weight;R code;};\n    std::vector<I> ys;\n    ys.reserve(p.size());\n\
    \    for(auto a:p)ys.push_back(a.y);\n    std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    const int m=static_cast<int>(ys.size());\n    std::vector<Row> rows;\n  \
    \  rows.reserve(p.size());\n    for(auto a:p)rows.push_back({a.x,1+int(std::lower_bound(ys.begin(),ys.end(),a.y)-ys.begin()),a.weight,a.rule});\n\
    \    std::sort(rows.begin(),rows.end(),[](Row a,Row b){return std::pair{a.x,a.y}<std::pair{b.x,b.y};});\n\
    \    std::vector<I> dp(std::size_t(m)+1);\n    for(std::size_t l=0;l<rows.size();){\n\
    \        std::size_t r=l;\n        int lo=0,hi=m;\n        while(r<rows.size()&&rows[r].x==rows[l].x){\n\
    \            if(rows[r].code==R::include)lo=std::max(lo,rows[r].y);\n        \
    \    if(rows[r].code==R::exclude)hi=std::min(hi,rows[r].y-1);\n            ++r;\n\
    \        }\n        if(lo>hi)return std::nullopt;\n        std::size_t z=l;\n\
    \        I reward=0;\n        for(int y=0;y<=m;++y){\n            while(z<r&&rows[z].y==y)reward+=rows[z++].weight;\n\
    \            dp[y]=lo<=y&&y<=hi&&dp[y]!=impossible?dp[y]+reward:impossible;\n\
    \        }\n        for(int y=m;y--;)dp[y]=std::max(dp[y],dp[y+1]);\n        l=r;\n\
    \    }\n    return dp[0]==impossible?std::nullopt:std::optional{dp[0]};\n}\nstatic\
    \ void verify(const std::vector<P>& p,const S::Result& r){\n    std::vector<bool>\
    \ used(p.size());\n    I s=0;\n    for(int i:r.included){assert(!used[i]);used[i]=true;s+=p[i].weight;}\n\
    \    assert(s==r.weight);\n    for(std::size_t i=1;i<r.staircase.size();++i){\n\
    \        assert(r.staircase[i-1].x<r.staircase[i].x);\n        assert(r.staircase[i-1].max_y>=r.staircase[i].max_y);\n\
    \    }\n    for(std::size_t i=0;i<p.size();i++){\n        auto z=std::lower_bound(r.staircase.begin(),r.staircase.end(),p[i].x,\n\
    \                                 [](const auto& a,I b){return a.x<b;});\n   \
    \     assert(z!=r.staircase.end()&&z->x==p[i].x);\n        assert(used[i]==(z->max_y&&p[i].y<=*z->max_y));\n\
    \        if(p[i].rule==R::include)assert(used[i]);\n        if(p[i].rule==R::exclude)assert(!used[i]);\n\
    \    }\n}\nint main(){\n    std::mt19937_64 rng(16988972);\n    for(auto[n,x,y,mode]:{std::tuple{14000,14000,14000,0},{10000,10000,10000,1},\n\
    \                          {24000,900,360,2},{90000,300,300,3},{64,64,64,4}}){\n\
    \        std::vector<P> p;\n        for(int j=0;j<n;j++){\n            const I\
    \ a=mode==0||mode==1?j:I(rng()%x);\n            const I b=mode==0?I((j*7381u)%unsigned(y)):I(rng()%y);\n\
    \            R rule=R::free;\n            if(mode==1&&j%29==0)rule=a+b<n?R::include:R::exclude;\n\
    \            p.push_back({a,b,I(rng()%2001)-1000,rule});\n        }\n        std::shuffle(p.begin(),p.end(),rng);\n\
    \        const auto expected=dense(p);\n        assert(expected);\n        std::array<std::vector<double>,2>\
    \ time;\n        for(int j=0;j<5;j++)for(int k=0;k<2;k++){\n            const\
    \ int method=(j+k)%2;\n            const auto start=C::now();\n            if(method==0){\n\
    \                const auto out=dense(p);\n                const auto end=C::now();\n\
    \                assert(out==expected);\n                time[method].push_back(std::chrono::duration<double,std::milli>(end-start).count());\n\
    \            }else{\n                const auto out=S::solve(p);\n           \
    \     const auto end=C::now();\n                assert(out&&out->weight==*expected);\n\
    \                verify(p,*out);\n                time[method].push_back(std::chrono::duration<double,std::milli>(end-start).count());\n\
    \            }\n        }\n        for(auto& a:time)std::sort(a.begin(),a.end());\n\
    \        std::cout<<\"mode \"<<mode<<\" n \"<<n<<\" dense/segment-tree \"\n  \
    \               <<time[0][2]<<\"/\"<<time[1][2]<<\"ms\\n\"<<std::flush;\n    }\n\
    }\n"
  code: "#include \"../fast/optimization/DominanceDownset.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <chrono>\n#include <cstdint>\n\
    #include <cstdlib>\n#include <iostream>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <tuple>\n#include <vector>\nusing S=eez::fast::DominanceDownset;\n\
    using P=S::Point;\nusing R=S::Requirement;\nusing I=S::I;\nusing C=std::chrono::steady_clock;\n\
    \nstatic std::optional<I> dense(const std::vector<P>& p){\n    constexpr I impossible=std::numeric_limits<I>::min()/4;\n\
    \    struct Row {I x;int y;I weight;R code;};\n    std::vector<I> ys;\n    ys.reserve(p.size());\n\
    \    for(auto a:p)ys.push_back(a.y);\n    std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    const int m=static_cast<int>(ys.size());\n    std::vector<Row> rows;\n  \
    \  rows.reserve(p.size());\n    for(auto a:p)rows.push_back({a.x,1+int(std::lower_bound(ys.begin(),ys.end(),a.y)-ys.begin()),a.weight,a.rule});\n\
    \    std::sort(rows.begin(),rows.end(),[](Row a,Row b){return std::pair{a.x,a.y}<std::pair{b.x,b.y};});\n\
    \    std::vector<I> dp(std::size_t(m)+1);\n    for(std::size_t l=0;l<rows.size();){\n\
    \        std::size_t r=l;\n        int lo=0,hi=m;\n        while(r<rows.size()&&rows[r].x==rows[l].x){\n\
    \            if(rows[r].code==R::include)lo=std::max(lo,rows[r].y);\n        \
    \    if(rows[r].code==R::exclude)hi=std::min(hi,rows[r].y-1);\n            ++r;\n\
    \        }\n        if(lo>hi)return std::nullopt;\n        std::size_t z=l;\n\
    \        I reward=0;\n        for(int y=0;y<=m;++y){\n            while(z<r&&rows[z].y==y)reward+=rows[z++].weight;\n\
    \            dp[y]=lo<=y&&y<=hi&&dp[y]!=impossible?dp[y]+reward:impossible;\n\
    \        }\n        for(int y=m;y--;)dp[y]=std::max(dp[y],dp[y+1]);\n        l=r;\n\
    \    }\n    return dp[0]==impossible?std::nullopt:std::optional{dp[0]};\n}\nstatic\
    \ void verify(const std::vector<P>& p,const S::Result& r){\n    std::vector<bool>\
    \ used(p.size());\n    I s=0;\n    for(int i:r.included){assert(!used[i]);used[i]=true;s+=p[i].weight;}\n\
    \    assert(s==r.weight);\n    for(std::size_t i=1;i<r.staircase.size();++i){\n\
    \        assert(r.staircase[i-1].x<r.staircase[i].x);\n        assert(r.staircase[i-1].max_y>=r.staircase[i].max_y);\n\
    \    }\n    for(std::size_t i=0;i<p.size();i++){\n        auto z=std::lower_bound(r.staircase.begin(),r.staircase.end(),p[i].x,\n\
    \                                 [](const auto& a,I b){return a.x<b;});\n   \
    \     assert(z!=r.staircase.end()&&z->x==p[i].x);\n        assert(used[i]==(z->max_y&&p[i].y<=*z->max_y));\n\
    \        if(p[i].rule==R::include)assert(used[i]);\n        if(p[i].rule==R::exclude)assert(!used[i]);\n\
    \    }\n}\nint main(){\n    std::mt19937_64 rng(16988972);\n    for(auto[n,x,y,mode]:{std::tuple{14000,14000,14000,0},{10000,10000,10000,1},\n\
    \                          {24000,900,360,2},{90000,300,300,3},{64,64,64,4}}){\n\
    \        std::vector<P> p;\n        for(int j=0;j<n;j++){\n            const I\
    \ a=mode==0||mode==1?j:I(rng()%x);\n            const I b=mode==0?I((j*7381u)%unsigned(y)):I(rng()%y);\n\
    \            R rule=R::free;\n            if(mode==1&&j%29==0)rule=a+b<n?R::include:R::exclude;\n\
    \            p.push_back({a,b,I(rng()%2001)-1000,rule});\n        }\n        std::shuffle(p.begin(),p.end(),rng);\n\
    \        const auto expected=dense(p);\n        assert(expected);\n        std::array<std::vector<double>,2>\
    \ time;\n        for(int j=0;j<5;j++)for(int k=0;k<2;k++){\n            const\
    \ int method=(j+k)%2;\n            const auto start=C::now();\n            if(method==0){\n\
    \                const auto out=dense(p);\n                const auto end=C::now();\n\
    \                assert(out==expected);\n                time[method].push_back(std::chrono::duration<double,std::milli>(end-start).count());\n\
    \            }else{\n                const auto out=S::solve(p);\n           \
    \     const auto end=C::now();\n                assert(out&&out->weight==*expected);\n\
    \                verify(p,*out);\n                time[method].push_back(std::chrono::duration<double,std::milli>(end-start).count());\n\
    \            }\n        }\n        for(auto& a:time)std::sort(a.begin(),a.end());\n\
    \        std::cout<<\"mode \"<<mode<<\" n \"<<n<<\" dense/segment-tree \"\n  \
    \               <<time[0][2]<<\"/\"<<time[1][2]<<\"ms\\n\"<<std::flush;\n    }\n\
    }\n"
  dependsOn:
  - fast/optimization/DominanceDownset.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: benchmarks/dominance_downset.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/dominance_downset.cpp
layout: document
redirect_from:
- /library/benchmarks/dominance_downset.cpp
- /library/benchmarks/dominance_downset.cpp.html
title: benchmarks/dominance_downset.cpp
---
