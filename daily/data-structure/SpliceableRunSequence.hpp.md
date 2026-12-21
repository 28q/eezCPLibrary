---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_spliced_runs_and_thresholds.cpp
    title: tests/daily_spliced_runs_and_thresholds.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/SpliceableRunSequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SpliceableRunSequence.hpp
  bundledCode: "#line 2 \"daily/data-structure/SpliceableRunSequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SpliceableRunSequence.hpp.html\n\
    #include <algorithm>\n#include <atomic>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\n// Mutable run-length sequence.\
    \ One treap node per maximal run.\ntemplate<class T,class Equal=std::equal_to<T>>\n\
    class SpliceableRunSequence {\npublic:\n    using Index=std::uint64_t;\n    struct\
    \ Run { Index l,r; T value; };\nprivate:\n    struct Best { Index pos=0,len=0;\
    \ };\n    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node\
    \ {\n        T value;\n        Index len,total,priority,runs=1;\n        Best\
    \ best;\n        Ptr left,right;\n        Node(const T& x,Index n,Index p):value(x),len(n),total(n),priority(p),best{0,n}\
    \ {}\n    };\n    [[no_unique_address]] Equal eq_;\n    Index state_;\n    Ptr\
    \ root_;\n    inline static std::atomic<Index> next_{0xbea4eae3ad13f321ULL};\n\
    \    static constexpr Index step=0x9e3779b97f4a7c15ULL;\n    static Index hash(Index\
    \ x) {\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    Index random() { return hash(state_+=step);\
    \ }\n    static Index length(const Ptr& p) { return p?p->total:0; }\n    static\
    \ Index run_count(const Ptr& p) { return p?p->runs:0; }\n    static Best choose(Best\
    \ a,Best b) {\n        return a.len>b.len || (a.len==b.len && a.pos<b.pos)?a:b;\n\
    \    }\n    static void pull(Node& p) {\n        const auto l=length(p.left),right=l+p.len;\n\
    \        p.total=right+length(p.right);\n        p.runs=1+run_count(p.left)+run_count(p.right);\n\
    \        p.best={l,p.len};\n        if (p.left) p.best=choose(p.best,p.left->best);\n\
    \        if (p.right) p.best=choose(p.best,{right+p.right->best.pos,p.right->best.len});\n\
    \    }\n    Ptr node(const T& value,Index len) { return std::make_unique<Node>(value,len,random());\
    \ }\n    static Ptr join(Ptr a,Ptr b) {\n        if (!a || !b) return a?std::move(a):std::move(b);\n\
    \        if (a->priority>b->priority) {\n            a->right=join(std::move(a->right),std::move(b));\n\
    \            pull(*a); return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b); return b;\n    }\n    static Ptr extract_first(Ptr& p) {\n\
    \        if (p->left) { auto t=extract_first(p->left); pull(*p); return t; }\n\
    \        auto t=std::move(p);\n        p=std::move(t->right);\n        pull(*t);\n\
    \        return t;\n    }\n    static Ptr extract_last(Ptr& p) {\n        if (p->right)\
    \ { auto t=extract_last(p->right); pull(*p); return t; }\n        auto t=std::move(p);\n\
    \        p=std::move(t->left);\n        pull(*t);\n        return t;\n    }\n\
    \    static const Node& edge(const Ptr& p,bool last) {\n        const auto* q=p.get();\n\
    \        while (const auto* child=last?q->right.get():q->left.get()) q=child;\n\
    \        return *q;\n    }\n    Ptr concat(Ptr a,Ptr b) {\n        if (!a || !b)\
    \ return a?std::move(a):std::move(b);\n        if (!eq_(edge(a,true).value,edge(b,false).value))\
    \ return join(std::move(a),std::move(b));\n        auto x=extract_last(a),y=extract_first(b);\n\
    \        auto middle=node(x->value,x->len+y->len);\n        return join(join(std::move(a),std::move(middle)),std::move(b));\n\
    \    }\n    static std::pair<const Node*,Index> locate(const Ptr& p,Index i) {\n\
    \        auto* x=p.get();\n        Index base=0;\n        while (x) {\n      \
    \      const auto l=base+length(x->left);\n            if (i<l) x=x->left.get();\n\
    \            else if (i-l<x->len) return {x,l};\n            else { base=l+x->len;\
    \ x=x->right.get(); }\n        }\n        return {};\n    }\n    // Split only\
    \ on a run boundary, so priorities are preserved.\n    static std::pair<Ptr,Ptr>\
    \ split_boundary(Ptr p,Index k) {\n        if (!p) return {};\n        const auto\
    \ l=length(p->left);\n        if (k<=l) {\n            auto [a,b]=split_boundary(std::move(p->left),k);\n\
    \            p->left=std::move(b); pull(*p);\n            return {std::move(a),std::move(p)};\n\
    \        }\n        auto [a,b]=split_boundary(std::move(p->right),k-l-p->len);\n\
    \        p->right=std::move(a); pull(*p);\n        return {std::move(p),std::move(b)};\n\
    \    }\n    std::pair<Ptr,Ptr> split(Ptr p,Index k) {\n        if (!k) return\
    \ {nullptr,std::move(p)};\n        if (k==length(p)) return {std::move(p),nullptr};\n\
    \        const auto start=locate(p,k).second;\n        auto [a,b]=split_boundary(std::move(p),start);\n\
    \        if (start==k) return {std::move(a),std::move(b)};\n        auto q=extract_first(b);\n\
    \        auto left=node(q->value,k-start),right=node(q->value,q->len-(k-start));\n\
    \        return {join(std::move(a),std::move(left)),join(std::move(right),std::move(b))};\n\
    \    }\n    static Best longest(const Ptr& p,Index start,Index l,Index r) {\n\
    \        if (!p || start>=r || start+p->total<=l) return {};\n        if (l<=start\
    \ && start+p->total<=r) return {start+p->best.pos,p->best.len};\n        const\
    \ auto a=start+length(p->left),b=a+p->len;\n        auto best=choose(longest(p->left,start,l,r),longest(p->right,b,l,r));\n\
    \        const auto s=std::max(a,l),t=std::min(b,r);\n        if (s<t) best=choose(best,{s,t-s});\n\
    \        return best;\n    }\n    template<class Emit>\n    static void visit(const\
    \ Ptr& p,Index start,Index l,Index r,Emit& emit) {\n        if (!p || start>=r\
    \ || start+p->total<=l) return;\n        const auto a=start+length(p->left),b=a+p->len;\n\
    \        visit(p->left,start,l,r,emit);\n        const auto s=std::max(a,l),t=std::min(b,r);\n\
    \        if (s<t) emit(s,t,p->value);\n        visit(p->right,b,l,r,emit);\n \
    \   }\n    void check(Index l,Index r) const {\n        if (l>r || r>size()) throw\
    \ std::out_of_range(\"run sequence interval\");\n    }\n    void check_growth(Index\
    \ count) const {\n        if (count>std::numeric_limits<Index>::max()-size())\
    \ throw std::length_error(\"run sequence length\");\n    }\npublic:\n    explicit\
    \ SpliceableRunSequence(Equal eq=Equal{})\n        :eq_(std::move(eq)),state_(hash(next_.fetch_add(step,std::memory_order_relaxed)))\
    \ {}\n    SpliceableRunSequence(Index count,const T& value,Equal eq=Equal{}):SpliceableRunSequence(std::move(eq))\
    \ {\n        if (count) root_=node(value,count);\n    }\n    Index size() const\
    \ { return length(root_); }\n    Index runs() const { return run_count(root_);\
    \ }\n    Run run_at(Index i) const {\n        if (i>=size()) throw std::out_of_range(\"\
    run sequence position\");\n        const auto [p,l]=locate(root_,i);\n       \
    \ return {l,l+p->len,p->value};\n    }\n    T at(Index i) const { return run_at(i).value;\
    \ }\n    void insert(Index i,Index count,const T& value) {\n        check(i,i);\
    \ check_growth(count);\n        if (!count) return;\n        auto m=node(value,count);\n\
    \        auto [a,b]=split(std::move(root_),i);\n        root_=concat(concat(std::move(a),std::move(m)),std::move(b));\n\
    \    }\n    SpliceableRunSequence cut(Index l,Index r) {\n        check(l,r);\n\
    \        SpliceableRunSequence result(eq_);\n        if (l==r) return result;\n\
    \        auto [ab,c]=split(std::move(root_),r);\n        auto [a,b]=split(std::move(ab),l);\n\
    \        result.root_=std::move(b);\n        root_=concat(std::move(a),std::move(c));\n\
    \        return result;\n    }\n    void erase(Index l,Index r) { (void)cut(l,r);\
    \ }\n    void fill(Index l,Index r,const T& x) {\n        check(l,r);\n      \
    \  if (l==r) return;\n        auto m=node(x,r-l);\n        auto [ab,c]=split(std::move(root_),r);\n\
    \        auto [a,b]=split(std::move(ab),l);\n        root_=concat(concat(std::move(a),std::move(m)),std::move(c));\n\
    \    }\n    // Both sequences must use the same equivalence relation.\n    void\
    \ splice(Index i,SpliceableRunSequence& other) {\n        if (this==&other) throw\
    \ std::invalid_argument(\"cannot splice into itself\");\n        check(i,i); check_growth(other.size());\n\
    \        if (!other.size()) return;\n        auto [a,b]=split(std::move(root_),i);\n\
    \        root_=concat(concat(std::move(a),std::move(other.root_)),std::move(b));\n\
    \    }\n    std::optional<Run> longest_run(Index l,Index r) const {\n        check(l,r);\n\
    \        if (l==r) return std::nullopt;\n        const auto q=longest(root_,0,l,r);\n\
    \        return Run{q.pos,q.pos+q.len,at(q.pos)};\n    }\n    template<class Emit>\n\
    \    void visit_runs(Index l,Index r,Emit emit) const {\n        check(l,r);\n\
    \        if (l<r) visit(root_,0,l,r,emit);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SpliceableRunSequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/SpliceableRunSequence.hpp.html\n\
    #include <algorithm>\n#include <atomic>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\n// Mutable run-length sequence.\
    \ One treap node per maximal run.\ntemplate<class T,class Equal=std::equal_to<T>>\n\
    class SpliceableRunSequence {\npublic:\n    using Index=std::uint64_t;\n    struct\
    \ Run { Index l,r; T value; };\nprivate:\n    struct Best { Index pos=0,len=0;\
    \ };\n    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n    struct Node\
    \ {\n        T value;\n        Index len,total,priority,runs=1;\n        Best\
    \ best;\n        Ptr left,right;\n        Node(const T& x,Index n,Index p):value(x),len(n),total(n),priority(p),best{0,n}\
    \ {}\n    };\n    [[no_unique_address]] Equal eq_;\n    Index state_;\n    Ptr\
    \ root_;\n    inline static std::atomic<Index> next_{0xbea4eae3ad13f321ULL};\n\
    \    static constexpr Index step=0x9e3779b97f4a7c15ULL;\n    static Index hash(Index\
    \ x) {\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n        x=(x^(x>>27))*0x94d049bb133111ebULL;\n\
    \        return x^(x>>31);\n    }\n    Index random() { return hash(state_+=step);\
    \ }\n    static Index length(const Ptr& p) { return p?p->total:0; }\n    static\
    \ Index run_count(const Ptr& p) { return p?p->runs:0; }\n    static Best choose(Best\
    \ a,Best b) {\n        return a.len>b.len || (a.len==b.len && a.pos<b.pos)?a:b;\n\
    \    }\n    static void pull(Node& p) {\n        const auto l=length(p.left),right=l+p.len;\n\
    \        p.total=right+length(p.right);\n        p.runs=1+run_count(p.left)+run_count(p.right);\n\
    \        p.best={l,p.len};\n        if (p.left) p.best=choose(p.best,p.left->best);\n\
    \        if (p.right) p.best=choose(p.best,{right+p.right->best.pos,p.right->best.len});\n\
    \    }\n    Ptr node(const T& value,Index len) { return std::make_unique<Node>(value,len,random());\
    \ }\n    static Ptr join(Ptr a,Ptr b) {\n        if (!a || !b) return a?std::move(a):std::move(b);\n\
    \        if (a->priority>b->priority) {\n            a->right=join(std::move(a->right),std::move(b));\n\
    \            pull(*a); return a;\n        }\n        b->left=join(std::move(a),std::move(b->left));\n\
    \        pull(*b); return b;\n    }\n    static Ptr extract_first(Ptr& p) {\n\
    \        if (p->left) { auto t=extract_first(p->left); pull(*p); return t; }\n\
    \        auto t=std::move(p);\n        p=std::move(t->right);\n        pull(*t);\n\
    \        return t;\n    }\n    static Ptr extract_last(Ptr& p) {\n        if (p->right)\
    \ { auto t=extract_last(p->right); pull(*p); return t; }\n        auto t=std::move(p);\n\
    \        p=std::move(t->left);\n        pull(*t);\n        return t;\n    }\n\
    \    static const Node& edge(const Ptr& p,bool last) {\n        const auto* q=p.get();\n\
    \        while (const auto* child=last?q->right.get():q->left.get()) q=child;\n\
    \        return *q;\n    }\n    Ptr concat(Ptr a,Ptr b) {\n        if (!a || !b)\
    \ return a?std::move(a):std::move(b);\n        if (!eq_(edge(a,true).value,edge(b,false).value))\
    \ return join(std::move(a),std::move(b));\n        auto x=extract_last(a),y=extract_first(b);\n\
    \        auto middle=node(x->value,x->len+y->len);\n        return join(join(std::move(a),std::move(middle)),std::move(b));\n\
    \    }\n    static std::pair<const Node*,Index> locate(const Ptr& p,Index i) {\n\
    \        auto* x=p.get();\n        Index base=0;\n        while (x) {\n      \
    \      const auto l=base+length(x->left);\n            if (i<l) x=x->left.get();\n\
    \            else if (i-l<x->len) return {x,l};\n            else { base=l+x->len;\
    \ x=x->right.get(); }\n        }\n        return {};\n    }\n    // Split only\
    \ on a run boundary, so priorities are preserved.\n    static std::pair<Ptr,Ptr>\
    \ split_boundary(Ptr p,Index k) {\n        if (!p) return {};\n        const auto\
    \ l=length(p->left);\n        if (k<=l) {\n            auto [a,b]=split_boundary(std::move(p->left),k);\n\
    \            p->left=std::move(b); pull(*p);\n            return {std::move(a),std::move(p)};\n\
    \        }\n        auto [a,b]=split_boundary(std::move(p->right),k-l-p->len);\n\
    \        p->right=std::move(a); pull(*p);\n        return {std::move(p),std::move(b)};\n\
    \    }\n    std::pair<Ptr,Ptr> split(Ptr p,Index k) {\n        if (!k) return\
    \ {nullptr,std::move(p)};\n        if (k==length(p)) return {std::move(p),nullptr};\n\
    \        const auto start=locate(p,k).second;\n        auto [a,b]=split_boundary(std::move(p),start);\n\
    \        if (start==k) return {std::move(a),std::move(b)};\n        auto q=extract_first(b);\n\
    \        auto left=node(q->value,k-start),right=node(q->value,q->len-(k-start));\n\
    \        return {join(std::move(a),std::move(left)),join(std::move(right),std::move(b))};\n\
    \    }\n    static Best longest(const Ptr& p,Index start,Index l,Index r) {\n\
    \        if (!p || start>=r || start+p->total<=l) return {};\n        if (l<=start\
    \ && start+p->total<=r) return {start+p->best.pos,p->best.len};\n        const\
    \ auto a=start+length(p->left),b=a+p->len;\n        auto best=choose(longest(p->left,start,l,r),longest(p->right,b,l,r));\n\
    \        const auto s=std::max(a,l),t=std::min(b,r);\n        if (s<t) best=choose(best,{s,t-s});\n\
    \        return best;\n    }\n    template<class Emit>\n    static void visit(const\
    \ Ptr& p,Index start,Index l,Index r,Emit& emit) {\n        if (!p || start>=r\
    \ || start+p->total<=l) return;\n        const auto a=start+length(p->left),b=a+p->len;\n\
    \        visit(p->left,start,l,r,emit);\n        const auto s=std::max(a,l),t=std::min(b,r);\n\
    \        if (s<t) emit(s,t,p->value);\n        visit(p->right,b,l,r,emit);\n \
    \   }\n    void check(Index l,Index r) const {\n        if (l>r || r>size()) throw\
    \ std::out_of_range(\"run sequence interval\");\n    }\n    void check_growth(Index\
    \ count) const {\n        if (count>std::numeric_limits<Index>::max()-size())\
    \ throw std::length_error(\"run sequence length\");\n    }\npublic:\n    explicit\
    \ SpliceableRunSequence(Equal eq=Equal{})\n        :eq_(std::move(eq)),state_(hash(next_.fetch_add(step,std::memory_order_relaxed)))\
    \ {}\n    SpliceableRunSequence(Index count,const T& value,Equal eq=Equal{}):SpliceableRunSequence(std::move(eq))\
    \ {\n        if (count) root_=node(value,count);\n    }\n    Index size() const\
    \ { return length(root_); }\n    Index runs() const { return run_count(root_);\
    \ }\n    Run run_at(Index i) const {\n        if (i>=size()) throw std::out_of_range(\"\
    run sequence position\");\n        const auto [p,l]=locate(root_,i);\n       \
    \ return {l,l+p->len,p->value};\n    }\n    T at(Index i) const { return run_at(i).value;\
    \ }\n    void insert(Index i,Index count,const T& value) {\n        check(i,i);\
    \ check_growth(count);\n        if (!count) return;\n        auto m=node(value,count);\n\
    \        auto [a,b]=split(std::move(root_),i);\n        root_=concat(concat(std::move(a),std::move(m)),std::move(b));\n\
    \    }\n    SpliceableRunSequence cut(Index l,Index r) {\n        check(l,r);\n\
    \        SpliceableRunSequence result(eq_);\n        if (l==r) return result;\n\
    \        auto [ab,c]=split(std::move(root_),r);\n        auto [a,b]=split(std::move(ab),l);\n\
    \        result.root_=std::move(b);\n        root_=concat(std::move(a),std::move(c));\n\
    \        return result;\n    }\n    void erase(Index l,Index r) { (void)cut(l,r);\
    \ }\n    void fill(Index l,Index r,const T& x) {\n        check(l,r);\n      \
    \  if (l==r) return;\n        auto m=node(x,r-l);\n        auto [ab,c]=split(std::move(root_),r);\n\
    \        auto [a,b]=split(std::move(ab),l);\n        root_=concat(concat(std::move(a),std::move(m)),std::move(c));\n\
    \    }\n    // Both sequences must use the same equivalence relation.\n    void\
    \ splice(Index i,SpliceableRunSequence& other) {\n        if (this==&other) throw\
    \ std::invalid_argument(\"cannot splice into itself\");\n        check(i,i); check_growth(other.size());\n\
    \        if (!other.size()) return;\n        auto [a,b]=split(std::move(root_),i);\n\
    \        root_=concat(concat(std::move(a),std::move(other.root_)),std::move(b));\n\
    \    }\n    std::optional<Run> longest_run(Index l,Index r) const {\n        check(l,r);\n\
    \        if (l==r) return std::nullopt;\n        const auto q=longest(root_,0,l,r);\n\
    \        return Run{q.pos,q.pos+q.len,at(q.pos)};\n    }\n    template<class Emit>\n\
    \    void visit_runs(Index l,Index r,Emit emit) const {\n        check(l,r);\n\
    \        if (l<r) visit(root_,0,l,r,emit);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/SpliceableRunSequence.hpp
  requiredBy:
  - tests/daily_spliced_runs_and_thresholds.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/SpliceableRunSequence.hpp
