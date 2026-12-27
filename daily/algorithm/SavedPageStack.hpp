// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SavedPageStack.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SavedPageStack.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class SavedPageStack {
  struct Node {
    int value, parent;
  };
  std::vector<Node> nodes;
  std::map<int, int> pages;
  int at = -1;

public:
  void append(int x) {
    if (nodes.size() >= std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("notebook too long");
    }
    nodes.push_back({x, at});
    at = int(nodes.size()) - 1;
  }
  void pop() {
    if (at >= 0) {
      at = nodes[at].parent;
    }
  }
  void save(int page) { pages[page] = at; }
  void load(int page) {
    auto p = pages.find(page);
    at = p == pages.end() ? -1 : p->second;
  }
  std::optional<int> top() const {
    if (at < 0) {
      return std::nullopt;
    }
    return nodes[at].value;
  }
  std::vector<int> values() const {
    std::vector<int> v;
    for (int i = at; i >= 0; i = nodes[i].parent) {
      v.push_back(nodes[i].value);
    }
    std::reverse(v.begin(), v.end());
    return v;
  }
};
} // namespace eez::daily
