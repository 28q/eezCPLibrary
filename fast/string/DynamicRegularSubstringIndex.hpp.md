---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/dynamic_regular_substrings.cpp
    title: benchmarks/dynamic_regular_substrings.cpp
  - icon: ':warning:'
    path: tests/fast_dynamic_regular_substring_index.cpp
    title: tests/fast_dynamic_regular_substring_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/string/DynamicRegularSubstringIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/string/DynamicRegularSubstringIndex.hpp
  bundledCode: "#line 2 \"fast/string/DynamicRegularSubstringIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/DynamicRegularSubstringIndex.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\nstruct DynamicRegularSubstringOptions\
    \ {\n    std::size_t block_size=24;\n    std::size_t max_tree_state_cells=5000000;\n\
    };\n\nstruct DynamicRegularSubstringAnswer {\n    using Interval=std::pair<std::size_t,std::size_t>;\n\
    \    std::uint64_t count=0;\n    std::optional<Interval> shortest,longest;\n \
    \   friend bool operator==(const DynamicRegularSubstringAnswer&,const DynamicRegularSubstringAnswer&)=default;\n\
    };\n\nclass DynamicRegularSubstringIndex {\n    using I=std::uint32_t;\n    using\
    \ U=std::uint64_t;\n    struct Group {\n        I count=0,minimum=0,maximum=0;\n\
    \        void add(Group x,I shift=0) {\n            if (!x.count) return;\n  \
    \          const I l=x.minimum+shift,r=x.maximum+shift;\n            if (!count)\
    \ { minimum=l;maximum=r; }\n            else { minimum=std::min(minimum,l);maximum=std::max(maximum,r);\
    \ }\n            count+=x.count;\n        }\n    };\n    struct Interval {\n \
    \       I l=0,r=0;\n        bool empty() const { return l==r; }\n    };\n    struct\
    \ State { int whole; Group prefixes,suffixes; };\n    struct Summary {\n     \
    \   I length=0;\n        U count=0;\n        Interval shortest,longest;\n    \
    \    std::vector<State> state;\n        explicit Summary(std::size_t states=0):state(states)\
    \ {}\n    };\n\n    std::vector<int> text_,delta_;\n    std::vector<unsigned char>\
    \ accepting_;\n    std::size_t states_,alphabet_,block_,base_=1;\n    int init_;\n\
    \    std::vector<Summary> tree_;\n    Summary scratch_;\n\n    void validate_symbol(int\
    \ c) const {\n        if (c<0||static_cast<std::size_t>(c)>=alphabet_)\n     \
    \       throw std::out_of_range(\"regular substring symbol\");\n    }\n    void\
    \ reset(Summary& a) const {\n        a.length=0;\n        a.count=0;\n       \
    \ a.shortest=a.longest={};\n        for (std::size_t q=0;q<states_;++q) a.state[q]={static_cast<int>(q),{},{}};\n\
    \    }\n    static Interval shifted(Interval x,I offset) { return {x.l+offset,x.r+offset};\
    \ }\n    static void choose(Interval& best,Interval x,bool longest) {\n      \
    \  if (x.empty()) return;\n        const auto a=x.r-x.l,b=best.r-best.l;\n   \
    \     if (best.empty()||(a==b?x.l<best.l:(longest?a>b:a<b))) best=x;\n    }\n\
    \    static void copy(const Summary& from,Summary& out) {\n        out.length=from.length;\n\
    \        out.count=from.count;\n        out.shortest=from.shortest;\n        out.longest=from.longest;\n\
    \        std::copy(from.state.begin(),from.state.end(),out.state.begin());\n \
    \   }\n    void append(const Summary& left,int symbol,Summary& out) const {\n\
    \        assert(&left!=&out);\n        const int* row=delta_.data()+static_cast<std::size_t>(symbol)*states_;\n\
    \        out.length=left.length+1;\n        out.count=left.count;\n        out.shortest=left.shortest;\n\
    \        out.longest=left.longest;\n        for (std::size_t q=0;q<states_;++q)\
    \ {\n            const auto& a=left.state[q];\n            const int target=a.whole<0?-1:row[a.whole];\n\
    \            out.state[q]={target,a.prefixes,{}};\n            if (target>=0&&accepting_[target])\n\
    \                out.state[q].prefixes.add({1,out.length,out.length});\n     \
    \   }\n        for (std::size_t q=0;q<states_;++q)\n            if (const int\
    \ v=row[q];v>=0) out.state[v].suffixes.add(left.state[q].suffixes,1);\n      \
    \  if (const int v=row[init_];v>=0) out.state[v].suffixes.add({1,1,1});\n    \
    \    for (std::size_t q=0;q<states_;++q) if (accepting_[q]) {\n            const\
    \ auto x=out.state[q].suffixes;\n            if (!x.count) continue;\n       \
    \     out.count+=x.count;\n            choose(out.shortest,{out.length-x.minimum,out.length},false);\n\
    \            choose(out.longest,{out.length-x.maximum,out.length},true);\n   \
    \     }\n    }\n    void join(const Summary& a,const Summary& b,Summary& out)\
    \ const {\n        assert(&a!=&out && &b!=&out);\n        if (!a.length) {copy(b,out);return;}\n\
    \        if (!b.length) {copy(a,out);return;}\n        out.length=a.length+b.length;\n\
    \        out.count=a.count+b.count;\n        out.shortest=a.shortest;\n      \
    \  out.longest=a.longest;\n        choose(out.shortest,shifted(b.shortest,a.length),false);\n\
    \        choose(out.longest,shifted(b.longest,a.length),true);\n        for (std::size_t\
    \ q=0;q<states_;++q) {\n            const auto& x=a.state[q];\n            const\
    \ auto& y=b.state[q];\n            auto& z=out.state[q];\n            z={-1,x.prefixes,y.suffixes};\n\
    \            if (x.whole>=0) {\n                const auto& extension=b.state[x.whole];\n\
    \                z.whole=extension.whole;\n                z.prefixes.add(extension.prefixes,a.length);\n\
    \            }\n        }\n        for (std::size_t q=0;q<states_;++q) {\n   \
    \         // A crossing substring is a nonempty suffix, then a nonempty prefix.\n\
    \            const auto suf=a.state[q].suffixes;\n            const auto& right=b.state[q];\n\
    \            if (!suf.count) continue;\n            if (right.whole>=0) out.state[right.whole].suffixes.add(suf,b.length);\n\
    \            const auto pre=right.prefixes;\n            if (!pre.count) continue;\n\
    \            out.count+=U(suf.count)*pre.count;\n            choose(out.shortest,{a.length-suf.minimum,a.length+pre.minimum},false);\n\
    \            choose(out.longest,{a.length-suf.maximum,a.length+pre.maximum},true);\n\
    \        }\n    }\n    void scan(std::size_t l,std::size_t r,Summary& out,Summary&\
    \ temp) const {\n        reset(out);\n        for (;l<r;++l) {\n            append(out,text_[l],temp);\n\
    \            std::swap(out,temp);\n        }\n    }\n    void rebuild(std::size_t\
    \ block_id) {\n        const auto l=block_id*block_;\n        const auto r=l+std::min(block_,size()-l);\n\
    \        scan(l,r,tree_[base_+block_id],scratch_);\n    }\n    static DynamicRegularSubstringAnswer\
    \ answer(const Summary& s,std::size_t offset) {\n        DynamicRegularSubstringAnswer\
    \ out;\n        out.count=s.count;\n        if (!s.shortest.empty()) out.shortest.emplace(offset+s.shortest.l,offset+s.shortest.r);\n\
    \        if (!s.longest.empty()) out.longest.emplace(offset+s.longest.l,offset+s.longest.r);\n\
    \        return out;\n    }\n\npublic:\n    // transitions[symbol * states + state],\
    \ with -1 for a missing transition.\n    DynamicRegularSubstringIndex(std::span<const\
    \ int> text,int states,int alphabet,int initial,\n                           \
    \      std::span<const int> transitions,std::span<const int> accepting,\n    \
    \                             DynamicRegularSubstringOptions options={})\n   \
    \     : states_(0),alphabet_(0),block_(1),init_(initial) {\n        if (states<=0||alphabet<=0||initial<0||initial>=states||!options.block_size)\n\
    \            throw std::invalid_argument(\"regular substring automaton size\"\
    );\n        states_=static_cast<std::size_t>(states);\n        alphabet_=static_cast<std::size_t>(alphabet);\n\
    \        if (alphabet_>transitions.size()/states_||alphabet_*states_!=transitions.size())\n\
    \            throw std::invalid_argument(\"regular substring transition table\
    \ size\");\n        if (text.size()>std::numeric_limits<I>::max())\n         \
    \   throw std::length_error(\"regular substring text size\");\n        for (int\
    \ v:transitions) if (v < -1 || v>=states)\n            throw std::out_of_range(\"\
    regular substring transition state\");\n        for (int c:text) validate_symbol(c);\n\
    \        accepting_.resize(states_);\n        for (int q:accepting) {\n      \
    \      if (q<0||q>=states) throw std::out_of_range(\"regular substring accepting\
    \ state\");\n            accepting_[q]=1;\n        }\n        if (text.empty())\
    \ return;\n        block_=std::min(options.block_size,text.size());\n        const\
    \ auto blocks=text.size()/block_+(text.size()%block_!=0);\n        const auto\
    \ limit=tree_.max_size();\n        while (base_<blocks) {\n            if (base_>limit/4)\
    \ throw std::length_error(\"regular substring block tree size\");\n          \
    \  base_*=2;\n        }\n        if (base_>limit/2 || 2*base_-1>options.max_tree_state_cells/states_)\n\
    \            throw std::length_error(\"regular substring tree state-cell budget\"\
    );\n        text_.assign(text.begin(),text.end());\n        delta_.assign(transitions.begin(),transitions.end());\n\
    \        scratch_=Summary(states_);\n        tree_.reserve(2*base_);\n       \
    \ tree_.emplace_back();\n        for (std::size_t i=1;i<2*base_;++i) tree_.emplace_back(states_);\n\
    \        for (std::size_t i=0;i<blocks;++i) rebuild(i);\n        for (std::size_t\
    \ i=blocks;i<base_;++i) reset(tree_[base_+i]);\n        for (auto i=base_;--i;)\
    \ join(tree_[2*i],tree_[2*i+1],tree_[i]);\n    }\n\n    std::size_t size() const\
    \ { return text_.size(); }\n    int symbol(std::size_t i) const { return text_.at(i);\
    \ }\n\n    void set(std::size_t i,int c) {\n        if (i>=size()) throw std::out_of_range(\"\
    regular substring edit position\");\n        validate_symbol(c);\n        if (text_[i]==c)\
    \ return;\n        text_[i]=c;\n        rebuild(i/block_);\n        for (auto\
    \ p=(base_+i/block_)/2;p;p/=2) join(tree_[2*p],tree_[2*p+1],tree_[p]);\n    }\n\
    \n    DynamicRegularSubstringAnswer all() const {\n        if (text_.empty())\
    \ return {};\n        return answer(tree_[1],0);\n    }\n\n    DynamicRegularSubstringAnswer\
    \ query(std::size_t l,std::size_t r) const {\n        if (l>r||r>size()) throw\
    \ std::out_of_range(\"regular substring range\");\n        if (l==r) return {};\n\
    \        if (l==0&&r==size()) return all();\n        auto a=l/block_+(l%block_!=0);\n\
    \        auto b=r/block_;\n        Summary left(states_),temp(states_);\n    \
    \    if (a>=b) {scan(l,r,left,temp);return answer(left,l);}\n        Summary right(states_);\n\
    \        scan(l,a*block_,left,temp);\n        scan(b*block_,r,right,temp);\n \
    \       for (a+=base_,b+=base_;a<b;a/=2,b/=2) {\n            if (a&1) {join(left,tree_[a++],temp);std::swap(left,temp);}\n\
    \            if (b&1) {join(tree_[--b],right,temp);std::swap(right,temp);}\n \
    \       }\n        join(left,right,temp);\n        return answer(temp,l);\n  \
    \  }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/string/DynamicRegularSubstringIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/string/DynamicRegularSubstringIndex.hpp.html\n\
    #include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\nstruct DynamicRegularSubstringOptions\
    \ {\n    std::size_t block_size=24;\n    std::size_t max_tree_state_cells=5000000;\n\
    };\n\nstruct DynamicRegularSubstringAnswer {\n    using Interval=std::pair<std::size_t,std::size_t>;\n\
    \    std::uint64_t count=0;\n    std::optional<Interval> shortest,longest;\n \
    \   friend bool operator==(const DynamicRegularSubstringAnswer&,const DynamicRegularSubstringAnswer&)=default;\n\
    };\n\nclass DynamicRegularSubstringIndex {\n    using I=std::uint32_t;\n    using\
    \ U=std::uint64_t;\n    struct Group {\n        I count=0,minimum=0,maximum=0;\n\
    \        void add(Group x,I shift=0) {\n            if (!x.count) return;\n  \
    \          const I l=x.minimum+shift,r=x.maximum+shift;\n            if (!count)\
    \ { minimum=l;maximum=r; }\n            else { minimum=std::min(minimum,l);maximum=std::max(maximum,r);\
    \ }\n            count+=x.count;\n        }\n    };\n    struct Interval {\n \
    \       I l=0,r=0;\n        bool empty() const { return l==r; }\n    };\n    struct\
    \ State { int whole; Group prefixes,suffixes; };\n    struct Summary {\n     \
    \   I length=0;\n        U count=0;\n        Interval shortest,longest;\n    \
    \    std::vector<State> state;\n        explicit Summary(std::size_t states=0):state(states)\
    \ {}\n    };\n\n    std::vector<int> text_,delta_;\n    std::vector<unsigned char>\
    \ accepting_;\n    std::size_t states_,alphabet_,block_,base_=1;\n    int init_;\n\
    \    std::vector<Summary> tree_;\n    Summary scratch_;\n\n    void validate_symbol(int\
    \ c) const {\n        if (c<0||static_cast<std::size_t>(c)>=alphabet_)\n     \
    \       throw std::out_of_range(\"regular substring symbol\");\n    }\n    void\
    \ reset(Summary& a) const {\n        a.length=0;\n        a.count=0;\n       \
    \ a.shortest=a.longest={};\n        for (std::size_t q=0;q<states_;++q) a.state[q]={static_cast<int>(q),{},{}};\n\
    \    }\n    static Interval shifted(Interval x,I offset) { return {x.l+offset,x.r+offset};\
    \ }\n    static void choose(Interval& best,Interval x,bool longest) {\n      \
    \  if (x.empty()) return;\n        const auto a=x.r-x.l,b=best.r-best.l;\n   \
    \     if (best.empty()||(a==b?x.l<best.l:(longest?a>b:a<b))) best=x;\n    }\n\
    \    static void copy(const Summary& from,Summary& out) {\n        out.length=from.length;\n\
    \        out.count=from.count;\n        out.shortest=from.shortest;\n        out.longest=from.longest;\n\
    \        std::copy(from.state.begin(),from.state.end(),out.state.begin());\n \
    \   }\n    void append(const Summary& left,int symbol,Summary& out) const {\n\
    \        assert(&left!=&out);\n        const int* row=delta_.data()+static_cast<std::size_t>(symbol)*states_;\n\
    \        out.length=left.length+1;\n        out.count=left.count;\n        out.shortest=left.shortest;\n\
    \        out.longest=left.longest;\n        for (std::size_t q=0;q<states_;++q)\
    \ {\n            const auto& a=left.state[q];\n            const int target=a.whole<0?-1:row[a.whole];\n\
    \            out.state[q]={target,a.prefixes,{}};\n            if (target>=0&&accepting_[target])\n\
    \                out.state[q].prefixes.add({1,out.length,out.length});\n     \
    \   }\n        for (std::size_t q=0;q<states_;++q)\n            if (const int\
    \ v=row[q];v>=0) out.state[v].suffixes.add(left.state[q].suffixes,1);\n      \
    \  if (const int v=row[init_];v>=0) out.state[v].suffixes.add({1,1,1});\n    \
    \    for (std::size_t q=0;q<states_;++q) if (accepting_[q]) {\n            const\
    \ auto x=out.state[q].suffixes;\n            if (!x.count) continue;\n       \
    \     out.count+=x.count;\n            choose(out.shortest,{out.length-x.minimum,out.length},false);\n\
    \            choose(out.longest,{out.length-x.maximum,out.length},true);\n   \
    \     }\n    }\n    void join(const Summary& a,const Summary& b,Summary& out)\
    \ const {\n        assert(&a!=&out && &b!=&out);\n        if (!a.length) {copy(b,out);return;}\n\
    \        if (!b.length) {copy(a,out);return;}\n        out.length=a.length+b.length;\n\
    \        out.count=a.count+b.count;\n        out.shortest=a.shortest;\n      \
    \  out.longest=a.longest;\n        choose(out.shortest,shifted(b.shortest,a.length),false);\n\
    \        choose(out.longest,shifted(b.longest,a.length),true);\n        for (std::size_t\
    \ q=0;q<states_;++q) {\n            const auto& x=a.state[q];\n            const\
    \ auto& y=b.state[q];\n            auto& z=out.state[q];\n            z={-1,x.prefixes,y.suffixes};\n\
    \            if (x.whole>=0) {\n                const auto& extension=b.state[x.whole];\n\
    \                z.whole=extension.whole;\n                z.prefixes.add(extension.prefixes,a.length);\n\
    \            }\n        }\n        for (std::size_t q=0;q<states_;++q) {\n   \
    \         // A crossing substring is a nonempty suffix, then a nonempty prefix.\n\
    \            const auto suf=a.state[q].suffixes;\n            const auto& right=b.state[q];\n\
    \            if (!suf.count) continue;\n            if (right.whole>=0) out.state[right.whole].suffixes.add(suf,b.length);\n\
    \            const auto pre=right.prefixes;\n            if (!pre.count) continue;\n\
    \            out.count+=U(suf.count)*pre.count;\n            choose(out.shortest,{a.length-suf.minimum,a.length+pre.minimum},false);\n\
    \            choose(out.longest,{a.length-suf.maximum,a.length+pre.maximum},true);\n\
    \        }\n    }\n    void scan(std::size_t l,std::size_t r,Summary& out,Summary&\
    \ temp) const {\n        reset(out);\n        for (;l<r;++l) {\n            append(out,text_[l],temp);\n\
    \            std::swap(out,temp);\n        }\n    }\n    void rebuild(std::size_t\
    \ block_id) {\n        const auto l=block_id*block_;\n        const auto r=l+std::min(block_,size()-l);\n\
    \        scan(l,r,tree_[base_+block_id],scratch_);\n    }\n    static DynamicRegularSubstringAnswer\
    \ answer(const Summary& s,std::size_t offset) {\n        DynamicRegularSubstringAnswer\
    \ out;\n        out.count=s.count;\n        if (!s.shortest.empty()) out.shortest.emplace(offset+s.shortest.l,offset+s.shortest.r);\n\
    \        if (!s.longest.empty()) out.longest.emplace(offset+s.longest.l,offset+s.longest.r);\n\
    \        return out;\n    }\n\npublic:\n    // transitions[symbol * states + state],\
    \ with -1 for a missing transition.\n    DynamicRegularSubstringIndex(std::span<const\
    \ int> text,int states,int alphabet,int initial,\n                           \
    \      std::span<const int> transitions,std::span<const int> accepting,\n    \
    \                             DynamicRegularSubstringOptions options={})\n   \
    \     : states_(0),alphabet_(0),block_(1),init_(initial) {\n        if (states<=0||alphabet<=0||initial<0||initial>=states||!options.block_size)\n\
    \            throw std::invalid_argument(\"regular substring automaton size\"\
    );\n        states_=static_cast<std::size_t>(states);\n        alphabet_=static_cast<std::size_t>(alphabet);\n\
    \        if (alphabet_>transitions.size()/states_||alphabet_*states_!=transitions.size())\n\
    \            throw std::invalid_argument(\"regular substring transition table\
    \ size\");\n        if (text.size()>std::numeric_limits<I>::max())\n         \
    \   throw std::length_error(\"regular substring text size\");\n        for (int\
    \ v:transitions) if (v < -1 || v>=states)\n            throw std::out_of_range(\"\
    regular substring transition state\");\n        for (int c:text) validate_symbol(c);\n\
    \        accepting_.resize(states_);\n        for (int q:accepting) {\n      \
    \      if (q<0||q>=states) throw std::out_of_range(\"regular substring accepting\
    \ state\");\n            accepting_[q]=1;\n        }\n        if (text.empty())\
    \ return;\n        block_=std::min(options.block_size,text.size());\n        const\
    \ auto blocks=text.size()/block_+(text.size()%block_!=0);\n        const auto\
    \ limit=tree_.max_size();\n        while (base_<blocks) {\n            if (base_>limit/4)\
    \ throw std::length_error(\"regular substring block tree size\");\n          \
    \  base_*=2;\n        }\n        if (base_>limit/2 || 2*base_-1>options.max_tree_state_cells/states_)\n\
    \            throw std::length_error(\"regular substring tree state-cell budget\"\
    );\n        text_.assign(text.begin(),text.end());\n        delta_.assign(transitions.begin(),transitions.end());\n\
    \        scratch_=Summary(states_);\n        tree_.reserve(2*base_);\n       \
    \ tree_.emplace_back();\n        for (std::size_t i=1;i<2*base_;++i) tree_.emplace_back(states_);\n\
    \        for (std::size_t i=0;i<blocks;++i) rebuild(i);\n        for (std::size_t\
    \ i=blocks;i<base_;++i) reset(tree_[base_+i]);\n        for (auto i=base_;--i;)\
    \ join(tree_[2*i],tree_[2*i+1],tree_[i]);\n    }\n\n    std::size_t size() const\
    \ { return text_.size(); }\n    int symbol(std::size_t i) const { return text_.at(i);\
    \ }\n\n    void set(std::size_t i,int c) {\n        if (i>=size()) throw std::out_of_range(\"\
    regular substring edit position\");\n        validate_symbol(c);\n        if (text_[i]==c)\
    \ return;\n        text_[i]=c;\n        rebuild(i/block_);\n        for (auto\
    \ p=(base_+i/block_)/2;p;p/=2) join(tree_[2*p],tree_[2*p+1],tree_[p]);\n    }\n\
    \n    DynamicRegularSubstringAnswer all() const {\n        if (text_.empty())\
    \ return {};\n        return answer(tree_[1],0);\n    }\n\n    DynamicRegularSubstringAnswer\
    \ query(std::size_t l,std::size_t r) const {\n        if (l>r||r>size()) throw\
    \ std::out_of_range(\"regular substring range\");\n        if (l==r) return {};\n\
    \        if (l==0&&r==size()) return all();\n        auto a=l/block_+(l%block_!=0);\n\
    \        auto b=r/block_;\n        Summary left(states_),temp(states_);\n    \
    \    if (a>=b) {scan(l,r,left,temp);return answer(left,l);}\n        Summary right(states_);\n\
    \        scan(l,a*block_,left,temp);\n        scan(b*block_,r,right,temp);\n \
    \       for (a+=base_,b+=base_;a<b;a/=2,b/=2) {\n            if (a&1) {join(left,tree_[a++],temp);std::swap(left,temp);}\n\
    \            if (b&1) {join(tree_[--b],right,temp);std::swap(right,temp);}\n \
    \       }\n        join(left,right,temp);\n        return answer(temp,l);\n  \
    \  }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/string/DynamicRegularSubstringIndex.hpp
  requiredBy:
  - benchmarks/dynamic_regular_substrings.cpp
  - tests/fast_dynamic_regular_substring_index.cpp
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/string/DynamicRegularSubstringIndex.hpp
layout: document
title: "\u66F4\u65B0\u3067\u304D\u308B\u5217\u306E DFA \u53D7\u7406\u90E8\u5206\u6587\
  \u5B57\u5217"
