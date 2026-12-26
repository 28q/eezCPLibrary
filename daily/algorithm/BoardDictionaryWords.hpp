// https://28q.github.io/eezCPLibrary/daily/algorithm/BoardDictionaryWords.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoardDictionaryWords.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::vector<std::string> board_dictionary_words(const Bits &g,
                                                       const std::vector<std::string> &dict) {
  auto [h, w] = detail::shape(g);
  if (h > 12 || w > 12 ||
      dict.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - 1)) {
    throw std::invalid_argument("size");
  }
  auto valid = [](char c) { return c >= 'a' && c <= 'z'; };
  for (auto const &row : g) {
    for (char c : row) {
      if (!valid(c)) {
        throw std::invalid_argument("board letter");
      }
    }
  }
  struct Node {
    std::array<int, 26> next{};
    int word = -1;
  };
  std::vector<Node> trie(1);
  for (int i = 0; i < static_cast<int>(dict.size()); ++i) {
    const auto &s = dict[i];
    if (s.empty() || s.size() > 10) {
      throw std::invalid_argument("word length");
    }
    int t = 0;
    for (char c : s) {
      if (!valid(c)) {
        throw std::invalid_argument("word letter");
      }
      int k = c - 'a';
      if (!trie[t].next[k]) {
        if (trie.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max())) {
          throw std::length_error("trie");
        }
        trie[t].next[k] = static_cast<int>(trie.size());
        trie.emplace_back();
      }
      t = trie[t].next[k];
    }
    if (trie[t].word < 0) {
      trie[t].word = i;
    }
  }
  std::vector<bool> hit(dict.size()), used(h * w);
  auto dfs = [&](auto &&self, int r, int c, int t) -> void {
    int v = r * w + c, u = trie[t].next[g[r][c] - 'a'];
    if (!u || used[v]) {
      return;
    }
    if (trie[u].word >= 0) {
      hit[trie[u].word] = true;
    }
    used[v] = true;
    for (int d = 0; d < 4; ++d) {
      int y = r + detail::dr[d], x = c + detail::dc[d];
      if (y >= 0 && y < h && x >= 0 && x < w) {
        self(self, y, x, u);
      }
    }
    used[v] = false;
  };
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      dfs(dfs, r, c, 0);
    }
  }
  std::vector<std::string> ans;
  for (std::size_t i = 0; i < hit.size(); ++i) {
    if (hit[i]) {
      ans.push_back(dict[i]);
    }
  }
  return ans;
}
} // namespace eez::daily::board
