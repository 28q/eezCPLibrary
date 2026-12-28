#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReleasedTitleReadingOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReleasedTitleReadingOrder.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <queue>
#include <span>
#include <string>
#include <vector>

namespace eez::daily {
struct ReleasedTitleBook {
  std::uint32_t arrival;
  std::string title;
  std::uint32_t length;
};
inline std::vector<std::uint64_t>
released_title_reading_order(std::span<const ReleasedTitleBook> books) {
  std::vector<std::size_t> idx(books.size());
  std::iota(idx.begin(), idx.end(), std::size_t{0});
  std::sort(idx.begin(), idx.end(),
            [&](auto i, auto j) { return books[i].arrival < books[j].arrival; });
  auto cmp = [&](auto i, auto j) {
    return books[i].title != books[j].title ? books[i].title > books[j].title : i > j;
  };
  std::priority_queue<std::size_t, std::vector<std::size_t>, decltype(cmp)> q(cmp);
  std::vector<std::uint64_t> out(books.size());
  std::uint64_t now = 0;
  std::size_t i = 0;
  while (i < idx.size() || !q.empty()) {
    if (q.empty()) {
      now = std::max(now, std::uint64_t(books[idx[i]].arrival));
    }
    while (i < idx.size() && books[idx[i]].arrival <= now) {
      q.push(idx[i++]);
    }
    auto j = q.top();
    q.pop();
    now += books[j].length;
    out[j] = now;
  }
  return out;
}
} // namespace eez::daily
