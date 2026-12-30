---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/fixed_string_operations_05.cpp
    title: tests/fixed_string_operations_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/EditorHistoryOperations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditorHistoryOperations.hpp
  bundledCode: "#line 2 \"daily/string/EditorHistoryOperations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/EditorHistoryOperations.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <deque>\n#include <limits>\n#include <list>\n#include <map>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct EndEditBudget\
    \ {std::size_t drop,append,neutral_pairs,empty_backspaces;};\n// Optional empty-buffer\
    \ backspace; neutral pairs append a byte and immediately erase it.\ninline std::optional<EndEditBudget>\
    \ exact_end_edit_budget(std::string_view p,std::string_view q,\n        std::size_t\
    \ k,bool empty_backspace=true){\n    std::size_t h=0;while(h<p.size()&&h<q.size()&&p[h]==q[h])++h;\n\
    \    const auto d=p.size()-h,a=q.size()-h;\n    if(d>k||a>k-d)return std::nullopt;\n\
    \    auto left=k-d-a;\n    if(!(left%2))return EndEditBudget{d,a,left/2,0};\n\
    \    if(!empty_backspace||p.size()>k||q.size()>k-p.size())return std::nullopt;\n\
    \    return EndEditBudget{p.size(),q.size(),0,k-p.size()-q.size()};\n}\nclass\
    \ CopyAppendHistory {\n    struct Step{std::uint64_t end,source;bool reversed;};\n\
    \    std::string base_;std::vector<Step> steps_;\npublic:\n    explicit CopyAppendHistory(std::string_view\
    \ base):base_(base){}\n    std::uint64_t size()const{return steps_.empty()?base_.size():steps_.back().end;}\n\
    \    // Append a snapshot of current [l,r). Existing positions never change.\n\
    \    void append(std::uint64_t l,std::uint64_t r,bool reverse=false){\n      \
    \  if(l>r||r>size())throw std::out_of_range(\"copy interval\");\n        if(l==r)return;\n\
    \        auto n=size(),len=r-l;\n        if(len>std::numeric_limits<std::uint64_t>::max()-n)throw\
    \ std::overflow_error(\"copy log length\");\n        steps_.push_back({n+len,l,reverse});\n\
    \    }\n    std::optional<std::size_t> origin(std::uint64_t i)const{\n       \
    \ if(i>=size())return std::nullopt;\n        while(i>=base_.size()){\n       \
    \     auto it=std::upper_bound(steps_.begin(),steps_.end(),i,[](auto x,const Step&\
    \ s){return x<s.end;});\n            const auto before=it==steps_.begin()?std::uint64_t(base_.size()):(it-1)->end;\n\
    \            const auto off=it->reversed?it->end-i-1:i-before;\n            i=it->source+off;\n\
    \        }return std::size_t(i);\n    }\n    std::optional<char> at(std::uint64_t\
    \ i)const{auto p=origin(i);if(!p)return std::nullopt;return base_[*p];}\n};\n\
    class UndoCommandEditor {\n    struct Node{char c=0;std::size_t depth=0;std::vector<std::size_t>\
    \ up;};\n    std::vector<Node> nodes_{Node{}};std::vector<std::size_t> versions_{0};\n\
    public:\n    std::size_t commands()const{return versions_.size()-1;}\n    std::size_t\
    \ size()const{return nodes_[versions_.back()].depth;}\n    void type(char c){\n\
    \        const auto u=versions_.back(),v=nodes_.size();\n        Node x{c,nodes_[u].depth+1,{u}};\n\
    \        for(int j=1;j<std::bit_width(x.depth);++j)x.up.push_back(nodes_[x.up.back()].up[j-1]);\n\
    \        nodes_.push_back(std::move(x));versions_.push_back(v);\n    }\n    //\
    \ Undo the last t commands, counting BOTH type and prior undo commands. This itself\
    \ is a command.\n    void undo(std::size_t t){if(t>commands())throw std::out_of_range(\"\
    undo count\");const auto u=versions_[commands()-t];versions_.push_back(u);}\n\
    \    std::optional<char> at(std::size_t i)const{\n        if(i>=size())return\
    \ std::nullopt;\n        auto u=versions_.back(),delta=size()-i-1;for(unsigned\
    \ j=0;delta;++j,delta>>=1)if(delta&1)u=nodes_[u].up[j];\n        return nodes_[u].c;\n\
    \    }\n};\nstruct PrinterKey {char op,byte;}; // '+' types byte; '-' removes\
    \ the last byte; '!' prints.\ninline std::vector<PrinterKey> print_all_words(const\
    \ std::vector<std::string_view>& words){\n    struct Node{std::map<unsigned char,std::size_t>\
    \ kids;std::size_t prints=0;bool last=false;};\n    std::vector<Node> trie(1);std::string_view\
    \ deepest;\n    for(auto s:words){if(s.size()>deepest.size())deepest=s;std::size_t\
    \ u=0;\n        for(unsigned char c:s){auto it=trie[u].kids.find(c);if(it!=trie[u].kids.end())u=it->second;\n\
    \            else{auto v=trie.size();trie[u].kids.emplace(c,v);trie.emplace_back();u=v;}}++trie[u].prints;}\n\
    \    std::size_t u=0;trie[u].last=true;for(unsigned char c:deepest){u=trie[u].kids.at(c);trie[u].last=true;}\n\
    \    struct Event{std::size_t node;char c;bool exit;};std::vector<Event> work{{0,0,false}};std::vector<PrinterKey>\
    \ out;\n    while(!work.empty()){auto e=work.back();work.pop_back();const auto&\
    \ node=trie[e.node];\n        if(e.exit){out.push_back({'-',0});continue;}\n \
    \       if(e.node)out.push_back({'+',e.c});\n        for(std::size_t j=0;j<node.prints;++j)out.push_back({'!',0});\n\
    \        if(e.node&&!node.last)work.push_back({e.node,0,true});\n        for(auto\
    \ [c,v]:node.kids)if(trie[v].last)work.push_back({v,static_cast<char>(c),false});\n\
    \        for(auto it=node.kids.rbegin();it!=node.kids.rend();++it)if(!trie[it->second].last)work.push_back({it->second,static_cast<char>(it->first),false});\n\
    \    }return out;\n}\ninline std::string home_end_editor(std::string_view keys,char\
    \ home='[',char end=']') {\n    if(home==end)throw std::invalid_argument(\"equal\
    \ controls\");\n    std::list<char> text;auto cursor=text.end();\n    for(char\
    \ c:keys)if(c==home)cursor=text.begin();else if(c==end)cursor=text.end();else\
    \ text.insert(cursor,c);\n    return {text.begin(),text.end()};\n}\ninline std::string\
    \ reversal_key_editor(std::string_view keys,char reverse_key='i'){\n    bool flipped=false;std::deque<char>\
    \ s;for(char c:keys)if(c==reverse_key)flipped=!flipped;else if(flipped)s.push_front(c);else\
    \ s.push_back(c);\n    if(flipped)return {s.rbegin(),s.rend()};\n    return {s.begin(),s.end()};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/EditorHistoryOperations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/EditorHistoryOperations.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <deque>\n#include <limits>\n#include <list>\n#include <map>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <string>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct EndEditBudget\
    \ {std::size_t drop,append,neutral_pairs,empty_backspaces;};\n// Optional empty-buffer\
    \ backspace; neutral pairs append a byte and immediately erase it.\ninline std::optional<EndEditBudget>\
    \ exact_end_edit_budget(std::string_view p,std::string_view q,\n        std::size_t\
    \ k,bool empty_backspace=true){\n    std::size_t h=0;while(h<p.size()&&h<q.size()&&p[h]==q[h])++h;\n\
    \    const auto d=p.size()-h,a=q.size()-h;\n    if(d>k||a>k-d)return std::nullopt;\n\
    \    auto left=k-d-a;\n    if(!(left%2))return EndEditBudget{d,a,left/2,0};\n\
    \    if(!empty_backspace||p.size()>k||q.size()>k-p.size())return std::nullopt;\n\
    \    return EndEditBudget{p.size(),q.size(),0,k-p.size()-q.size()};\n}\nclass\
    \ CopyAppendHistory {\n    struct Step{std::uint64_t end,source;bool reversed;};\n\
    \    std::string base_;std::vector<Step> steps_;\npublic:\n    explicit CopyAppendHistory(std::string_view\
    \ base):base_(base){}\n    std::uint64_t size()const{return steps_.empty()?base_.size():steps_.back().end;}\n\
    \    // Append a snapshot of current [l,r). Existing positions never change.\n\
    \    void append(std::uint64_t l,std::uint64_t r,bool reverse=false){\n      \
    \  if(l>r||r>size())throw std::out_of_range(\"copy interval\");\n        if(l==r)return;\n\
    \        auto n=size(),len=r-l;\n        if(len>std::numeric_limits<std::uint64_t>::max()-n)throw\
    \ std::overflow_error(\"copy log length\");\n        steps_.push_back({n+len,l,reverse});\n\
    \    }\n    std::optional<std::size_t> origin(std::uint64_t i)const{\n       \
    \ if(i>=size())return std::nullopt;\n        while(i>=base_.size()){\n       \
    \     auto it=std::upper_bound(steps_.begin(),steps_.end(),i,[](auto x,const Step&\
    \ s){return x<s.end;});\n            const auto before=it==steps_.begin()?std::uint64_t(base_.size()):(it-1)->end;\n\
    \            const auto off=it->reversed?it->end-i-1:i-before;\n            i=it->source+off;\n\
    \        }return std::size_t(i);\n    }\n    std::optional<char> at(std::uint64_t\
    \ i)const{auto p=origin(i);if(!p)return std::nullopt;return base_[*p];}\n};\n\
    class UndoCommandEditor {\n    struct Node{char c=0;std::size_t depth=0;std::vector<std::size_t>\
    \ up;};\n    std::vector<Node> nodes_{Node{}};std::vector<std::size_t> versions_{0};\n\
    public:\n    std::size_t commands()const{return versions_.size()-1;}\n    std::size_t\
    \ size()const{return nodes_[versions_.back()].depth;}\n    void type(char c){\n\
    \        const auto u=versions_.back(),v=nodes_.size();\n        Node x{c,nodes_[u].depth+1,{u}};\n\
    \        for(int j=1;j<std::bit_width(x.depth);++j)x.up.push_back(nodes_[x.up.back()].up[j-1]);\n\
    \        nodes_.push_back(std::move(x));versions_.push_back(v);\n    }\n    //\
    \ Undo the last t commands, counting BOTH type and prior undo commands. This itself\
    \ is a command.\n    void undo(std::size_t t){if(t>commands())throw std::out_of_range(\"\
    undo count\");const auto u=versions_[commands()-t];versions_.push_back(u);}\n\
    \    std::optional<char> at(std::size_t i)const{\n        if(i>=size())return\
    \ std::nullopt;\n        auto u=versions_.back(),delta=size()-i-1;for(unsigned\
    \ j=0;delta;++j,delta>>=1)if(delta&1)u=nodes_[u].up[j];\n        return nodes_[u].c;\n\
    \    }\n};\nstruct PrinterKey {char op,byte;}; // '+' types byte; '-' removes\
    \ the last byte; '!' prints.\ninline std::vector<PrinterKey> print_all_words(const\
    \ std::vector<std::string_view>& words){\n    struct Node{std::map<unsigned char,std::size_t>\
    \ kids;std::size_t prints=0;bool last=false;};\n    std::vector<Node> trie(1);std::string_view\
    \ deepest;\n    for(auto s:words){if(s.size()>deepest.size())deepest=s;std::size_t\
    \ u=0;\n        for(unsigned char c:s){auto it=trie[u].kids.find(c);if(it!=trie[u].kids.end())u=it->second;\n\
    \            else{auto v=trie.size();trie[u].kids.emplace(c,v);trie.emplace_back();u=v;}}++trie[u].prints;}\n\
    \    std::size_t u=0;trie[u].last=true;for(unsigned char c:deepest){u=trie[u].kids.at(c);trie[u].last=true;}\n\
    \    struct Event{std::size_t node;char c;bool exit;};std::vector<Event> work{{0,0,false}};std::vector<PrinterKey>\
    \ out;\n    while(!work.empty()){auto e=work.back();work.pop_back();const auto&\
    \ node=trie[e.node];\n        if(e.exit){out.push_back({'-',0});continue;}\n \
    \       if(e.node)out.push_back({'+',e.c});\n        for(std::size_t j=0;j<node.prints;++j)out.push_back({'!',0});\n\
    \        if(e.node&&!node.last)work.push_back({e.node,0,true});\n        for(auto\
    \ [c,v]:node.kids)if(trie[v].last)work.push_back({v,static_cast<char>(c),false});\n\
    \        for(auto it=node.kids.rbegin();it!=node.kids.rend();++it)if(!trie[it->second].last)work.push_back({it->second,static_cast<char>(it->first),false});\n\
    \    }return out;\n}\ninline std::string home_end_editor(std::string_view keys,char\
    \ home='[',char end=']') {\n    if(home==end)throw std::invalid_argument(\"equal\
    \ controls\");\n    std::list<char> text;auto cursor=text.end();\n    for(char\
    \ c:keys)if(c==home)cursor=text.begin();else if(c==end)cursor=text.end();else\
    \ text.insert(cursor,c);\n    return {text.begin(),text.end()};\n}\ninline std::string\
    \ reversal_key_editor(std::string_view keys,char reverse_key='i'){\n    bool flipped=false;std::deque<char>\
    \ s;for(char c:keys)if(c==reverse_key)flipped=!flipped;else if(flipped)s.push_front(c);else\
    \ s.push_back(c);\n    if(flipped)return {s.rbegin(),s.rend()};\n    return {s.begin(),s.end()};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/EditorHistoryOperations.hpp
  requiredBy:
  - tests/fixed_string_operations_05.cpp
  timestamp: '2026-12-25 02:09:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/EditorHistoryOperations.hpp
