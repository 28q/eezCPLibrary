// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactSubboardOccurrences.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactSubboardOccurrences.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::vector<Cell> exact_subboard_occurrences(const Bits &a, const Bits &pattern) {
  auto [h, w] = detail::shape(a);
  auto [ph, pw] = detail::shape(pattern);
  if (!ph || !pw) {
    throw std::invalid_argument("empty pattern");
  }
  if (ph > h || pw > w) {
    return {};
  }
  struct Node {
    std::array<int, 256> go{};
    int fail = 0, id = -1;
  };
  std::vector<Node> tree(1);
  std::vector<int> word;
  for (auto &row : pattern) {
    int t = 0;
    for (unsigned char x : row) {
      if (!tree[t].go[x]) {
        int j = tree.size();
        tree[t].go[x] = j;
        tree.emplace_back();
      }
      t = tree[t].go[x];
    }
    if (tree[t].id < 0) {
      tree[t].id = static_cast<int>(word.size());
    }
    word.push_back(tree[t].id);
  }
  std::queue<int> q;
  for (auto edge : tree[0].go) {
    if (edge) {
      q.push(edge);
    }
  }
  while (!q.empty()) {
    int t = q.front();
    q.pop();
    for (int x = 0; x < 256; ++x) {
      int &c = tree[t].go[x];
      if (c) {
        tree[c].fail = tree[tree[t].fail].go[x];
        q.push(c);
      } else {
        c = tree[tree[t].fail].go[x];
      }
    }
  }
  std::vector<int> pi(ph);
  for (int i = 1; i < ph; ++i) {
    int k = pi[i - 1];
    while (k && word[k] != word[i]) {
      k = pi[k - 1];
    }
    if (word[k] == word[i]) {
      ++k;
    }
    pi[i] = k;
  }
  std::vector<int> matched(w);
  std::vector<Cell> out;
  for (int r = 0; r < h; ++r) {
    int t = 0;
    for (int c = 0; c < w; ++c) {
      t = tree[t].go[static_cast<unsigned char>(a[r][c])];
      int v = tree[t].id;
      int &k = matched[c];
      while (k && word[k] != v) {
        k = pi[k - 1];
      }
      if (word[k] == v) {
        ++k;
      }
      if (k == ph) {
        out.push_back({r - ph + 1, c - pw + 1});
        k = pi[k - 1];
      }
    }
  }
  return out;
}
} // namespace eez::daily::board
