---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/GlobalRelabelArray.hpp
    title: "\u914D\u5217\u5168\u4F53\u306E\u540C\u5024\u7F6E\u63DB\u3068\u70B9\u4EE3\
      \u5165"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/GlobalRelabelArray.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/GlobalRelabelArray.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Array with both point assignment and position-independent label changes.\n\
    template<class Label,class Less=std::less<Label>>\nclass GlobalRelabelArray {\n\
    \    using I=std::size_t;\n    struct Group {\n        I parent,nodes=1,active=0;\n\
    \        std::optional<Label> label;\n    };\n    using Labels=std::map<Label,I,Less>;\n\
    \    Labels active_;\n    std::vector<I> token_;\n    mutable std::vector<Group>\
    \ groups_; // find compresses historical group IDs\n\n    I root(I p) const {\n\
    \        auto q=p;\n        while (groups_[q].parent!=q) q=groups_[q].parent;\n\
    \        while (p!=q) {\n            const auto next=groups_[p].parent;\n    \
    \        groups_[p].parent=q;\n            p=next;\n        }\n        return\
    \ q;\n    }\n    I ensure(const Label& label) {\n        const auto p=groups_.size();\n\
    \        const auto [it,is_new]=active_.try_emplace(label,p);\n        if (is_new)\
    \ groups_.push_back({p,1,0,it->first});\n        return it->second;\n    }\n \
    \   void rename(typename Labels::iterator src,const Label& label) {\n        const\
    \ auto p=src->second;\n        auto it=active_.emplace(label,p).first;\n     \
    \   groups_[p].label=it->first;\n        active_.erase(src);\n    }\npublic:\n\
    \    explicit GlobalRelabelArray(std::span<const Label> values,Less less=Less{})\n\
    \        :active_(std::move(less)) {\n        token_.reserve(values.size());\n\
    \        for (const auto& x:values) {\n            auto p=ensure(x);\n       \
    \     token_.push_back(p);\n            ++groups_[p].active;\n        }\n    }\n\
    \    I size() const { return token_.size(); }\n    I distinct() const { return\
    \ active_.size(); }\n    I allocated_groups() const { return groups_.size(); }\n\
    \    Label get(I i) const { return *groups_[root(token_.at(i))].label; }\n   \
    \ I count(const Label& x) const {\n        const auto it=active_.find(x);\n  \
    \      return it==active_.end()?0:groups_[it->second].active;\n    }\n    bool\
    \ set(I i,const Label& x) {\n        auto& where=token_.at(i);\n        const\
    \ auto from=root(where);\n        auto to=active_.find(x);\n        if (to!=active_.end()\
    \ && to->second==from) return false;\n        if (to==active_.end() && groups_[from].active==1)\
    \ {\n            rename(active_.find(*groups_[from].label),x);\n            return\
    \ true;\n        }\n        const auto p=to==active_.end()?ensure(x):to->second;\n\
    \        where=p;\n        ++groups_[p].active;\n        if (--groups_[from].active==0)\
    \ {\n            active_.erase(*groups_[from].label);\n            groups_[from].label.reset();\n\
    \        }\n        return true;\n    }\n    // Returns the number of positions\
    \ whose label actually changes.\n    I replace_all(const Label& x,const Label&\
    \ y) {\n        const auto src=active_.find(x),dst=active_.find(y);\n        if\
    \ (src==active_.end() || src==dst) return 0;\n        auto a=src->second;\n  \
    \      const auto changed=groups_[a].active;\n        if (dst==active_.end())\
    \ rename(src,y);\n        else {\n            auto b=dst->second;\n          \
    \  if (groups_[a].nodes<groups_[b].nodes) std::swap(a,b);\n            groups_[b].parent=a;\n\
    \            groups_[a].nodes+=groups_[b].nodes;\n            groups_[a].active+=groups_[b].active;\n\
    \            groups_[a].label=dst->first;\n            groups_[b].active=0;\n\
    \            groups_[b].label.reset();\n            dst->second=a;\n         \
    \   active_.erase(src);\n        }\n        return changed;\n    }\n    void swap_labels(const\
    \ Label& x,const Label& y) {\n        const auto a=active_.find(x),b=active_.find(y);\n\
    \        if (a==b) return;\n        if (a==active_.end()) rename(b,x);\n     \
    \   else if (b==active_.end()) rename(a,y);\n        else {\n            std::swap(a->second,b->second);\n\
    \            groups_[a->second].label=a->first;\n            groups_[b->second].label=b->first;\n\
    \        }\n    }\n    std::vector<Label> materialize() const {\n        std::vector<Label>\
    \ result;\n        result.reserve(size());\n        for (auto p:token_) result.push_back(*groups_[root(p)].label);\n\
    \        return result;\n    }\n    template<class Emit>\n    void for_each_label(Emit\
    \ emit) const {\n        for (const auto& [label,p]:active_) emit(label,groups_[p].active);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_global_relabel.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #line 7 \"tests/daily_global_relabel.cpp\"\n#include <random>\n#include <stdexcept>\n\
    #include <string>\n#line 11 \"tests/daily_global_relabel.cpp\"\n\nusing eez::daily::GlobalRelabelArray;\n\
    using S=std::int64_t;\nstd::mt19937_64 rng(962791);\nint pick(int n) { return\
    \ static_cast<int>(rng()%n); }\n\nvoid reference() {\n    for(int t=0;t<390;++t)\
    \ {\n        int n=pick(160);\n        std::vector<S> a(n);\n        for(auto&\
    \ x:a) x=pick(11)-5;\n        GlobalRelabelArray<S> ds(a);\n        auto val=[&]()\
    \ -> S {\n            int x=pick(30);\n            if (x==0) return std::numeric_limits<S>::min();\n\
    \            if (x==1) return std::numeric_limits<S>::max();\n            if (x<=4)\
    \ return static_cast<S>(rng());\n            return x-18;\n        };\n      \
    \  for(int q=0;q<1000;++q) {\n            S x=val(),y=val();\n            int\
    \ k=pick(5);\n            if(k==0) {\n                const auto expected=x==y?0:std::count(a.begin(),a.end(),x);\n\
    \                assert(ds.replace_all(x,y)==static_cast<std::size_t>(expected));\n\
    \                std::replace(a.begin(),a.end(),x,y);\n            } else if(k==1)\
    \ {\n                ds.swap_labels(x,y);\n                for(auto& v:a) { if(v==x)\
    \ v=y; else if(v==y) v=x; }\n            } else if(k==2 && n) {\n            \
    \    int i=pick(n);\n                assert(ds.set(i,x)==(a[i]!=x));\n       \
    \         a[i]=x;\n            } else {\n                assert(ds.count(x)==static_cast<std::size_t>(std::count(a.begin(),a.end(),x)));\n\
    \                if(n) {\n                    int i=pick(n);\n               \
    \     assert(ds.get(i)==a[i]);\n                }\n            }\n           \
    \ assert(ds.size()==a.size());\n            if(q%7==0) {\n                assert(ds.materialize()==a);\n\
    \                std::map<S,std::size_t> hist,got;\n                for(auto i:a)\
    \ ++hist[i];\n                ds.for_each_label([&](auto c,auto f){assert(got.emplace(c,f).second);});\n\
    \                assert(got==hist && ds.distinct()==hist.size());\n          \
    \  }\n        }\n        assert(ds.materialize()==a);\n    }\n}\nvoid compare_only()\
    \ {\n    struct Label { std::string text; };\n    auto less=[](const Label& a,const\
    \ Label& b){ return a.text.size()<b.text.size(); };\n    const std::vector<Label>\
    \ a{{\"a\"},{\"long\"},{\"b\"},{\"qq\"}};\n    GlobalRelabelArray<Label,decltype(less)>\
    \ ds(a,less);\n    assert(ds.distinct()==3 && ds.get(2).text==\"a\");\n    assert(!ds.set(2,{\"\
    c\"}));\n    assert(ds.replace_all({\"z\"},{\"xxxx\"})==2);\n    assert(ds.get(0).text==\"\
    long\" && ds.count({\"yyyy\"})==3);\n    assert(ds.set(1,{\"mmm\"}) && ds.count({\"\
    aaa\"})==1);\n    ds.swap_labels({\"cc\"},{\"xxxxx\"});\n    assert(ds.get(3).text==\"\
    xxxxx\");\n    ds.swap_labels({\"xxxxx\"},{\"abcd\"});\n    assert(ds.get(3).text==\"\
    long\" && ds.get(0).text==\"xxxxx\");\n    auto copy=ds;\n    copy.replace_all({\"\
    xxxxx\"},{\"long\"});\n    assert(ds.get(0).text==\"xxxxx\" && copy.get(0).text==\"\
    long\");\n}\nvoid chains() {\n    constexpr int n=220000;\n    std::vector<int>\
    \ a(n);\n    for(int i=0;i<n;++i) a[i]=i;\n    GlobalRelabelArray<int> ds(a);\n\
    \    for(int i=0;i<n-1;++i)\n        assert(ds.replace_all(i,i+1)==static_cast<std::size_t>(i+1));\n\
    \    assert(ds.distinct()==1 && ds.count(n-1)==n && ds.get(0)==n-1);\n    const\
    \ auto before=ds.allocated_groups();\n    assert(ds.set(0,-1) && ds.allocated_groups()==before+1);\n\
    \    for(int i=-2;i>-50002;--i) assert(ds.set(0,i));\n    assert(ds.allocated_groups()==before+1\
    \ && ds.count(-50001)==1);\n    ds.swap_labels(-50001,n-1);\n    assert(ds.get(0)==n-1\
    \ && ds.get(1)==-50001 && ds.count(-50001)==n-1);\n    assert(ds.replace_all(n-1,-50001)==1);\n\
    \    const auto out=ds.materialize();\n    assert(std::all_of(out.begin(),out.end(),[](int\
    \ x){return x==-50001;}));\n    bool bad=false;\n    try { (void)ds.get(n); }\
    \ catch(const std::out_of_range&) { bad=true; }\n    assert(bad);\n}\nint main()\
    \ { reference(); compare_only(); chains(); }\n"
  code: "#include \"../daily/data-structure/GlobalRelabelArray.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <random>\n#include <stdexcept>\n#include <string>\n#include <vector>\n\nusing\
    \ eez::daily::GlobalRelabelArray;\nusing S=std::int64_t;\nstd::mt19937_64 rng(962791);\n\
    int pick(int n) { return static_cast<int>(rng()%n); }\n\nvoid reference() {\n\
    \    for(int t=0;t<390;++t) {\n        int n=pick(160);\n        std::vector<S>\
    \ a(n);\n        for(auto& x:a) x=pick(11)-5;\n        GlobalRelabelArray<S> ds(a);\n\
    \        auto val=[&]() -> S {\n            int x=pick(30);\n            if (x==0)\
    \ return std::numeric_limits<S>::min();\n            if (x==1) return std::numeric_limits<S>::max();\n\
    \            if (x<=4) return static_cast<S>(rng());\n            return x-18;\n\
    \        };\n        for(int q=0;q<1000;++q) {\n            S x=val(),y=val();\n\
    \            int k=pick(5);\n            if(k==0) {\n                const auto\
    \ expected=x==y?0:std::count(a.begin(),a.end(),x);\n                assert(ds.replace_all(x,y)==static_cast<std::size_t>(expected));\n\
    \                std::replace(a.begin(),a.end(),x,y);\n            } else if(k==1)\
    \ {\n                ds.swap_labels(x,y);\n                for(auto& v:a) { if(v==x)\
    \ v=y; else if(v==y) v=x; }\n            } else if(k==2 && n) {\n            \
    \    int i=pick(n);\n                assert(ds.set(i,x)==(a[i]!=x));\n       \
    \         a[i]=x;\n            } else {\n                assert(ds.count(x)==static_cast<std::size_t>(std::count(a.begin(),a.end(),x)));\n\
    \                if(n) {\n                    int i=pick(n);\n               \
    \     assert(ds.get(i)==a[i]);\n                }\n            }\n           \
    \ assert(ds.size()==a.size());\n            if(q%7==0) {\n                assert(ds.materialize()==a);\n\
    \                std::map<S,std::size_t> hist,got;\n                for(auto i:a)\
    \ ++hist[i];\n                ds.for_each_label([&](auto c,auto f){assert(got.emplace(c,f).second);});\n\
    \                assert(got==hist && ds.distinct()==hist.size());\n          \
    \  }\n        }\n        assert(ds.materialize()==a);\n    }\n}\nvoid compare_only()\
    \ {\n    struct Label { std::string text; };\n    auto less=[](const Label& a,const\
    \ Label& b){ return a.text.size()<b.text.size(); };\n    const std::vector<Label>\
    \ a{{\"a\"},{\"long\"},{\"b\"},{\"qq\"}};\n    GlobalRelabelArray<Label,decltype(less)>\
    \ ds(a,less);\n    assert(ds.distinct()==3 && ds.get(2).text==\"a\");\n    assert(!ds.set(2,{\"\
    c\"}));\n    assert(ds.replace_all({\"z\"},{\"xxxx\"})==2);\n    assert(ds.get(0).text==\"\
    long\" && ds.count({\"yyyy\"})==3);\n    assert(ds.set(1,{\"mmm\"}) && ds.count({\"\
    aaa\"})==1);\n    ds.swap_labels({\"cc\"},{\"xxxxx\"});\n    assert(ds.get(3).text==\"\
    xxxxx\");\n    ds.swap_labels({\"xxxxx\"},{\"abcd\"});\n    assert(ds.get(3).text==\"\
    long\" && ds.get(0).text==\"xxxxx\");\n    auto copy=ds;\n    copy.replace_all({\"\
    xxxxx\"},{\"long\"});\n    assert(ds.get(0).text==\"xxxxx\" && copy.get(0).text==\"\
    long\");\n}\nvoid chains() {\n    constexpr int n=220000;\n    std::vector<int>\
    \ a(n);\n    for(int i=0;i<n;++i) a[i]=i;\n    GlobalRelabelArray<int> ds(a);\n\
    \    for(int i=0;i<n-1;++i)\n        assert(ds.replace_all(i,i+1)==static_cast<std::size_t>(i+1));\n\
    \    assert(ds.distinct()==1 && ds.count(n-1)==n && ds.get(0)==n-1);\n    const\
    \ auto before=ds.allocated_groups();\n    assert(ds.set(0,-1) && ds.allocated_groups()==before+1);\n\
    \    for(int i=-2;i>-50002;--i) assert(ds.set(0,i));\n    assert(ds.allocated_groups()==before+1\
    \ && ds.count(-50001)==1);\n    ds.swap_labels(-50001,n-1);\n    assert(ds.get(0)==n-1\
    \ && ds.get(1)==-50001 && ds.count(-50001)==n-1);\n    assert(ds.replace_all(n-1,-50001)==1);\n\
    \    const auto out=ds.materialize();\n    assert(std::all_of(out.begin(),out.end(),[](int\
    \ x){return x==-50001;}));\n    bool bad=false;\n    try { (void)ds.get(n); }\
    \ catch(const std::out_of_range&) { bad=true; }\n    assert(bad);\n}\nint main()\
    \ { reference(); compare_only(); chains(); }\n"
  dependsOn:
  - daily/data-structure/GlobalRelabelArray.hpp
  isVerificationFile: false
  path: tests/daily_global_relabel.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_global_relabel.cpp
layout: document
redirect_from:
- /library/tests/daily_global_relabel.cpp
- /library/tests/daily_global_relabel.cpp.html
title: tests/daily_global_relabel.cpp
---
