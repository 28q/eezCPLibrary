#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonAgingServiceQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonAgingServiceQueue.hpp.html
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>

namespace eez::daily {
class CommonAgingServiceQueue {
  using Key = std::pair<std::int64_t, std::string>;
  std::uint32_t rate_;
  std::set<Key> q_;
  std::map<std::string, std::int64_t> mark_;

public:
  explicit CommonAgingServiceQueue(std::uint32_t rate) : rate_(rate) {
    if (rate > 2147483647u) {
      throw std::out_of_range("rate");
    }
  }
  void arrive(std::uint32_t time, std::string name, std::uint32_t base) {
    if (time > 2147483647u || base > 2147483647u) {
      throw std::out_of_range("time/base");
    }
    auto key = std::int64_t(rate_) * time - base;
    if (!mark_.emplace(name, key).second) {
      throw std::invalid_argument("already active");
    }
    q_.emplace(key, std::move(name));
  }
  bool leave(const std::string &name) {
    auto it = mark_.find(name);
    if (it == mark_.end()) {
      return false;
    }
    q_.erase({it->second, it->first});
    mark_.erase(it);
    return true;
  }
  std::optional<std::string> serve() {
    if (q_.empty()) {
      return std::nullopt;
    }
    std::string who = q_.begin()->second;
    leave(who);
    return who;
  }
};
} // namespace eez::daily
