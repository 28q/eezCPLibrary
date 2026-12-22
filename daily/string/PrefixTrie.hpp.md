---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_string_combinatorial.cpp
    title: tests/daily_string_combinatorial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/PrefixTrie.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixTrie.hpp
  bundledCode: "#line 2 \"daily/string/PrefixTrie.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixTrie.hpp.html\n\
    #include <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T = char, class Less = std::less<T>>\nclass PrefixTrie {\n    using Size = std::size_t;\n\
    \    struct Node {\n        std::map<T, Size, Less> child;\n        Size total\
    \ = 0, ends = 0;\n        explicit Node(const Less& less) : child(less) {}\n \
    \   };\n    Less less_;\n    std::vector<Node> nodes_;\n    std::vector<Size>\
    \ free_;\n\n    Size allocate() {\n        if (free_.empty()) {\n            nodes_.emplace_back(less_);\n\
    \            return nodes_.size() - 1;\n        }\n        // Pruned nodes have\
    \ no children and both counters are zero.\n        const auto v = free_.back();\n\
    \        free_.pop_back();\n        return v;\n    }\n\n    template<class Seq>\n\
    \    std::optional<Size> find(const Seq& word) const {\n        Size v = 0;\n\
    \        for (const auto& x : word) {\n            const auto it = nodes_[v].child.find(x);\n\
    \            if (it == nodes_[v].child.end()) return std::nullopt;\n         \
    \   v = it->second;\n        }\n        return v;\n    }\n\npublic:\n    explicit\
    \ PrefixTrie(Less less = {}) : less_(std::move(less)) { nodes_.emplace_back(less_);\
    \ }\n    Size size() const { return nodes_[0].total; }\n\n    template<class Seq>\n\
    \    void insert(const Seq& word) {\n        Size v = 0;\n        ++nodes_[v].total;\n\
    \        for (const auto& x : word) {\n            auto it = nodes_[v].child.find(x);\n\
    \            if (it == nodes_[v].child.end()) {\n                const auto u\
    \ = allocate();\n                nodes_[v].child.emplace(x, u);\n            \
    \    v = u;\n            } else v = it->second;\n            ++nodes_[v].total;\n\
    \        }\n        ++nodes_[v].ends;\n    }\n\n    template<class Seq>\n    bool\
    \ erase(const Seq& word) {\n        std::vector<Size> path{0};\n        for (const\
    \ auto& x : word) {\n            const auto& child = nodes_[path.back()].child;\n\
    \            const auto it = child.find(x);\n            if (it == child.end())\
    \ return false;\n            path.push_back(it->second);\n        }\n        auto&\
    \ ends = nodes_[path.back()].ends;\n        if (!ends) return false;\n       \
    \ --ends;\n        for (auto v : path) --nodes_[v].total;\n        for (Size i\
    \ = path.size() - 1; i && !nodes_[path[i]].total; --i) {\n            nodes_[path[i\
    \ - 1]].child.erase(word[i - 1]);\n            free_.push_back(path[i]);\n   \
    \     }\n        return true;\n    }\n\n    template<class Seq>\n    Size count(const\
    \ Seq& word) const {\n        const auto v = find(word);\n        return v ? nodes_[*v].ends\
    \ : 0;\n    }\n\n    template<class Seq>\n    Size count_prefix(const Seq& prefix)\
    \ const {\n        const auto v = find(prefix);\n        return v ? nodes_[*v].total\
    \ : 0;\n    }\n\n    template<class Seq>\n    std::optional<Size> longest_prefix_length(const\
    \ Seq& text) const {\n        std::optional<Size> ans;\n        if (nodes_[0].ends)\
    \ ans = 0;\n        Size v = 0, len = 0;\n        for (const auto& x : text) {\n\
    \            const auto it = nodes_[v].child.find(x);\n            if (it == nodes_[v].child.end())\
    \ break;\n            v = it->second;\n            ++len;\n            if (nodes_[v].ends)\
    \ ans = len;\n        }\n        return ans;\n    }\n\n    template<class Seq>\n\
    \    Size order_of_key(const Seq& word) const {\n        Size v = 0, ans = 0;\n\
    \        for (const auto& x : word) {\n            ans += nodes_[v].ends;\n  \
    \          const auto& child = nodes_[v].child;\n            const auto stop =\
    \ child.lower_bound(x);\n            for (auto it = child.begin(); it != stop;\
    \ ++it) ans += nodes_[it->second].total;\n            if (stop == child.end()\
    \ || less_(x, stop->first)) return ans;\n            v = stop->second;\n     \
    \   }\n        return ans;\n    }\n\n    std::optional<std::vector<T>> kth(Size\
    \ k) const {\n        if (k >= size()) return std::nullopt;\n        std::vector<T>\
    \ out;\n        Size v = 0;\n        while (k >= nodes_[v].ends) {\n         \
    \   k -= nodes_[v].ends;\n            for (const auto& [x, u] : nodes_[v].child)\
    \ {\n                if (k < nodes_[u].total) {\n                    out.push_back(x);\n\
    \                    v = u;\n                    break;\n                }\n \
    \               k -= nodes_[u].total;\n            }\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PrefixTrie.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/PrefixTrie.hpp.html\n#include\
    \ <cstddef>\n#include <functional>\n#include <map>\n#include <optional>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T =\
    \ char, class Less = std::less<T>>\nclass PrefixTrie {\n    using Size = std::size_t;\n\
    \    struct Node {\n        std::map<T, Size, Less> child;\n        Size total\
    \ = 0, ends = 0;\n        explicit Node(const Less& less) : child(less) {}\n \
    \   };\n    Less less_;\n    std::vector<Node> nodes_;\n    std::vector<Size>\
    \ free_;\n\n    Size allocate() {\n        if (free_.empty()) {\n            nodes_.emplace_back(less_);\n\
    \            return nodes_.size() - 1;\n        }\n        // Pruned nodes have\
    \ no children and both counters are zero.\n        const auto v = free_.back();\n\
    \        free_.pop_back();\n        return v;\n    }\n\n    template<class Seq>\n\
    \    std::optional<Size> find(const Seq& word) const {\n        Size v = 0;\n\
    \        for (const auto& x : word) {\n            const auto it = nodes_[v].child.find(x);\n\
    \            if (it == nodes_[v].child.end()) return std::nullopt;\n         \
    \   v = it->second;\n        }\n        return v;\n    }\n\npublic:\n    explicit\
    \ PrefixTrie(Less less = {}) : less_(std::move(less)) { nodes_.emplace_back(less_);\
    \ }\n    Size size() const { return nodes_[0].total; }\n\n    template<class Seq>\n\
    \    void insert(const Seq& word) {\n        Size v = 0;\n        ++nodes_[v].total;\n\
    \        for (const auto& x : word) {\n            auto it = nodes_[v].child.find(x);\n\
    \            if (it == nodes_[v].child.end()) {\n                const auto u\
    \ = allocate();\n                nodes_[v].child.emplace(x, u);\n            \
    \    v = u;\n            } else v = it->second;\n            ++nodes_[v].total;\n\
    \        }\n        ++nodes_[v].ends;\n    }\n\n    template<class Seq>\n    bool\
    \ erase(const Seq& word) {\n        std::vector<Size> path{0};\n        for (const\
    \ auto& x : word) {\n            const auto& child = nodes_[path.back()].child;\n\
    \            const auto it = child.find(x);\n            if (it == child.end())\
    \ return false;\n            path.push_back(it->second);\n        }\n        auto&\
    \ ends = nodes_[path.back()].ends;\n        if (!ends) return false;\n       \
    \ --ends;\n        for (auto v : path) --nodes_[v].total;\n        for (Size i\
    \ = path.size() - 1; i && !nodes_[path[i]].total; --i) {\n            nodes_[path[i\
    \ - 1]].child.erase(word[i - 1]);\n            free_.push_back(path[i]);\n   \
    \     }\n        return true;\n    }\n\n    template<class Seq>\n    Size count(const\
    \ Seq& word) const {\n        const auto v = find(word);\n        return v ? nodes_[*v].ends\
    \ : 0;\n    }\n\n    template<class Seq>\n    Size count_prefix(const Seq& prefix)\
    \ const {\n        const auto v = find(prefix);\n        return v ? nodes_[*v].total\
    \ : 0;\n    }\n\n    template<class Seq>\n    std::optional<Size> longest_prefix_length(const\
    \ Seq& text) const {\n        std::optional<Size> ans;\n        if (nodes_[0].ends)\
    \ ans = 0;\n        Size v = 0, len = 0;\n        for (const auto& x : text) {\n\
    \            const auto it = nodes_[v].child.find(x);\n            if (it == nodes_[v].child.end())\
    \ break;\n            v = it->second;\n            ++len;\n            if (nodes_[v].ends)\
    \ ans = len;\n        }\n        return ans;\n    }\n\n    template<class Seq>\n\
    \    Size order_of_key(const Seq& word) const {\n        Size v = 0, ans = 0;\n\
    \        for (const auto& x : word) {\n            ans += nodes_[v].ends;\n  \
    \          const auto& child = nodes_[v].child;\n            const auto stop =\
    \ child.lower_bound(x);\n            for (auto it = child.begin(); it != stop;\
    \ ++it) ans += nodes_[it->second].total;\n            if (stop == child.end()\
    \ || less_(x, stop->first)) return ans;\n            v = stop->second;\n     \
    \   }\n        return ans;\n    }\n\n    std::optional<std::vector<T>> kth(Size\
    \ k) const {\n        if (k >= size()) return std::nullopt;\n        std::vector<T>\
    \ out;\n        Size v = 0;\n        while (k >= nodes_[v].ends) {\n         \
    \   k -= nodes_[v].ends;\n            for (const auto& [x, u] : nodes_[v].child)\
    \ {\n                if (k < nodes_[u].total) {\n                    out.push_back(x);\n\
    \                    v = u;\n                    break;\n                }\n \
    \               k -= nodes_[u].total;\n            }\n        }\n        return\
    \ out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/PrefixTrie.hpp
  requiredBy:
  - tests/daily_string_combinatorial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/PrefixTrie.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u30C8\u30E9\u30A4\uFF08\u591A\u91CD\u96C6\u5408\u30FB\u9806\
  \u4F4D\uFF09"