layout: document
title: "\u540C\u5024\u306E\u9023\u7D9A\u533A\u9593\u3092\u5727\u7E2E\u3059\u308B\u5207\
  \u308A\u8CBC\u308A\u5217"
---

同じ値の繰り返しを含む列に、区間代入・削除・切り出し・別の列からの挿入が与えられる。
各照会時点で、指定位置の値または範囲内で同じ値が連続する区間を求める。

## API

- `SpliceableRunSequence<T,Equal>()`、`SpliceableRunSequence(count,value,equal)`：空の列または同じ値が続く列。
- `insert(i,count,value)`、`fill(l,r,value)`、`erase(l,r)`：繰り返しの挿入、区間代入、削除。区間は $[l,r)$。
- `cut(l,r)`：指定区間を元の列から取り出し、独立した列として返す。
- `splice(i,other)`：`other` の全体を位置 $i$ の直前に移す。末尾への挿入もでき、成功すれば `other` は空になる。同じ等値関係が必要で、その一致は検査しない。自己 splice は空の列でも std::invalid_argument。
- `at(i)`、`run_at(i)`：位置の値、またはその位置を含む最大の同値区間 `{l,r,value}`。
- `longest_run(l,r)`：区間内の最長同値連続区間、列全体の連続区間が照会境界をまたぐ場合は、照会区間との共通部分だけを使う。同じ長さなら左端が小さいもの。空なら `nullopt`。
- `visit_runs(l,r,emit)`：照会境界で切り詰めた同値区間を左から `emit(begin,end,value)` に渡す。コールバック内から元の列を変更しない。
- `size()`、`runs()`：要素数と、同値が途切れない連続区間の個数。

座標と長さは `uint64_t`。範囲外の添字・逆順区間は std::out_of_range、挿入後の長さが型の範囲を超える場合は std::length_error。値の等値関係を独自に指定した場合、同じとみなす値は一つの代表値に統合される。
長い同色区間や繰り返し列を、要素単位に展開せず移動できる。

## 計算量

操作対象の列の連続区間数の合計を $R$ とする。領域 $O(R)$。
長さ・区間数の照会は $O(1)$、切り貼り・照会・変更に必要な木操作は期待 $O(\log(R+2))$。
変更で捨てる区間の解放は個数に比例し、生成された区間数に対して償却できる。
列挙は出力件数を $K$ として期待 $O(\log(R+2)+K)$。
値の操作は定数時間とする。木が偏る場合は最悪 $O(R)$。
