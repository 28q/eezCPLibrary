---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/StreamingSubsequenceDictionary.hpp
    title: "\u8F9E\u66F8\u30D1\u30BF\u30FC\u30F3\u306E\u30B9\u30C8\u30EA\u30FC\u30DF\
      \u30F3\u30B0\u90E8\u5206\u5217\u7167\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/StreamingSubsequenceDictionary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/StreamingSubsequenceDictionary.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass StreamingSubsequenceDictionary\
    \ {\n    using Z=std::size_t;\n    static constexpr Z none=std::numeric_limits<Z>::max();\n\
    \    struct Node { Z parent=none,first=none,terminal=none,boundary=none; };\n\
    \    struct Edge { unsigned char byte; Z to,sibling,wait=none; };\n    struct\
    \ Pattern { Z node,other; };\n    std::vector<Node> nodes_{Node{}};\n    std::vector<Edge>\
    \ edges_;\n    std::vector<Pattern> patterns_;\n    std::array<Z,256> waits_{};\n\
    \    Z processed_=0,matched_=0;\n\n    Z extend(Z node,unsigned char c) {\n  \
    \      for (auto e=nodes_[node].first;e!=none;e=edges_[e].sibling)\n         \
    \   if (edges_[e].byte==c) return edges_[e].to;\n        const Z child=nodes_.size(),e=edges_.size();\n\
    \        nodes_.push_back(Node{node});\n        edges_.push_back(Edge{c,child,nodes_[node].first});\n\
    \        nodes_[node].first=e;\n        return child;\n    }\n    void enqueue_children(Z\
    \ node) {\n        for (auto i=nodes_[node].first;i!=none;i=edges_[i].sibling)\
    \ {\n            auto& e=edges_[i];\n            e.wait=waits_[e.byte];\n    \
    \        waits_[e.byte]=i;\n        }\n    }\n\npublic:\n    explicit StreamingSubsequenceDictionary(std::span<const\
    \ std::string_view> words) {\n        patterns_.reserve(words.size());\n     \
    \   for (auto w:words) {\n            Z node=0;\n            for (unsigned char\
    \ c:w) node=extend(node,c);\n            patterns_.push_back({node,nodes_[node].terminal});\n\
    \            nodes_[node].terminal=patterns_.size()-1;\n        }\n        reset();\n\
    \    }\n    Z processed() const { return processed_; }\n    Z matched() const\
    \ { return matched_; }\n\n    void reset() {\n        for (auto& node:nodes_)\
    \ node.boundary=none;\n        waits_.fill(none);\n        nodes_[0].boundary=0;\n\
    \        enqueue_children(0);\n        processed_=matched_=0;\n        for (auto\
    \ k=nodes_[0].terminal;k!=none;k=patterns_[k].other) ++matched_;\n    }\n\n  \
    \  // List only patterns completed by the current byte (empty patterns start completed).\n\
    \    std::vector<Z> push(unsigned char c) {\n        if (processed_==none-1) throw\
    \ std::length_error(\"subsequence stream too long\");\n        ++processed_;\n\
    \        std::vector<Z> out;\n        auto e=waits_[c];\n        waits_[c]=none;\
    \ // Children enqueued below wait for future bytes.\n        for (;e!=none;) {\n\
    \            const auto edge=edges_[e];\n            nodes_[edge.to].boundary=processed_;\n\
    \            enqueue_children(edge.to);\n            for (auto k=nodes_[edge.to].terminal;k!=none;k=patterns_[k].other)\
    \ out.push_back(k);\n            e=edge.wait;\n        }\n        matched_+=out.size();\n\
    \        return out;\n    }\n    std::optional<Z> completion(Z pattern) const\
    \ {\n        const auto b=nodes_[patterns_.at(pattern).node].boundary;\n     \
    \   if (b==none) return std::nullopt;\n        return b;\n    }\n    std::optional<std::vector<Z>>\
    \ embedding(Z pattern) const {\n        if (!completion(pattern)) return std::nullopt;\n\
    \        std::vector<Z> out;\n        for (auto v=patterns_[pattern].node;v;v=nodes_[v].parent)\n\
    \            out.push_back(nodes_[v].boundary-1);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_streaming_subsequence_dictionary.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <string>\n#line 6 \"tests/daily_streaming_subsequence_dictionary.cpp\"\
    \nusing M=eez::daily::StreamingSubsequenceDictionary;\nusing Z=std::size_t;\n\
    std::optional<std::vector<Z>> oracle(std::string_view word,std::string_view prefix)\
    \ {\n    std::vector<Z> out;\n    Z i=0;\n    for (auto c:word) {\n        auto\
    \ p=prefix.find(c,i);\n        if (p==std::string_view::npos) return std::nullopt;\n\
    \        out.push_back(p);\n        i=p+1;\n    }\n    return out;\n}\nvoid check(const\
    \ std::vector<std::string_view>& w,std::string_view text) {\n    M index(w);\n\
    \    for (int iter=0;iter<2;++iter) {\n        index.reset();\n        std::vector<bool>\
    \ done(w.size());\n        for (Z i=0;i<w.size();++i) {\n            done[i]=w[i].empty();\n\
    \            assert(index.embedding(i)==oracle(w[i],\"\"));\n        }\n     \
    \   for (Z l=0;l<text.size();++l) {\n            auto got=index.push(static_cast<unsigned\
    \ char>(text[l]));\n            std::vector<Z> expected;\n            Z count=0;\n\
    \            for (Z i=0;i<w.size();++i) {\n                const auto e=oracle(w[i],text.substr(0,l+1));\n\
    \                if (e && !done[i]) expected.push_back(i);\n                done[i]=bool(e);\n\
    \                count+=done[i];\n                assert(index.embedding(i)==e);\n\
    \                if (e) assert(index.completion(i)==(e->empty()?0:e->back()+1));\n\
    \                else assert(!index.completion(i));\n            }\n         \
    \   std::sort(got.begin(),got.end());\n            assert(got==expected && count==index.matched()\
    \ && index.processed()==l+1);\n        }\n        assert(index.matched()==Z(std::count(done.begin(),done.end(),true)));\n\
    \    }\n}\nint main() {\n    const std::vector<std::string_view> a={\"a\",\"bb\"\
    ,\"acd\",\"ace\"},b={\"ahjpjau\",\"ja\",\"ahbwzgqnuk\",\"tnmlanowax\"};\n    check(a,\"\
    abcde\"); check(b,\"dsahjpjauf\");\n    auto count=[](auto w,std::string_view\
    \ s) {\n        M i(w);\n        for (unsigned char c:s) i.push(c);\n        return\
    \ i.matched();\n    };\n    assert(count(a,\"abcde\")==3 && count(b,\"dsahjpjauf\"\
    )==2);\n    std::mt19937 rng(135);\n    const unsigned char alphabet[]={0,19,97,129,255};\n\
    \    for (int i=0;i<3200;++i) {\n        std::vector<std::string> patterns(rng()%18);\n\
    \        for (auto& w:patterns) {\n            w.resize(rng()%12);\n         \
    \   for (auto& c:w) c=static_cast<char>(alphabet[rng()%5]);\n            if (&w!=patterns.data()\
    \ && rng()%5==0) w=patterns.front();\n        }\n        std::vector<std::string_view>\
    \ w(patterns.begin(),patterns.end());\n        std::string text(rng()%65,'\\0');\n\
    \        for (auto& c:text) c=static_cast<char>(alphabet[rng()%5]);\n        check(w,text);\n\
    \    }\n    const std::string long_word(160000,'x');\n    const std::string_view\
    \ words[]={long_word,long_word,long_word,\"\"};\n    M deep(words);\n    for (int\
    \ i=0;i<159999;++i) assert(deep.push('x').empty());\n    auto hits=deep.push('x');\n\
    \    assert(hits.size()==3 && deep.matched()==4);\n    const auto witness=deep.embedding(2);\n\
    \    assert(witness && witness->size()==160000 && witness->front()==0 && witness->back()==159999);\n\
    \    deep.reset();\n    assert(deep.matched()==1 && !deep.embedding(0));\n}\n"
  code: "#include \"../daily/string/StreamingSubsequenceDictionary.hpp\"\n#include\
    \ <cassert>\n#include <random>\n#include <string>\n#include <vector>\nusing M=eez::daily::StreamingSubsequenceDictionary;\n\
    using Z=std::size_t;\nstd::optional<std::vector<Z>> oracle(std::string_view word,std::string_view\
    \ prefix) {\n    std::vector<Z> out;\n    Z i=0;\n    for (auto c:word) {\n  \
    \      auto p=prefix.find(c,i);\n        if (p==std::string_view::npos) return\
    \ std::nullopt;\n        out.push_back(p);\n        i=p+1;\n    }\n    return\
    \ out;\n}\nvoid check(const std::vector<std::string_view>& w,std::string_view\
    \ text) {\n    M index(w);\n    for (int iter=0;iter<2;++iter) {\n        index.reset();\n\
    \        std::vector<bool> done(w.size());\n        for (Z i=0;i<w.size();++i)\
    \ {\n            done[i]=w[i].empty();\n            assert(index.embedding(i)==oracle(w[i],\"\
    \"));\n        }\n        for (Z l=0;l<text.size();++l) {\n            auto got=index.push(static_cast<unsigned\
    \ char>(text[l]));\n            std::vector<Z> expected;\n            Z count=0;\n\
    \            for (Z i=0;i<w.size();++i) {\n                const auto e=oracle(w[i],text.substr(0,l+1));\n\
    \                if (e && !done[i]) expected.push_back(i);\n                done[i]=bool(e);\n\
    \                count+=done[i];\n                assert(index.embedding(i)==e);\n\
    \                if (e) assert(index.completion(i)==(e->empty()?0:e->back()+1));\n\
    \                else assert(!index.completion(i));\n            }\n         \
    \   std::sort(got.begin(),got.end());\n            assert(got==expected && count==index.matched()\
    \ && index.processed()==l+1);\n        }\n        assert(index.matched()==Z(std::count(done.begin(),done.end(),true)));\n\
    \    }\n}\nint main() {\n    const std::vector<std::string_view> a={\"a\",\"bb\"\
    ,\"acd\",\"ace\"},b={\"ahjpjau\",\"ja\",\"ahbwzgqnuk\",\"tnmlanowax\"};\n    check(a,\"\
    abcde\"); check(b,\"dsahjpjauf\");\n    auto count=[](auto w,std::string_view\
    \ s) {\n        M i(w);\n        for (unsigned char c:s) i.push(c);\n        return\
    \ i.matched();\n    };\n    assert(count(a,\"abcde\")==3 && count(b,\"dsahjpjauf\"\
    )==2);\n    std::mt19937 rng(135);\n    const unsigned char alphabet[]={0,19,97,129,255};\n\
    \    for (int i=0;i<3200;++i) {\n        std::vector<std::string> patterns(rng()%18);\n\
    \        for (auto& w:patterns) {\n            w.resize(rng()%12);\n         \
    \   for (auto& c:w) c=static_cast<char>(alphabet[rng()%5]);\n            if (&w!=patterns.data()\
    \ && rng()%5==0) w=patterns.front();\n        }\n        std::vector<std::string_view>\
    \ w(patterns.begin(),patterns.end());\n        std::string text(rng()%65,'\\0');\n\
    \        for (auto& c:text) c=static_cast<char>(alphabet[rng()%5]);\n        check(w,text);\n\
    \    }\n    const std::string long_word(160000,'x');\n    const std::string_view\
    \ words[]={long_word,long_word,long_word,\"\"};\n    M deep(words);\n    for (int\
    \ i=0;i<159999;++i) assert(deep.push('x').empty());\n    auto hits=deep.push('x');\n\
    \    assert(hits.size()==3 && deep.matched()==4);\n    const auto witness=deep.embedding(2);\n\
    \    assert(witness && witness->size()==160000 && witness->front()==0 && witness->back()==159999);\n\
    \    deep.reset();\n    assert(deep.matched()==1 && !deep.embedding(0));\n}\n"
  dependsOn:
  - daily/string/StreamingSubsequenceDictionary.hpp
  isVerificationFile: false
  path: tests/daily_streaming_subsequence_dictionary.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_streaming_subsequence_dictionary.cpp
layout: document
redirect_from:
- /library/tests/daily_streaming_subsequence_dictionary.cpp
- /library/tests/daily_streaming_subsequence_dictionary.cpp.html
title: tests/daily_streaming_subsequence_dictionary.cpp
---
