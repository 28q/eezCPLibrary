---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/string/DynamicRegularSubstringIndex.hpp
    title: "\u66F4\u65B0\u3067\u304D\u308B\u5217\u306E DFA \u53D7\u7406\u90E8\u5206\
      \u6587\u5B57\u5217"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \  }\n};\n\n} // namespace eez::fast\n#line 3 \"benchmarks/dynamic_regular_substrings.cpp\"\
    \n#include <chrono>\n#line 6 \"benchmarks/dynamic_regular_substrings.cpp\"\n#include\
    \ <iomanip>\n#include <iostream>\n#include <random>\n#line 10 \"benchmarks/dynamic_regular_substrings.cpp\"\
    \n#include <string_view>\n#line 13 \"benchmarks/dynamic_regular_substrings.cpp\"\
    \n\nusing namespace eez::fast;\n\nnamespace {\n\nusing Answer=DynamicRegularSubstringAnswer;\n\
    using Clock=std::chrono::steady_clock;\nstruct Operation { bool edit; std::size_t\
    \ l,r; int symbol; };\n\nclass FreshStateScan {\n    struct Group { std::uint64_t\
    \ count=0; std::size_t first=0,last=0; };\n    std::vector<int> text_;\n    std::span<const\
    \ int> delta_;\n    std::vector<unsigned char> accepted_;\n    int states_,initial_;\n\
    \    std::vector<Group> a_,b_;\n\n    static void put(Group& g,Group x) {\n  \
    \      if (!g.count) g=x;\n        else {\n            g.count+=x.count;\n   \
    \         g.first=std::min(g.first,x.first);\n            g.last=std::max(g.last,x.last);\n\
    \        }\n    }\n    static void take(std::optional<Answer::Interval>& best,std::size_t\
    \ l,std::size_t r,bool longest) {\n        if (!best) {best.emplace(l,r);return;}\n\
    \        const auto old=best->second-best->first,h=r-l;\n        if (h==old?l<best->first:(longest?h>old:h<old))\
    \ best.emplace(l,r);\n    }\n\npublic:\n    FreshStateScan(const std::vector<int>&\
    \ text,int states,int initial,\n                   const std::vector<int>& delta,const\
    \ std::vector<int>& accepted)\n        :text_(text),delta_(delta),accepted_(states),states_(states),initial_(initial),\n\
    \         a_(states),b_(states) {\n        for (int q:accepted) accepted_[q]=1;\n\
    \    }\n    void set(std::size_t i,int c){text_[i]=c;}\n    Answer query(std::size_t\
    \ l,std::size_t r) {\n        Answer answer;\n        std::fill(a_.begin(),a_.end(),Group{});\n\
    \        for (;l<r;++l) {\n            put(a_[initial_],{1,l,l});\n          \
    \  std::fill(b_.begin(),b_.end(),Group{});\n            const int* row=delta_.data()+text_[l]*states_;\n\
    \            for (int q=0;q<states_;++q) if (row[q]>=0&&a_[q].count) put(b_[row[q]],a_[q]);\n\
    \            for (int q=0;q<states_;++q) if (accepted_[q]&&b_[q].count) {\n  \
    \              answer.count+=b_[q].count;\n                take(answer.shortest,b_[q].last,l+1,false);\n\
    \                take(answer.longest,b_[q].first,l+1,true);\n            }\n \
    \           a_.swap(b_);\n        }\n        return answer;\n    }\n};\n\ntemplate<class\
    \ Index>\nstd::vector<Answer> apply(Index& idx,const std::vector<Operation>& ops)\
    \ {\n    std::vector<Answer> answer;\n    answer.reserve(ops.size());\n    for\
    \ (const auto [edit,l,r,symbol]:ops) {\n        if (edit) idx.set(l,symbol);\n\
    \        else answer.push_back(idx.query(l,r));\n    }\n    return answer;\n}\n\
    \nstruct Timed { double build,operations,total; std::vector<Answer> answer; };\n\
    \ntemplate<class Create>\nTimed timed(const Create& make,const std::vector<Operation>&\
    \ ops) {\n    const auto start=Clock::now();\n    auto engine=make();\n    const\
    \ auto built=Clock::now();\n    auto answer=apply(engine,ops);\n    const auto\
    \ end=Clock::now();\n    const auto ms=[](auto elapsed){return std::chrono::duration<double,std::milli>(elapsed).count();};\n\
    \    return {ms(built-start),ms(end-built),ms(end-start),std::move(answer)};\n\
    }\ndouble median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}\n\
    \nvoid run(std::string_view name,std::size_t n,std::size_t operations,int states,bool\
    \ short_windows) {\n    constexpr int sigma=5;\n    std::mt19937_64 rng(221919);\n\
    \    std::vector<int> text(n),delta(sigma*states),accepted;\n    for (auto& c:text)\
    \ c=static_cast<int>(rng()%sigma);\n    for (auto& v:delta) v=static_cast<int>(rng()%(states+1))-1;\n\
    \    for (int q=0;q<states;++q) if (q%3==0) accepted.push_back(q);\n    std::vector<Operation>\
    \ ops;\n    for (std::size_t i=0;i<operations;++i) {\n        if (i%4==0) ops.push_back({true,rng()%n,0,static_cast<int>(rng()%sigma)});\n\
    \        else {\n            auto l=rng()%(n+1),r=rng()%(n+1);\n            if\
    \ (short_windows) r=std::min(n,l+r%8);\n            if (l>r) std::swap(l,r);\n\
    \            ops.push_back({false,l,r,0});\n        }\n    }\n    const auto index=[&]{return\
    \ DynamicRegularSubstringIndex(text,states,sigma,0,delta,accepted);};\n    const\
    \ auto scan=[&]{return FreshStateScan(text,states,0,delta,accepted);};\n    std::vector<double>\
    \ construct,index_ops,index_total,scan_total;\n    for (int rep=0;rep<3;++rep)\
    \ {\n        Timed a,b;\n        if (rep%2) {a=timed(index,ops);b=timed(scan,ops);}\n\
    \        else {b=timed(scan,ops);a=timed(index,ops);}\n        if (a.answer!=b.answer)\
    \ throw std::runtime_error(\"DFA profile timing disagrees\");\n        construct.push_back(a.build);index_ops.push_back(a.operations);\n\
    \        index_total.push_back(a.total);scan_total.push_back(b.total);\n    }\n\
    \    std::cout<<name<<\" n=\"<<n<<\" ops=\"<<operations<<\" K=\"<<states<<std::fixed<<std::setprecision(2)\n\
    \             <<\" index=\"<<median(index_total)<<\"ms (build=\"<<median(construct)\n\
    \             <<\"ms ops=\"<<median(index_ops)<<\"ms) full-state scan=\"<<median(scan_total)<<\"\
    ms\\n\";\n}\n} // namespace\n\nint main() {\n    run(\"mixed broad\",90000,4200,8,false);\n\
    \    run(\"many states broad\",50000,2100,36,false);\n    run(\"tiny ranges\"\
    ,90000,14000,3,true);\n    run(\"few tiny with many states\",90000,80,36,true);\n\
    }\n"
  code: "#include \"../fast/string/DynamicRegularSubstringIndex.hpp\"\n#include <algorithm>\n\
    #include <chrono>\n#include <cstddef>\n#include <cstdint>\n#include <iomanip>\n\
    #include <iostream>\n#include <random>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nusing namespace eez::fast;\n\nnamespace\
    \ {\n\nusing Answer=DynamicRegularSubstringAnswer;\nusing Clock=std::chrono::steady_clock;\n\
    struct Operation { bool edit; std::size_t l,r; int symbol; };\n\nclass FreshStateScan\
    \ {\n    struct Group { std::uint64_t count=0; std::size_t first=0,last=0; };\n\
    \    std::vector<int> text_;\n    std::span<const int> delta_;\n    std::vector<unsigned\
    \ char> accepted_;\n    int states_,initial_;\n    std::vector<Group> a_,b_;\n\
    \n    static void put(Group& g,Group x) {\n        if (!g.count) g=x;\n      \
    \  else {\n            g.count+=x.count;\n            g.first=std::min(g.first,x.first);\n\
    \            g.last=std::max(g.last,x.last);\n        }\n    }\n    static void\
    \ take(std::optional<Answer::Interval>& best,std::size_t l,std::size_t r,bool\
    \ longest) {\n        if (!best) {best.emplace(l,r);return;}\n        const auto\
    \ old=best->second-best->first,h=r-l;\n        if (h==old?l<best->first:(longest?h>old:h<old))\
    \ best.emplace(l,r);\n    }\n\npublic:\n    FreshStateScan(const std::vector<int>&\
    \ text,int states,int initial,\n                   const std::vector<int>& delta,const\
    \ std::vector<int>& accepted)\n        :text_(text),delta_(delta),accepted_(states),states_(states),initial_(initial),\n\
    \         a_(states),b_(states) {\n        for (int q:accepted) accepted_[q]=1;\n\
    \    }\n    void set(std::size_t i,int c){text_[i]=c;}\n    Answer query(std::size_t\
    \ l,std::size_t r) {\n        Answer answer;\n        std::fill(a_.begin(),a_.end(),Group{});\n\
    \        for (;l<r;++l) {\n            put(a_[initial_],{1,l,l});\n          \
    \  std::fill(b_.begin(),b_.end(),Group{});\n            const int* row=delta_.data()+text_[l]*states_;\n\
    \            for (int q=0;q<states_;++q) if (row[q]>=0&&a_[q].count) put(b_[row[q]],a_[q]);\n\
    \            for (int q=0;q<states_;++q) if (accepted_[q]&&b_[q].count) {\n  \
    \              answer.count+=b_[q].count;\n                take(answer.shortest,b_[q].last,l+1,false);\n\
    \                take(answer.longest,b_[q].first,l+1,true);\n            }\n \
    \           a_.swap(b_);\n        }\n        return answer;\n    }\n};\n\ntemplate<class\
    \ Index>\nstd::vector<Answer> apply(Index& idx,const std::vector<Operation>& ops)\
    \ {\n    std::vector<Answer> answer;\n    answer.reserve(ops.size());\n    for\
    \ (const auto [edit,l,r,symbol]:ops) {\n        if (edit) idx.set(l,symbol);\n\
    \        else answer.push_back(idx.query(l,r));\n    }\n    return answer;\n}\n\
    \nstruct Timed { double build,operations,total; std::vector<Answer> answer; };\n\
    \ntemplate<class Create>\nTimed timed(const Create& make,const std::vector<Operation>&\
    \ ops) {\n    const auto start=Clock::now();\n    auto engine=make();\n    const\
    \ auto built=Clock::now();\n    auto answer=apply(engine,ops);\n    const auto\
    \ end=Clock::now();\n    const auto ms=[](auto elapsed){return std::chrono::duration<double,std::milli>(elapsed).count();};\n\
    \    return {ms(built-start),ms(end-built),ms(end-start),std::move(answer)};\n\
    }\ndouble median(std::vector<double> a) {std::sort(a.begin(),a.end());return a[a.size()/2];}\n\
    \nvoid run(std::string_view name,std::size_t n,std::size_t operations,int states,bool\
    \ short_windows) {\n    constexpr int sigma=5;\n    std::mt19937_64 rng(221919);\n\
    \    std::vector<int> text(n),delta(sigma*states),accepted;\n    for (auto& c:text)\
    \ c=static_cast<int>(rng()%sigma);\n    for (auto& v:delta) v=static_cast<int>(rng()%(states+1))-1;\n\
    \    for (int q=0;q<states;++q) if (q%3==0) accepted.push_back(q);\n    std::vector<Operation>\
    \ ops;\n    for (std::size_t i=0;i<operations;++i) {\n        if (i%4==0) ops.push_back({true,rng()%n,0,static_cast<int>(rng()%sigma)});\n\
    \        else {\n            auto l=rng()%(n+1),r=rng()%(n+1);\n            if\
    \ (short_windows) r=std::min(n,l+r%8);\n            if (l>r) std::swap(l,r);\n\
    \            ops.push_back({false,l,r,0});\n        }\n    }\n    const auto index=[&]{return\
    \ DynamicRegularSubstringIndex(text,states,sigma,0,delta,accepted);};\n    const\
    \ auto scan=[&]{return FreshStateScan(text,states,0,delta,accepted);};\n    std::vector<double>\
    \ construct,index_ops,index_total,scan_total;\n    for (int rep=0;rep<3;++rep)\
    \ {\n        Timed a,b;\n        if (rep%2) {a=timed(index,ops);b=timed(scan,ops);}\n\
    \        else {b=timed(scan,ops);a=timed(index,ops);}\n        if (a.answer!=b.answer)\
    \ throw std::runtime_error(\"DFA profile timing disagrees\");\n        construct.push_back(a.build);index_ops.push_back(a.operations);\n\
    \        index_total.push_back(a.total);scan_total.push_back(b.total);\n    }\n\
    \    std::cout<<name<<\" n=\"<<n<<\" ops=\"<<operations<<\" K=\"<<states<<std::fixed<<std::setprecision(2)\n\
    \             <<\" index=\"<<median(index_total)<<\"ms (build=\"<<median(construct)\n\
    \             <<\"ms ops=\"<<median(index_ops)<<\"ms) full-state scan=\"<<median(scan_total)<<\"\
    ms\\n\";\n}\n} // namespace\n\nint main() {\n    run(\"mixed broad\",90000,4200,8,false);\n\
    \    run(\"many states broad\",50000,2100,36,false);\n    run(\"tiny ranges\"\
    ,90000,14000,3,true);\n    run(\"few tiny with many states\",90000,80,36,true);\n\
    }\n"
  dependsOn:
  - fast/string/DynamicRegularSubstringIndex.hpp
  isVerificationFile: false
  path: benchmarks/dynamic_regular_substrings.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/dynamic_regular_substrings.cpp
layout: document
redirect_from:
- /library/benchmarks/dynamic_regular_substrings.cpp
- /library/benchmarks/dynamic_regular_substrings.cpp.html
title: benchmarks/dynamic_regular_substrings.cpp
---
