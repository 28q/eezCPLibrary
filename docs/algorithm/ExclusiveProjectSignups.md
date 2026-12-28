---
title: 複数団体への重複登録を除き、団体別の有効人数を順位づける
documentation_of: ../../daily/algorithm/ExclusiveProjectSignups.hpp
---

団体名と登録者名のリストが与えられる。同じ団体内の重複は一人とし、複数の団体に登録した人はどこにも数えない。 登録がゼロの団体も含め、人数降順・同数なら団体名順の一覧を返す。

## API

<code>exclusive_project_signups(sheets)</code>。入力は団体名をキーとする文字列リスト。

~~~cpp
#include "daily/algorithm/ExclusiveProjectSignups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::map<std::string,std::vector<std::string>> s{ {"A",{"p","q","q"}},{"B",{"p"}} };auto r=exclusive_project_signups(s);assert(r[0].first=="A" && r[0].second==1);
}
~~~

## 正当性と計算量

各人を最初の所属に対応づけ、異なる所属が出たときだけ無効にする。したがって有効な各人を最後に一度だけ加算できる。

登録行数 $R$、登録者数 $U$、団体数 $G$。文字列比較を除き時間 $O(R\log U+(U+G)\log G)$、補助空間 $O(U+G)$。