---

## 問題

決定性有限オートマトン（DFA）と記号列が与えられる。
記号 1 個の置き換えを処理しながら、指定区間 $[l,r)$ に含まれる
空でない部分文字列のうち、DFA が受理するものを数える。
受理される最短・最長の区間も求める。

## API

`#include "fast/string/DynamicRegularSubstringIndex.hpp"`、名前空間は `eez::fast`。

- `DynamicRegularSubstringIndex(text, states, alphabet, initial, transitions, accepting, options)`：
  記号・状態は $0$ 始まり。記号 $c$ で状態 $q$ からの遷移先を
  `transitions[c * states + q]` に入れる。遷移なしは `-1`。
  `accepting` は受理状態の番号の列。空や重複も許す。
- `set(i,c)`：位置 $i$ の記号を $c$ に置き換える。`symbol(i)` は現在の記号。
- `query(l,r)`：`{count,shortest,longest}` を返す。最短・最長の区間はともに元の列の座標で、
  同じ長さなら左端が最も小さいもの。受理する非空区間がなければ両方とも `nullopt`。
- `all()`：列全体の答え。`size()` は列の長さ。
- `DynamicRegularSubstringOptions{block_size,max_tree_state_cells}`：
  既定はブロック長 24、木の状態セル上限 500 万。長さやメモリに応じて調整できる。

