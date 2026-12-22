---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/RegularSubstringProfile.hpp
    title: "DFA\u304C\u53D7\u7406\u3059\u308B\u9023\u7D9A\u90E8\u5206\u5217\u306E\u500B\
      \u6570\u3068\u6700\u77ED\u30FB\u6700\u9577\u533A\u9593"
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
    \  }\n};\n\n} // namespace eez::fast\n#line 2 \"daily/string/RegularSubstringProfile.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/RegularSubstringProfile.hpp.html\n\
    #line 11 \"daily/string/RegularSubstringProfile.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct RegularSubstringProfile {\n    std::uint64_t total = 0;\n    std::vector<std::uint64_t>\
    \ ending_at, by_final_state;\n    std::optional<std::pair<std::size_t,std::size_t>>\
    \ shortest, longest;\n};\n\ntemplate<class Seq, class Step, class Accept>\nRegularSubstringProfile\n\
    regular_substring_profile(const Seq& text, std::size_t states, std::size_t initial,\n\
    \                          Step step, Accept accept, std::uint64_t mod) {\n  \
    \  using Id = std::size_t;\n    using U = std::uint64_t;\n    if (initial >= states\
    \ || mod == 0) throw std::invalid_argument(\"invalid regular substring profile\
    \ DFA or modulus\");\n    constexpr Id absent = std::numeric_limits<Id>::max();\n\
    \    struct Group { U count = 0; Id first = absent, last = 0; };\n    std::vector<Group>\
    \ current(states), next(states);\n    std::vector<bool> accepting(states);\n \
    \   for (Id q=0;q<states;++q) accepting[q]=accept(q);\n    RegularSubstringProfile\
    \ out;\n    const Id n = text.size();\n    out.ending_at.resize(n);\n    out.by_final_state.resize(states);\n\
    \    const auto add=[&](U a,U b) { return a>=mod-b ? a-(mod-b) : a+b; };\n   \
    \ const auto update=[](auto& result, Id l, Id r, bool longest) {\n        if (result)\
    \ {\n            const Id old=result->second-result->first, len=r-l;\n       \
    \     if (len==old ? l>=result->first : (longest ? len<old : len>old)) return;\n\
    \        }\n        result.emplace(l,r);\n    };\n\n    for (Id i=0;i<n;++i) {\n\
    \        auto& start=current[initial];\n        start.count=add(start.count,U(1)%mod);\n\
    \        if (start.first==absent) start.first=i;\n        start.last=i;\n    \
    \    std::fill(next.begin(),next.end(),Group{});\n        for (Id q=0;q<states;++q)\
    \ {\n            const auto& from=current[q];\n            if (from.first==absent)\
    \ continue;\n            const std::optional<Id> v=step(q,text[i]);\n        \
    \    if (!v) continue;\n            if (*v>=states) throw std::out_of_range(\"\
    regular substring DFA transition\");\n            auto& to=next[*v];\n       \
    \     to.count=add(to.count,from.count);\n            to.first=std::min(to.first,from.first);\n\
    \            to.last=std::max(to.last,from.last);\n        }\n        for (Id\
    \ q=0;q<states;++q) {\n            const auto& v=next[q];\n            if (v.first==absent)\
    \ continue;\n            out.by_final_state[q]=add(out.by_final_state[q],v.count);\n\
    \            if (accepting[q]) {\n                out.ending_at[i]=add(out.ending_at[i],v.count);\n\
    \                update(out.longest,v.first,i+1,true);\n                update(out.shortest,v.last,i+1,false);\n\
    \            }\n        }\n        out.total=add(out.total,out.ending_at[i]);\n\
    \        current.swap(next);\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 7 \"tests/fast_dynamic_regular_substring_index.cpp\"\n#include <iostream>\n\
    #line 10 \"tests/fast_dynamic_regular_substring_index.cpp\"\n#include <random>\n\
    #line 15 \"tests/fast_dynamic_regular_substring_index.cpp\"\n\nusing namespace\
    \ eez::fast;\n\nnamespace {\n\nusing Answer=DynamicRegularSubstringAnswer;\nusing\
    \ Interval=Answer::Interval;\n\nAnswer brute(const std::vector<int>& text,int\
    \ states,int initial,\n             std::span<const int> delta,std::span<const\
    \ int> accepted,\n             std::size_t l,std::size_t r) {\n    Answer out;\n\
    \    for (auto i=l;i<r;++i) {\n        int q=initial;\n        for (auto j=i;j<r;++j)\
    \ {\n            q=delta[static_cast<std::size_t>(text[j])*static_cast<std::size_t>(states)+q];\n\
    \            if (q<0) break;\n            if (std::find(accepted.begin(),accepted.end(),q)==accepted.end())\
    \ continue;\n            ++out.count;\n            const auto span=j+1-i;\n  \
    \          // Enumeration visits starts in increasing order, so only a strict\n\
    \            // change of length can beat a previously found extremum.\n     \
    \       if (!out.shortest||span<out.shortest->second-out.shortest->first) out.shortest.emplace(i,j+1);\n\
    \            if (!out.longest||span>out.longest->second-out.longest->first) out.longest.emplace(i,j+1);\n\
    \        }\n    }\n    return out;\n}\n\ntemplate<class Error,class F>\nvoid throws(F\
    \ f) {\n    try { f();assert(false); }\n    catch (const Error&) {}\n}\n\nvoid\
    \ boundary_tests() {\n    const int text[]{0,1,0},delta[]{0,1,1,0},acc[]{1};\n\
    \    DynamicRegularSubstringIndex idx(text,2,2,0,delta,acc,{1});\n    assert(idx.size()==3&&idx.symbol(1)==1);\n\
    \    assert((idx.all()==Answer{4,Interval(1,2),Interval(0,3)}));\n    assert(idx.query(0,3)==idx.all());\n\
    \    assert(idx.query(0,0)==Answer{}&&idx.query(3,3)==Answer{});\n    idx.set(1,0);\n\
    \    assert(idx.symbol(1)==0&&idx.all()==Answer{});\n    idx.set(0,1);\n    idx.set(0,1);\n\
    \    assert((idx.all()==Answer{3,Interval(0,1),Interval(0,3)}));\n    assert(idx.query(1,3)==Answer{});\n\
    \n    const int broken[]{-1},state[]{0},repeat[]{0,0,0};\n    const DynamicRegularSubstringIndex\
    \ empty({},1,1,0,broken,state,{3,0});\n    const DynamicRegularSubstringIndex\
    \ dead(repeat,1,1,0,broken,state);\n    assert(!empty.size()&&empty.all()==Answer{}&&empty.query(0,0)==Answer{});\n\
    \    assert(dead.all()==Answer{}&&dead.query(1,2)==Answer{}); // The empty word\
    \ is not counted.\n    const int none[]{0},plain_rules[]{0};\n    const DynamicRegularSubstringIndex\
    \ no_accept(none,1,1,0,plain_rules,{});\n    assert(no_accept.all()==Answer{});\n\
    \n    const int bad_symbol[]{2},bad_accept[]{2},broken_low[]{-2,1,1,0},broken_high[]{2,1,1,0};\n\
    \    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex x(text,0,2,0,delta,acc);\
    \ });\n    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,0,0,delta,acc); });\n    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,2,2,delta,acc); });\n    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,2,0,acc,acc); });\n    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,2,0,delta,acc,{0}); });\n    throws<std::length_error>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,2,0,delta,acc,{1,13}); });\n    const DynamicRegularSubstringIndex\
    \ exact_budget(text,2,2,0,delta,acc,{1,14});\n    assert(exact_budget.all().count==4);\n\
    \    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(bad_symbol,2,2,0,delta,acc);\
    \ });\n    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,broken_low,acc);\
    \ });\n    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,broken_high,acc);\
    \ });\n    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,delta,bad_accept);\
    \ });\n    throws<std::out_of_range>([&]{ (void)idx.query(2,1); });\n    throws<std::out_of_range>([&]{\
    \ (void)idx.query(0,4); });\n    throws<std::out_of_range>([&]{ idx.set(3,0);\
    \ });\n    throws<std::out_of_range>([&]{ idx.set(0,-1); });\n    throws<std::out_of_range>([&]{\
    \ (void)idx.symbol(3); });\n    assert((idx.all()==Answer{3,Interval(0,1),Interval(0,3)}));\n\
    \n    // Input containers can be reused freely; table and accepted list are copied.\n\
    \    std::vector<int> word{1,0},tab{0,1,1,0},yes{1};\n    DynamicRegularSubstringIndex\
    \ copy_test(word,2,2,0,tab,yes,\n        {std::numeric_limits<std::size_t>::max(),2});\n\
    \    word.clear();tab.clear();yes.clear();\n    assert((copy_test.all()==Answer{2,Interval(0,1),Interval(0,2)}));\n\
    \    copy_test.set(0,0);\n    assert(copy_test.all()==Answer{});\n}\n\nstd::size_t\
    \ wide_controls() {\n    constexpr std::size_t n=145000;\n    const int rule[]{0,-1},accept[]{0};\n\
    \    const std::vector<int> all(n,0);\n    const auto tri=[](std::size_t x){return\
    \ std::uint64_t(x)*(x+1)/2;};\n    DynamicRegularSubstringIndex g(all,1,2,0,rule,accept);\n\
    \    assert((g.all()==Answer{tri(n),Interval(0,1),Interval(0,n)}));\n    assert(g.all().count>std::numeric_limits<std::uint32_t>::max());\n\
    \    g.set(n/2,1);\n    assert((g.all()==Answer{tri(n/2)+tri(n-n/2-1),Interval(0,1),Interval(0,n/2)}));\n\
    \    g.set(n/2-1,1);\n    assert((g.all()==Answer{2*tri(n/2-1),Interval(0,1),Interval(0,n/2-1)}));\n\
    \    std::mt19937_64 rng(22121019);\n    for (std::size_t i=0;i<4500;++i) {\n\
    \        auto l=rng()%(n+1),r=rng()%(n+1);\n        if (l>r) std::swap(l,r);\n\
    \        if (i%5==0) r=std::min(n,l+i%23);\n        Answer ans;\n        const\
    \ auto run=[&](std::size_t a,std::size_t b) {\n            if (a>=b) return;\n\
    \            ans.count+=tri(b-a);\n            if (!ans.shortest) ans.shortest.emplace(a,a+1);\n\
    \            if (!ans.longest||b-a>ans.longest->second-ans.longest->first) ans.longest.emplace(a,b);\n\
    \        };\n        run(l,std::min(r,n/2-1));\n        run(std::max(l,n/2+1),r);\n\
    \        assert(g.query(l,r)==ans);\n    }\n    return 4500;\n}\n\n} // namespace\n\
    \nint main() {\n    boundary_tests();\n    std::size_t tested=wide_controls(),edits=0,static_agree=0;\n\
    \    for (int enc=0;enc<81;++enc) {\n        std::vector<int> delta;\n       \
    \ for (int i=0,k=enc;i<4;++i,k/=3) delta.push_back(k%3-1);\n        for (int bits=0;bits<4;++bits)\
    \ {\n            std::vector<int> accept;\n            for (int q=0;q<2;++q) if\
    \ ((bits>>q)&1) accept.push_back(q);\n            for (int init=0;init<2;++init)\
    \ {\n                for (std::size_t n=0;n<=4;++n) for (std::size_t v=0;v<(std::size_t{1}<<n);++v)\
    \ {\n                    std::vector<int> a(n);\n                    for (std::size_t\
    \ i=0;i<n;++i) a[i]=static_cast<int>((v>>i)&1);\n                    DynamicRegularSubstringIndex\
    \ g(a,2,2,init,delta,accept,{1+(v+enc)%6});\n                    for (std::size_t\
    \ r=0;r<=n;++r) for (std::size_t l=0;l<=r;++l) {\n                        assert(g.query(l,r)==brute(a,2,init,delta,accept,l,r));\n\
    \                        ++tested;\n                    }\n                  \
    \  if (n) {\n                        a.back()=1-a.back();g.set(n-1,a.back());\n\
    \                        assert(g.all()==brute(a,2,init,delta,accept,0,n));\n\
    \                        ++edits;++tested;\n                    }\n          \
    \      }\n            }\n        }\n    }\n    std::mt19937_64 rng(221914);\n\
    \    for (int rep=0;rep<2300;++rep) {\n        const int states=1+static_cast<int>(rng()%12),sigma=1+static_cast<int>(rng()%7),\n\
    \                  init=static_cast<int>(rng()%states);\n        const std::size_t\
    \ n=1+rng()%95;\n        std::vector<int> text(n),delta(states*sigma),accept;\n\
    \        for (auto& c:text) c=static_cast<int>(rng()%sigma);\n        for (auto&\
    \ q:delta) q=static_cast<int>(rng()%(states+1))-1;\n        for (int q=0;q<states;++q)\
    \ if (rng()%3) accept.push_back(q);\n        DynamicRegularSubstringIndex index(text,states,sigma,init,delta,accept,{1+rng()%40});\n\
    \        assert(index.size()==n);\n        for (int i=0;i<65;++i) {\n        \
    \    if (i%3==0) {\n                const auto pos=rng()%n;\n                const\
    \ int c=static_cast<int>(rng()%sigma);\n                index.set(pos,c);text[pos]=c;\n\
    \                assert(index.symbol(pos)==c);\n                ++edits;\n   \
    \         }\n            auto l=rng()%(n+1),r=rng()%(n+1);\n            if (l>r)\
    \ std::swap(l,r);\n            if (i%6==0) {l=0;r=n;}\n            const auto\
    \ got=index.query(l,r);\n            assert(got==brute(text,states,init,delta,accept,l,r));\n\
    \            if (l==0&&r==n) assert(got==index.all());\n            if (rep<180&&i%6==0)\
    \ {\n                const auto old=eez::daily::regular_substring_profile(\n \
    \                   std::span<const int>(text).subspan(l,r-l),states,init,\n \
    \                   [&](std::size_t q,int c)->std::optional<std::size_t> {\n \
    \                       const int target=delta[c*states+q];\n                \
    \        if (target<0) return std::nullopt;\n                        return static_cast<std::size_t>(target);\n\
    \                    },\n                    [&](std::size_t q){return std::find(accept.begin(),accept.end(),static_cast<int>(q))!=accept.end();},\n\
    \                    std::numeric_limits<std::uint64_t>::max());\n           \
    \     assert(old.total==got.count&&old.shortest==got.shortest&&old.longest==got.longest);\n\
    \                ++static_agree;\n            }\n            ++tested;\n     \
    \   }\n    }\n    std::cout<<tested<<\" exact DFA range results, \"<<edits<<\"\
    \ edits, \"\n             <<static_agree<<\" previous static profiles\\n\";\n\
    }\n"
  code: "#include \"../fast/string/DynamicRegularSubstringIndex.hpp\"\n#include \"\
    ../daily/string/RegularSubstringProfile.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n#include\
    \ <limits>\n#include <optional>\n#include <random>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nusing namespace eez::fast;\n\
    \nnamespace {\n\nusing Answer=DynamicRegularSubstringAnswer;\nusing Interval=Answer::Interval;\n\
    \nAnswer brute(const std::vector<int>& text,int states,int initial,\n        \
    \     std::span<const int> delta,std::span<const int> accepted,\n            \
    \ std::size_t l,std::size_t r) {\n    Answer out;\n    for (auto i=l;i<r;++i)\
    \ {\n        int q=initial;\n        for (auto j=i;j<r;++j) {\n            q=delta[static_cast<std::size_t>(text[j])*static_cast<std::size_t>(states)+q];\n\
    \            if (q<0) break;\n            if (std::find(accepted.begin(),accepted.end(),q)==accepted.end())\
    \ continue;\n            ++out.count;\n            const auto span=j+1-i;\n  \
    \          // Enumeration visits starts in increasing order, so only a strict\n\
    \            // change of length can beat a previously found extremum.\n     \
    \       if (!out.shortest||span<out.shortest->second-out.shortest->first) out.shortest.emplace(i,j+1);\n\
    \            if (!out.longest||span>out.longest->second-out.longest->first) out.longest.emplace(i,j+1);\n\
    \        }\n    }\n    return out;\n}\n\ntemplate<class Error,class F>\nvoid throws(F\
    \ f) {\n    try { f();assert(false); }\n    catch (const Error&) {}\n}\n\nvoid\
    \ boundary_tests() {\n    const int text[]{0,1,0},delta[]{0,1,1,0},acc[]{1};\n\
    \    DynamicRegularSubstringIndex idx(text,2,2,0,delta,acc,{1});\n    assert(idx.size()==3&&idx.symbol(1)==1);\n\
    \    assert((idx.all()==Answer{4,Interval(1,2),Interval(0,3)}));\n    assert(idx.query(0,3)==idx.all());\n\
    \    assert(idx.query(0,0)==Answer{}&&idx.query(3,3)==Answer{});\n    idx.set(1,0);\n\
    \    assert(idx.symbol(1)==0&&idx.all()==Answer{});\n    idx.set(0,1);\n    idx.set(0,1);\n\
    \    assert((idx.all()==Answer{3,Interval(0,1),Interval(0,3)}));\n    assert(idx.query(1,3)==Answer{});\n\
    \n    const int broken[]{-1},state[]{0},repeat[]{0,0,0};\n    const DynamicRegularSubstringIndex\
    \ empty({},1,1,0,broken,state,{3,0});\n    const DynamicRegularSubstringIndex\
    \ dead(repeat,1,1,0,broken,state);\n    assert(!empty.size()&&empty.all()==Answer{}&&empty.query(0,0)==Answer{});\n\
    \    assert(dead.all()==Answer{}&&dead.query(1,2)==Answer{}); // The empty word\
    \ is not counted.\n    const int none[]{0},plain_rules[]{0};\n    const DynamicRegularSubstringIndex\
    \ no_accept(none,1,1,0,plain_rules,{});\n    assert(no_accept.all()==Answer{});\n\
    \n    const int bad_symbol[]{2},bad_accept[]{2},broken_low[]{-2,1,1,0},broken_high[]{2,1,1,0};\n\
    \    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex x(text,0,2,0,delta,acc);\
    \ });\n    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,0,0,delta,acc); });\n    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,2,2,delta,acc); });\n    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,2,0,acc,acc); });\n    throws<std::invalid_argument>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,2,0,delta,acc,{0}); });\n    throws<std::length_error>([&]{ const DynamicRegularSubstringIndex\
    \ x(text,2,2,0,delta,acc,{1,13}); });\n    const DynamicRegularSubstringIndex\
    \ exact_budget(text,2,2,0,delta,acc,{1,14});\n    assert(exact_budget.all().count==4);\n\
    \    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(bad_symbol,2,2,0,delta,acc);\
    \ });\n    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,broken_low,acc);\
    \ });\n    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,broken_high,acc);\
    \ });\n    throws<std::out_of_range>([&]{ const DynamicRegularSubstringIndex x(text,2,2,0,delta,bad_accept);\
    \ });\n    throws<std::out_of_range>([&]{ (void)idx.query(2,1); });\n    throws<std::out_of_range>([&]{\
    \ (void)idx.query(0,4); });\n    throws<std::out_of_range>([&]{ idx.set(3,0);\
    \ });\n    throws<std::out_of_range>([&]{ idx.set(0,-1); });\n    throws<std::out_of_range>([&]{\
    \ (void)idx.symbol(3); });\n    assert((idx.all()==Answer{3,Interval(0,1),Interval(0,3)}));\n\
    \n    // Input containers can be reused freely; table and accepted list are copied.\n\
    \    std::vector<int> word{1,0},tab{0,1,1,0},yes{1};\n    DynamicRegularSubstringIndex\
    \ copy_test(word,2,2,0,tab,yes,\n        {std::numeric_limits<std::size_t>::max(),2});\n\
    \    word.clear();tab.clear();yes.clear();\n    assert((copy_test.all()==Answer{2,Interval(0,1),Interval(0,2)}));\n\
    \    copy_test.set(0,0);\n    assert(copy_test.all()==Answer{});\n}\n\nstd::size_t\
    \ wide_controls() {\n    constexpr std::size_t n=145000;\n    const int rule[]{0,-1},accept[]{0};\n\
    \    const std::vector<int> all(n,0);\n    const auto tri=[](std::size_t x){return\
    \ std::uint64_t(x)*(x+1)/2;};\n    DynamicRegularSubstringIndex g(all,1,2,0,rule,accept);\n\
    \    assert((g.all()==Answer{tri(n),Interval(0,1),Interval(0,n)}));\n    assert(g.all().count>std::numeric_limits<std::uint32_t>::max());\n\
    \    g.set(n/2,1);\n    assert((g.all()==Answer{tri(n/2)+tri(n-n/2-1),Interval(0,1),Interval(0,n/2)}));\n\
    \    g.set(n/2-1,1);\n    assert((g.all()==Answer{2*tri(n/2-1),Interval(0,1),Interval(0,n/2-1)}));\n\
    \    std::mt19937_64 rng(22121019);\n    for (std::size_t i=0;i<4500;++i) {\n\
    \        auto l=rng()%(n+1),r=rng()%(n+1);\n        if (l>r) std::swap(l,r);\n\
    \        if (i%5==0) r=std::min(n,l+i%23);\n        Answer ans;\n        const\
    \ auto run=[&](std::size_t a,std::size_t b) {\n            if (a>=b) return;\n\
    \            ans.count+=tri(b-a);\n            if (!ans.shortest) ans.shortest.emplace(a,a+1);\n\
    \            if (!ans.longest||b-a>ans.longest->second-ans.longest->first) ans.longest.emplace(a,b);\n\
    \        };\n        run(l,std::min(r,n/2-1));\n        run(std::max(l,n/2+1),r);\n\
    \        assert(g.query(l,r)==ans);\n    }\n    return 4500;\n}\n\n} // namespace\n\
    \nint main() {\n    boundary_tests();\n    std::size_t tested=wide_controls(),edits=0,static_agree=0;\n\
    \    for (int enc=0;enc<81;++enc) {\n        std::vector<int> delta;\n       \
    \ for (int i=0,k=enc;i<4;++i,k/=3) delta.push_back(k%3-1);\n        for (int bits=0;bits<4;++bits)\
    \ {\n            std::vector<int> accept;\n            for (int q=0;q<2;++q) if\
    \ ((bits>>q)&1) accept.push_back(q);\n            for (int init=0;init<2;++init)\
    \ {\n                for (std::size_t n=0;n<=4;++n) for (std::size_t v=0;v<(std::size_t{1}<<n);++v)\
    \ {\n                    std::vector<int> a(n);\n                    for (std::size_t\
    \ i=0;i<n;++i) a[i]=static_cast<int>((v>>i)&1);\n                    DynamicRegularSubstringIndex\
    \ g(a,2,2,init,delta,accept,{1+(v+enc)%6});\n                    for (std::size_t\
    \ r=0;r<=n;++r) for (std::size_t l=0;l<=r;++l) {\n                        assert(g.query(l,r)==brute(a,2,init,delta,accept,l,r));\n\
    \                        ++tested;\n                    }\n                  \
    \  if (n) {\n                        a.back()=1-a.back();g.set(n-1,a.back());\n\
    \                        assert(g.all()==brute(a,2,init,delta,accept,0,n));\n\
    \                        ++edits;++tested;\n                    }\n          \
    \      }\n            }\n        }\n    }\n    std::mt19937_64 rng(221914);\n\
    \    for (int rep=0;rep<2300;++rep) {\n        const int states=1+static_cast<int>(rng()%12),sigma=1+static_cast<int>(rng()%7),\n\
    \                  init=static_cast<int>(rng()%states);\n        const std::size_t\
    \ n=1+rng()%95;\n        std::vector<int> text(n),delta(states*sigma),accept;\n\
    \        for (auto& c:text) c=static_cast<int>(rng()%sigma);\n        for (auto&\
    \ q:delta) q=static_cast<int>(rng()%(states+1))-1;\n        for (int q=0;q<states;++q)\
    \ if (rng()%3) accept.push_back(q);\n        DynamicRegularSubstringIndex index(text,states,sigma,init,delta,accept,{1+rng()%40});\n\
    \        assert(index.size()==n);\n        for (int i=0;i<65;++i) {\n        \
    \    if (i%3==0) {\n                const auto pos=rng()%n;\n                const\
    \ int c=static_cast<int>(rng()%sigma);\n                index.set(pos,c);text[pos]=c;\n\
    \                assert(index.symbol(pos)==c);\n                ++edits;\n   \
    \         }\n            auto l=rng()%(n+1),r=rng()%(n+1);\n            if (l>r)\
    \ std::swap(l,r);\n            if (i%6==0) {l=0;r=n;}\n            const auto\
    \ got=index.query(l,r);\n            assert(got==brute(text,states,init,delta,accept,l,r));\n\
    \            if (l==0&&r==n) assert(got==index.all());\n            if (rep<180&&i%6==0)\
    \ {\n                const auto old=eez::daily::regular_substring_profile(\n \
    \                   std::span<const int>(text).subspan(l,r-l),states,init,\n \
    \                   [&](std::size_t q,int c)->std::optional<std::size_t> {\n \
    \                       const int target=delta[c*states+q];\n                \
    \        if (target<0) return std::nullopt;\n                        return static_cast<std::size_t>(target);\n\
    \                    },\n                    [&](std::size_t q){return std::find(accept.begin(),accept.end(),static_cast<int>(q))!=accept.end();},\n\
    \                    std::numeric_limits<std::uint64_t>::max());\n           \
    \     assert(old.total==got.count&&old.shortest==got.shortest&&old.longest==got.longest);\n\
    \                ++static_agree;\n            }\n            ++tested;\n     \
    \   }\n    }\n    std::cout<<tested<<\" exact DFA range results, \"<<edits<<\"\
    \ edits, \"\n             <<static_agree<<\" previous static profiles\\n\";\n\
    }\n"
  dependsOn:
  - fast/string/DynamicRegularSubstringIndex.hpp
  - daily/string/RegularSubstringProfile.hpp
  isVerificationFile: false
  path: tests/fast_dynamic_regular_substring_index.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:47:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_dynamic_regular_substring_index.cpp
layout: document
redirect_from:
- /library/tests/fast_dynamic_regular_substring_index.cpp
- /library/tests/fast_dynamic_regular_substring_index.cpp.html
title: tests/fast_dynamic_regular_substring_index.cpp
---
