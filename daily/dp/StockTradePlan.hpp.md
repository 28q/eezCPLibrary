---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_density_and_scheduling.cpp
    title: tests/daily_density_and_scheduling.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/StockTradePlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/StockTradePlan.hpp
  bundledCode: "#line 2 \"daily/dp/StockTradePlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/StockTradePlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct StockTradePlanResult {\n\
    \    std::int64_t profit;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ trades;\n};\n\n// A completed trade pays fee. After selling on d the next buy\
    \ is at least d+cooldown+1.\ninline StockTradePlanResult stock_trade_plan(\n \
    \   std::span<const std::int64_t> price,std::size_t k,std::int64_t fee,std::size_t\
    \ cooldown=0) {\n    using I=std::int64_t;\n    if (fee<0) throw std::invalid_argument(\"\
    negative trade fee\");\n    for (auto x:price) if (x<0) throw std::invalid_argument(\"\
    negative trade price\");\n    const auto n=price.size();\n    k=std::min(k,n/2);\n\
    \    if (!k) return {0,{}};\n    k=std::min(k,1+(cooldown>n-2?std::size_t{0}:(n-2)/(cooldown+2)));\n\
    \    struct State {\n        std::optional<I> profit;\n        bool advanced=false;\n\
    \    };\n    std::vector<std::vector<State>> cash(k+1,std::vector<State>(n+1)),hold=cash;\n\
    \    cash[0][0].profit=0;\n    const auto previous=[&](std::size_t d) {return\
    \ d-1>cooldown?d-1-cooldown:0;};\n    for (std::size_t t=0;t<=k;++t) {\n     \
    \   for (std::size_t d=1;d<=n;++d) {\n            const auto p=price[d-1];\n \
    \           cash[t][d]={cash[t][d-1].profit,false};\n            hold[t][d]={hold[t][d-1].profit,false};\n\
    \            if (t && hold[t-1][d-1].profit) {\n                const auto x=*hold[t-1][d-1].profit,\
    \ y=p-fee;\n                if (x>0 && y>std::numeric_limits<I>::max()-x)\n  \
    \                  throw std::overflow_error(\"optimal trading profit\");\n  \
    \              // Negative cash states can be ignored: their entire closed prefix\
    \ can be omitted.\n                if (x>=-y) {\n                    const auto\
    \ value=x+y;\n                    if (!cash[t][d].profit || value>*cash[t][d].profit)\
    \ cash[t][d]={value,true};\n                }\n            }\n            if (cash[t][previous(d)].profit)\
    \ {\n                const auto value=*cash[t][previous(d)].profit-p;\n      \
    \          if (!hold[t][d].profit || value>*hold[t][d].profit) hold[t][d]={value,true};\n\
    \            }\n        }\n    }\n    std::size_t best=0;\n    for (std::size_t\
    \ t=1;t<=k;++t)\n        if (cash[t][n].profit && *cash[t][n].profit>*cash[best][n].profit)\
    \ best=t;\n    StockTradePlanResult out{*cash[best][n].profit,{}};\n    for (auto\
    \ t=best,d=n;t;) {\n        while (!cash[t][d].advanced) --d;\n        const auto\
    \ sale=d;\n        for (--t,--d;!hold[t][d].advanced;--d) {}\n        out.trades.emplace_back(d-1,sale-1);\n\
    \        d=previous(d);\n    }\n    std::reverse(out.trades.begin(),out.trades.end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/StockTradePlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/StockTradePlan.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct StockTradePlanResult {\n    std::int64_t\
    \ profit;\n    std::vector<std::pair<std::size_t,std::size_t>> trades;\n};\n\n\
    // A completed trade pays fee. After selling on d the next buy is at least d+cooldown+1.\n\
    inline StockTradePlanResult stock_trade_plan(\n    std::span<const std::int64_t>\
    \ price,std::size_t k,std::int64_t fee,std::size_t cooldown=0) {\n    using I=std::int64_t;\n\
    \    if (fee<0) throw std::invalid_argument(\"negative trade fee\");\n    for\
    \ (auto x:price) if (x<0) throw std::invalid_argument(\"negative trade price\"\
    );\n    const auto n=price.size();\n    k=std::min(k,n/2);\n    if (!k) return\
    \ {0,{}};\n    k=std::min(k,1+(cooldown>n-2?std::size_t{0}:(n-2)/(cooldown+2)));\n\
    \    struct State {\n        std::optional<I> profit;\n        bool advanced=false;\n\
    \    };\n    std::vector<std::vector<State>> cash(k+1,std::vector<State>(n+1)),hold=cash;\n\
    \    cash[0][0].profit=0;\n    const auto previous=[&](std::size_t d) {return\
    \ d-1>cooldown?d-1-cooldown:0;};\n    for (std::size_t t=0;t<=k;++t) {\n     \
    \   for (std::size_t d=1;d<=n;++d) {\n            const auto p=price[d-1];\n \
    \           cash[t][d]={cash[t][d-1].profit,false};\n            hold[t][d]={hold[t][d-1].profit,false};\n\
    \            if (t && hold[t-1][d-1].profit) {\n                const auto x=*hold[t-1][d-1].profit,\
    \ y=p-fee;\n                if (x>0 && y>std::numeric_limits<I>::max()-x)\n  \
    \                  throw std::overflow_error(\"optimal trading profit\");\n  \
    \              // Negative cash states can be ignored: their entire closed prefix\
    \ can be omitted.\n                if (x>=-y) {\n                    const auto\
    \ value=x+y;\n                    if (!cash[t][d].profit || value>*cash[t][d].profit)\
    \ cash[t][d]={value,true};\n                }\n            }\n            if (cash[t][previous(d)].profit)\
    \ {\n                const auto value=*cash[t][previous(d)].profit-p;\n      \
    \          if (!hold[t][d].profit || value>*hold[t][d].profit) hold[t][d]={value,true};\n\
    \            }\n        }\n    }\n    std::size_t best=0;\n    for (std::size_t\
    \ t=1;t<=k;++t)\n        if (cash[t][n].profit && *cash[t][n].profit>*cash[best][n].profit)\
    \ best=t;\n    StockTradePlanResult out{*cash[best][n].profit,{}};\n    for (auto\
    \ t=best,d=n;t;) {\n        while (!cash[t][d].advanced) --d;\n        const auto\
    \ sale=d;\n        for (--t,--d;!hold[t][d].advanced;--d) {}\n        out.trades.emplace_back(d-1,sale-1);\n\
    \        d=previous(d);\n    }\n    std::reverse(out.trades.begin(),out.trades.end());\n\
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/StockTradePlan.hpp
  requiredBy:
  - tests/daily_density_and_scheduling.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/StockTradePlan.hpp
