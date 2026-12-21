---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CoordinateCompression.hpp
    title: "\u5EA7\u6A19\u5727\u7E2E\u3068\u5883\u754C\u306E\u691C\u7D22"
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/LongestCommonSubsequence.hpp
    title: "\u6700\u9577\u5171\u901A\u90E8\u5206\u5217\uFF08LCS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneNeighbors.hpp
    title: "\u5DE6\u53F3\u306E\u6700\u8FD1\u508D\u3068\u30D2\u30B9\u30C8\u30B0\u30E9\
      \u30E0\u306E\u6700\u5927\u9577\u65B9\u5F62"
  - icon: ':warning:'
    path: daily/algorithm/SlidingWindowExtrema.hpp
    title: "\u56FA\u5B9A\u5E45\u306E\u5168\u533A\u9593\u306E\u6700\u5C0F\u30FB\u6700\
      \u5927\u4F4D\u7F6E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/CoordinateCompression.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateCompression.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T, class Less = std::less<>>\nclass CoordinateCompression {\n    std::vector<T>\
    \ keys_;\n    Less less_;\npublic:\n    explicit CoordinateCompression(std::vector<T>\
    \ keys, Less less = {})\n        : keys_(std::move(keys)), less_(std::move(less))\
    \ {\n        std::sort(keys_.begin(), keys_.end(), less_);\n        keys_.erase(std::unique(keys_.begin(),\
    \ keys_.end(), [&](const T& a, const T& b) {\n            return !less_(a,b) &&\
    \ !less_(b,a);\n        }), keys_.end());\n    }\n    std::size_t size() const\
    \ { return keys_.size(); }\n    const std::vector<T>& values() const { return\
    \ keys_; }\n    auto lower(const T& x) const -> std::size_t {\n        return\
    \ std::lower_bound(keys_.begin(), keys_.end(), x, less_) - keys_.begin();\n  \
    \  }\n    auto upper(const T& x) const -> std::size_t {\n        return std::upper_bound(keys_.begin(),\
    \ keys_.end(), x, less_) - keys_.begin();\n    }\n    bool contains(const T& x)\
    \ const {\n        auto i = lower(x);\n        return i < size() && !less_(x,\
    \ keys_[i]);\n    }\n    std::size_t rank(const T& x) const {\n        auto i\
    \ = lower(x);\n        if (i == size() || less_(x, keys_[i])) throw std::out_of_range(\"\
    unregistered coordinate\");\n        return i;\n    }\n    template<class Range>\n\
    \    std::vector<std::size_t> encode(const Range& a) const {\n        std::vector<std::size_t>\
    \ out;\n        for (const auto& x : a) out.push_back(rank(x));\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/InversionCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/InversionCount.hpp.html\n\
    #line 4 \"daily/algorithm/InversionCount.hpp\"\n#include <cstdint>\n#line 6 \"\
    daily/algorithm/InversionCount.hpp\"\n#include <numeric>\n#line 8 \"daily/algorithm/InversionCount.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct InversionProfile {\n    std::uint64_t total\
    \ = 0;\n    std::vector<std::size_t> greater_before, smaller_after;\n};\nnamespace\
    \ inversion_detail {\ntemplate<bool profile, class Seq, class Less>\nInversionProfile\
    \ solve(const Seq& a, Less less) {\n    const std::size_t n = a.size();\n    std::vector<std::size_t>\
    \ id(n), tmp(n);\n    std::iota(id.begin(), id.end(), std::size_t{0});\n    InversionProfile\
    \ out;\n    if constexpr (profile) { out.greater_before.resize(n); out.smaller_after.resize(n);\
    \ }\n    auto sort = [&](auto&& self, std::size_t l, std::size_t r) -> void {\n\
    \        if (r-l < 2) return;\n        auto m = l+(r-l)/2;\n        self(self,l,m);\
    \ self(self,m,r);\n        auto i=l, j=m;\n        for (auto k=l; k<r; ++k) {\n\
    \            if (j<r && (i==m || less(a[id[j]],a[id[i]]))) {\n               \
    \ out.total += m-i;\n                if constexpr (profile) out.greater_before[id[j]]\
    \ += m-i;\n                tmp[k] = id[j++];\n            } else {\n         \
    \       if constexpr (profile) out.smaller_after[id[i]] += j-m;\n            \
    \    tmp[k] = id[i++];\n            }\n        }\n        for (auto k=l; k<r;\
    \ ++k) id[k]=tmp[k];\n    };\n    sort(sort,0,n);\n    return out;\n}\n} // namespace\
    \ inversion_detail\n\ntemplate<class Seq, class Less = std::less<>>\nstd::uint64_t\
    \ inversion_count(const Seq& a, Less less = {}) {\n    return inversion_detail::solve<false>(a,less).total;\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nInversionProfile inversion_profile(const\
    \ Seq& a, Less less = {}) {\n    return inversion_detail::solve<true>(a,less);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
    #line 7 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class LisOrder { strict, nondecreasing };\nstruct LisResult {\n  \
    \  std::vector<std::size_t> indices, ending_length;\n};\nnamespace lis_detail\
    \ {\ntemplate<class Seq, class Less, class Visit>\nstd::vector<std::size_t> tails(const\
    \ Seq& a, LisOrder order, Less less, Visit visit) {\n    std::vector<std::size_t>\
    \ t;\n    for (std::size_t i=0; i<a.size(); ++i) {\n        auto before = [&](auto\
    \ x, auto y) { return less(a[x],a[y]); };\n        auto it = order == LisOrder::strict\
    \ ? std::lower_bound(t.begin(),t.end(),i,before)\n                           \
    \                 : std::upper_bound(t.begin(),t.end(),i,before);\n        auto\
    \ k = static_cast<std::size_t>(it-t.begin());\n        visit(i,k,k ? t[k-1] :\
    \ a.size());\n        if (it == t.end()) t.push_back(i); else *it = i;\n    }\n\
    \    return t;\n}\n} // namespace lis_detail\n\ntemplate<class Seq, class Less\
    \ = std::less<>>\nstd::size_t lis_length(const Seq& a, LisOrder order = LisOrder::strict,\
    \ Less less = {}) {\n    return lis_detail::tails(a,order,less,[](auto,auto,auto){}).size();\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nLisResult longest_increasing_subsequence(const\
    \ Seq& a, LisOrder order = LisOrder::strict, Less less = {}) {\n    LisResult\
    \ out;\n    out.ending_length.resize(a.size());\n    std::vector<std::size_t>\
    \ prev(a.size());\n    auto t = lis_detail::tails(a,order,less,[&](auto i, auto\
    \ k, auto p){\n        out.ending_length[i] = k+1;\n        prev[i] = p;\n   \
    \ });\n    if (!t.empty()) {\n        for (auto i=t.back(); i!=a.size(); i=prev[i])\
    \ out.indices.push_back(i);\n        std::reverse(out.indices.begin(),out.indices.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LongestCommonSubsequence.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestCommonSubsequence.hpp.html\n\
    #line 8 \"daily/algorithm/LongestCommonSubsequence.hpp\"\n\nnamespace eez::daily\
    \ {\n\nnamespace lcs_detail {\nusing Indices = std::vector<std::pair<std::size_t,std::size_t>>;\n\
    // Prefix lengths against the shorter sequence; backward scans compute suffixes.\n\
    template<class Match>\nstd::vector<std::size_t> row(std::size_t l, std::size_t\
    \ r, std::size_t p, std::size_t q,\n                             bool backward,\
    \ Match& match) {\n    std::vector<std::size_t> d(q-p+1);\n    for (std::size_t\
    \ i=0; i<r-l; ++i) {\n        std::size_t diag=0;\n        for (std::size_t j=0;\
    \ j<q-p; ++j) {\n            auto old=d[j+1];\n            d[j+1] = match(backward?r-1-i:l+i,\
    \ backward?q-1-j:p+j) ? diag+1 : std::max(d[j],old);\n            diag=old;\n\
    \        }\n    }\n    return d;\n}\ntemplate<class Match>\nIndices witness(std::size_t\
    \ n, std::size_t m, Match match, bool swap_axes) {\n    Indices out;\n    auto\
    \ add=[&](auto i, auto j){ if (swap_axes) out.emplace_back(j,i); else out.emplace_back(i,j);\
    \ };\n    auto rec=[&](auto&& self, std::size_t l, std::size_t r, std::size_t\
    \ p, std::size_t q)->void {\n        if (l==r || p==q) return;\n        if (r-l==1)\
    \ { for (auto j=p;j<q;++j) if (match(l,j)) { add(l,j); break; } return; }\n  \
    \      if (q-p==1) { for (auto i=l;i<r;++i) if (match(i,p)) { add(i,p); break;\
    \ } return; }\n        const auto mid=l+(r-l)/2;\n        std::size_t split=0;\n\
    \        {\n            auto left=row(l,mid,p,q,false,match), right=row(mid,r,p,q,true,match);\n\
    \            for (std::size_t j=1;j<=q-p;++j)\n                if (left[j]+right[q-p-j]\
    \ > left[split]+right[q-p-split]) split=j;\n        }\n        self(self,l,mid,p,p+split);\
    \ self(self,mid,r,p+split,q);\n    };\n    rec(rec,0,n,0,m);\n    return out;\n\
    }\n} // namespace lcs_detail\n\ntemplate<class A, class B, class Eq=std::equal_to<>>\n\
    std::size_t lcs_length(const A& a, const B& b, Eq eq={}) {\n    const std::size_t\
    \ n=a.size(), m=b.size();\n    if (n==0 || m==0) return 0;\n    bool swap_axes=n<m;\n\
    \    auto match=[&](auto i,auto j){return swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n\
    \    return lcs_detail::row(0,std::max(n,m),0,std::min(n,m),false,match).back();\n\
    }\ntemplate<class A, class B, class Eq=std::equal_to<>>\nstd::vector<std::pair<std::size_t,std::size_t>>\
    \ lcs_indices(const A& a, const B& b, Eq eq={}) {\n    const std::size_t n=a.size(),\
    \ m=b.size();\n    bool swap_axes=n<m;\n    auto match=[&](auto i,auto j){return\
    \ swap_axes ? eq(a[j],b[i]) : eq(a[i],b[j]);};\n    return lcs_detail::witness(std::max(n,m),std::min(n,m),match,swap_axes);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SlidingWindowExtrema.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingWindowExtrema.hpp.html\n\
    #line 4 \"daily/algorithm/SlidingWindowExtrema.hpp\"\n#include <deque>\n#line\
    \ 8 \"daily/algorithm/SlidingWindowExtrema.hpp\"\n\nnamespace eez::daily {\n\n\
    enum class WindowTie { first, last };\n\n// One index for each full window. less<>\
    \ selects minima, greater<> maxima.\ntemplate<class Seq, class Better = std::less<>>\n\
    std::vector<std::size_t> sliding_argbest(const Seq& a, std::size_t width,\n  \
    \                                        Better better = {}, WindowTie tie = WindowTie::first)\
    \ {\n    if (!width) throw std::invalid_argument(\"window width must be positive\"\
    );\n    std::vector<std::size_t> out;\n    if (width > a.size()) return out;\n\
    \    out.reserve(a.size()-width+1);\n    std::deque<std::size_t> q;\n    for (std::size_t\
    \ i=0; i<a.size(); ++i) {\n        if (i>=width && q.front()==i-width) q.pop_front();\n\
    \        while (!q.empty() && (tie == WindowTie::first ? better(a[i],a[q.back()])\n\
    \                                                       : !better(a[q.back()],a[i])))\
    \ q.pop_back();\n        q.push_back(i);\n        if (i>=width-1) out.push_back(q.front());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MonotoneNeighbors.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneNeighbors.hpp.html\n\
    #line 6 \"daily/algorithm/MonotoneNeighbors.hpp\"\n#include <limits>\n#line 8\
    \ \"daily/algorithm/MonotoneNeighbors.hpp\"\n#include <type_traits>\n#line 10\
    \ \"daily/algorithm/MonotoneNeighbors.hpp\"\n\nnamespace eez::daily {\n\nenum\
    \ class NeighborSide { left, right };\nenum class NeighborOrder { strict, or_equal\
    \ };\n\n// Missing neighbors use a.size(). better selects smaller or larger elements.\n\
    template<class Seq, class Better = std::less<>>\nstd::vector<std::size_t> nearest_better(const\
    \ Seq& a, NeighborSide side,\n    NeighborOrder order = NeighborOrder::strict,\
    \ Better better = {}) {\n    const auto n = a.size();\n    std::vector<std::size_t>\
    \ ans(n,n), st;\n    for (std::size_t t=0; t<n; ++t) {\n        auto i = side\
    \ == NeighborSide::left ? t : n-1-t;\n        while (!st.empty() && (order==NeighborOrder::strict\
    \ ? !better(a[st.back()],a[i])\n                                             \
    \                : better(a[i],a[st.back()]))) st.pop_back();\n        if (!st.empty())\
    \ ans[i]=st.back();\n        st.push_back(i);\n    }\n    return ans;\n}\n\nstruct\
    \ HistogramRectangle {\n    std::size_t left=0, right=0;  // half-open [left,right)\n\
    \    std::uint64_t height=0, area=0;\n};\ntemplate<class Seq>\nHistogramRectangle\
    \ largest_histogram_rectangle(const Seq& h) {\n    using T = std::remove_cvref_t<decltype(h[0])>;\n\
    \    static_assert(std::is_integral_v<T> && sizeof(T)<=8);\n    HistogramRectangle\
    \ ans;\n    std::vector<std::size_t> st;\n    auto flush = [&](std::size_t r)\
    \ {\n        const auto height = static_cast<std::uint64_t>(h[st.back()]);\n \
    \       st.pop_back();\n        const auto l = st.empty() ? 0 : st.back()+1;\n\
    \        const auto width = r-l;\n        if (height > std::numeric_limits<std::uint64_t>::max()/width)\n\
    \            throw std::overflow_error(\"histogram area exceeds uint64_t\");\n\
    \        if (height*width>ans.area) ans={l,r,height,height*width};\n    };\n \
    \   for (std::size_t i=0; i<h.size(); ++i) {\n        if constexpr (std::is_signed_v<T>)\
    \ if (h[i]<0) throw std::invalid_argument(\"negative height\");\n        while\
    \ (!st.empty() && h[st.back()]>=h[i]) flush(i);\n        st.push_back(i);\n  \
    \  }\n    while (!st.empty()) flush(h.size());\n    return ans;\n}\n\n} // namespace\
    \ eez::daily\n#line 8 \"tests/daily_sequence.cpp\"\n#include <cassert>\n#line\
    \ 10 \"tests/daily_sequence.cpp\"\n#include <iostream>\n#line 13 \"tests/daily_sequence.cpp\"\
    \n#include <random>\n#include <set>\n#include <string>\n#line 17 \"tests/daily_sequence.cpp\"\
    \n\nusing namespace eez::daily;\nusing Ids=std::vector<std::size_t>;\nusing Seq=std::vector<int>;\n\
    \ntemplate<class Less>\nvoid check_ordered(const Seq& a, Less less) {\n    const\
    \ auto n=a.size();\n    const std::set<int,Less> keys(a.begin(),a.end(),less);\n\
    \    CoordinateCompression cc(a,less);\n    assert(cc.values()==Seq(keys.begin(),keys.end()));\n\
    \    for (int x=-1;x<=4;++x) {\n        assert(cc.lower(x)==static_cast<std::size_t>(std::distance(keys.begin(),keys.lower_bound(x))));\n\
    \        assert(cc.upper(x)==static_cast<std::size_t>(std::distance(keys.begin(),keys.upper_bound(x))));\n\
    \        assert(cc.contains(x)==keys.contains(x));\n    }\n    const auto ranks=cc.encode(a);\n\
    \    for (std::size_t i=0;i<n;++i) assert(cc.values()[ranks[i]]==a[i]);\n    std::uint64_t\
    \ count=0;\n    Ids before(n),after(n);\n    for (std::size_t i=0;i<n;++i) for\
    \ (std::size_t j=i+1;j<n;++j)\n        if(less(a[j],a[i])) {++count;++after[i];++before[j];}\n\
    \    const auto ip=inversion_profile(a,less);\n    assert(ip.total==count && inversion_count(a,less)==count\
    \ && ip.greater_before==before && ip.smaller_after==after);\n    for (auto order\
    \ : {LisOrder::strict,LisOrder::nondecreasing}) {\n        auto ok=[&](auto i,auto\
    \ j){return order==LisOrder::strict?less(a[i],a[j]):!less(a[j],a[i]);};\n    \
    \    Ids dp(n,1); std::size_t best=0;\n        for (std::size_t i=0;i<n;++i) {\n\
    \            for(std::size_t j=0;j<i;++j) if(ok(j,i)) dp[i]=std::max(dp[i],dp[j]+1);\n\
    \            best=std::max(best,dp[i]);\n        }\n        auto [ids,ending]=longest_increasing_subsequence(a,order,less);\n\
    \        assert(ending==dp && ids.size()==best && lis_length(a,order,less)==best);\n\
    \        for(auto i:ids) assert(i<n);\n        for(std::size_t k=1;k<ids.size();++k)\
    \ assert(ids[k-1]<ids[k] && ok(ids[k-1],ids[k]));\n    }\n    for(auto side:{NeighborSide::left,\
    \ NeighborSide::right}) for(auto order:{NeighborOrder::strict,NeighborOrder::or_equal})\
    \ {\n        auto ids=nearest_better(a,side,order,less);\n        for(std::size_t\
    \ i=0;i<n;++i) {\n            std::size_t target=n;\n            for(std::size_t\
    \ j=0;j<n;++j) if((side==NeighborSide::left?j<i:j>i) &&\n                (order==NeighborOrder::strict\
    \ ? less(a[j],a[i]) : !less(a[i],a[j]))) {\n                target=j; if(side==NeighborSide::right)\
    \ break;\n            }\n            assert(ids[i]==target);\n        }\n    }\n\
    \    for(std::size_t w=1;w<=n+1;++w) for(auto tie:{WindowTie::first,WindowTie::last})\
    \ {\n        auto ids=sliding_argbest(a,w,less,tie);\n        assert(ids.size()==(w<=n?n-w+1:0));\n\
    \        for(std::size_t l=0;l<ids.size();++l) {\n            auto best=l;\n \
    \           for(auto j=l+1;j<l+w;++j)\n                if(less(a[j],a[best]) ||\
    \ (tie==WindowTie::last && a[j]==a[best])) best=j;\n            assert(ids[l]==best);\n\
    \        }\n    }\n}\n\ntemplate<class A,class B,class Eq>\nvoid check_lcs(const\
    \ A& a,const B& b,Eq eq) {\n    const std::size_t n=a.size(),m=b.size();\n   \
    \ std::vector<Ids> d(n+1,Ids(m+1));\n    for(std::size_t i=0;i<n;++i) for(std::size_t\
    \ j=0;j<m;++j) {\n        d[i+1][j+1]=std::max(d[i+1][j],d[i][j+1]);\n       \
    \ if(eq(a[i],b[j])) d[i+1][j+1]=std::max(d[i+1][j+1],d[i][j]+1);\n    }\n    assert(lcs_length(a,b,eq)==d[n][m]);\n\
    \    auto pairs=lcs_indices(a,b,eq);\n    assert(pairs.size()==d[n][m]);\n   \
    \ for(std::size_t k=0;k<pairs.size();++k) {\n        auto [i,j]=pairs[k]; assert(i<n\
    \ && j<m && eq(a[i],b[j]));\n        if(k) assert(pairs[k-1].first<i && pairs[k-1].second<j);\n\
    \    }\n}\n\nvoid check_histogram(const Seq& a) {\n    const auto rect=largest_histogram_rectangle(a);\n\
    \    std::uint64_t best=0;\n    for(std::size_t i=0;i<a.size();++i) {\n      \
    \  int mn=a[i];\n        for(std::size_t j=i;j<a.size();++j) {\n            mn=std::min(mn,a[j]);\n\
    \            best=std::max(best,std::uint64_t(mn)*(j-i+1));\n        }\n    }\n\
    \    assert(rect.left<=rect.right && rect.right<=a.size());\n    assert(rect.height*(rect.right-rect.left)==best\
    \ && rect.area==best);\n    for(auto i=rect.left;i<rect.right;++i) assert(rect.height<=std::uint64_t(a[i]));\n\
    }\nint main() {\n    std::size_t sequences=0,pairs=0;\n    std::vector<Seq> small;\n\
    \    for(int n=0,p=1;n<=8;++n,p*=3) for(int mask=0;mask<p;++mask) {\n        Seq\
    \ a(n); int m=mask; for(int& x:a){x=m%3;m/=3;}\n        check_ordered(a,std::less<>{});check_ordered(a,std::greater<>{});check_histogram(a);++sequences;\n\
    \        if(n<=4) small.push_back(a);\n    }\n    for(const auto& a:small) for(const\
    \ auto& b:small) {check_lcs(a,b,std::equal_to<>{});++pairs;}\n    std::mt19937\
    \ gen(113);\n    for(int t=0;t<1700;++t) {\n        Seq a(gen()%35),b(gen()%35);\n\
    \        for(auto& x:a) x=gen()%8;\n        for(auto& x:b) x=gen()%8;\n      \
    \  check_lcs(a,b,std::equal_to<>{});++pairs;\n        if(t<200){check_ordered(a,std::less<>{});check_histogram(a);++sequences;}\n\
    \    }\n    struct Key {int k;}; auto by_key=[](auto x,auto y){return x.k<y.k;};\n\
    \    CoordinateCompression keys(std::vector<Key>{ {1},{1},{0} },by_key);\n   \
    \ assert(keys.size()==2 && keys.rank(Key{1})==1 && !keys.contains(Key{2}));\n\
    \    bool missing=false;\n    try { (void)keys.rank(Key{2}); } catch(const std::out_of_range&)\
    \ { missing=true; } assert(missing);\n    std::vector<Key> keyseq{ {3},{1},{1},{2}\
    \ };\n    assert(lis_length(keyseq,LisOrder::nondecreasing,by_key)==3 && inversion_count(keyseq,by_key)==3);\n\
    \    auto heterogeneous=[](Key a,int b){return a.k==b;};\n    check_lcs(keyseq,Seq{1},heterogeneous);check_lcs(keyseq,Seq{2,2,3,0,1,1},heterogeneous);\n\
    \    struct IntSized {\n        Seq a;\n        int size() const { return static_cast<int>(a.size());\
    \ }\n        int operator[](std::size_t i) const { return a[i]; }\n    };\n  \
    \  check_lcs(IntSized{ {2,1,3} },Seq{1,3},std::equal_to<>{});\n    check_lcs(Seq{1,3},IntSized{\
    \ {2,1,3} },std::equal_to<>{});\n    check_lcs(IntSized{},Seq{1,3},std::equal_to<>{});\n\
    \    bool invalid=false;try{(void)sliding_argbest(Seq{},0);}catch(const std::invalid_argument&){invalid=true;}assert(invalid);\n\
    \    bool negative=false;try{(void)largest_histogram_rectangle(Seq{2,-1});}catch(const\
    \ std::invalid_argument&){negative=true;}assert(negative);\n    auto hi=std::numeric_limits<std::uint64_t>::max();\n\
    \    assert(largest_histogram_rectangle(std::vector{hi}).area==hi);\n    bool\
    \ overflow=false; try{(void)largest_histogram_rectangle(std::vector{hi,hi});}catch(const\
    \ std::overflow_error&){overflow=true;}assert(overflow);\n    Seq desc(100000);std::iota(desc.rbegin(),desc.rend(),0);\n\
    \    auto ip=inversion_profile(desc);\n    assert(ip.total==4999950000ULL && ip.greater_before.back()==99999\
    \ && ip.smaller_after.front()==99999);\n    assert(lis_length(desc)==1 && lis_length(desc,LisOrder::strict,std::greater<>{})==desc.size());\n\
    \    auto w=sliding_argbest(desc,1000);assert(w.size()==99001 && w.front()==999\
    \ && w.back()==99999);\n    check_lcs(std::string(\"abracadabra\"),std::string(\"\
    cadabra\"),std::equal_to<>{});\n    std::cout<<sequences<<\" sequences / \"<<pairs<<\"\
    \ LCS pairs / 100k boundary OK\\n\";\n}\n"
  code: "#include \"../daily/algorithm/CoordinateCompression.hpp\"\n#include \"../daily/algorithm/InversionCount.hpp\"\
    \n#include \"../daily/algorithm/LongestIncreasingSubsequence.hpp\"\n#include \"\
    ../daily/algorithm/LongestCommonSubsequence.hpp\"\n#include \"../daily/algorithm/SlidingWindowExtrema.hpp\"\
    \n#include \"../daily/algorithm/MonotoneNeighbors.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <numeric>\n#include <random>\n#include <set>\n#include <string>\n#include\
    \ <vector>\n\nusing namespace eez::daily;\nusing Ids=std::vector<std::size_t>;\n\
    using Seq=std::vector<int>;\n\ntemplate<class Less>\nvoid check_ordered(const\
    \ Seq& a, Less less) {\n    const auto n=a.size();\n    const std::set<int,Less>\
    \ keys(a.begin(),a.end(),less);\n    CoordinateCompression cc(a,less);\n    assert(cc.values()==Seq(keys.begin(),keys.end()));\n\
    \    for (int x=-1;x<=4;++x) {\n        assert(cc.lower(x)==static_cast<std::size_t>(std::distance(keys.begin(),keys.lower_bound(x))));\n\
    \        assert(cc.upper(x)==static_cast<std::size_t>(std::distance(keys.begin(),keys.upper_bound(x))));\n\
    \        assert(cc.contains(x)==keys.contains(x));\n    }\n    const auto ranks=cc.encode(a);\n\
    \    for (std::size_t i=0;i<n;++i) assert(cc.values()[ranks[i]]==a[i]);\n    std::uint64_t\
    \ count=0;\n    Ids before(n),after(n);\n    for (std::size_t i=0;i<n;++i) for\
    \ (std::size_t j=i+1;j<n;++j)\n        if(less(a[j],a[i])) {++count;++after[i];++before[j];}\n\
    \    const auto ip=inversion_profile(a,less);\n    assert(ip.total==count && inversion_count(a,less)==count\
    \ && ip.greater_before==before && ip.smaller_after==after);\n    for (auto order\
    \ : {LisOrder::strict,LisOrder::nondecreasing}) {\n        auto ok=[&](auto i,auto\
    \ j){return order==LisOrder::strict?less(a[i],a[j]):!less(a[j],a[i]);};\n    \
    \    Ids dp(n,1); std::size_t best=0;\n        for (std::size_t i=0;i<n;++i) {\n\
    \            for(std::size_t j=0;j<i;++j) if(ok(j,i)) dp[i]=std::max(dp[i],dp[j]+1);\n\
    \            best=std::max(best,dp[i]);\n        }\n        auto [ids,ending]=longest_increasing_subsequence(a,order,less);\n\
    \        assert(ending==dp && ids.size()==best && lis_length(a,order,less)==best);\n\
    \        for(auto i:ids) assert(i<n);\n        for(std::size_t k=1;k<ids.size();++k)\
    \ assert(ids[k-1]<ids[k] && ok(ids[k-1],ids[k]));\n    }\n    for(auto side:{NeighborSide::left,\
    \ NeighborSide::right}) for(auto order:{NeighborOrder::strict,NeighborOrder::or_equal})\
    \ {\n        auto ids=nearest_better(a,side,order,less);\n        for(std::size_t\
    \ i=0;i<n;++i) {\n            std::size_t target=n;\n            for(std::size_t\
    \ j=0;j<n;++j) if((side==NeighborSide::left?j<i:j>i) &&\n                (order==NeighborOrder::strict\
    \ ? less(a[j],a[i]) : !less(a[i],a[j]))) {\n                target=j; if(side==NeighborSide::right)\
    \ break;\n            }\n            assert(ids[i]==target);\n        }\n    }\n\
    \    for(std::size_t w=1;w<=n+1;++w) for(auto tie:{WindowTie::first,WindowTie::last})\
    \ {\n        auto ids=sliding_argbest(a,w,less,tie);\n        assert(ids.size()==(w<=n?n-w+1:0));\n\
    \        for(std::size_t l=0;l<ids.size();++l) {\n            auto best=l;\n \
    \           for(auto j=l+1;j<l+w;++j)\n                if(less(a[j],a[best]) ||\
    \ (tie==WindowTie::last && a[j]==a[best])) best=j;\n            assert(ids[l]==best);\n\
    \        }\n    }\n}\n\ntemplate<class A,class B,class Eq>\nvoid check_lcs(const\
    \ A& a,const B& b,Eq eq) {\n    const std::size_t n=a.size(),m=b.size();\n   \
    \ std::vector<Ids> d(n+1,Ids(m+1));\n    for(std::size_t i=0;i<n;++i) for(std::size_t\
    \ j=0;j<m;++j) {\n        d[i+1][j+1]=std::max(d[i+1][j],d[i][j+1]);\n       \
    \ if(eq(a[i],b[j])) d[i+1][j+1]=std::max(d[i+1][j+1],d[i][j]+1);\n    }\n    assert(lcs_length(a,b,eq)==d[n][m]);\n\
    \    auto pairs=lcs_indices(a,b,eq);\n    assert(pairs.size()==d[n][m]);\n   \
    \ for(std::size_t k=0;k<pairs.size();++k) {\n        auto [i,j]=pairs[k]; assert(i<n\
    \ && j<m && eq(a[i],b[j]));\n        if(k) assert(pairs[k-1].first<i && pairs[k-1].second<j);\n\
    \    }\n}\n\nvoid check_histogram(const Seq& a) {\n    const auto rect=largest_histogram_rectangle(a);\n\
    \    std::uint64_t best=0;\n    for(std::size_t i=0;i<a.size();++i) {\n      \
    \  int mn=a[i];\n        for(std::size_t j=i;j<a.size();++j) {\n            mn=std::min(mn,a[j]);\n\
    \            best=std::max(best,std::uint64_t(mn)*(j-i+1));\n        }\n    }\n\
    \    assert(rect.left<=rect.right && rect.right<=a.size());\n    assert(rect.height*(rect.right-rect.left)==best\
    \ && rect.area==best);\n    for(auto i=rect.left;i<rect.right;++i) assert(rect.height<=std::uint64_t(a[i]));\n\
    }\nint main() {\n    std::size_t sequences=0,pairs=0;\n    std::vector<Seq> small;\n\
    \    for(int n=0,p=1;n<=8;++n,p*=3) for(int mask=0;mask<p;++mask) {\n        Seq\
    \ a(n); int m=mask; for(int& x:a){x=m%3;m/=3;}\n        check_ordered(a,std::less<>{});check_ordered(a,std::greater<>{});check_histogram(a);++sequences;\n\
    \        if(n<=4) small.push_back(a);\n    }\n    for(const auto& a:small) for(const\
    \ auto& b:small) {check_lcs(a,b,std::equal_to<>{});++pairs;}\n    std::mt19937\
    \ gen(113);\n    for(int t=0;t<1700;++t) {\n        Seq a(gen()%35),b(gen()%35);\n\
    \        for(auto& x:a) x=gen()%8;\n        for(auto& x:b) x=gen()%8;\n      \
    \  check_lcs(a,b,std::equal_to<>{});++pairs;\n        if(t<200){check_ordered(a,std::less<>{});check_histogram(a);++sequences;}\n\
    \    }\n    struct Key {int k;}; auto by_key=[](auto x,auto y){return x.k<y.k;};\n\
    \    CoordinateCompression keys(std::vector<Key>{ {1},{1},{0} },by_key);\n   \
    \ assert(keys.size()==2 && keys.rank(Key{1})==1 && !keys.contains(Key{2}));\n\
    \    bool missing=false;\n    try { (void)keys.rank(Key{2}); } catch(const std::out_of_range&)\
    \ { missing=true; } assert(missing);\n    std::vector<Key> keyseq{ {3},{1},{1},{2}\
    \ };\n    assert(lis_length(keyseq,LisOrder::nondecreasing,by_key)==3 && inversion_count(keyseq,by_key)==3);\n\
    \    auto heterogeneous=[](Key a,int b){return a.k==b;};\n    check_lcs(keyseq,Seq{1},heterogeneous);check_lcs(keyseq,Seq{2,2,3,0,1,1},heterogeneous);\n\
    \    struct IntSized {\n        Seq a;\n        int size() const { return static_cast<int>(a.size());\
    \ }\n        int operator[](std::size_t i) const { return a[i]; }\n    };\n  \
    \  check_lcs(IntSized{ {2,1,3} },Seq{1,3},std::equal_to<>{});\n    check_lcs(Seq{1,3},IntSized{\
    \ {2,1,3} },std::equal_to<>{});\n    check_lcs(IntSized{},Seq{1,3},std::equal_to<>{});\n\
    \    bool invalid=false;try{(void)sliding_argbest(Seq{},0);}catch(const std::invalid_argument&){invalid=true;}assert(invalid);\n\
    \    bool negative=false;try{(void)largest_histogram_rectangle(Seq{2,-1});}catch(const\
    \ std::invalid_argument&){negative=true;}assert(negative);\n    auto hi=std::numeric_limits<std::uint64_t>::max();\n\
    \    assert(largest_histogram_rectangle(std::vector{hi}).area==hi);\n    bool\
    \ overflow=false; try{(void)largest_histogram_rectangle(std::vector{hi,hi});}catch(const\
    \ std::overflow_error&){overflow=true;}assert(overflow);\n    Seq desc(100000);std::iota(desc.rbegin(),desc.rend(),0);\n\
    \    auto ip=inversion_profile(desc);\n    assert(ip.total==4999950000ULL && ip.greater_before.back()==99999\
    \ && ip.smaller_after.front()==99999);\n    assert(lis_length(desc)==1 && lis_length(desc,LisOrder::strict,std::greater<>{})==desc.size());\n\
    \    auto w=sliding_argbest(desc,1000);assert(w.size()==99001 && w.front()==999\
    \ && w.back()==99999);\n    check_lcs(std::string(\"abracadabra\"),std::string(\"\
    cadabra\"),std::equal_to<>{});\n    std::cout<<sequences<<\" sequences / \"<<pairs<<\"\
    \ LCS pairs / 100k boundary OK\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/CoordinateCompression.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  - daily/algorithm/LongestCommonSubsequence.hpp
  - daily/algorithm/SlidingWindowExtrema.hpp
  - daily/algorithm/MonotoneNeighbors.hpp
  isVerificationFile: false
  path: tests/daily_sequence.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_sequence.cpp
layout: document
redirect_from:
- /library/tests/daily_sequence.cpp
- /library/tests/daily_sequence.cpp.html
title: tests/daily_sequence.cpp
---
