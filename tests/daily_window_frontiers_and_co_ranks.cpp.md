---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/MonotoneWindowFrontiers.hpp
    title: "\u5C3A\u53D6\u308A\u6CD5\u306B\u3088\u308B\u53EF\u5909\u9577\u533A\u9593\
      \u306E\u5883\u754C"
  - icon: ':warning:'
    path: daily/algorithm/SortedMergeView.hpp
    title: "\u4E8C\u3064\u306E\u6574\u5217\u5217\u306E\u5B89\u5B9A\u30DE\u30FC\u30B8\
      \u4E0A\u3067\u9806\u4F4D\u7167\u4F1A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/MonotoneWindowFrontiers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneWindowFrontiers.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct MonotoneWindowInterval\
    \ {\n    std::size_t l,r;\n    bool operator==(const MonotoneWindowInterval&)\
    \ const=default;\n};\nstruct MonotoneWindowFrontiers {\n    std::vector<std::size_t>\
    \ right;\n    std::uint64_t nonempty_count=0;\n    std::optional<MonotoneWindowInterval>\
    \ shortest,longest;\n};\n\nnamespace monotone_windows_detail {\ninline void check(std::size_t\
    \ n) {\n    if (n>std::numeric_limits<std::uint32_t>::max() || n==std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"monotone window size\");\n}\ninline void add(MonotoneWindowFrontiers&\
    \ out,std::size_t l,std::size_t first,std::size_t last) {\n    if (first>last)\
    \ return;\n    out.nonempty_count+=last-first+1;\n    // Left endpoints are processed\
    \ in ascending order, so equal-length\n    // witnesses already in the result\
    \ win ties.\n    if (!out.shortest || first-l<out.shortest->r-out.shortest->l)\
    \ out.shortest=MonotoneWindowInterval{l,first};\n    if (!out.longest || last-l>out.longest->r-out.longest->l)\
    \ out.longest=MonotoneWindowInterval{l,last};\n}\n} // namespace monotone_windows_detail\n\
    \n// Every subwindow of a valid window is valid; empty windows are valid.\n//\
    \ State starts empty. try_push_right(i) pushes iff the window stays valid;\n//\
    \ false must leave the state untouched. pop_left(i) removes an active item.\n\
    template<class State>\nMonotoneWindowFrontiers monotone_max_right(std::size_t\
    \ n,State& state) {\n    monotone_windows_detail::check(n);\n    MonotoneWindowFrontiers\
    \ out;\n    out.right.reserve(n);\n    std::size_t r=0;\n    for (std::size_t\
    \ l=0;l<n;++l) {\n        while (r<n && state.try_push_right(r)) ++r;\n      \
    \  out.right.push_back(r);\n        monotone_windows_detail::add(out,l,l+1,r);\n\
    \        if (l<r) state.pop_left(l);\n        else ++r;\n    }\n    return out;\n\
    }\n\n// Every superwindow of a valid window is valid. State starts empty and\n\
    // exposes push_right(i), pop_left(i), and accepts(l,r) on the current window.\n\
    // The frontier uses n+1 for a left endpoint with no valid right endpoint.\ntemplate<class\
    \ State>\nMonotoneWindowFrontiers monotone_min_right(std::size_t n,State& state)\
    \ {\n    monotone_windows_detail::check(n);\n    MonotoneWindowFrontiers out;\n\
    \    out.right.reserve(n);\n    std::size_t r=0;\n    for (std::size_t l=0;l<n;++l)\
    \ {\n        auto valid=state.accepts(l,r);\n        while (r<n && !valid) {\n\
    \            state.push_right(r++);\n            valid=state.accepts(l,r);\n \
    \       }\n        out.right.push_back(valid?r:n+1);\n        if (valid) monotone_windows_detail::add(out,l,r==l?l+1:r,n);\n\
    \        if (l<r) state.pop_left(l);\n        else ++r;\n    }\n    return out;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SortedMergeView.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SortedMergeView.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/algorithm/SortedMergeView.hpp\"\n#include\
    \ <functional>\n#line 7 \"daily/algorithm/SortedMergeView.hpp\"\n#include <span>\n\
    #line 9 \"daily/algorithm/SortedMergeView.hpp\"\n#include <utility>\n\nnamespace\
    \ eez::daily {\n\n// Nonowning stable merge of two ranges already sorted by the\
    \ same order.\ntemplate<class T,class Less=std::less<T>>\nclass SortedMergeView\
    \ {\n    std::span<const T> a_,b_;\n    [[no_unique_address]] Less less_;\n  \
    \  bool second_first(std::size_t i,std::size_t j) const {\n        return j<b_.size()\
    \ && (i==a_.size() || less_(b_[j],a_[i]));\n    }\npublic:\n    struct Location\
    \ {\n        bool second;\n        std::size_t index;\n        bool operator==(const\
    \ Location&) const=default;\n    };\n    SortedMergeView(std::span<const T> a,std::span<const\
    \ T> b,Less less=Less{})\n        :a_(a),b_(b),less_(std::move(less)) {\n    \
    \    if (b_.size()>std::numeric_limits<std::size_t>::max()-a_.size())\n      \
    \      throw std::length_error(\"merge length\");\n    }\n    std::size_t size()\
    \ const { return a_.size()+b_.size(); }\n    // Numbers of a- and b-elements in\
    \ the first k merged positions.\n    std::pair<std::size_t,std::size_t> split(std::size_t\
    \ k) const {\n        if (k>size()) throw std::out_of_range(\"merge split\");\n\
    \        std::size_t lo=k>b_.size()?k-b_.size():0,hi=std::min(k,a_.size());\n\
    \        while (lo<hi) {\n            const auto i=lo+(hi-lo)/2,j=k-i;\n     \
    \       if (j && i<a_.size() && !less_(b_[j-1],a_[i])) lo=i+1;\n            else\
    \ hi=i;\n        }\n        return {lo,k-lo};\n    }\n    Location location(std::size_t\
    \ k) const {\n        if (k>=size()) throw std::out_of_range(\"merge position\"\
    );\n        const auto [i,j]=split(k);\n        return second_first(i,j)?Location{true,j}:Location{false,i};\n\
    \    }\n    const T& at(std::size_t k) const {\n        const auto z=location(k);\n\
    \        return z.second?b_[z.index]:a_[z.index];\n    }\n    std::size_t count_before(const\
    \ T& value) const {\n        const auto a=std::lower_bound(a_.begin(),a_.end(),value,less_)-a_.begin();\n\
    \        const auto b=std::lower_bound(b_.begin(),b_.end(),value,less_)-b_.begin();\n\
    \        return static_cast<std::size_t>(a)+static_cast<std::size_t>(b);\n   \
    \ }\n    std::size_t count_through(const T& value) const {\n        const auto\
    \ a=std::upper_bound(a_.begin(),a_.end(),value,less_)-a_.begin();\n        const\
    \ auto b=std::upper_bound(b_.begin(),b_.end(),value,less_)-b_.begin();\n     \
    \   return static_cast<std::size_t>(a)+static_cast<std::size_t>(b);\n    }\n \
    \   template<class Emit>\n    void visit(std::size_t l,std::size_t r,Emit emit)\
    \ const {\n        if (l>r || r>size()) throw std::out_of_range(\"merge range\"\
    );\n        auto [i,j]=split(l);\n        for (;l<r;++l) {\n            if (second_first(i,j))\
    \ { emit(Location{true,j},b_[j]); ++j; }\n            else { emit(Location{false,i},a_[i]);\
    \ ++i; }\n        }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"tests/daily_window_frontiers_and_co_ranks.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 7 \"tests/daily_window_frontiers_and_co_ranks.cpp\"\
    \n#include <deque>\n#line 9 \"tests/daily_window_frontiers_and_co_ranks.cpp\"\n\
    #include <numeric>\n#include <random>\n#include <tuple>\n#line 13 \"tests/daily_window_frontiers_and_co_ranks.cpp\"\
    \n\nusing namespace eez::daily;\nstd::mt19937_64 rng(249813);\nint pick(int n)\
    \ { return static_cast<int>(rng()%n); }\nstruct Scan {\n    const std::vector<int>&\
    \ a;\n    int threshold,sum=0,distinct=0;\n    std::array<int,8> count{};\n  \
    \  std::deque<std::size_t> active;\n    void push_right(std::size_t i) {\n   \
    \     if (!active.empty()) assert(active.back()+1==i);\n        active.push_back(i);\n\
    \        sum+=a[i];\n        distinct+=(count[a[i]]++==0);\n    }\n    bool try_push_right(std::size_t\
    \ i) {\n        if (sum+a[i]>threshold) return false;\n        push_right(i);\n\
    \        return true;\n    }\n    bool accepts(std::size_t l,std::size_t r) const\
    \ {\n        assert(active.size()==r-l);\n        if(!active.empty()) assert(active.front()==l\
    \ && active.back()+1==r);\n        return distinct>=threshold;\n    }\n    void\
    \ pop_left(std::size_t i) {\n        assert(active.front()==i);\n        active.pop_front();\n\
    \        sum-=a[i]; distinct-=(--count[a[i]]==0);\n    }\n};\nMonotoneWindowFrontiers\
    \ brute(const std::vector<int>& a,int k,bool maximum) {\n    MonotoneWindowFrontiers\
    \ out;\n    for(std::size_t l=0;l<a.size();++l) {\n        auto endpoint=maximum?l:a.size()+1;\n\
    \        int sum=0,distinct=0;\n        std::array<int,8> count{};\n        for(std::size_t\
    \ r=l;r<=a.size();++r) {\n            if(r!=l) { sum+=a[r-1]; distinct+=(count[a[r-1]]++==0);\
    \ }\n            if(maximum?sum>k:distinct<k) continue;\n            if(maximum)\
    \ endpoint=r; else endpoint=std::min(endpoint,r);\n            if(r==l) continue;\n\
    \            ++out.nonempty_count;\n            if(!out.shortest || r-l<out.shortest->r-out.shortest->l)\
    \ out.shortest=MonotoneWindowInterval{l,r};\n            if(!out.longest || r-l>out.longest->r-out.longest->l)\
    \ out.longest=MonotoneWindowInterval{l,r};\n        }\n        out.right.push_back(endpoint);\n\
    \    }\n    return out;\n}\nvoid windows() {\n    for(int t=0;t<2900;++t) {\n\
    \        std::vector<int> a(pick(220));\n        for(auto& x:a) x=pick(8);\n \
    \       const int k=pick(35),d=pick(11);\n        Scan upper{a,k,0,0,{},{}};\n\
    \        Scan lower{a,d,0,0,{},{}};\n        auto check=[](const auto& a,const\
    \ auto& b) {\n            assert(a.right==b.right && a.nonempty_count==b.nonempty_count);\n\
    \            assert(a.shortest==b.shortest && a.longest==b.longest);\n       \
    \ };\n        check(monotone_max_right(a.size(),upper),brute(a,k,true));\n   \
    \     check(monotone_min_right(a.size(),lower),brute(a,d,false));\n        assert(lower.active.empty()\
    \ && lower.sum==0 && upper.active.empty() && upper.sum==0);\n    }\n    const\
    \ std::vector<int> all(200000,2);\n    Scan s{all,0,0,0,{},{}};\n    const auto\
    \ out=monotone_min_right(all.size(),s);\n    assert(out.nonempty_count==std::uint64_t{200000}*200001/2\
    \ && out.right.back()==199999);\n    Scan none{all,1,0,0,{},{}};\n    const auto\
    \ no=monotone_max_right(all.size(),none);\n    assert(!no.shortest && !no.longest\
    \ && no.right.back()==199999 && no.nonempty_count==0);\n}\nvoid merge_ranks()\
    \ {\n    struct Item { int key,label; bool operator==(const Item&) const=default;\
    \ };\n    for (int t=0;t<1500;++t) {\n        auto less=[&](const Item& a,const\
    \ Item& b){return t%3?a.key<b.key:a.key>b.key;};\n        std::vector<Item> a(pick(160)),b(pick(160));\n\
    \        for(std::size_t i=0;i<a.size();++i) a[i]={pick(20),static_cast<int>(i)};\n\
    \        for(std::size_t i=0;i<b.size();++i) b[i]={pick(20),1000+static_cast<int>(i)};\n\
    \        std::stable_sort(a.begin(),a.end(),less);\n        std::stable_sort(b.begin(),b.end(),less);\n\
    \        using View=SortedMergeView<Item,decltype(less)>;\n        using Loc=View::Location;\n\
    \        const View view(a,b,less);\n        std::vector<std::pair<Loc,Item>>\
    \ ref;\n        for(std::size_t i=0;i<a.size();++i) ref.emplace_back(Loc{false,i},a[i]);\n\
    \        for(std::size_t j=0;j<b.size();++j) ref.emplace_back(Loc{true,j},b[j]);\n\
    \        std::stable_sort(ref.begin(),ref.end(),[&](const auto& x,const auto&\
    \ y){return less(x.second,y.second);});\n        std::size_t m=0,n=0;\n      \
    \  assert(view.size()==ref.size());\n        for(std::size_t k=0;k<=ref.size();++k)\
    \ {\n            assert((view.split(k)==std::pair{m,n}));\n            if(k==ref.size())\
    \ break;\n            const auto [loc,x]=ref[k];\n            assert(loc==view.location(k)\
    \ && view.at(k)==x);\n            if(loc.second) ++n; else ++m;\n        }\n \
    \       for(int q=0;q<40;++q) {\n            int l=pick(ref.size()+1),r=pick(ref.size()+1);\n\
    \            if(l>r) std::swap(l,r);\n            std::vector<std::pair<Loc,Item>>\
    \ got;\n            view.visit(l,r,[&](auto loc,auto x){got.emplace_back(loc,x);});\n\
    \            assert(std::equal(got.begin(),got.end(),ref.begin()+l,ref.begin()+r));\n\
    \            const Item x{pick(24)-2,0};\n            std::size_t before=0,through=0;\n\
    \            for(const auto& [loc,y]:ref) { before+=less(y,x); through+=!less(x,y);\
    \ }\n            assert(view.count_before(x)==before && view.count_through(x)==through);\n\
    \        }\n    }\n    std::vector<int> a(700000),b{399999};\n    std::iota(a.begin(),a.end(),0);\n\
    \    SortedMergeView<int> view(a,b);\n    assert(!view.location(399999).second\
    \ && view.location(400000).second && view.at(400001)==400000);\n    bool bad=false;\n\
    \    try { (void)view.split(view.size()+1); } catch (const std::out_of_range&)\
    \ { bad=true; }\n    assert(bad);\n}\nint main() { windows(); merge_ranks(); }\n"
  code: "#include \"../daily/algorithm/MonotoneWindowFrontiers.hpp\"\n#include \"\
    ../daily/algorithm/SortedMergeView.hpp\"\n#include <algorithm>\n#include <array>\n\
    #include <cassert>\n#include <cstdint>\n#include <deque>\n#include <functional>\n\
    #include <numeric>\n#include <random>\n#include <tuple>\n#include <vector>\n\n\
    using namespace eez::daily;\nstd::mt19937_64 rng(249813);\nint pick(int n) { return\
    \ static_cast<int>(rng()%n); }\nstruct Scan {\n    const std::vector<int>& a;\n\
    \    int threshold,sum=0,distinct=0;\n    std::array<int,8> count{};\n    std::deque<std::size_t>\
    \ active;\n    void push_right(std::size_t i) {\n        if (!active.empty())\
    \ assert(active.back()+1==i);\n        active.push_back(i);\n        sum+=a[i];\n\
    \        distinct+=(count[a[i]]++==0);\n    }\n    bool try_push_right(std::size_t\
    \ i) {\n        if (sum+a[i]>threshold) return false;\n        push_right(i);\n\
    \        return true;\n    }\n    bool accepts(std::size_t l,std::size_t r) const\
    \ {\n        assert(active.size()==r-l);\n        if(!active.empty()) assert(active.front()==l\
    \ && active.back()+1==r);\n        return distinct>=threshold;\n    }\n    void\
    \ pop_left(std::size_t i) {\n        assert(active.front()==i);\n        active.pop_front();\n\
    \        sum-=a[i]; distinct-=(--count[a[i]]==0);\n    }\n};\nMonotoneWindowFrontiers\
    \ brute(const std::vector<int>& a,int k,bool maximum) {\n    MonotoneWindowFrontiers\
    \ out;\n    for(std::size_t l=0;l<a.size();++l) {\n        auto endpoint=maximum?l:a.size()+1;\n\
    \        int sum=0,distinct=0;\n        std::array<int,8> count{};\n        for(std::size_t\
    \ r=l;r<=a.size();++r) {\n            if(r!=l) { sum+=a[r-1]; distinct+=(count[a[r-1]]++==0);\
    \ }\n            if(maximum?sum>k:distinct<k) continue;\n            if(maximum)\
    \ endpoint=r; else endpoint=std::min(endpoint,r);\n            if(r==l) continue;\n\
    \            ++out.nonempty_count;\n            if(!out.shortest || r-l<out.shortest->r-out.shortest->l)\
    \ out.shortest=MonotoneWindowInterval{l,r};\n            if(!out.longest || r-l>out.longest->r-out.longest->l)\
    \ out.longest=MonotoneWindowInterval{l,r};\n        }\n        out.right.push_back(endpoint);\n\
    \    }\n    return out;\n}\nvoid windows() {\n    for(int t=0;t<2900;++t) {\n\
    \        std::vector<int> a(pick(220));\n        for(auto& x:a) x=pick(8);\n \
    \       const int k=pick(35),d=pick(11);\n        Scan upper{a,k,0,0,{},{}};\n\
    \        Scan lower{a,d,0,0,{},{}};\n        auto check=[](const auto& a,const\
    \ auto& b) {\n            assert(a.right==b.right && a.nonempty_count==b.nonempty_count);\n\
    \            assert(a.shortest==b.shortest && a.longest==b.longest);\n       \
    \ };\n        check(monotone_max_right(a.size(),upper),brute(a,k,true));\n   \
    \     check(monotone_min_right(a.size(),lower),brute(a,d,false));\n        assert(lower.active.empty()\
    \ && lower.sum==0 && upper.active.empty() && upper.sum==0);\n    }\n    const\
    \ std::vector<int> all(200000,2);\n    Scan s{all,0,0,0,{},{}};\n    const auto\
    \ out=monotone_min_right(all.size(),s);\n    assert(out.nonempty_count==std::uint64_t{200000}*200001/2\
    \ && out.right.back()==199999);\n    Scan none{all,1,0,0,{},{}};\n    const auto\
    \ no=monotone_max_right(all.size(),none);\n    assert(!no.shortest && !no.longest\
    \ && no.right.back()==199999 && no.nonempty_count==0);\n}\nvoid merge_ranks()\
    \ {\n    struct Item { int key,label; bool operator==(const Item&) const=default;\
    \ };\n    for (int t=0;t<1500;++t) {\n        auto less=[&](const Item& a,const\
    \ Item& b){return t%3?a.key<b.key:a.key>b.key;};\n        std::vector<Item> a(pick(160)),b(pick(160));\n\
    \        for(std::size_t i=0;i<a.size();++i) a[i]={pick(20),static_cast<int>(i)};\n\
    \        for(std::size_t i=0;i<b.size();++i) b[i]={pick(20),1000+static_cast<int>(i)};\n\
    \        std::stable_sort(a.begin(),a.end(),less);\n        std::stable_sort(b.begin(),b.end(),less);\n\
    \        using View=SortedMergeView<Item,decltype(less)>;\n        using Loc=View::Location;\n\
    \        const View view(a,b,less);\n        std::vector<std::pair<Loc,Item>>\
    \ ref;\n        for(std::size_t i=0;i<a.size();++i) ref.emplace_back(Loc{false,i},a[i]);\n\
    \        for(std::size_t j=0;j<b.size();++j) ref.emplace_back(Loc{true,j},b[j]);\n\
    \        std::stable_sort(ref.begin(),ref.end(),[&](const auto& x,const auto&\
    \ y){return less(x.second,y.second);});\n        std::size_t m=0,n=0;\n      \
    \  assert(view.size()==ref.size());\n        for(std::size_t k=0;k<=ref.size();++k)\
    \ {\n            assert((view.split(k)==std::pair{m,n}));\n            if(k==ref.size())\
    \ break;\n            const auto [loc,x]=ref[k];\n            assert(loc==view.location(k)\
    \ && view.at(k)==x);\n            if(loc.second) ++n; else ++m;\n        }\n \
    \       for(int q=0;q<40;++q) {\n            int l=pick(ref.size()+1),r=pick(ref.size()+1);\n\
    \            if(l>r) std::swap(l,r);\n            std::vector<std::pair<Loc,Item>>\
    \ got;\n            view.visit(l,r,[&](auto loc,auto x){got.emplace_back(loc,x);});\n\
    \            assert(std::equal(got.begin(),got.end(),ref.begin()+l,ref.begin()+r));\n\
    \            const Item x{pick(24)-2,0};\n            std::size_t before=0,through=0;\n\
    \            for(const auto& [loc,y]:ref) { before+=less(y,x); through+=!less(x,y);\
    \ }\n            assert(view.count_before(x)==before && view.count_through(x)==through);\n\
    \        }\n    }\n    std::vector<int> a(700000),b{399999};\n    std::iota(a.begin(),a.end(),0);\n\
    \    SortedMergeView<int> view(a,b);\n    assert(!view.location(399999).second\
    \ && view.location(400000).second && view.at(400001)==400000);\n    bool bad=false;\n\
    \    try { (void)view.split(view.size()+1); } catch (const std::out_of_range&)\
    \ { bad=true; }\n    assert(bad);\n}\nint main() { windows(); merge_ranks(); }\n"
  dependsOn:
  - daily/algorithm/MonotoneWindowFrontiers.hpp
  - daily/algorithm/SortedMergeView.hpp
  isVerificationFile: false
  path: tests/daily_window_frontiers_and_co_ranks.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_window_frontiers_and_co_ranks.cpp
layout: document
redirect_from:
- /library/tests/daily_window_frontiers_and_co_ranks.cpp
- /library/tests/daily_window_frontiers_and_co_ranks.cpp.html
title: tests/daily_window_frontiers_and_co_ranks.cpp
---