入力の表と記号列はコピーする。DFA の遷移・受理状態は構築後に変えない。
開始状態が受理状態でも、空文字列は数えない。答えは異なる文字列の種類数ではなく出現数。
位置・記号・遷移先・受理状態が範囲外なら `out_of_range`、DFA のサイズ・初期状態・表の長さや
ブロック長が不正なら `invalid_argument`。列長が 32 ビット符号なし整数に収まらないか、
木が予算を超えれば `length_error`。個数は `uint64_t` に正確に収まる。

~~~cpp
#include "fast/string/DynamicRegularSubstringIndex.hpp"
#include <cassert>

int main() {
    // 1 が奇数個の部分文字列を受理する DFA。
    const int bits[]{0,1,0};
    const int transition[]{0,1, 1,0}; // 0 では保持、1 では反転
    const int accepted[]{1};
    eez::fast::DynamicRegularSubstringIndex index(bits,2,2,0,transition,accepted);
    const auto a=index.query(0,3);
    assert(a.count==4 && a.shortest->first==1 && a.shortest->second==2);
    assert(a.longest->first==0 && a.longest->second==3);
    index.set(1,0);
    assert(index.all().count==0);
}
~~~

## 仕組み

各ブロックや木の区間で、状態ごとの全区間の遷移先、受理される非空接頭辞の個数・長さの両極値、
および開始状態から読んだ非空接尾辞の到達状態ごとの個数・長さの両極値を持つ。