---

## 問題

列の多重集合と列を1個ずつ追加・削除する操作に対して、完全一致・接頭辞一致の個数および辞書順の順位と列を求める。

## API

名前空間は `eez::daily`。`PrefixTrie<T, Less>` の既定の要素型は `char`。

- `insert(word)` / `erase(word)`：1 個追加・削除する。`insert` の戻り値はなし。`erase` は削除できたときに `true`、該当なしなら `false`。同じ列も別々に数える。
- `size()` / `count(word)` / `count_prefix(prefix)`：総数、完全一致の個数、接頭辞が一致する個数。
- `longest_prefix_length(text)`：登録列のうち text の接頭辞であるものの最長長。該当なしは `std::nullopt`。空列が登録済みで他に一致しなければ、値0を返す。
- `order_of_key(word)`：word より辞書順で小さい登録列の個数。`kth(k)`：0 始まりで k 番目の列を `vector<T>` で返す。範囲外は `std::nullopt`。比較関数で同値の別表記は区別せず、`kth` は保持された辺ラベルを返す。
- 空列も登録できる。空接頭辞での `count_prefix` は総数。要素の同値は `Less` で両方向とも偽のとき。入力には `std::string_view` や `std::vector` を使える。削除対象は添字アクセスも必要。総数は `size_t` に収まること。