layout: document
title: "\u6587\u5B57\u5217\u306E\u5C65\u6B74\u30FB\u633F\u5165\u4F4D\u7F6E\u30FB\u53CD\
  \u8EE2\u30FB\u8F9E\u66F8\u51FA\u529B"
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="exact-append-backspace-budget"></a>

## 末尾の追加・削除をちょうど K 回使う

P の末尾に1文字追加するか末尾文字を消す。ちょうど K 回で Q を得られるかを判定する。

- **API:** `exact_end_edit_budget(P,Q,K,empty_backspace=true)`。drop 文字を消し、empty_backspaces 回だけ空の削除を行い、neutral_pairs 回「追加して即削除」、最後に Q の末尾 append 文字を付ける。不能は nullopt。
- **根拠:** 最長共通接頭辞を残す経路が最短。余剰が偶数なら追加と削除の対で消化でき、奇数なら空列を経由して空削除する必要がある。
- **計算量:** 時間 $O(\min(N,M))$、領域 $O(1)$。

<a id="append-snapshot-copied-interval"></a>

## 指定区間の末尾コピー反復後の文字列の位置照会

現在の P の区間を末尾へコピーする操作が与えられる。最終列を展開せずに任意位置の元文字を求める。

- **API:** `CopyAppendHistory(P); append(l,r,reverse=false); origin(i); at(i)`。コピー時点の半開区間を使用し、反転も選べる。範囲外照会は nullopt、不正区間は out_of_range、uint64_t に収まらない長さは overflow_error。
- **根拠:** 追加後の終端が単調なので、位置を生成した操作を二分探索し、追記時点で既に存在した位置へ移せる。繰り返すと必ず元列に戻る。
- **計算量:** 追加は償却 $O(1)$、$C$ 操作中 $H$ 世代を遡る照会は $O(H\log(C+2))$、領域 $O(N+C)$。

