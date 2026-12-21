---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/string/AhoCorasick.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u7167\u5408\uFF08Aho\u2013\
      Corasick\uFF09"
  - icon: ':warning:'
    path: daily/string/MinimumPatternWindow.hpp
    title: "\u8907\u6570\u30D1\u30BF\u30FC\u30F3\u306E\u51FA\u73FE\u500B\u6570\u3092\
      \u6E80\u305F\u3059\u6700\u77ED\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/MinimumPatternWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/MinimumPatternWindow.hpp.html\n\
    #line 2 \"daily/string/AhoCorasick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AhoCorasick.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct LowercaseAlphabet {\n    int operator()(char c) const { return c\
    \ >= 'a' && c <= 'z' ? c - 'a' : -1; }\n};\n\ntemplate<std::size_t Sigma = 26,\
    \ class Alphabet = LowercaseAlphabet>\nclass AhoCorasick {\n    static_assert(Sigma\
    \ > 0);\n    using Size = std::size_t;\n    static constexpr auto none = std::numeric_limits<Size>::max();\n\
    \    struct Node {\n        std::array<int, Sigma> next{};\n        int parent\
    \ = 0, failure = 0, output = -1;\n        Size ids = none;\n    };\n    Alphabet\
    \ alphabet_;\n    std::vector<Node> nodes_{1};\n    std::vector<int> terminals_,\
    \ bfs_{0};\n    std::vector<Size> lengths_, next_id_;\n\n    void check(int v)\
    \ const {\n        if (v < 0 || v >= states()) throw std::out_of_range(\"automaton\
    \ state\");\n    }\n    Size letter(char c) const {\n        auto x = static_cast<Size>(alphabet_(c));\n\
    \        if (x >= Sigma) throw std::invalid_argument(\"character outside alphabet\"\
    );\n        return x;\n    }\n\npublic:\n    template<class Dict>\n    explicit\
    \ AhoCorasick(const Dict& patterns, Alphabet alphabet = {}) : alphabet_(std::move(alphabet))\
    \ {\n        for (const std::string_view p : patterns) {\n            int v =\
    \ 0;\n            for (char c : p) {\n                const auto x = letter(c);\n\
    \                if (!nodes_[v].next[x]) {\n                    if (nodes_.size()\
    \ >= Size(std::numeric_limits<int>::max()))\n                        throw std::length_error(\"\
    too many automaton states\");\n                    nodes_[v].next[x] = states();\n\
    \                    nodes_.emplace_back();\n                    nodes_.back().parent\
    \ = v;\n                }\n                v = nodes_[v].next[x];\n          \
    \  }\n            next_id_.push_back(nodes_[v].ids);\n            nodes_[v].ids\
    \ = terminals_.size();\n            terminals_.push_back(v);\n            lengths_.push_back(p.size());\n\
    \        }\n        for (int u : nodes_[0].next) if (u) bfs_.push_back(u);\n \
    \       for (Size i = 1; i < bfs_.size(); ++i) {\n            const auto v = bfs_[i],\
    \ f = nodes_[v].failure;\n            nodes_[v].output = nodes_[f].ids == none\
    \ ? nodes_[f].output : f;\n            for (Size x = 0; x < Sigma; ++x) {\n  \
    \              const int u = nodes_[v].next[x], w = nodes_[f].next[x];\n     \
    \           if (!u) nodes_[v].next[x] = w;\n                else {\n         \
    \           nodes_[u].failure = w;\n                    bfs_.push_back(u);\n \
    \               }\n            }\n        }\n    }\n\n    int states() const {\
    \ return static_cast<int>(nodes_.size()); }\n    int advance(int v, char c) const\
    \ { check(v); return nodes_[v].next[letter(c)]; }\n    int parent(int v) const\
    \ { check(v); return nodes_[v].parent; }\n    int failure(int v) const { check(v);\
    \ return nodes_[v].failure; }\n    int terminal_state(Size id) const { return\
    \ terminals_.at(id); }\n    const std::vector<int>& bfs_order() const { return\
    \ bfs_; }\n\n    template<class Visit>\n    void for_each_output(int v, Visit&&\
    \ visit) const {\n        check(v);\n        for (; v >= 0; v = nodes_[v].output)\n\
    \            for (auto id = nodes_[v].ids; id != none; id = next_id_[id]) visit(id);\n\
    \    }\n\n    template<class Visit>\n    void for_each_match(std::string_view\
    \ text, Visit&& visit) const {\n        int v = 0;\n        Size r = 0;\n    \
    \    auto output = [&](Size id) { visit(id, r - lengths_[id], r); };\n       \
    \ for_each_output(v, output);\n        for (char c : text) {\n            ++r;\n\
    \            v = advance(v, c);\n            for_each_output(v, output);\n   \
    \     }\n    }\n\n    std::vector<Size> occurrence_counts(std::string_view text)\
    \ const {\n        std::vector<Size> sum(nodes_.size());\n        int v = 0;\n\
    \        ++sum[0];\n        for (char c : text) {\n            v = advance(v,\
    \ c);\n            ++sum[v];\n        }\n        for (Size i = bfs_.size(); i\
    \ > 1; --i) {\n            const auto u = bfs_[i - 1];\n            sum[nodes_[u].failure]\
    \ += sum[u];\n        }\n        std::vector<Size> out;\n        out.reserve(terminals_.size());\n\
    \        for (int u : terminals_) out.push_back(sum[u]);\n        return out;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/string/MinimumPatternWindow.hpp\"\
    \n#include <map>\n#include <optional>\n#include <set>\n#include <span>\n#line\
    \ 14 \"daily/string/MinimumPatternWindow.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ PatternWindowRequirement { std::string_view pattern; std::size_t count; };\n\
    \ntemplate<std::size_t Sigma=26,class Alphabet=LowercaseAlphabet>\nclass MinimumPatternWindow\
    \ {\npublic:\n    using Window=std::pair<std::size_t,std::size_t>;\n\n    explicit\
    \ MinimumPatternWindow(std::span<const PatternWindowRequirement> requirements,\n\
    \                                  Alphabet alphabet={})\n        : MinimumPatternWindow(prepare(requirements),std::move(alphabet))\
    \ {}\n\n    std::size_t pattern_count() const { return quota_.size(); }\n\n  \
    \  std::optional<Window> shortest_window(std::string_view text) const {\n    \
    \    if (quota_.empty()) return Window{0,0};\n        std::optional<Window> out;\n\
    \        std::set<std::pair<Id,Id>> front;\n        scan(text,[&](Id id,std::optional<Id>\
    \ old,Id l,Id r) {\n            if (old) front.erase({*old,id});\n           \
    \ front.emplace(l,id);\n            if (front.size()==quota_.size()) improve(out,{front.begin()->first,r});\n\
    \        });\n        return out;\n    }\n\n    // One result per distinct positive-quota\
    \ pattern, in first-appearance order.\n    std::vector<std::optional<Window>>\
    \ shortest_for_each(std::string_view text) const {\n        std::vector<std::optional<Window>>\
    \ out(quota_.size());\n        scan(text,[&](Id id,std::optional<Id>,Id l,Id r)\
    \ { improve(out[id],{l,r}); });\n        return out;\n    }\n\nprivate:\n    using\
    \ Id=std::size_t;\n    struct Prepared {\n        std::vector<std::string_view>\
    \ words;\n        std::vector<Id> quota;\n    };\n    struct Bucket {\n      \
    \  std::vector<Id> recent;\n        Id head=0;\n    };\n\n    AhoCorasick<Sigma,Alphabet>\
    \ aho_;\n    std::vector<Id> quota_;\n\n    MinimumPatternWindow(Prepared ready,Alphabet\
    \ alphabet)\n        : aho_(ready.words,std::move(alphabet)),quota_(std::move(ready.quota))\
    \ {}\n\n    static Prepared prepare(std::span<const PatternWindowRequirement>\
    \ req) {\n        Prepared ready;\n        std::map<std::string_view,Id> ids;\n\
    \        for (const auto& [word,count]:req) {\n            if (!count) continue;\n\
    \            if (word.empty()) throw std::invalid_argument(\"minimum pattern window\
    \ has an empty pattern\");\n            const auto [it,fresh]=ids.try_emplace(word,ready.words.size());\n\
    \            if (fresh) {\n                ready.words.push_back(word);\n    \
    \            ready.quota.push_back(count);\n            } else {\n           \
    \     auto& q=ready.quota[it->second];\n                if (q>std::numeric_limits<Id>::max()-count)\n\
    \                    throw std::length_error(\"minimum pattern window quota overflow\"\
    );\n                q+=count;\n            }\n        }\n        return ready;\n\
    \    }\n\n    template<class Visit>\n    void scan(std::string_view text,Visit\
    \ visit) const {\n        if (quota_.empty()) return;\n        std::vector<Bucket>\
    \ buckets(quota_.size());\n        aho_.for_each_match(text,[&](Id id,Id left,Id\
    \ right) {\n            auto& b=buckets[id];\n            const auto need=quota_[id];\n\
    \            std::optional<Id> old;\n            if (b.recent.size()<need) {\n\
    \                b.recent.push_back(left);\n                if (b.recent.size()<need)\
    \ return;\n            } else {\n                old=b.recent[b.head];\n     \
    \           b.recent[b.head++]=left;\n                if (b.head==need) b.head=0;\n\
    \            }\n            visit(id,old,b.recent[b.head],right);\n        });\n\
    \    }\n\n    static void improve(std::optional<Window>& out,Window x) {\n   \
    \     const auto len=x.second-x.first;\n        if (!out || std::pair{len,x.first}<std::pair{out->second-out->first,out->first})\
    \ out=x;\n    }\n};\n\nstruct MinimumPatternWindowByteAlphabet {\n    int operator()(char\
    \ c) const { return static_cast<unsigned char>(c); }\n};\nusing ByteMinimumPatternWindow=MinimumPatternWindow<256,MinimumPatternWindowByteAlphabet>;\n\
    \n} // namespace eez::daily\n#line 2 \"tests/daily_minimum_pattern_window.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n\nusing namespace\
    \ eez::daily;\nusing Id=std::size_t;\nusing Req=std::vector<PatternWindowRequirement>;\n\
    using Window=std::pair<Id,Id>;\n\nstatic Req merged(const Req& q) {\n    Req out;\n\
    \    for (const auto r:q) if (r.count) {\n        bool visible=false;\n      \
    \  for (auto& s:out) if (s.pattern==r.pattern) {s.count+=r.count;visible=true;break;}\n\
    \        if (!visible) out.push_back(r);\n    }\n    return out;\n}\nstatic std::optional<Window>\
    \ brute(std::string_view s,const Req& req) {\n    for (Id len=0;len<=s.size();++len)\n\
    \        for (Id l=0;l+len<=s.size();++l) {\n            bool ok=true;\n     \
    \       for (const auto& [p,k]:req) {\n                Id count=0;\n         \
    \       for (Id i=l;i+p.size()<=l+len;++i) count+=s.substr(i,p.size())==p;\n \
    \               if (count<k) {ok=false;break;}\n            }\n            if\
    \ (ok) return Window{l,l+len};\n        }\n    return std::nullopt;\n}\n\ntemplate<class\
    \ Index>\nstatic void verify(std::string_view s,const Req& q) {\n    const Index\
    \ index(q);\n    const auto group=merged(q);\n    assert(index.pattern_count()==group.size());\n\
    \    assert(index.shortest_window(s)==brute(s,group));\n    const auto each=index.shortest_for_each(s);\n\
    \    assert(each.size()==group.size());\n    for (Id i=0;i<each.size();++i) assert(each[i]==brute(s,Req{group[i]}));\n\
    }\n\nstatic void sample(std::string_view s,const Req& q,const std::vector<int>&\
    \ want) {\n    const MinimumPatternWindow<> index(q);\n    const auto r=index.shortest_for_each(s);\n\
    \    assert(r.size()==want.size());\n    for (Id i=0;i<r.size();++i)\n       \
    \ assert((r[i] ? int(r[i]->second-r[i]->first) : -1)==want[i]);\n}\n\nint main()\
    \ {\n    sample(\"aaaaa\",{{\"a\",3},{\"aa\",3},{\"aaa\",2},{\"aaaa\",3},{\"aaaaa\"\
    ,1}},{3,4,4,-1,5});\n    sample(\"abbb\",{{\"b\",4},{\"ab\",1},{\"bb\",3},{\"\
    abb\",1},{\"bbb\",2},{\"a\",1},{\"abbb\",2}},\n           {-1,2,-1,3,-1,1,-1});\n\
    \    verify<MinimumPatternWindow<>>(\"\",{});\n    verify<MinimumPatternWindow<>>(\"\
    \",{{\"a\",1}});\n    verify<MinimumPatternWindow<>>(\"ababa\",{{\"aba\",1},{\"\
    ba\",2},{\"aba\",1}});\n    verify<MinimumPatternWindow<>>(\"xabaaxaba\",{{\"\"\
    ,0},{\"ab\",1},{\"\",0},{\"aa\",1}});\n    verify<ByteMinimumPatternWindow>(std::string(\"\
    \\xff\\0\\xff\\0\\0\",5),\n        {{std::string_view(\"\\xff\\0\",2),2},{std::string_view(\"\
    \\0\",1),3}});\n\n    std::mt19937 rng(65963);\n    for (int t=0;t<10300;++t)\
    \ {\n        const auto word=[&](Id len) {\n            std::string s(len,'a');\n\
    \            for (auto& c:s) c=t%2 ? char('a'+rng()%3) : static_cast<char>(rng()%256);\n\
    \            return s;\n        };\n        const auto text=word(rng()%23);\n\
    \        std::vector<std::string> patterns(rng()%11);\n        for (Id i=0;i<patterns.size();++i)\
    \ {\n            if (i && t%5==0) patterns[i]=patterns[rng()%i];\n           \
    \ else if (!text.empty() && t%4==0) {\n                const Id l=rng()%text.size();\n\
    \                patterns[i]=text.substr(l,1+rng()%5);\n            } else patterns[i]=word(1+rng()%5);\n\
    \        }\n        Req q;\n        for (const auto& p:patterns) q.push_back({p,rng()%5});\n\
    \        if (t%2) verify<MinimumPatternWindow<>>(text,q);\n        else verify<ByteMinimumPatternWindow>(text,q);\n\
    \    }\n    const MinimumPatternWindow<> impossible(Req{{\"a\",std::numeric_limits<Id>::max()}});\n\
    \    assert(!impossible.shortest_window(\"aaaaa\"));\n    bool caught=false;\n\
    \    try { (void)MinimumPatternWindow<>(Req{{\"\",1}}); } catch(const std::invalid_argument&)\
    \ { caught=true; }\n    assert(caught);\n    caught=false;\n    try { (void)MinimumPatternWindow<>(Req{{\"\
    a\",std::numeric_limits<Id>::max()},{\"a\",1}}); }\n    catch(const std::length_error&)\
    \ { caught=true; }\n    assert(caught);\n\n    std::vector<std::string> patterns;\n\
    \    for (Id i=1;i<=16;++i) patterns.emplace_back(i,'a');\n    Req q;\n    for\
    \ (const auto& p:patterns) q.push_back({p,300});\n    const MinimumPatternWindow<>\
    \ index(q);\n    const std::string large(30000,'a');\n    assert(index.shortest_window(large)==Window(0,315));\n\
    \    const auto each=index.shortest_for_each(large);\n    for (Id i=0;i<each.size();++i)\
    \ assert(each[i]==Window(0,300+i));\n}\n"
  code: "#include \"../daily/string/MinimumPatternWindow.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <string>\n\nusing namespace eez::daily;\nusing Id=std::size_t;\n\
    using Req=std::vector<PatternWindowRequirement>;\nusing Window=std::pair<Id,Id>;\n\
    \nstatic Req merged(const Req& q) {\n    Req out;\n    for (const auto r:q) if\
    \ (r.count) {\n        bool visible=false;\n        for (auto& s:out) if (s.pattern==r.pattern)\
    \ {s.count+=r.count;visible=true;break;}\n        if (!visible) out.push_back(r);\n\
    \    }\n    return out;\n}\nstatic std::optional<Window> brute(std::string_view\
    \ s,const Req& req) {\n    for (Id len=0;len<=s.size();++len)\n        for (Id\
    \ l=0;l+len<=s.size();++l) {\n            bool ok=true;\n            for (const\
    \ auto& [p,k]:req) {\n                Id count=0;\n                for (Id i=l;i+p.size()<=l+len;++i)\
    \ count+=s.substr(i,p.size())==p;\n                if (count<k) {ok=false;break;}\n\
    \            }\n            if (ok) return Window{l,l+len};\n        }\n    return\
    \ std::nullopt;\n}\n\ntemplate<class Index>\nstatic void verify(std::string_view\
    \ s,const Req& q) {\n    const Index index(q);\n    const auto group=merged(q);\n\
    \    assert(index.pattern_count()==group.size());\n    assert(index.shortest_window(s)==brute(s,group));\n\
    \    const auto each=index.shortest_for_each(s);\n    assert(each.size()==group.size());\n\
    \    for (Id i=0;i<each.size();++i) assert(each[i]==brute(s,Req{group[i]}));\n\
    }\n\nstatic void sample(std::string_view s,const Req& q,const std::vector<int>&\
    \ want) {\n    const MinimumPatternWindow<> index(q);\n    const auto r=index.shortest_for_each(s);\n\
    \    assert(r.size()==want.size());\n    for (Id i=0;i<r.size();++i)\n       \
    \ assert((r[i] ? int(r[i]->second-r[i]->first) : -1)==want[i]);\n}\n\nint main()\
    \ {\n    sample(\"aaaaa\",{{\"a\",3},{\"aa\",3},{\"aaa\",2},{\"aaaa\",3},{\"aaaaa\"\
    ,1}},{3,4,4,-1,5});\n    sample(\"abbb\",{{\"b\",4},{\"ab\",1},{\"bb\",3},{\"\
    abb\",1},{\"bbb\",2},{\"a\",1},{\"abbb\",2}},\n           {-1,2,-1,3,-1,1,-1});\n\
    \    verify<MinimumPatternWindow<>>(\"\",{});\n    verify<MinimumPatternWindow<>>(\"\
    \",{{\"a\",1}});\n    verify<MinimumPatternWindow<>>(\"ababa\",{{\"aba\",1},{\"\
    ba\",2},{\"aba\",1}});\n    verify<MinimumPatternWindow<>>(\"xabaaxaba\",{{\"\"\
    ,0},{\"ab\",1},{\"\",0},{\"aa\",1}});\n    verify<ByteMinimumPatternWindow>(std::string(\"\
    \\xff\\0\\xff\\0\\0\",5),\n        {{std::string_view(\"\\xff\\0\",2),2},{std::string_view(\"\
    \\0\",1),3}});\n\n    std::mt19937 rng(65963);\n    for (int t=0;t<10300;++t)\
    \ {\n        const auto word=[&](Id len) {\n            std::string s(len,'a');\n\
    \            for (auto& c:s) c=t%2 ? char('a'+rng()%3) : static_cast<char>(rng()%256);\n\
    \            return s;\n        };\n        const auto text=word(rng()%23);\n\
    \        std::vector<std::string> patterns(rng()%11);\n        for (Id i=0;i<patterns.size();++i)\
    \ {\n            if (i && t%5==0) patterns[i]=patterns[rng()%i];\n           \
    \ else if (!text.empty() && t%4==0) {\n                const Id l=rng()%text.size();\n\
    \                patterns[i]=text.substr(l,1+rng()%5);\n            } else patterns[i]=word(1+rng()%5);\n\
    \        }\n        Req q;\n        for (const auto& p:patterns) q.push_back({p,rng()%5});\n\
    \        if (t%2) verify<MinimumPatternWindow<>>(text,q);\n        else verify<ByteMinimumPatternWindow>(text,q);\n\
    \    }\n    const MinimumPatternWindow<> impossible(Req{{\"a\",std::numeric_limits<Id>::max()}});\n\
    \    assert(!impossible.shortest_window(\"aaaaa\"));\n    bool caught=false;\n\
    \    try { (void)MinimumPatternWindow<>(Req{{\"\",1}}); } catch(const std::invalid_argument&)\
    \ { caught=true; }\n    assert(caught);\n    caught=false;\n    try { (void)MinimumPatternWindow<>(Req{{\"\
    a\",std::numeric_limits<Id>::max()},{\"a\",1}}); }\n    catch(const std::length_error&)\
    \ { caught=true; }\n    assert(caught);\n\n    std::vector<std::string> patterns;\n\
    \    for (Id i=1;i<=16;++i) patterns.emplace_back(i,'a');\n    Req q;\n    for\
    \ (const auto& p:patterns) q.push_back({p,300});\n    const MinimumPatternWindow<>\
    \ index(q);\n    const std::string large(30000,'a');\n    assert(index.shortest_window(large)==Window(0,315));\n\
    \    const auto each=index.shortest_for_each(large);\n    for (Id i=0;i<each.size();++i)\
    \ assert(each[i]==Window(0,300+i));\n}\n"
  dependsOn:
  - daily/string/MinimumPatternWindow.hpp
  - daily/string/AhoCorasick.hpp
  isVerificationFile: false
  path: tests/daily_minimum_pattern_window.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_minimum_pattern_window.cpp
layout: document
redirect_from:
- /library/tests/daily_minimum_pattern_window.cpp
- /library/tests/daily_minimum_pattern_window.cpp.html
title: tests/daily_minimum_pattern_window.cpp
---
