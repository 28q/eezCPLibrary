#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RentalEventBilling.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RentalEventBilling.hpp.html
#include <cstdint>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

namespace eez::daily {
class RentalEventBilling {
public:
  struct Tariff {
    std::uint32_t price, pickup, per_km;
  };

private:
  struct Account {
    std::optional<std::string> car;
    std::uint64_t bill = 0;
    bool bad = false;
  };
  std::map<std::string, Tariff> catalog_;
  std::map<std::string, Account> accounts_;

public:
  explicit RentalEventBilling(std::map<std::string, Tariff> catalog)
      : catalog_(std::move(catalog)) {}
  void pickup(std::string name, const std::string &model) {
    auto c = catalog_.find(model);
    if (c == catalog_.end()) {
      throw std::invalid_argument("unknown model");
    }
    auto &s = accounts_[name];
    if (s.car) {
      s.bad = true;
    } else {
      s.car = model;
      s.bill += c->second.pickup;
    }
  }
  void give_back(std::string name, std::uint32_t km) {
    auto &s = accounts_[name];
    if (!s.car) {
      s.bad = true;
    } else {
      s.bill += std::uint64_t(catalog_.at(*s.car).per_km) * km;
      s.car.reset();
    }
  }
  void damage(std::string name, std::uint32_t pct) {
    if (pct > 100) {
      throw std::invalid_argument("percentage");
    }
    auto &s = accounts_[name];
    if (!s.car) {
      s.bad = true;
    } else {
      s.bill += (std::uint64_t(catalog_.at(*s.car).price) * pct + 99) / 100;
    }
  }
  std::map<std::string, std::optional<std::uint64_t>> charges() const {
    std::map<std::string, std::optional<std::uint64_t>> r;
    for (const auto &[n, s] : accounts_) {
      r[n] = s.bad || s.car ? std::nullopt : std::optional{s.bill};
    }
    return r;
  }
};
} // namespace eez::daily