<a id="undo-including-undo-command-editor"></a>

## 末尾追加と履歴巻き戻しを行う文字列の位置照会

空列に1文字追記する操作と直前 t コマンドを取り消す操作を処理し、現在列の指定位置を読む。

- **API:** `UndoCommandEditor; type(c); undo(t); at(i); size(); commands()`。undo(0) も1コマンド。取り消しすぎは out_of_range、範囲外の文字照会は nullopt。
- **根拠:** 履歴の各時刻が保持するのは末尾ノードのポインタだけ。追記はその子の追加、取り消しは古いポインタの再登録で、文字の照会には親の倍長ジャンプ表を使う。
- **計算量:** $C$ コマンドに対し追記・照会 $O(\log(C+2))$、undo は償却 $O(1)$、領域 $O(C\log(C+2))$。

<a id="trie-type-printer-shortest-tour"></a>

## 末尾追加・削除・全体出力による指定辞書の最小出力操作列

空列から始め、1文字の末尾追加・末尾削除・現在語の印字を各1手とする。指定語を指定個数ずつ印字する最短手順を求める。

- **API:** `print_all_words(words)`。入力は vector<string_view>。重複・空語も可。PrinterKey の op が + は byte の追記、- は末尾削除、! は印字。
- **根拠:** trie の各辺を少なくとも1回下り、最後の語への経路以外は戻る必要がある。最長語を最後に訪れる DFS は辺数 E、最長長 D、印字数 T に対して $2E-D+T$ 手を達成する。
- **計算量:** 総文字数 L、固定バイト種で時間・領域 $O(L+T)$。再帰を使わない。

