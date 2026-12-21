---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/ClampedWalkIndex.hpp
    title: "\u4E0A\u4E0B\u9650\u4ED8\u304D\u52A0\u6E1B\u7B97\u306E\u533A\u9593\u5408\
      \u6210\u3068\u9006\u50CF"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/ClampedWalkIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/ClampedWalkIndex.hpp.html\n\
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
    } // namespace eez::daily\n#line 4 \"daily/data-structure/ClampedWalkIndex.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/data-structure/ClampedWalkIndex.hpp\"\n\
    #include <cstdint>\n#include <optional>\n#include <span>\n#line 11 \"daily/data-structure/ClampedWalkIndex.hpp\"\
    \n\nnamespace eez::daily {\n\n// Fixed timeline of shifts followed by optional\
    \ clipping. Values are\n// integer states in the closed universe [0,capacity].\n\
    class ClampedWalkIndex {\npublic:\n    using Value=std::uint64_t;\n    struct\
    \ Bounds {\n        Value lo,hi;\n        bool operator==(const Bounds&) const=default;\n\
    \    };\n    enum class Direction { add,subtract };\n    struct Step {\n     \
    \   Value amount;\n        Direction direction=Direction::add;\n        std::optional<Bounds>\
    \ bounds=std::nullopt;\n        static Step shift(std::int64_t delta,std::optional<Bounds>\
    \ b=std::nullopt) {\n            return delta<0?Step{0-Value(delta),Direction::subtract,b}:Step{Value(delta),Direction::add,b};\n\
    \        }\n    };\n    class Transfer {\n        friend class ClampedWalkIndex;\n\
    \        Value capacity_,start_,lo_,hi_;\n\n        Transfer(Value capacity,Value\
    \ start,Value lo,Value hi)\n            :capacity_(capacity),start_(start),lo_(lo),hi_(hi)\
    \ {}\n        Value unchecked(Value x) const {\n            return lo_+std::min(hi_-lo_,x-std::min(start_,x));\n\
    \        }\n    public:\n        static Transfer identity(Value capacity) { return\
    \ Transfer(capacity,0,0,capacity); }\n        Value capacity() const { return\
    \ capacity_; }\n        Bounds image() const { return {lo_,hi_}; }\n        Value\
    \ apply(Value start_value) const {\n            if (start_value>capacity_) throw\
    \ std::out_of_range(\"clamped walk start value\");\n            return unchecked(start_value);\n\
    \        }\n        // Closed interval of inputs giving outputs in the specified\
    \ interval.\n        std::optional<Bounds> preimage(Bounds y) const {\n      \
    \      if (y.lo>y.hi || y.hi>capacity_) throw std::out_of_range(\"clamped walk\
    \ output bounds\");\n            if (y.hi<lo_ || y.lo>hi_) return std::nullopt;\n\
    \            return Bounds{y.lo<=lo_?0:start_+(y.lo-lo_),y.hi>=hi_?capacity_:start_+(y.hi-lo_)};\n\
    \        }\n        // Apply this transfer first, then 'after'.\n        Transfer\
    \ then(const Transfer& after) const {\n            if (capacity_!=after.capacity_)\
    \ throw std::invalid_argument(\"clamped walk capacities\");\n            const\
    \ auto lo=after.unchecked(lo_),hi=after.unchecked(hi_);\n            if (lo==hi)\
    \ return Transfer(capacity_,0,lo,hi);\n            const auto extra=after.start_-std::min(after.start_,lo_);\n\
    \            return Transfer(capacity_,start_+extra,lo,hi);\n        }\n    };\n\
    \    static Transfer single(Value capacity,const Step& step) {\n        const\
    \ auto bounds=step.bounds.value_or(Bounds{0,capacity});\n        if (bounds.lo>bounds.hi\
    \ || bounds.hi>capacity) throw std::out_of_range(\"clamped walk step bounds\"\
    );\n        const auto amount=std::min(step.amount,capacity);\n        const auto\
    \ shift=step.direction==Direction::add?Transfer(capacity,0,amount,capacity)\n\
    \                                                      :Transfer(capacity,amount,0,capacity-amount);\n\
    \        return shift.then(Transfer(capacity,bounds.lo,bounds.lo,bounds.hi));\n\
    \    }\nprivate:\n    struct Compose {\n        Transfer operator()(const Transfer&\
    \ a,const Transfer& b) const { return a.then(b); }\n    };\n    Value capacity_;\n\
    \    SegmentTree<Transfer,Compose> tree_;\n\n    static std::vector<Transfer>\
    \ initial(Value capacity,std::span<const Step> steps) {\n        std::vector<Transfer>\
    \ out;\n        out.reserve(steps.size());\n        for (const auto& step:steps)\
    \ out.push_back(single(capacity,step));\n        return out;\n    }\npublic:\n\
    \    ClampedWalkIndex(Value capacity,std::span<const Step> steps)\n        :capacity_(capacity),tree_(initial(capacity,steps),Transfer::identity(capacity),Compose{})\
    \ {}\n    Value capacity() const { return capacity_; }\n    std::size_t size()\
    \ const { return tree_.size(); }\n    void set(std::size_t i,const Step& step)\
    \ { tree_.set(i,single(capacity_,step)); }\n    Transfer query(std::size_t l,std::size_t\
    \ r) const { return tree_.fold(l,r); }\n    Transfer all() const { return tree_.all_fold();\
    \ }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_clamped_walk.cpp\"\
    \n#include <cassert>\n#line 7 \"tests/daily_clamped_walk.cpp\"\n#include <random>\n\
    #line 10 \"tests/daily_clamped_walk.cpp\"\n\nusing W=eez::daily::ClampedWalkIndex;\n\
    using U=W::Value;\nusing Step=W::Step;\nusing B=W::Bounds;\nconstexpr U max=std::numeric_limits<U>::max();\n\
    std::mt19937_64 rng(73590);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\nU until(U cap) { return cap==max?rng():rng()%(cap+1); }\nStep random_step(U\
    \ c) {\n    U a=until(c),b=until(c);\n    if(a>b) std::swap(a,b);\n    return\
    \ {pick(8)?until(c):max,pick(2)?W::Direction::add:W::Direction::subtract,\n  \
    \          pick(3)?std::optional<B>(B{a,b}):std::nullopt};\n}\n\nU apply(U c,U\
    \ x,const Step& s) {\n    if(s.direction==W::Direction::add) {\n        if(s.amount<=c-x)\
    \ x+=s.amount;\n        else x=c;\n    } else {\n        if(s.amount<=x) x-=s.amount;\n\
    \        else x=0;\n    }\n    if(s.bounds) {\n        if(x<s.bounds->lo) x=s.bounds->lo;\n\
    \        if(x>s.bounds->hi) x=s.bounds->hi;\n    }\n    return x;\n}\nU replay(U\
    \ c,std::vector<Step> const& a,int l,int r,U x) {\n    for(int i=l;i<r;++i) x=apply(c,x,a[i]);\n\
    \    return x;\n}\ntemplate<class F>\nstd::optional<B> inverse(U cap,B range,F\
    \ f) {\n    if (f(cap)<range.lo || f(0)>range.hi) return std::nullopt;\n    U\
    \ lo=0,hi=cap;\n    while(lo<hi) {\n        U x=lo+(hi-lo)/2;\n        if (f(x)>=range.lo)\
    \ hi=x;\n        else lo=x+1;\n    }\n    const U first=lo;\n    if(f(first)>range.hi)\
    \ return std::nullopt;\n    hi=cap;\n    while(lo<hi) {\n        U d=hi-lo,x=lo+d/2+d%2;\n\
    \        if(f(x)<=range.hi) lo=x;\n        else hi=x-1;\n    }\n    return B{first,lo};\n\
    }\nvoid exhaustive() {\n    for(U c=0;c<=7;++c) {\n        std::vector<Step> all;\n\
    \        for(U a=0;a<=c+2;++a) for(U l=0;l<=c;++l) for(U r=l;r<=c;++r)\n     \
    \       for(auto d:{W::Direction::add,W::Direction::subtract}) all.push_back({a,d,B{l,r}});\n\
    \        std::vector<W::Transfer> transfer;\n        for (const auto& e:all) transfer.push_back(W::single(c,e));\n\
    \        for (std::size_t i=0;i<all.size();++i) for (std::size_t j=0;j<all.size();++j)\
    \ {\n            auto composed=transfer[i].then(transfer[j]);\n            for(U\
    \ x=0;x<=c;++x) assert(composed.apply(x)==apply(c,apply(c,x,all[i]),all[j]));\n\
    \            if((i+j)%17==0) {\n                U a=until(c),b=until(c);\n   \
    \             if(a>b) std::swap(a,b);\n                std::optional<B> ref;\n\
    \                for(U x=0;x<=c;++x) {\n                    auto y=apply(c,apply(c,x,all[i]),all[j]);\n\
    \                    if(a<=y && y<=b) {\n                        if(!ref) ref=B{x,x};\n\
    \                        else ref->hi=x;\n                    }\n            \
    \    }\n                assert(composed.preimage({a,b})==ref);\n            }\n\
    \        }\n    }\n}\nvoid updates() {\n    for(int t=0;t<420;++t) {\n       \
    \ U c=t%4==0?max:t%4==1?rng():pick(50);\n        int n=pick(170);\n        std::vector<Step>\
    \ a(n);\n        for(auto& step:a) step=random_step(c);\n        W ds(c,a);\n\
    \        for(int q=0;q<520;++q) {\n            if(n && q%3==0) {\n           \
    \     int i=pick(n);\n                ds.set(i,a[i]=random_step(c));\n       \
    \     }\n            int l=pick(n+1),r=pick(n+1);\n            if(l>r) std::swap(l,r);\n\
    \            U x=until(c);\n            auto z=ds.query(l,r);\n            auto\
    \ f=[&](auto k){return replay(c,a,l,r,k);};\n            assert(z.apply(x)==f(x));\n\
    \            assert((z.image()==B{f(0),f(c)}));\n            if(q%8==0) {\n  \
    \              U a=until(c),b=until(c);\n                if(a>b) std::swap(a,b);\n\
    \                assert(z.preimage({a,b})==inverse(c,{a,b},f));\n            }\n\
    \            if(q%21==0) {\n                int m=l+pick(r-l+1);\n           \
    \     const auto y=ds.query(l,m).then(ds.query(m,r));\n                assert(y.apply(x)==z.apply(x));\n\
    \            }\n        }\n    }\n}\nvoid edges() {\n    constexpr U sign=U{1}<<63;\n\
    \    auto neg=Step::shift(std::numeric_limits<std::int64_t>::min());\n    assert(neg.amount==sign\
    \ && neg.direction==W::Direction::subtract);\n    auto sub=W::single(max,neg);\n\
    \    auto sat=W::single(max,Step{max,W::Direction::add,std::nullopt});\n    assert(sub.apply(max)==max-sign\
    \ && sat.apply(0)==max);\n    assert((sat.preimage({max,max})==B{0,max}));\n \
    \   assert(!sat.preimage({0,max-1}));\n    std::vector<Step> big;\n    for(int\
    \ i=0;i<110000;++i) {\n        big.push_back(Step::shift(1));\n        big.push_back(Step::shift(-1));\n\
    \    }\n    W ds(max,big);\n    assert(ds.all().apply(max)==max-1 && ds.all().apply(0)==0);\n\
    \    ds.set(big.size()-1,Step::shift(0,B{2,5}));\n    assert(ds.all().apply(max)==5\
    \ && ds.all().apply(0)==2);\n    assert((ds.all().preimage({2,2})==B{0,1}));\n\
    \    auto id=W::Transfer::identity(max);\n    assert(id.apply(max)==max && id.apply(0)==0);\n\
    \    bool bad=false;\n    try { (void)id.then(W::Transfer::identity(3)); } catch(const\
    \ std::invalid_argument&) { bad=true; }\n    assert(bad);\n}\nint main(){ exhaustive();\
    \ updates(); edges(); }\n"
  code: "#include \"../daily/data-structure/ClampedWalkIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <random>\n#include <stdexcept>\n#include <vector>\n\nusing W=eez::daily::ClampedWalkIndex;\n\
    using U=W::Value;\nusing Step=W::Step;\nusing B=W::Bounds;\nconstexpr U max=std::numeric_limits<U>::max();\n\
    std::mt19937_64 rng(73590);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\nU until(U cap) { return cap==max?rng():rng()%(cap+1); }\nStep random_step(U\
    \ c) {\n    U a=until(c),b=until(c);\n    if(a>b) std::swap(a,b);\n    return\
    \ {pick(8)?until(c):max,pick(2)?W::Direction::add:W::Direction::subtract,\n  \
    \          pick(3)?std::optional<B>(B{a,b}):std::nullopt};\n}\n\nU apply(U c,U\
    \ x,const Step& s) {\n    if(s.direction==W::Direction::add) {\n        if(s.amount<=c-x)\
    \ x+=s.amount;\n        else x=c;\n    } else {\n        if(s.amount<=x) x-=s.amount;\n\
    \        else x=0;\n    }\n    if(s.bounds) {\n        if(x<s.bounds->lo) x=s.bounds->lo;\n\
    \        if(x>s.bounds->hi) x=s.bounds->hi;\n    }\n    return x;\n}\nU replay(U\
    \ c,std::vector<Step> const& a,int l,int r,U x) {\n    for(int i=l;i<r;++i) x=apply(c,x,a[i]);\n\
    \    return x;\n}\ntemplate<class F>\nstd::optional<B> inverse(U cap,B range,F\
    \ f) {\n    if (f(cap)<range.lo || f(0)>range.hi) return std::nullopt;\n    U\
    \ lo=0,hi=cap;\n    while(lo<hi) {\n        U x=lo+(hi-lo)/2;\n        if (f(x)>=range.lo)\
    \ hi=x;\n        else lo=x+1;\n    }\n    const U first=lo;\n    if(f(first)>range.hi)\
    \ return std::nullopt;\n    hi=cap;\n    while(lo<hi) {\n        U d=hi-lo,x=lo+d/2+d%2;\n\
    \        if(f(x)<=range.hi) lo=x;\n        else hi=x-1;\n    }\n    return B{first,lo};\n\
    }\nvoid exhaustive() {\n    for(U c=0;c<=7;++c) {\n        std::vector<Step> all;\n\
    \        for(U a=0;a<=c+2;++a) for(U l=0;l<=c;++l) for(U r=l;r<=c;++r)\n     \
    \       for(auto d:{W::Direction::add,W::Direction::subtract}) all.push_back({a,d,B{l,r}});\n\
    \        std::vector<W::Transfer> transfer;\n        for (const auto& e:all) transfer.push_back(W::single(c,e));\n\
    \        for (std::size_t i=0;i<all.size();++i) for (std::size_t j=0;j<all.size();++j)\
    \ {\n            auto composed=transfer[i].then(transfer[j]);\n            for(U\
    \ x=0;x<=c;++x) assert(composed.apply(x)==apply(c,apply(c,x,all[i]),all[j]));\n\
    \            if((i+j)%17==0) {\n                U a=until(c),b=until(c);\n   \
    \             if(a>b) std::swap(a,b);\n                std::optional<B> ref;\n\
    \                for(U x=0;x<=c;++x) {\n                    auto y=apply(c,apply(c,x,all[i]),all[j]);\n\
    \                    if(a<=y && y<=b) {\n                        if(!ref) ref=B{x,x};\n\
    \                        else ref->hi=x;\n                    }\n            \
    \    }\n                assert(composed.preimage({a,b})==ref);\n            }\n\
    \        }\n    }\n}\nvoid updates() {\n    for(int t=0;t<420;++t) {\n       \
    \ U c=t%4==0?max:t%4==1?rng():pick(50);\n        int n=pick(170);\n        std::vector<Step>\
    \ a(n);\n        for(auto& step:a) step=random_step(c);\n        W ds(c,a);\n\
    \        for(int q=0;q<520;++q) {\n            if(n && q%3==0) {\n           \
    \     int i=pick(n);\n                ds.set(i,a[i]=random_step(c));\n       \
    \     }\n            int l=pick(n+1),r=pick(n+1);\n            if(l>r) std::swap(l,r);\n\
    \            U x=until(c);\n            auto z=ds.query(l,r);\n            auto\
    \ f=[&](auto k){return replay(c,a,l,r,k);};\n            assert(z.apply(x)==f(x));\n\
    \            assert((z.image()==B{f(0),f(c)}));\n            if(q%8==0) {\n  \
    \              U a=until(c),b=until(c);\n                if(a>b) std::swap(a,b);\n\
    \                assert(z.preimage({a,b})==inverse(c,{a,b},f));\n            }\n\
    \            if(q%21==0) {\n                int m=l+pick(r-l+1);\n           \
    \     const auto y=ds.query(l,m).then(ds.query(m,r));\n                assert(y.apply(x)==z.apply(x));\n\
    \            }\n        }\n    }\n}\nvoid edges() {\n    constexpr U sign=U{1}<<63;\n\
    \    auto neg=Step::shift(std::numeric_limits<std::int64_t>::min());\n    assert(neg.amount==sign\
    \ && neg.direction==W::Direction::subtract);\n    auto sub=W::single(max,neg);\n\
    \    auto sat=W::single(max,Step{max,W::Direction::add,std::nullopt});\n    assert(sub.apply(max)==max-sign\
    \ && sat.apply(0)==max);\n    assert((sat.preimage({max,max})==B{0,max}));\n \
    \   assert(!sat.preimage({0,max-1}));\n    std::vector<Step> big;\n    for(int\
    \ i=0;i<110000;++i) {\n        big.push_back(Step::shift(1));\n        big.push_back(Step::shift(-1));\n\
    \    }\n    W ds(max,big);\n    assert(ds.all().apply(max)==max-1 && ds.all().apply(0)==0);\n\
    \    ds.set(big.size()-1,Step::shift(0,B{2,5}));\n    assert(ds.all().apply(max)==5\
    \ && ds.all().apply(0)==2);\n    assert((ds.all().preimage({2,2})==B{0,1}));\n\
    \    auto id=W::Transfer::identity(max);\n    assert(id.apply(max)==max && id.apply(0)==0);\n\
    \    bool bad=false;\n    try { (void)id.then(W::Transfer::identity(3)); } catch(const\
    \ std::invalid_argument&) { bad=true; }\n    assert(bad);\n}\nint main(){ exhaustive();\
    \ updates(); edges(); }\n"
  dependsOn:
  - daily/data-structure/ClampedWalkIndex.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: tests/daily_clamped_walk.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_clamped_walk.cpp
layout: document
redirect_from:
- /library/tests/daily_clamped_walk.cpp
- /library/tests/daily_clamped_walk.cpp.html
title: tests/daily_clamped_walk.cpp
---
