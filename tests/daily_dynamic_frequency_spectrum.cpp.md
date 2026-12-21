---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/DynamicFrequencySpectrum.hpp
    title: "\u52D5\u7684\u591A\u91CD\u96C6\u5408\u306E\u983B\u5EA6\u5206\u5E03\u3068\
      \u6700\u983B\u5024"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/DynamicFrequencySpectrum.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicFrequencySpectrum.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <set>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Multiset with online keys; the histogram is indexed by frequencies,\n// not\
    \ by key values. Zero-frequency keys are not stored.\ntemplate<class Key,class\
    \ Less=std::less<Key>>\nclass DynamicFrequencySpectrum {\npublic:\n    using Count=std::size_t;\n\
    \    struct Mode { Count frequency; Key key; };\nprivate:\n    struct Order {\n\
    \        using is_transparent=void;\n        [[no_unique_address]] Less less;\n\
    \        bool operator()(const Mode& a,const Mode& b) const {\n            if\
    \ (a.frequency!=b.frequency) return a.frequency>b.frequency;\n            return\
    \ less(a.key,b.key);\n        }\n        bool operator()(const Mode& a,Count b)\
    \ const { return a.frequency>b; }\n        bool operator()(Count a,const Mode&\
    \ b) const { return a>b.frequency; }\n    };\n    using Counts=std::map<Key,Count,Less>;\n\
    \    Count capacity_,size_=0;\n    std::uint64_t pairs_=0;\n    Counts counts_;\n\
    \    std::set<Mode,Order> ranked_;\n    std::vector<std::uint32_t> bit_;\n\n \
    \   static Count check(Count limit) {\n        if (limit>std::numeric_limits<std::uint32_t>::max()\
    \ || limit==std::numeric_limits<Count>::max())\n            throw std::length_error(\"\
    frequency spectrum capacity\");\n        return limit;\n    }\n    static Count\
    \ lowbit(Count p) { return p&(0-p); }\n    static std::uint64_t choose_two(Count\
    \ f) {\n        return f?std::uint64_t(f)*(f-1)/2:0;\n    }\n    void change_bin(Count\
    \ p,bool add) {\n        // Called only for positive frequencies.\n        for\
    \ (;;) {\n            if (add) ++bit_[p]; else --bit_[p];\n            const auto\
    \ step=lowbit(p);\n            if (step>capacity_-p) break;\n            p+=step;\n\
    \        }\n    }\n    Count prefix(Count p) const {\n        Count sum=0;\n \
    \       for(;p;p-=lowbit(p)) sum+=bit_[p];\n        return sum;\n    }\n    Count\
    \ first_prefix(Count want,bool biased) const {\n        Count p=0;\n        std::uint64_t\
    \ sum=0;\n        for (auto step=std::bit_floor(capacity_);step;step/=2) {\n \
    \           if (step>capacity_-p) continue;\n            const auto q=p+step;\n\
    \            const auto next=sum+bit_[q];\n            if (next+(biased?q:0)<want)\
    \ { p=q; sum=next; }\n        }\n        return p+1;\n    }\n    void replace(typename\
    \ Counts::iterator it,const Key& key,Count value) {\n        const auto old=it==counts_.end()?0:it->second;\n\
    \        if (old==value) return;\n        if (old) {\n            auto node=ranked_.extract(Mode{old,it->first});\n\
    \            if (value) {\n                node.value().frequency=value;\n   \
    \             ranked_.insert(std::move(node));\n            }\n            change_bin(old,false);\n\
    \        } else {\n            it=counts_.emplace(key,value).first;\n        \
    \    ranked_.insert(Mode{value,it->first});\n        }\n        if (value) {\n\
    \            it->second=value;\n            change_bin(value,true);\n        }\
    \ else counts_.erase(it);\n        size_=size_-old+value;\n        pairs_=pairs_-choose_two(old)+choose_two(value);\n\
    \    }\npublic:\n    explicit DynamicFrequencySpectrum(Count capacity,Less less=Less{})\n\
    \        :capacity_(check(capacity)),counts_(less),ranked_(Order{std::move(less)}),bit_(capacity_+1)\
    \ {}\n    Count capacity() const { return capacity_; }\n    Count size() const\
    \ { return size_; }\n    Count distinct() const { return counts_.size(); }\n \
    \   Count frequency(const Key& key) const {\n        const auto it=counts_.find(key);\n\
    \        return it==counts_.end()?0:it->second;\n    }\n    void set_frequency(const\
    \ Key& key,Count value) {\n        auto it=counts_.find(key);\n        const auto\
    \ old=it==counts_.end()?0:it->second;\n        if (value>capacity_-(size_-old))\
    \ throw std::length_error(\"frequency spectrum capacity\");\n        replace(it,key,value);\n\
    \    }\n    void add(const Key& key,Count amount=1) {\n        if (amount>capacity_-size_)\
    \ throw std::length_error(\"frequency spectrum capacity\");\n        auto it=counts_.find(key);\n\
    \        const auto old=it==counts_.end()?0:it->second;\n        replace(it,key,old+amount);\n\
    \    }\n    bool erase(const Key& key,Count amount=1) {\n        auto it=counts_.find(key);\n\
    \        const auto old=it==counts_.end()?0:it->second;\n        if (amount>old)\
    \ return false;\n        replace(it,key,old-amount);\n        return true;\n \
    \   }\n    Count count_exactly(Count f) const {\n        return f && f<=capacity_?prefix(f)-prefix(f-1):0;\n\
    \    }\n    Count count_at_least(Count f) const {\n        if (!f) return distinct();\n\
    \        return f<=capacity_?distinct()-prefix(f-1):0;\n    }\n    std::optional<Count>\
    \ kth_frequency(Count k) const {\n        return k<distinct()?std::optional<Count>(first_prefix(k+1,false)):std::nullopt;\n\
    \    }\n    std::optional<Mode> mode() const {\n        if (ranked_.empty()) return\
    \ std::nullopt;\n        return *ranked_.begin();\n    }\n    template<class Emit>\n\
    \    void visit_keys(Count f,Emit emit) const {\n        const auto [a,b]=ranked_.equal_range(f);\n\
    \        for(auto it=a;it!=b;++it) emit(it->key);\n    }\n    std::uint64_t equal_pairs()\
    \ const { return pairs_; }\n    std::uint64_t square_sum() const { return size_+2*pairs_;\
    \ }\n    // h is feasible iff prefix(h-1)+(h-1) < distinct().\n    Count h_index()\
    \ const { return distinct()?first_prefix(distinct(),true):0; }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_dynamic_frequency_spectrum.cpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#line 7 \"tests/daily_dynamic_frequency_spectrum.cpp\"\
    \n#include <random>\n#line 9 \"tests/daily_dynamic_frequency_spectrum.cpp\"\n\
    #include <string>\n#line 11 \"tests/daily_dynamic_frequency_spectrum.cpp\"\n\n\
    using eez::daily::DynamicFrequencySpectrum;\nusing S=std::int64_t;\nusing U=std::uint64_t;\n\
    std::mt19937_64 rng(841903);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\n\nvoid randomized() {\n    for(int t=0;t<430;++t) {\n        const int cap=pick(300);\n\
    \        DynamicFrequencySpectrum<S> ds(cap);\n        std::map<S,std::size_t>\
    \ ref;\n        std::size_t size=0;\n        auto key=[&]() -> S {\n         \
    \   int x=pick(35);\n            if(x==0) return std::numeric_limits<S>::min();\n\
    \            if(x==1) return std::numeric_limits<S>::max();\n            if(x<5)\
    \ return static_cast<S>(rng());\n            return x-19;\n        };\n      \
    \  for(int q=0;q<870;++q) {\n            const auto x=key();\n            const\
    \ auto old=ref.contains(x)?ref.at(x):0;\n            std::size_t amount=q%17==0?0:pick(40);\n\
    \            const auto k=pick(3);\n            if(k==0) {\n                bool\
    \ allowed=amount<=old;\n                assert(ds.erase(x,amount)==allowed);\n\
    \                if(allowed) {\n                    if(amount==old) ref.erase(x);\
    \ else ref[x]-=amount;\n                    size-=amount;\n                }\n\
    \            } else {\n                const auto target=k==1?amount:old+amount;\n\
    \                const bool allowed=target<=static_cast<std::size_t>(cap)-size+old;\n\
    \                bool success=true;\n                try {\n                 \
    \   if(k==1) ds.set_frequency(x,amount);\n                    else ds.add(x,amount);\n\
    \                } catch(const std::length_error&) { success=false; }\n      \
    \          assert(success==allowed);\n                if(allowed) {\n        \
    \            if(target) ref[x]=target; else ref.erase(x);\n                  \
    \  size=size-old+target;\n                }\n            }\n            assert(ds.size()==size\
    \ && ds.distinct()==ref.size() && ds.frequency(x)==(ref.contains(x)?ref.at(x):0));\n\
    \            std::vector<std::size_t> freq;\n            U squares=0,pairs=0;\n\
    \            for(auto [x,y]:ref) { freq.push_back(y); squares+=U(y)*y; pairs+=U(y)*(y-1)/2;\
    \ }\n            std::sort(freq.begin(),freq.end());\n            std::size_t\
    \ h=0;\n            for(std::size_t i=0;i<freq.size();++i) if(freq[freq.size()-i-1]>=i+1)\
    \ h=i+1;\n            assert(ds.h_index()==h && ds.equal_pairs()==pairs && ds.square_sum()==squares);\n\
    \            auto mode=ds.mode();\n            if(ref.empty()) assert(!mode);\n\
    \            else {\n                auto i=std::find_if(ref.begin(),ref.end(),[&](const\
    \ auto& p){return p.second==freq.back();});\n                assert(mode && mode->frequency==i->second\
    \ && mode->key==i->first);\n            }\n            const auto idx=static_cast<std::size_t>(pick(ref.size()+1));\n\
    \            auto r=ds.kth_frequency(idx);\n            if(idx>=freq.size()) assert(!r);\
    \ else assert(r==freq[idx]);\n            const auto f=q%19==0?0:q%5==0?static_cast<std::size_t>(cap)+1:pick(50);\n\
    \            std::vector<S> actual,expected;\n            std::size_t at_least=0;\n\
    \            for(auto [x,y]:ref) {\n                if(y==f) expected.push_back(x);\n\
    \                at_least+=(y>=f);\n            }\n            ds.visit_keys(f,[&](S\
    \ v){actual.push_back(v);});\n            assert(actual==expected && ds.count_exactly(f)==expected.size()\
    \ && ds.count_at_least(f)==at_least);\n        }\n    }\n}\nvoid boundary() {\n\
    \    DynamicFrequencySpectrum<int> s(300000);\n    s.add(9,299999); s.add(-10,1);\n\
    \    assert(s.h_index()==1 && s.mode()->key==9 && s.kth_frequency(1)==299999);\n\
    \    assert(s.square_sum()==U{299999}*299999+1 && s.count_at_least(1)==2);\n \
    \   assert(s.erase(9,299998) && s.mode()->key==-10);\n    for(int i=0;i<100000;++i)\
    \ s.set_frequency(i,2);\n    assert(s.h_index()==2 && s.mode()->key==0 && s.count_exactly(2)==100000);\n\
    \    assert(s.count_at_least(0)==100001 && s.count_exactly(0)==0);\n    auto clone=s;\n\
    \    clone.set_frequency(-10,50000);\n    assert(clone.mode()->key==-10 && s.mode()->key==0);\n\
    \    struct Compare {\n        bool operator()(const std::string& a,const std::string&\
    \ b) const { return a.size()>b.size(); }\n    };\n    DynamicFrequencySpectrum<std::string,Compare>\
    \ names(15);\n    names.add(\"abc\",2); names.add(\"xyz\",2); names.add(\"z\"\
    ,4);\n    assert(names.distinct()==2 && names.mode()->key==\"abc\");\n    names.set_frequency(\"\
    aaa\",6);\n    assert(names.frequency(\"XXX\")==6 && names.mode()->key==\"abc\"\
    );\n}\nint main(){ randomized(); boundary(); }\n"
  code: "#include \"../daily/data-structure/DynamicFrequencySpectrum.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <random>\n#include <stdexcept>\n#include <string>\n#include\
    \ <vector>\n\nusing eez::daily::DynamicFrequencySpectrum;\nusing S=std::int64_t;\n\
    using U=std::uint64_t;\nstd::mt19937_64 rng(841903);\nint pick(int n) { return\
    \ static_cast<int>(rng()%n); }\n\nvoid randomized() {\n    for(int t=0;t<430;++t)\
    \ {\n        const int cap=pick(300);\n        DynamicFrequencySpectrum<S> ds(cap);\n\
    \        std::map<S,std::size_t> ref;\n        std::size_t size=0;\n        auto\
    \ key=[&]() -> S {\n            int x=pick(35);\n            if(x==0) return std::numeric_limits<S>::min();\n\
    \            if(x==1) return std::numeric_limits<S>::max();\n            if(x<5)\
    \ return static_cast<S>(rng());\n            return x-19;\n        };\n      \
    \  for(int q=0;q<870;++q) {\n            const auto x=key();\n            const\
    \ auto old=ref.contains(x)?ref.at(x):0;\n            std::size_t amount=q%17==0?0:pick(40);\n\
    \            const auto k=pick(3);\n            if(k==0) {\n                bool\
    \ allowed=amount<=old;\n                assert(ds.erase(x,amount)==allowed);\n\
    \                if(allowed) {\n                    if(amount==old) ref.erase(x);\
    \ else ref[x]-=amount;\n                    size-=amount;\n                }\n\
    \            } else {\n                const auto target=k==1?amount:old+amount;\n\
    \                const bool allowed=target<=static_cast<std::size_t>(cap)-size+old;\n\
    \                bool success=true;\n                try {\n                 \
    \   if(k==1) ds.set_frequency(x,amount);\n                    else ds.add(x,amount);\n\
    \                } catch(const std::length_error&) { success=false; }\n      \
    \          assert(success==allowed);\n                if(allowed) {\n        \
    \            if(target) ref[x]=target; else ref.erase(x);\n                  \
    \  size=size-old+target;\n                }\n            }\n            assert(ds.size()==size\
    \ && ds.distinct()==ref.size() && ds.frequency(x)==(ref.contains(x)?ref.at(x):0));\n\
    \            std::vector<std::size_t> freq;\n            U squares=0,pairs=0;\n\
    \            for(auto [x,y]:ref) { freq.push_back(y); squares+=U(y)*y; pairs+=U(y)*(y-1)/2;\
    \ }\n            std::sort(freq.begin(),freq.end());\n            std::size_t\
    \ h=0;\n            for(std::size_t i=0;i<freq.size();++i) if(freq[freq.size()-i-1]>=i+1)\
    \ h=i+1;\n            assert(ds.h_index()==h && ds.equal_pairs()==pairs && ds.square_sum()==squares);\n\
    \            auto mode=ds.mode();\n            if(ref.empty()) assert(!mode);\n\
    \            else {\n                auto i=std::find_if(ref.begin(),ref.end(),[&](const\
    \ auto& p){return p.second==freq.back();});\n                assert(mode && mode->frequency==i->second\
    \ && mode->key==i->first);\n            }\n            const auto idx=static_cast<std::size_t>(pick(ref.size()+1));\n\
    \            auto r=ds.kth_frequency(idx);\n            if(idx>=freq.size()) assert(!r);\
    \ else assert(r==freq[idx]);\n            const auto f=q%19==0?0:q%5==0?static_cast<std::size_t>(cap)+1:pick(50);\n\
    \            std::vector<S> actual,expected;\n            std::size_t at_least=0;\n\
    \            for(auto [x,y]:ref) {\n                if(y==f) expected.push_back(x);\n\
    \                at_least+=(y>=f);\n            }\n            ds.visit_keys(f,[&](S\
    \ v){actual.push_back(v);});\n            assert(actual==expected && ds.count_exactly(f)==expected.size()\
    \ && ds.count_at_least(f)==at_least);\n        }\n    }\n}\nvoid boundary() {\n\
    \    DynamicFrequencySpectrum<int> s(300000);\n    s.add(9,299999); s.add(-10,1);\n\
    \    assert(s.h_index()==1 && s.mode()->key==9 && s.kth_frequency(1)==299999);\n\
    \    assert(s.square_sum()==U{299999}*299999+1 && s.count_at_least(1)==2);\n \
    \   assert(s.erase(9,299998) && s.mode()->key==-10);\n    for(int i=0;i<100000;++i)\
    \ s.set_frequency(i,2);\n    assert(s.h_index()==2 && s.mode()->key==0 && s.count_exactly(2)==100000);\n\
    \    assert(s.count_at_least(0)==100001 && s.count_exactly(0)==0);\n    auto clone=s;\n\
    \    clone.set_frequency(-10,50000);\n    assert(clone.mode()->key==-10 && s.mode()->key==0);\n\
    \    struct Compare {\n        bool operator()(const std::string& a,const std::string&\
    \ b) const { return a.size()>b.size(); }\n    };\n    DynamicFrequencySpectrum<std::string,Compare>\
    \ names(15);\n    names.add(\"abc\",2); names.add(\"xyz\",2); names.add(\"z\"\
    ,4);\n    assert(names.distinct()==2 && names.mode()->key==\"abc\");\n    names.set_frequency(\"\
    aaa\",6);\n    assert(names.frequency(\"XXX\")==6 && names.mode()->key==\"abc\"\
    );\n}\nint main(){ randomized(); boundary(); }\n"
  dependsOn:
  - daily/data-structure/DynamicFrequencySpectrum.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_frequency_spectrum.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_frequency_spectrum.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_frequency_spectrum.cpp
- /library/tests/daily_dynamic_frequency_spectrum.cpp.html
title: tests/daily_dynamic_frequency_spectrum.cpp
---