<a id="home-end-inline-editor"></a>

## 挿入位置を先頭・末尾へ切り替える文字挿入列の復元

通常キーをカーソル位置に挿入し、Home/End でカーソルを先頭/末尾へ移す。打鍵列の最終結果を求める。

- **API:** `home_end_editor(keys,home,end)`。デフォルトで [ は Home、] は End。同じ制御キーを2種類に割り当てると invalid_argument。
- **根拠:** カーソルのすぐ右の要素へのイテレータを保持し、Home/End で先頭/終端に設定、通常キーはその直前に挿入する。
- **計算量:** 時間・領域 $O(N)$。

<a id="reverse-buffer-typing-key"></a>

## 末尾一文字追加と全体反転の操作列の最終文字列

通常キーで末尾に1文字追記し、指定キーではそれまでの全文字を反転する。打鍵列から最終列を求める。

- **API:** `reversal_key_editor(keys,reverse_key)`。既定の反転キーは i。制御キー自身は出力しない。
- **根拠:** 向き1ビットと両端キューを保持し、反転中は反対側の端で追記を受ける。最後に現在方向に一度だけ読む。
- **計算量:** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/EditorHistoryOperations.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::exact_end_edit_budget("a","a",3); assert(w && w->empty_backspaces==1); }
    { eez::daily::CopyAppendHistory e("abc"); e.append(0,3,true); assert(e.at(3)=='c' && e.origin(5)==0); }
    { eez::daily::UndoCommandEditor e; e.type('x'); e.type('y'); e.undo(1); e.undo(1); assert(e.at(1)=='y'); }
    { auto w=eez::daily::print_all_words({"ab","ac"}); assert(w.size()==6); }
    { assert(eez::daily::home_end_editor("abc[xy]z")=="xyabcz"); }
    { assert(eez::daily::reversal_key_editor("string")=="rtsng"); }
}
~~~