layout: document
title: "\u4FA1\u683C\u5217\u306E\u6700\u5927\u53D6\u5F15\u76CA DP\uFF08\u56DE\u6570\
  \u4E0A\u9650\u30FB\u624B\u6570\u6599\u30FB\u58F2\u5374\u5F8C\u5F85\u6A5F\uFF09"
---

日ごとの価格、取引回数の上限、手数料、待機日数が与えられる。1単位だけ保有できるときの最大取引益と取引日を求める。

## API

- `stock_trade_plan(price,k,fee,cooldown=0)`：最大の `profit` と、時系列順の0始まりの `{買日,売日}` の列 `trades` を返す。
- 売却のたびに手数料を払う。売日の翌日から指定日数は買えない。買日と売日は別の日とする。取引しない選択も可。同じ最大利益なら取引回数が最も少ない計画を返す。

## 制約（適用条件）

- 価格と手数料は非負の符号付き64ビット。負なら `std::invalid_argument`。最適利益が表現できない場合は `std::overflow_error`。
- 日数 $N$、実行可能回数を考慮した上限 $$K'$$ として、取引可能なら時間・空間 $$O(NK')$$。取引不可な場合は価格を検査するだけで、時間 $O(N)$、追加領域 $O(1)$。

検索例：最大売買益、売却後クールダウン、売買手数料、stock trading dynamic programming.