左右にまたがる部分文字列は、左の非空接尾辞の後に右の非空接頭辞を読むもの。
左の接尾辞の到達状態ごとに右の受理接頭辞と組み合わせるので、積の和で個数が得られる。
最短・最長もそれぞれの長さの両極値を組み合わせる。内部の確定済みの答えと比較し、
同じ長さならより早い左端を残す。DFA の遷移先は各状態で高々 1 つなので、結合は状態数に比例する。

## 計算量

列長 $N$、DFA の状態数 $K$、アルファベット数 $\Sigma$、受理状態リストの長さ $A$、
ブロック長 $B$、ブロック数 $H=\lceil N/B\rceil$ とする。小さい入力でも対数項は少なくとも定数時間とする。

- 構築 $O(NK+K\Sigma+A)$。リストの重複も読み込むため $A$ を含む。
- 1 文字変更と任意区間照会は $O(K(B+\log H))$。短区間は実際に含まれる文字数に比例して走査する。
- `all()` は $O(1)$。領域は $O(N+K(\Sigma+H))$。

更新なしで列全体の結果を 1 回だけ求める場合や、各右端・各最終状態の出現数が必要な場合は、
[RegularSubstringProfile](https://28q.github.io/eezCPLibrary/daily/string/RegularSubstringProfile.hpp.html)
による静的走査が使える。

## 実測

`benchmarks/dynamic_regular_substrings.cpp`、GCC 14、`-O3 -DNDEBUG -mno-avx -mno-avx2`。
同じ CPU に固定した 3 回の中央値（ms）。各ケースは 4 操作に 1 回が文字変更で、残りが照会。
比較先は照会ごとに状態別の接尾辞を左から計算し直す方法で、同じ個数と最短・最長を返す。

| 列長・状態数・操作数・条件 | 構築 | 更新と照会 | 合計 | 状態別の再走査 |
| --- | ---: | ---: | ---: | ---: |
| 90,000・8・4,200、広い区間 | 9.64 | 15.11 | 24.75 | 3,904 |
| 50,000・36・2,100、広い区間 | 29.68 | 28.49 | 58.16 | 5,382 |
| 90,000・3・14,000、長さ 0〜7 の区間 | 5.37 | 6.97 | 13.76 | 2.68 |
| 90,000・36・80、長さ 0〜7 の区間 | 51.56 | 0.33 | 51.83 | 0.05 |

短い区間ばかりなら再走査が速い。状態数が大きい場合は前処理と木の使用領域も増える。

検索例：動的 DFA、文字の更新、正規言語に属する部分文字列、regular substring count。
