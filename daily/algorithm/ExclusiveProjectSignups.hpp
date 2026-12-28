#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExclusiveProjectSignups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExclusiveProjectSignups.hpp.html
#include <algorithm>
#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<std::string, std::size_t>>
exclusive_project_signups(const std::map<std::string, std::vector<std::string>> &sheets) {
  std::map<std::string, std::optional<std::string>> owner;
  std::map<std::string, std::size_t> count;
  for (const auto &[g, members] : sheets) {
    count[g] = 0;
    for (const auto &s : members) {
      auto [it, added] = owner.emplace(s, g);
      if (!added && it->second && *it->second != g) {
        it->second.reset();
      }
    }
  }
  for (const auto &[name, group] : owner) {
    if (group) {
      ++count[*group];
    }
  }
  std::vector<std::pair<std::string, std::size_t>> r(count.begin(), count.end());
  std::sort(r.begin(), r.end(), [](const auto &a, const auto &b) {
    return a.second != b.second ? a.second > b.second : a.first < b.first;
  });
  return r;
}
} // namespace eez::daily
