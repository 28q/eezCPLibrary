---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicInversionCount.hpp
    title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u5168\u8EE2\u5012\u6570"
  - icon: ':warning:'
    path: daily/data-structure/EliasFano.hpp
    title: "Elias\u2013Fano \u306B\u3088\u308B\u5358\u8ABF\u6574\u6570\u5217\u306E\
      \u5727\u7E2E\u3068\u63A2\u7D22"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredFenwick2D.hpp
    title: "\u5EA7\u6A19\u3092\u4E8B\u524D\u767B\u9332\u3059\u308B\u758E\u306A2\u6B21\
      \u5143 Fenwick \u6728 (RegisteredFenwick2D)"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/RegisteredRectangleAddSum.hpp
    title: "\u767B\u9332\u6E08\u307F\u9577\u65B9\u5F62\u306E\u52A0\u7B97\u3068\u683C\
      \u5B50\u70B9\u306E\u30AA\u30F3\u30E9\u30A4\u30F3\u7DCF\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SeparableRectangleSum.hpp
    title: "\u5206\u96E2\u91CD\u307F\u4ED8\u304D\u306E\u9759\u7684\u306A\u9577\u65B9\
      \u5F62\u52A0\u7B97\u30FB\u9577\u65B9\u5F62\u7DCF\u548C (SeparableRectangleSum)"
  - icon: ':warning:'
    path: daily/data-structure/StaticBitVector.hpp
    title: "\u9759\u7684\u30D3\u30C3\u30C8\u5217\u306E rank / select"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicInversionCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicInversionCount.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/data-structure/DynamicInversionCount.hpp\"\
    \n#include <cstdint>\n#include <functional>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#line 13 \"daily/data-structure/DynamicInversionCount.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Key,class Less = std::less<Key>>\n\
    class DynamicInversionCount {\n    using S=std::size_t;\n    using I=long long;\n\
    \    using Table=RegisteredFenwick2D<I>;\n    std::vector<Key> keys_;\n    std::vector<I>\
    \ current_;\n    std::vector<std::vector<I>> allowed_;\n    std::optional<Table>\
    \ table_;\n    I total_=0;\n    [[no_unique_address]] Less less_;\n\n    I rank(const\
    \ Key& x) const {\n        return static_cast<I>(std::lower_bound(keys_.begin(),keys_.end(),x,less_)-keys_.begin());\n\
    \    }\n    void index(S i) const { if(i>=current_.size())throw std::out_of_range(\"\
    DynamicInversionCount index\"); }\n    // Earlier keys strictly greater, and later\
    \ keys strictly less.\n    I contribution(S i,I key) const {\n        const auto\
    \ x=static_cast<I>(i), n=static_cast<I>(current_.size()), k=static_cast<I>(keys_.size());\n\
    \        return (table_->prefix(x,k)-table_->prefix(x,key+1))\n              +(table_->prefix(n,key)-table_->prefix(x+1,key));\n\
    \    }\n\npublic:\n    using Candidate=std::pair<S,Key>;\n    DynamicInversionCount(const\
    \ std::vector<Key>& initial,const std::vector<Candidate>& candidates,\n      \
    \                    Less less={})\n        : keys_(initial), current_(initial.size()),\
    \ allowed_(initial.size()), less_(std::move(less)) {\n        if (initial.size()>static_cast<S>(std::numeric_limits<int>::max())\
    \ ||\n            candidates.size()>static_cast<S>(std::numeric_limits<int>::max())-initial.size())\n\
    \            throw std::length_error(\"DynamicInversionCount size\");\n      \
    \  for(const auto& [i,key]:candidates){index(i);keys_.push_back(key);}\n     \
    \   std::stable_sort(keys_.begin(),keys_.end(),less_);\n        keys_.erase(std::unique(keys_.begin(),keys_.end(),[&](const\
    \ Key& a,const Key& b){\n            return !less_(a,b)&&!less_(b,a);\n      \
    \  }),keys_.end());\n        for(S i=0;i<initial.size();++i) allowed_[i].push_back(current_[i]=rank(initial[i]));\n\
    \        for(const auto& [i,key]:candidates)allowed_[i].push_back(rank(key));\n\
    \        std::vector<typename Table::Point> points;\n        points.reserve(initial.size()+candidates.size());\n\
    \        for(S i=0;i<allowed_.size();++i){\n            auto& row=allowed_[i];\n\
    \            std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());\n\
    \            for(auto x:row)points.emplace_back(static_cast<I>(i),x);\n      \
    \  }\n        table_.emplace(points);\n        for(S i=0;i<current_.size();++i){\n\
    \            total_+=contribution(i,current_[i]);\n            table_->add(static_cast<I>(i),current_[i],1);\n\
    \        }\n    }\n    S size() const { return current_.size(); }\n    std::int64_t\
    \ count() const { return total_; }\n    std::int64_t incident(S i) const { index(i);return\
    \ contribution(i,current_[i]); }\n    typename std::vector<Key>::const_reference\
    \ get(S i) const { index(i);return keys_[current_[i]]; }\n    bool set(S i,const\
    \ Key& value) {\n        index(i);\n        const auto k=rank(value);\n      \
    \  if (static_cast<S>(k)==keys_.size() || less_(value,keys_[k]) ||\n         \
    \   !std::binary_search(allowed_[i].begin(),allowed_[i].end(),k)) return false;\n\
    \        const I old=current_[i],x=static_cast<I>(i);\n        if(old==k)return\
    \ true;\n        total_-=contribution(i,old);\n        table_->add(x,old,-1);\n\
    \        total_+=contribution(i,k);\n        table_->add(x,k,1);\n        current_[i]=k;\n\
    \        return true;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/EliasFano.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/EliasFano.hpp.html\n\
    #line 2 \"daily/data-structure/StaticBitVector.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticBitVector.hpp.html\n\
    #line 4 \"daily/data-structure/StaticBitVector.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#line 9 \"daily/data-structure/StaticBitVector.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass StaticBitVector {\n    std::size_t n_;\n    std::vector<std::uint64_t>\
    \ words_;\n    std::vector<std::size_t> prefix_;\n\n    static std::uint64_t mask(std::size_t\
    \ n) {\n        return n == 64 ? ~std::uint64_t(0) : (std::uint64_t(1) << n) -\
    \ 1;\n    }\n\npublic:\n    explicit StaticBitVector(const std::vector<bool>&\
    \ bits)\n        : n_(bits.size()), words_(n_ / 64 + (n_ % 64 != 0)), prefix_(words_.size()\
    \ + 1) {\n        for (std::size_t i = 0; i < n_; ++i)\n            if (bits[i])\
    \ words_[i / 64] |= std::uint64_t(1) << (i % 64);\n        for (std::size_t i\
    \ = 0; i < words_.size(); ++i)\n            prefix_[i + 1] = prefix_[i] + std::popcount(words_[i]);\n\
    \    }\n\n    std::size_t size() const { return n_; }\n    bool get(std::size_t\
    \ i) const { assert(i < n_); return (words_[i / 64] >> (i % 64)) & 1; }\n\n  \
    \  std::size_t rank(std::size_t r, bool bit = true) const {\n        assert(r\
    \ <= n_);\n        auto ones = prefix_[r / 64];\n        if (r % 64) ones += std::popcount(words_[r\
    \ / 64] & mask(r % 64));\n        return bit ? ones : r - ones;\n    }\n\n   \
    \ std::size_t select(std::size_t k, bool bit = true) const {\n        if (k >=\
    \ rank(n_, bit)) return n_;\n        auto before = [&](std::size_t b) {\n    \
    \        const auto pos = b < words_.size() ? b * 64 : n_;\n            return\
    \ bit ? prefix_[b] : pos - prefix_[b];\n        };\n        std::size_t lo = 0,\
    \ hi = words_.size();\n        while (hi - lo > 1) {\n            const auto m\
    \ = lo + (hi - lo) / 2;\n            if (before(m) <= k) lo = m; else hi = m;\n\
    \        }\n        auto w = bit ? words_[lo] : ~words_[lo] & mask(std::min<std::size_t>(64,\
    \ n_ - lo * 64));\n        for (k -= before(lo); k; --k) w &= w - 1;\n       \
    \ return lo * 64 + std::countr_zero(w);\n    }\n\n    std::size_t next(std::size_t\
    \ i, bool bit = true) const { return select(rank(i, bit), bit); }\n};\n\n} //\
    \ namespace eez::daily\n#line 12 \"daily/data-structure/EliasFano.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass EliasFano {\n    using S = std::size_t;\n    using U =\
    \ std::uint64_t;\n    S n_ = 0, width_ = 0;\n    U first_ = 0, last_ = 0, mask_\
    \ = 0;\n    std::vector<U> low_;\n    std::optional<StaticBitVector> high_;\n\n\
    \    U low(S i) const {\n        if (!width_) return 0;\n        const S bit =\
    \ i * width_, p = bit / 64, shift = bit % 64;\n        U x = low_[p] >> shift;\n\
    \        if (shift + width_ > 64) x |= low_[p+1] << (64-shift);\n        return\
    \ x & mask_;\n    }\n    S bound(U key,bool upper) const {\n        if (!n_ ||\
    \ key < first_) return 0;\n        if (key > last_) return n_;\n        const\
    \ U x = key-first_, suffix = x&mask_;\n        const S q = static_cast<S>(x>>width_);\n\
    \        S l = q ? high_->select(q-1,false)-(q-1) : 0;\n        S r = high_->select(q,false)-q;\n\
    \        while(l<r) {\n            const S m = l+(r-l)/2;\n            if (upper\
    \ ? low(m)<=suffix : low(m)<suffix) l=m+1;\n            else r=m;\n        }\n\
    \        return l;\n    }\n\npublic:\n    explicit EliasFano(const std::vector<U>&\
    \ values) : n_(values.size()) {\n        if (values.empty()) return;\n       \
    \ if (!std::is_sorted(values.begin(),values.end()))\n            throw std::invalid_argument(\"\
    EliasFano requires sorted input\");\n        first_=values.front(); last_=values.back();\n\
    \        const U ratio=(last_-first_)/n_;\n        if (ratio) width_=std::bit_width(ratio)-1;\n\
    \        mask_=(U(1)<<width_)-1;\n        const U largest=(last_-first_)>>width_;\n\
    \        if (largest >= std::numeric_limits<S>::max()-n_)\n            throw std::length_error(\"\
    EliasFano high bits\");\n        std::vector<bool> h(n_+static_cast<S>(largest)+1);\n\
    \        if (width_ && n_>std::numeric_limits<S>::max()/width_)\n            throw\
    \ std::length_error(\"EliasFano low bits\");\n        const S count=n_*width_;\n\
    \        low_.resize(count/64+(count%64!=0));\n        for (S i=0;i<n_;++i) {\n\
    \            const U x=values[i]-first_;\n            h[static_cast<S>(x>>width_)+i]=true;\n\
    \            if (width_) {\n                const S bit=i*width_, p=bit/64, shift=bit%64;\n\
    \                low_[p]|=(x&mask_)<<shift;\n                if (shift+width_>64)\
    \ low_[p+1]|=(x&mask_)>>(64-shift);\n            }\n        }\n        high_.emplace(h);\n\
    \    }\n    S size() const { return n_; }\n    U at(S i) const {\n        if(i>=n_)throw\
    \ std::out_of_range(\"EliasFano index\");\n        const U high=static_cast<U>(high_->select(i)-i);\n\
    \        return first_+((high<<width_)|low(i));\n    }\n    S lower_bound(U key)\
    \ const { return bound(key,false); }\n    S upper_bound(U key) const { return\
    \ bound(key,true); }\n    S count(U key) const { return upper_bound(key)-lower_bound(key);\
    \ }\n    std::optional<U> predecessor(U key) const {\n        const auto i=upper_bound(key);return\
    \ i ? std::optional<U>{at(i-1)} : std::nullopt;\n    }\n    std::optional<U> successor(U\
    \ key) const {\n        const auto i=lower_bound(key);return i<n_ ? std::optional<U>{at(i)}\
    \ : std::nullopt;\n    }\n    S packed_low_bits() const { return n_*width_; }\n\
    \    S unary_high_bits() const { return high_ ? high_->size() : 0; }\n};\n\n}\
    \ // namespace eez::daily\n#line 2 \"daily/data-structure/RegisteredRectangleAddSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredRectangleAddSum.hpp.html\n\
    #line 2 \"daily/data-structure/SeparableRectangleSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SeparableRectangleSum.hpp.html\n\
    \n#line 5 \"daily/data-structure/SeparableRectangleSum.hpp\"\n#include <array>\n\
    #line 10 \"daily/data-structure/SeparableRectangleSum.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Coord>\nstruct HalfOpenRectangle { Coord left,bottom,right,top;\
    \ };\ntemplate<class Coord,class T>\nstruct WeightedRectangle { HalfOpenRectangle<Coord>\
    \ box; T weight; };\n\n// Sum over the intersection of every update and each query,\
    \ measured by\n// (F(right)-F(left)) * (G(top)-G(bottom)). T is a commutative\
    \ ring.\ntemplate<class Coord,class T,class F,class G>\nstd::vector<T> separable_rectangle_sum(\n\
    \    std::span<const WeightedRectangle<Coord,T>> updates,\n    std::span<const\
    \ HalfOpenRectangle<Coord>> queries,\n    F x_prefix,G y_prefix,T zero=T{}) {\n\
    \    enum Kind { query_left,query_right,add_left,add_right };\n    struct Event\
    \ { Coord x; std::size_t index; Kind kind; };\n    using Moments=std::array<T,4>;\n\
    \    std::vector<Event> events;\n    std::vector<Coord> ys;\n    auto nonempty=[](const\
    \ HalfOpenRectangle<Coord>& b) {\n        if(b.right<b.left || b.top<b.bottom)\n\
    \            throw std::invalid_argument(\"inverted rectangle\");\n        return\
    \ b.left<b.right && b.bottom<b.top;\n    };\n    for(std::size_t i=0;i<updates.size();++i)\
    \ {\n        const auto& b=updates[i].box;\n        if(!nonempty(b)) continue;\n\
    \        events.push_back({b.left,i,add_left});\n        events.push_back({b.right,i,add_right});\n\
    \        ys.push_back(b.bottom); ys.push_back(b.top);\n    }\n    for(std::size_t\
    \ i=0;i<queries.size();++i) {\n        const auto& b=queries[i];\n        if(!nonempty(b))\
    \ continue;\n        events.push_back({b.left,i,query_left});\n        events.push_back({b.right,i,query_right});\n\
    \    }\n    std::sort(events.begin(),events.end(),[](const Event& a,const Event&\
    \ b) {\n        if(a.x<b.x) return true;\n        if(b.x<a.x) return false;\n\
    \        return a.kind<b.kind; // query uses only updates at strictly smaller\
    \ x\n    });\n    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end(),[](const\
    \ Coord& a,const Coord& b) {\n        return !(a<b) && !(b<a);\n    }),ys.end());\n\
    \    Moments empty{zero,zero,zero,zero};\n    std::vector<Moments> bit(ys.size()+1,empty);\n\
    \    std::vector<T> answer(queries.size(),zero);\n    auto rank=[&](const Coord&\
    \ y) {\n        return std::size_t(std::lower_bound(ys.begin(),ys.end(),y)-ys.begin());\n\
    \    };\n    auto add=[&](const Coord& y,const T& x,const T& w) {\n        const\
    \ T z=y_prefix(y), wx=w*x, wz=w*z;\n        const Moments m{w,wx,wz,wx*z};\n \
    \       for(auto i=rank(y)+1;i<bit.size();i+=i&-i)\n            for(int j=0;j<4;++j)\
    \ bit[i][j]=bit[i][j]+m[j];\n    };\n    auto corner=[&](const Coord& y,const\
    \ T& x) {\n        auto m=empty;\n        for(auto i=rank(y);i;i-=i&-i)\n    \
    \        for(int j=0;j<4;++j) m[j]=m[j]+bit[i][j];\n        const T z=y_prefix(y);\n\
    \        return (x*m[0]-m[1])*z-x*m[2]+m[3];\n    };\n    for(const auto& e:events)\
    \ {\n        const T x=x_prefix(e.x);\n        if(e.kind==query_left || e.kind==query_right)\
    \ {\n            const auto& b=queries[e.index];\n            const T delta=corner(b.top,x)-corner(b.bottom,x);\n\
    \            auto& a=answer[e.index];\n            a=e.kind==query_left ? a-delta\
    \ : a+delta;\n        } else {\n            const auto& item=updates[e.index];\n\
    \            const T w=e.kind==add_left ? item.weight : zero-item.weight;\n  \
    \          add(item.box.bottom,x,w);\n            add(item.box.top,x,zero-w);\n\
    \        }\n    }\n    return answer;\n}\n\n} // namespace eez::daily\n#line 9\
    \ \"daily/data-structure/RegisteredRectangleAddSum.hpp\"\n#include <tuple>\n#line\
    \ 11 \"daily/data-structure/RegisteredRectangleAddSum.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Ring weights; updates apply to integer lattice points of a half-open\
    \ rectangle.\ntemplate<class T>\nclass RegisteredRectangleAddSum {\n    using\
    \ C=long long;\n    struct Moment {\n        T w{},wx{},wy{},wxy{};\n        friend\
    \ Moment operator+(const Moment& a,const Moment& b) {\n            return {a.w+b.w,a.wx+b.wx,a.wy+b.wy,a.wxy+b.wxy};\n\
    \        }\n    };\n    using Tree=RegisteredFenwick2D<Moment>;\n\npublic:\n \
    \   using Rectangle=HalfOpenRectangle<C>;\n\nprivate:\n    using Point=typename\
    \ Tree::Point;\n    std::vector<Rectangle> allowed_;\n    std::optional<Tree>\
    \ table_;\n    static auto order(const Rectangle& a) { return std::tie(a.left,a.bottom,a.right,a.top);\
    \ }\n    static bool nonempty(const Rectangle& a) {\n        if(a.right<a.left\
    \ || a.top<a.bottom)throw std::invalid_argument(\"RegisteredRectangleAddSum inverted\
    \ rectangle\");\n        return a.left<a.right && a.bottom<a.top;\n    }\n   \
    \ void corner(C x,C y,const T& w) {\n        const T X(x),Y(y),wx=w*X;\n     \
    \   table_->add(x,y,{w,wx,w*Y,wx*Y});\n    }\n\npublic:\n    explicit RegisteredRectangleAddSum(const\
    \ std::vector<Rectangle>& allowed) {\n        for(const auto& r:allowed)if(nonempty(r))allowed_.push_back(r);\n\
    \        std::sort(allowed_.begin(),allowed_.end(),[](const auto& a,const auto&\
    \ b){return order(a)<order(b);});\n        allowed_.erase(std::unique(allowed_.begin(),allowed_.end(),[](const\
    \ auto& a,const auto& b){\n            return order(a)==order(b);\n        }),allowed_.end());\n\
    \        std::vector<Point> points;\n        if(allowed_.size()>points.max_size()/4)throw\
    \ std::length_error(\"RegisteredRectangleAddSum size\");\n        points.reserve(allowed_.size()*4);\n\
    \        for(const auto& r:allowed_){\n            points.emplace_back(r.left,r.bottom);points.emplace_back(r.left,r.top);\n\
    \            points.emplace_back(r.right,r.bottom);points.emplace_back(r.right,r.top);\n\
    \        }\n        table_.emplace(points);\n    }\n    bool add(const Rectangle&\
    \ r,const T& value) {\n        if(!nonempty(r))return true;\n        if(!std::binary_search(allowed_.begin(),allowed_.end(),r,[](const\
    \ auto& a,const auto& b){\n            return order(a)<order(b);\n        }))return\
    \ false;\n        const T minus=T{}-value;\n        corner(r.left,r.bottom,value);corner(r.left,r.top,minus);\n\
    \        corner(r.right,r.bottom,minus);corner(r.right,r.top,value);\n       \
    \ return true;\n    }\n    // Weighted sum over all integer lattice points x<a\
    \ and y<b.\n    T prefix(C a,C b) const {\n        const auto m=table_->prefix(a,b);\n\
    \        const T x(a),y(b);\n        return (m.w*x-m.wx)*y-m.wy*x+m.wxy;\n   \
    \ }\n    T sum(const Rectangle& r) const {\n        if(!nonempty(r))return T{};\n\
    \        return (prefix(r.right,r.top)-prefix(r.left,r.top))\n             - (prefix(r.right,r.bottom)-prefix(r.left,r.bottom));\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2 \"\
    daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 9 \"tests/daily_rank_inversion_rectangle.cpp\"\
    \n#include <random>\n#include <string>\n#line 12 \"tests/daily_rank_inversion_rectangle.cpp\"\
    \nusing namespace eez::daily;\nusing U=std::uint64_t;\nconstexpr U mx=std::numeric_limits<U>::max();\n\
    std::mt19937_64 rng(42187);\nint rnd(int n){return static_cast<int>(rng()%static_cast<unsigned>(n));}\n\
    void elias() {\n    for(int trial=0;trial<900;++trial) {\n        std::vector<U>\
    \ a(static_cast<std::size_t>(rnd(950)));\n        for(auto& x:a) {\n         \
    \   switch(trial%6){\n                case 0:x=rng();break;\n                case\
    \ 1:x=rng()%65536;break;\n                case 2:x=mx-rng()%65536;break;\n   \
    \             case 3:x=rng()%2 ? U(7) : mx;break;\n                case 4:x=(rng()%9000)<<45;break;\n\
    \                default:x=73;break;\n            }\n        }\n        std::sort(a.begin(),a.end());\n\
    \        EliasFano f(a);\n        for(std::size_t i=0;i<a.size();++i)assert(f.at(i)==a[i]);\n\
    \        assert(f.unary_high_bits()<=3*a.size()+1);\n        for(int i=0;i<160;++i)\
    \ {\n            U x=(!a.empty()&&i%3)?a[rng()%a.size()]:rng();\n            auto\
    \ l=std::lower_bound(a.begin(),a.end(),x),r=std::upper_bound(a.begin(),a.end(),x);\n\
    \            assert(f.lower_bound(x)==static_cast<std::size_t>(l-a.begin()));\n\
    \            assert(f.upper_bound(x)==static_cast<std::size_t>(r-a.begin()));\n\
    \            assert(f.count(x)==static_cast<std::size_t>(r-l));\n            assert(f.predecessor(x)==(r==a.begin()?std::optional<U>{}:*(r-1)));\n\
    \            assert(f.successor(x)==(l==a.end()?std::optional<U>{}:*l));\n   \
    \     }\n    }\n    EliasFano f({U(0),mx});\n    assert(f.at(1)==mx&&f.lower_bound(mx)==1&&f.upper_bound(mx)==2&&f.count(0)==1);\n\
    }\nvoid inversions() {\n    for(int it=0;it<500;++it) {\n        int n=1+rnd(85);\n\
    \        std::vector<std::string> a(n);\n        auto cmp=[it](auto const& x,auto\
    \ const& y){return (it%2)?x>y:x<y;};\n        using I=DynamicInversionCount<std::string,decltype(cmp)>;\n\
    \        std::vector<typename I::Candidate> choices;\n        std::vector<std::vector<std::string>>\
    \ bucket(n);\n        for(int i=0;i<n;++i) {\n            a[i]=std::to_string(rnd(21));\n\
    \            for(int j=0;j<10;++j) {\n                auto x=std::to_string(rnd(21));\n\
    \                bucket[i].push_back(x);choices.emplace_back(i,x);\n         \
    \   }\n        }\n        I inv(a,choices,cmp);\n        for(int j=0;j<140;++j)\
    \ {\n            int i=rnd(n);\n            assert(inv.get(i)==a[i]&&!inv.set(i,\"\
    invalid\"));\n            auto x=bucket[i][rnd(10)];\n            assert(inv.set(i,x));\
    \ a[i]=x;\n            std::int64_t count=0,incident=0;\n            for(int l=0;l<n;++l)for(int\
    \ r=l+1;r<n;++r)if(cmp(a[r],a[l])){\n                ++count;\n              \
    \  if(i==l||i==r)++incident;\n            }\n            assert(inv.count()==count&&inv.incident(i)==incident);\n\
    \        }\n    }\n    DynamicInversionCount<bool> bits(std::vector<bool>{true,false,false},{{1,true}});\n\
    \    assert(bits.count()==2 && bits.get(1)==false);\n    assert(bits.set(1,true)\
    \ && bits.count()==2 && bits.get(1)==true);\n}\ntemplate<class R>\nR rect(){int\
    \ x=rnd(22)-11,y=rnd(22)-11,u=rnd(22)-11,v=rnd(22)-11;if(x>u)std::swap(x,u);if(y>v)std::swap(y,v);return\
    \ {x,y,u,v};}\nvoid rectangles() {\n    using T=long long;\n    using D=RegisteredRectangleAddSum<T>;\n\
    \    using R=D::Rectangle;\n    for(int i=0;i<350;++i){\n        std::vector<R>\
    \ choices(1+rnd(60));\n        for(auto& r:choices)r=rect<R>();\n        D d(choices);\n\
    \        std::vector a(22,std::vector<T>(22));\n        for(int j=0;j<185;++j){\n\
    \            R c=choices[rnd(static_cast<int>(choices.size()))];\n           \
    \ int x=rnd(71)-35;\n            assert(d.add(c,x));\n            for(long long\
    \ i=c.left;i<c.right;++i)\n              for(long long j=c.bottom;j<c.top;++j)a[i+11][j+11]+=x;\n\
    \            assert(!d.add({100,100,101,101},23));\n            auto q=rect<R>();\n\
    \            long long expected=0;\n            for(long long i=q.left;i<q.right;++i)\n\
    \              for(long long j=q.bottom;j<q.top;++j)expected+=a[i+11][j+11];\n\
    \            assert(d.sum(q)==expected);\n        }\n    }\n    using M=ModInt<998244353>;\n\
    \    using L=RegisteredRectangleAddSum<M>;\n    constexpr auto lo=std::numeric_limits<long\
    \ long>::min(),hi=std::numeric_limits<long long>::max();\n    const L::Rectangle\
    \ all{lo,lo,hi,hi}, unit{lo,lo,lo+1,lo+1};\n    L full({all,unit});\n    assert(full.add(all,M(7)));\n\
    \    assert(full.add(unit,M(-2)));\n    M length(mx);\n    assert(full.sum(all)==length*length*M(7)-M(2));\n\
    \    assert(full.sum(unit)==M(5));\n    assert(full.sum({hi-1,hi-1,hi,hi})==M(7));\n\
    }\nint main(){elias();inversions();rectangles();}\n"
  code: "#include \"../daily/data-structure/DynamicInversionCount.hpp\"\n#include\
    \ \"../daily/data-structure/EliasFano.hpp\"\n#include \"../daily/data-structure/RegisteredRectangleAddSum.hpp\"\
    \n#include \"../daily/math/ModInt.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <random>\n#include <string>\n\
    #include <vector>\nusing namespace eez::daily;\nusing U=std::uint64_t;\nconstexpr\
    \ U mx=std::numeric_limits<U>::max();\nstd::mt19937_64 rng(42187);\nint rnd(int\
    \ n){return static_cast<int>(rng()%static_cast<unsigned>(n));}\nvoid elias() {\n\
    \    for(int trial=0;trial<900;++trial) {\n        std::vector<U> a(static_cast<std::size_t>(rnd(950)));\n\
    \        for(auto& x:a) {\n            switch(trial%6){\n                case\
    \ 0:x=rng();break;\n                case 1:x=rng()%65536;break;\n            \
    \    case 2:x=mx-rng()%65536;break;\n                case 3:x=rng()%2 ? U(7) :\
    \ mx;break;\n                case 4:x=(rng()%9000)<<45;break;\n              \
    \  default:x=73;break;\n            }\n        }\n        std::sort(a.begin(),a.end());\n\
    \        EliasFano f(a);\n        for(std::size_t i=0;i<a.size();++i)assert(f.at(i)==a[i]);\n\
    \        assert(f.unary_high_bits()<=3*a.size()+1);\n        for(int i=0;i<160;++i)\
    \ {\n            U x=(!a.empty()&&i%3)?a[rng()%a.size()]:rng();\n            auto\
    \ l=std::lower_bound(a.begin(),a.end(),x),r=std::upper_bound(a.begin(),a.end(),x);\n\
    \            assert(f.lower_bound(x)==static_cast<std::size_t>(l-a.begin()));\n\
    \            assert(f.upper_bound(x)==static_cast<std::size_t>(r-a.begin()));\n\
    \            assert(f.count(x)==static_cast<std::size_t>(r-l));\n            assert(f.predecessor(x)==(r==a.begin()?std::optional<U>{}:*(r-1)));\n\
    \            assert(f.successor(x)==(l==a.end()?std::optional<U>{}:*l));\n   \
    \     }\n    }\n    EliasFano f({U(0),mx});\n    assert(f.at(1)==mx&&f.lower_bound(mx)==1&&f.upper_bound(mx)==2&&f.count(0)==1);\n\
    }\nvoid inversions() {\n    for(int it=0;it<500;++it) {\n        int n=1+rnd(85);\n\
    \        std::vector<std::string> a(n);\n        auto cmp=[it](auto const& x,auto\
    \ const& y){return (it%2)?x>y:x<y;};\n        using I=DynamicInversionCount<std::string,decltype(cmp)>;\n\
    \        std::vector<typename I::Candidate> choices;\n        std::vector<std::vector<std::string>>\
    \ bucket(n);\n        for(int i=0;i<n;++i) {\n            a[i]=std::to_string(rnd(21));\n\
    \            for(int j=0;j<10;++j) {\n                auto x=std::to_string(rnd(21));\n\
    \                bucket[i].push_back(x);choices.emplace_back(i,x);\n         \
    \   }\n        }\n        I inv(a,choices,cmp);\n        for(int j=0;j<140;++j)\
    \ {\n            int i=rnd(n);\n            assert(inv.get(i)==a[i]&&!inv.set(i,\"\
    invalid\"));\n            auto x=bucket[i][rnd(10)];\n            assert(inv.set(i,x));\
    \ a[i]=x;\n            std::int64_t count=0,incident=0;\n            for(int l=0;l<n;++l)for(int\
    \ r=l+1;r<n;++r)if(cmp(a[r],a[l])){\n                ++count;\n              \
    \  if(i==l||i==r)++incident;\n            }\n            assert(inv.count()==count&&inv.incident(i)==incident);\n\
    \        }\n    }\n    DynamicInversionCount<bool> bits(std::vector<bool>{true,false,false},{{1,true}});\n\
    \    assert(bits.count()==2 && bits.get(1)==false);\n    assert(bits.set(1,true)\
    \ && bits.count()==2 && bits.get(1)==true);\n}\ntemplate<class R>\nR rect(){int\
    \ x=rnd(22)-11,y=rnd(22)-11,u=rnd(22)-11,v=rnd(22)-11;if(x>u)std::swap(x,u);if(y>v)std::swap(y,v);return\
    \ {x,y,u,v};}\nvoid rectangles() {\n    using T=long long;\n    using D=RegisteredRectangleAddSum<T>;\n\
    \    using R=D::Rectangle;\n    for(int i=0;i<350;++i){\n        std::vector<R>\
    \ choices(1+rnd(60));\n        for(auto& r:choices)r=rect<R>();\n        D d(choices);\n\
    \        std::vector a(22,std::vector<T>(22));\n        for(int j=0;j<185;++j){\n\
    \            R c=choices[rnd(static_cast<int>(choices.size()))];\n           \
    \ int x=rnd(71)-35;\n            assert(d.add(c,x));\n            for(long long\
    \ i=c.left;i<c.right;++i)\n              for(long long j=c.bottom;j<c.top;++j)a[i+11][j+11]+=x;\n\
    \            assert(!d.add({100,100,101,101},23));\n            auto q=rect<R>();\n\
    \            long long expected=0;\n            for(long long i=q.left;i<q.right;++i)\n\
    \              for(long long j=q.bottom;j<q.top;++j)expected+=a[i+11][j+11];\n\
    \            assert(d.sum(q)==expected);\n        }\n    }\n    using M=ModInt<998244353>;\n\
    \    using L=RegisteredRectangleAddSum<M>;\n    constexpr auto lo=std::numeric_limits<long\
    \ long>::min(),hi=std::numeric_limits<long long>::max();\n    const L::Rectangle\
    \ all{lo,lo,hi,hi}, unit{lo,lo,lo+1,lo+1};\n    L full({all,unit});\n    assert(full.add(all,M(7)));\n\
    \    assert(full.add(unit,M(-2)));\n    M length(mx);\n    assert(full.sum(all)==length*length*M(7)-M(2));\n\
    \    assert(full.sum(unit)==M(5));\n    assert(full.sum({hi-1,hi-1,hi,hi})==M(7));\n\
    }\nint main(){elias();inversions();rectangles();}\n"
  dependsOn:
  - daily/data-structure/DynamicInversionCount.hpp
  - daily/data-structure/RegisteredFenwick2D.hpp
  - daily/data-structure/EliasFano.hpp
  - daily/data-structure/StaticBitVector.hpp
  - daily/data-structure/RegisteredRectangleAddSum.hpp
  - daily/data-structure/SeparableRectangleSum.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_rank_inversion_rectangle.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rank_inversion_rectangle.cpp
layout: document
redirect_from:
- /library/tests/daily_rank_inversion_rectangle.cpp
- /library/tests/daily_rank_inversion_rectangle.cpp.html
title: tests/daily_rank_inversion_rectangle.cpp
---
