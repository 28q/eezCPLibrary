---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_41.cpp
    title: tests/multiset_expansion_41.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_41_samples.cpp
    title: tests/multiset_expansion_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RentalEventBilling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RentalEventBilling.hpp
  bundledCode: "#line 2 \"daily/algorithm/RentalEventBilling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RentalEventBilling.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <utility>\n\nnamespace eez::daily {\nclass RentalEventBilling\
    \ {\npublic:\n  struct Tariff {\n    std::uint32_t price, pickup, per_km;\n  };\n\
    \nprivate:\n  struct Account {\n    std::optional<std::string> car;\n    std::uint64_t\
    \ bill = 0;\n    bool bad = false;\n  };\n  std::map<std::string, Tariff> catalog_;\n\
    \  std::map<std::string, Account> accounts_;\n\npublic:\n  explicit RentalEventBilling(std::map<std::string,\
    \ Tariff> catalog)\n      : catalog_(std::move(catalog)) {}\n  void pickup(std::string\
    \ name, const std::string &model) {\n    auto c = catalog_.find(model);\n    if\
    \ (c == catalog_.end()) {\n      throw std::invalid_argument(\"unknown model\"\
    );\n    }\n    auto &s = accounts_[name];\n    if (s.car) {\n      s.bad = true;\n\
    \    } else {\n      s.car = model;\n      s.bill += c->second.pickup;\n    }\n\
    \  }\n  void give_back(std::string name, std::uint32_t km) {\n    auto &s = accounts_[name];\n\
    \    if (!s.car) {\n      s.bad = true;\n    } else {\n      s.bill += std::uint64_t(catalog_.at(*s.car).per_km)\
    \ * km;\n      s.car.reset();\n    }\n  }\n  void damage(std::string name, std::uint32_t\
    \ pct) {\n    if (pct > 100) {\n      throw std::invalid_argument(\"percentage\"\
    );\n    }\n    auto &s = accounts_[name];\n    if (!s.car) {\n      s.bad = true;\n\
    \    } else {\n      s.bill += (std::uint64_t(catalog_.at(*s.car).price) * pct\
    \ + 99) / 100;\n    }\n  }\n  std::map<std::string, std::optional<std::uint64_t>>\
    \ charges() const {\n    std::map<std::string, std::optional<std::uint64_t>> r;\n\
    \    for (const auto &[n, s] : accounts_) {\n      r[n] = s.bad || s.car ? std::nullopt\
    \ : std::optional{s.bill};\n    }\n    return r;\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RentalEventBilling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RentalEventBilling.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <utility>\n\nnamespace eez::daily {\nclass RentalEventBilling\
    \ {\npublic:\n  struct Tariff {\n    std::uint32_t price, pickup, per_km;\n  };\n\
    \nprivate:\n  struct Account {\n    std::optional<std::string> car;\n    std::uint64_t\
    \ bill = 0;\n    bool bad = false;\n  };\n  std::map<std::string, Tariff> catalog_;\n\
    \  std::map<std::string, Account> accounts_;\n\npublic:\n  explicit RentalEventBilling(std::map<std::string,\
    \ Tariff> catalog)\n      : catalog_(std::move(catalog)) {}\n  void pickup(std::string\
    \ name, const std::string &model) {\n    auto c = catalog_.find(model);\n    if\
    \ (c == catalog_.end()) {\n      throw std::invalid_argument(\"unknown model\"\
    );\n    }\n    auto &s = accounts_[name];\n    if (s.car) {\n      s.bad = true;\n\
    \    } else {\n      s.car = model;\n      s.bill += c->second.pickup;\n    }\n\
    \  }\n  void give_back(std::string name, std::uint32_t km) {\n    auto &s = accounts_[name];\n\
    \    if (!s.car) {\n      s.bad = true;\n    } else {\n      s.bill += std::uint64_t(catalog_.at(*s.car).per_km)\
    \ * km;\n      s.car.reset();\n    }\n  }\n  void damage(std::string name, std::uint32_t\
    \ pct) {\n    if (pct > 100) {\n      throw std::invalid_argument(\"percentage\"\
    );\n    }\n    auto &s = accounts_[name];\n    if (!s.car) {\n      s.bad = true;\n\
    \    } else {\n      s.bill += (std::uint64_t(catalog_.at(*s.car).price) * pct\
    \ + 99) / 100;\n    }\n  }\n  std::map<std::string, std::optional<std::uint64_t>>\
    \ charges() const {\n    std::map<std::string, std::optional<std::uint64_t>> r;\n\
    \    for (const auto &[n, s] : accounts_) {\n      r[n] = s.bad || s.car ? std::nullopt\
    \ : std::optional{s.bill};\n    }\n    return r;\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RentalEventBilling.hpp
  requiredBy:
  - tests/multiset_expansion_41_samples.cpp
  - tests/multiset_expansion_41.cpp
  timestamp: '2026-12-28 17:46:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RentalEventBilling.hpp
layout: document
title: "\u8CB8\u51FA\u30FB\u8FD4\u5374\u30FB\u640D\u50B7\u30A4\u30D9\u30F3\u30C8\u304B\
  \u3089\u5229\u7528\u8005\u3054\u3068\u306E\u8ACB\u6C42\u3092\u96C6\u8A08\u3059\u308B"
---

車種ごとの料金表に対し、一人一台の貸出、距離付き返却、割合付き損傷を時刻順に処理する。 利用者別の料金を返す。貸出が重なる、未貸出への記録がある、未返却などの矛盾はその人だけ無効。

## API

<code>RentalEventBilling(catalog)</code> の <code>pickup(name,type), give_back(name,km), damage(name,percent), charges()</code>。料金は非負32ビット、総額は64ビットに収まること。

~~~cpp
#include "daily/algorithm/RentalEventBilling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RentalEventBilling b({ {"van",{101,3,2}} });b.pickup("p","van");b.damage("p",1);b.give_back("p",4);assert(b.charges().at("p")==13);
}
~~~

## 正当性と計算量

各人の現在の車種・累積料金・恒久的な違反印を順に更新する。損傷費用は各イベントごとに切り上げる。最後に貸出中なら精算できない。

車種数 $M$、利用者数 $N$。イベントごと $O(\log N+\log M)$、一覧 $O(N\log N)$、空間 $O(N+M)$。文字列の比較費用を除く。
