// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LabeledGapErasureList.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LabeledGapErasureList.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class LabeledGapErasureList {
  struct Node {
    int label, l = -1, r = -1;
    bool live = true;
  };
  std::vector<Node> nodes;
  std::map<int, int> index;
  int locate(int label) const {
    auto it = index.find(label);
    if (it == index.end() || !nodes[it->second].live) {
      throw std::invalid_argument("missing live label");
    }
    return it->second;
  }

public:
  explicit LabeledGapErasureList(int first = 0) : nodes{{first}}, index{{first, 0}} {}
  void insert_after(int at, int label) {
    int p = locate(at);
    if (index.contains(label)) {
      throw std::invalid_argument("label has been used");
    }
    if (nodes.size() >= std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("too many nodes");
    }
    int id = int(nodes.size()), q = nodes[p].r;
    nodes.push_back({label, p, q, true});
    index[label] = id;
    nodes[p].r = id;
    if (q >= 0) {
      nodes[q].l = id;
    }
  }
  struct Removed {
    int count;
    std::int64_t sum;
  };
  Removed erase_between(int x, int y) {
    int p = locate(x), q = locate(y);
    if (p == q) {
      return {0, 0};
    }
    int l = p, r = p;
    while (l != q && r != q) {
      if (l >= 0) {
        l = nodes[l].l;
      }
      if (r >= 0) {
        r = nodes[r].r;
      }
    }
    if (l == q) {
      std::swap(p, q);
    }
    Removed z{};
    for (int j = nodes[p].r; j != q; j = nodes[j].r) {
      nodes[j].live = false;
      ++z.count;
      z.sum += nodes[j].label;
    }
    nodes[p].r = q;
    nodes[q].l = p;
    return z;
  }
  bool contains(int x) const {
    auto it = index.find(x);
    return it != index.end() && nodes[it->second].live;
  }
};
} // namespace eez::daily