~~~cpp
#include "daily/string/PrefixTrie.hpp"
#include <cassert>
#include <string_view>
int main() {
    using namespace std::literals;
    eez::daily::PrefixTrie trie;
    trie.insert("ab"sv);
    trie.insert("a"sv);
    trie.insert("ab"sv);
    assert(trie.count_prefix("a"sv) == 3 && trie.count("ab"sv) == 2);
    assert(trie.order_of_key("ab"sv) == 1 && trie.kth(0)->size() == 1);
    assert(trie.longest_prefix_length("abc"sv) == 2 && trie.erase("ab"sv));
}
~~~

## 計算量

列長を $L$、操作前後における一ノードの最大分岐数を $\sigma$ とする。
非空列の追加・削除・個数・最長一致は、$\sigma\ge2$ で $O(L\log\sigma)$、$\sigma\le1$ で $O(L)$（追加・削除は償却）。空列の操作は定数時間。根しかないトライへの**照会・削除**は定数時間だが、非空列の追加は列全体を読む。`erase` の経路記録は作業領域 $O(L)$。
順位・選択は訪れたノードの分岐も走査し、訪問長 $L>0$・分岐数 $\sigma>0$ なら最悪 $O(L\sigma)$。順位の $L$ は照会列長、選択の $L$ は結果の列長。
空間は同時に保持したトライの最大ノード数に比例する。削除したノードは再利用する。
