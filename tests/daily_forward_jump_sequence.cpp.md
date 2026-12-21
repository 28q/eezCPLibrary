---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/ForwardJumpSequence.hpp
    title: "\u70B9\u5909\u66F4\u3064\u304D\u524D\u9032\u30B8\u30E3\u30F3\u30D7\u306E\
      \u533A\u9593\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/ForwardJumpSequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/ForwardJumpSequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T,class Op>\nclass ForwardJumpSequence\
    \ {\n    using Index = std::size_t;\n    struct Shortcut {\n        Index destination,last,steps;\n\
    \        T aggregate;\n    };\n\npublic:\n    struct Walk {\n        Index destination,steps;\n\
    \        std::optional<Index> last_source;\n        T aggregate;\n    };\n\n \
    \   ForwardJumpSequence(std::vector<Index> next,std::vector<T> label,Op op,T identity,\n\
    \                        Index block_size = 0)\n        : next_(std::move(next)),label_(std::move(label)),op_(std::move(op)),\n\
    \          identity_(std::move(identity)),width_(block_size ? block_size : default_width(size()))\
    \ {\n        if (label_.size() != size()) throw std::invalid_argument(\"ForwardJumpSequence\
    \ labels size\");\n        for (Index i = 0; i < size(); ++i) validate_edge(i,next_[i]);\n\
    \        jump_.resize(size(),Shortcut{0,0,0,identity_});\n        for (Index start\
    \ = 0; start < size();) {\n            const Index stop = start+std::min(size()-start,width_);\n\
    \            rebuild(start,stop);\n            start = stop;\n        }\n    }\n\
    \n    Index size() const { return next_.size(); }\n    Index next(Index i) const\
    \ { return next_.at(i); }\n    decltype(auto) label(Index i) const { return label_.at(i);\
    \ }\n\n    void set(Index i,Index j,T value) {\n        validate_edge(i,j);\n\
    \        next_[i] = j;\n        label_[i] = std::move(value);\n        rebuild_block(i);\n\
    \    }\n\n    void set_next(Index i,Index j) {\n        validate_edge(i,j);\n\
    \        if (next_[i] == j) return;\n        next_[i] = j;\n        rebuild_block(i);\n\
    \    }\n\n    void set_label(Index i,T value) {\n        label_.at(i) = std::move(value);\n\
    \        rebuild_block(i);\n    }\n\n    Walk walk(Index start,std::uint64_t steps)\
    \ const {\n        validate_start(start);\n        Walk answer{start,0,std::nullopt,identity_};\n\
    \        while (steps && answer.destination != size()) {\n            const auto&\
    \ q = jump_[answer.destination];\n            if (q.steps <= steps) {\n      \
    \          steps -= q.steps;\n                append(answer,q);\n            }\
    \ else {\n                // Once a full shortcut is too long, the walk ends in\
    \ this block.\n                for (std::uint64_t j = 0; j < steps; ++j) step(answer);\n\
    \                break;\n            }\n        }\n        return answer;\n  \
    \  }\n\n    Walk exit(Index start,Index limit) const {\n        validate_start(start);\n\
    \        validate_start(limit);\n        Walk answer{start,0,std::nullopt,identity_};\n\
    \        while (answer.destination < limit) {\n            const auto i = answer.destination;\n\
    \            if (block_end(i) <= limit) append(answer,jump_[i]);\n           \
    \ else step(answer);\n        }\n        return answer;\n    }\n\n    template<class\
    \ Pred>\n    Walk max_prefix(Index start,Pred accept) const {\n        validate_start(start);\n\
    \        if (!std::invoke(accept,identity_)) throw std::invalid_argument(\"ForwardJumpSequence\
    \ predicate identity\");\n        Walk answer{start,0,std::nullopt,identity_};\n\
    \        while (answer.destination != size()) {\n            const auto i = answer.destination;\n\
    \            const auto& q = jump_[i];\n            T next = std::invoke(op_,answer.aggregate,q.aggregate);\n\
    \            if (std::invoke(accept,next)) {\n                answer.aggregate\
    \ = std::move(next);\n                answer.destination = q.destination;\n  \
    \              answer.steps += q.steps;\n                answer.last_source =\
    \ q.last;\n            } else {\n                const auto stop = block_end(i);\n\
    \                while (answer.destination < stop) {\n                    const\
    \ auto source = answer.destination;\n                    next = std::invoke(op_,answer.aggregate,label_[source]);\n\
    \                    if (!std::invoke(accept,next)) return answer;\n         \
    \           answer.aggregate = std::move(next);\n                    answer.destination\
    \ = next_[source];\n                    ++answer.steps;\n                    answer.last_source\
    \ = source;\n                }\n            }\n        }\n        return answer;\n\
    \    }\n\nprivate:\n    std::vector<Index> next_;\n    std::vector<T> label_;\n\
    \    Op op_;\n    T identity_;\n    Index width_;\n    std::vector<Shortcut> jump_;\n\
    \n    static Index default_width(Index n) {\n        Index s = 1;\n        while\
    \ (s < n/s) ++s;\n        return s;\n    }\n\n    Index block_end(Index i) const\
    \ {\n        const Index start = i-i%width_;\n        return start+std::min(size()-start,width_);\n\
    \    }\n\n    void validate_edge(Index i,Index j) const {\n        if (i >= size()\
    \ || j <= i || j > size()) throw std::out_of_range(\"ForwardJumpSequence edge\"\
    );\n    }\n\n    void validate_start(Index i) const {\n        if (i > size())\
    \ throw std::out_of_range(\"ForwardJumpSequence position\");\n    }\n\n    void\
    \ rebuild(Index start,Index stop) {\n        for (Index i = stop; i != start;)\
    \ {\n            --i;\n            const Index j = next_[i];\n            if (j\
    \ >= stop) jump_[i] = {j,i,1,label_[i]};\n            else {\n               \
    \ const auto& q = jump_[j];\n                jump_[i] = {q.destination,q.last,q.steps+1,std::invoke(op_,label_[i],q.aggregate)};\n\
    \            }\n        }\n    }\n\n    void rebuild_block(Index i) { rebuild(i-i%width_,block_end(i));\
    \ }\n\n    void step(Walk& out) const {\n        const Index i = out.destination;\n\
    \        out.aggregate = std::invoke(op_,out.aggregate,label_[i]);\n        out.destination\
    \ = next_[i];\n        ++out.steps;\n        out.last_source = i;\n    }\n\n \
    \   void append(Walk& out,const Shortcut& q) const {\n        out.aggregate =\
    \ std::invoke(op_,out.aggregate,q.aggregate);\n        out.destination = q.destination;\n\
    \        out.steps += q.steps;\n        out.last_source = q.last;\n    }\n};\n\
    \n} // namespace eez::daily\n#line 3 \"tests/daily_forward_jump_sequence.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_forward_jump_sequence.cpp\"\n#include\
    \ <limits>\n#include <numeric>\n#line 9 \"tests/daily_forward_jump_sequence.cpp\"\
    \n#include <random>\n#line 11 \"tests/daily_forward_jump_sequence.cpp\"\n\nusing\
    \ eez::daily::ForwardJumpSequence;\nusing I = std::size_t;\nusing U = std::uint64_t;\n\
    \nstruct Label {\n    U multiplier, offset, cost;\n};\nconstexpr U mod = 65521;\n\
    constexpr Label identity{1,0,0};\nauto compose = [](const Label& a,const Label&\
    \ b) {\n    return Label{a.multiplier*b.multiplier%mod,\n        (b.multiplier*a.offset+b.offset)%mod,a.cost+b.cost};\n\
    };\n\ntemplate<class Walk>\nvoid verify(const Walk& result,const std::vector<I>&\
    \ to,const std::vector<Label>& a,\n            I start,U steps,I limit,U budget)\
    \ {\n    I count = 0;\n    std::optional<I> last;\n    U cost = 0, v0 = 0, v1\
    \ = 1;\n    auto i = start;\n    while (i < to.size() && i < limit && count <\
    \ steps && a[i].cost <= budget-cost) {\n        const auto& x = a[i];\n      \
    \  v0 = (x.multiplier*v0+x.offset)%mod;\n        v1 = (x.multiplier*v1+x.offset)%mod;\n\
    \        cost += x.cost;\n        ++count;\n        last = i;\n        i = to[i];\n\
    \    }\n    assert(result.destination == i && result.last_source == last && result.steps\
    \ == count);\n    assert(result.aggregate.cost == cost);\n    assert(result.aggregate.offset\
    \ == v0);\n    assert(result.aggregate.multiplier == (mod+v1-v0)%mod);\n}\n\n\
    int main() {\n    constexpr auto inf = std::numeric_limits<U>::max();\n    std::mt19937_64\
    \ gen(5484952);\n    for (unsigned t = 0; t < 900; ++t) {\n        const I n =\
    \ t%140;\n        std::vector<I> next(n);\n        std::vector<Label> a(n);\n\
    \        const auto label = [&]() { return Label{gen()%mod,gen()%mod,gen()%16};\
    \ };\n        const auto destination = [&](I i) { return std::min(n,i+1+static_cast<I>(gen()%9));\
    \ };\n        for (I i = 0; i < n; ++i) next[i] = destination(i),a[i] = label();\n\
    \        ForwardJumpSequence ds(next,a,compose,identity,t%29);\n        for (unsigned\
    \ q = 0; q < 100; ++q) {\n            if (n && q%2 == 0) {\n                const\
    \ I i = gen()%n;\n                if (q%6 == 0) ds.set(i,next[i]=destination(i),a[i]=label());\n\
    \                else if (q%6 == 2) ds.set_next(i,next[i]=destination(i));\n \
    \               else ds.set_label(i,a[i]=label());\n                assert(ds.next(i)\
    \ == next[i] && ds.label(i).offset == a[i].offset);\n            }\n         \
    \   const I s = gen()%(n+1), limit = (q%3 == 0 ? n : gen()%(n+1));\n         \
    \   const U length = (q%5 == 0 ? inf : gen()%32), budget = gen()%127;\n      \
    \      verify(ds.walk(s,length),next,a,s,length,n,inf);\n            verify(ds.exit(s,limit),next,a,s,inf,limit,inf);\n\
    \            verify(ds.max_prefix(s,[=](const auto& x){return x.cost <= budget;}),\n\
    \                   next,a,s,inf,n,budget);\n        }\n    }\n\n    constexpr\
    \ I n = 210000;\n    std::vector<I> next(n);\n    std::iota(next.begin(),next.end(),I{1});\n\
    \    std::vector<U> values(n,2);\n    ForwardJumpSequence chain(next,values,std::plus<U>{},U{0});\n\
    \    auto full = chain.walk(0,inf);\n    assert(full.destination == n && full.steps\
    \ == n && full.last_source == n-1);\n    assert(full.aggregate == 2*n);\n    auto\
    \ until = chain.exit(1,n/2);\n    assert(until.last_source == n/2-1 && until.aggregate\
    \ == n-2);\n    chain.set(n/3,n,4);\n    full = chain.exit(0,n/2);\n    assert(full.destination\
    \ == n && full.steps == n/3+1 && full.aggregate == 2*(n/3)+4);\n    auto budget\
    \ = chain.max_prefix(0,[](U s){return s <= 2*(n/3)+3;});\n    assert(budget.destination\
    \ == n/3 && budget.steps == n/3 && budget.last_source == n/3-1);\n    assert(!chain.walk(n,5).last_source);\n\
    \    try { chain.set_next(0,0); assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n    try { (void)chain.max_prefix(0,[](U){return false;}); assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)chain.exit(0,n+1);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n\n    const ForwardJumpSequence\
    \ bool_labels(std::vector<I>{1,2},std::vector<bool>{true,false},\n           \
    \                               std::logical_and<bool>{},true);\n    assert(bool_labels.label(0)\
    \ && !bool_labels.walk(0,2).aggregate);\n}\n"
  code: "#include \"../daily/data-structure/ForwardJumpSequence.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <random>\n#include <vector>\n\
    \nusing eez::daily::ForwardJumpSequence;\nusing I = std::size_t;\nusing U = std::uint64_t;\n\
    \nstruct Label {\n    U multiplier, offset, cost;\n};\nconstexpr U mod = 65521;\n\
    constexpr Label identity{1,0,0};\nauto compose = [](const Label& a,const Label&\
    \ b) {\n    return Label{a.multiplier*b.multiplier%mod,\n        (b.multiplier*a.offset+b.offset)%mod,a.cost+b.cost};\n\
    };\n\ntemplate<class Walk>\nvoid verify(const Walk& result,const std::vector<I>&\
    \ to,const std::vector<Label>& a,\n            I start,U steps,I limit,U budget)\
    \ {\n    I count = 0;\n    std::optional<I> last;\n    U cost = 0, v0 = 0, v1\
    \ = 1;\n    auto i = start;\n    while (i < to.size() && i < limit && count <\
    \ steps && a[i].cost <= budget-cost) {\n        const auto& x = a[i];\n      \
    \  v0 = (x.multiplier*v0+x.offset)%mod;\n        v1 = (x.multiplier*v1+x.offset)%mod;\n\
    \        cost += x.cost;\n        ++count;\n        last = i;\n        i = to[i];\n\
    \    }\n    assert(result.destination == i && result.last_source == last && result.steps\
    \ == count);\n    assert(result.aggregate.cost == cost);\n    assert(result.aggregate.offset\
    \ == v0);\n    assert(result.aggregate.multiplier == (mod+v1-v0)%mod);\n}\n\n\
    int main() {\n    constexpr auto inf = std::numeric_limits<U>::max();\n    std::mt19937_64\
    \ gen(5484952);\n    for (unsigned t = 0; t < 900; ++t) {\n        const I n =\
    \ t%140;\n        std::vector<I> next(n);\n        std::vector<Label> a(n);\n\
    \        const auto label = [&]() { return Label{gen()%mod,gen()%mod,gen()%16};\
    \ };\n        const auto destination = [&](I i) { return std::min(n,i+1+static_cast<I>(gen()%9));\
    \ };\n        for (I i = 0; i < n; ++i) next[i] = destination(i),a[i] = label();\n\
    \        ForwardJumpSequence ds(next,a,compose,identity,t%29);\n        for (unsigned\
    \ q = 0; q < 100; ++q) {\n            if (n && q%2 == 0) {\n                const\
    \ I i = gen()%n;\n                if (q%6 == 0) ds.set(i,next[i]=destination(i),a[i]=label());\n\
    \                else if (q%6 == 2) ds.set_next(i,next[i]=destination(i));\n \
    \               else ds.set_label(i,a[i]=label());\n                assert(ds.next(i)\
    \ == next[i] && ds.label(i).offset == a[i].offset);\n            }\n         \
    \   const I s = gen()%(n+1), limit = (q%3 == 0 ? n : gen()%(n+1));\n         \
    \   const U length = (q%5 == 0 ? inf : gen()%32), budget = gen()%127;\n      \
    \      verify(ds.walk(s,length),next,a,s,length,n,inf);\n            verify(ds.exit(s,limit),next,a,s,inf,limit,inf);\n\
    \            verify(ds.max_prefix(s,[=](const auto& x){return x.cost <= budget;}),\n\
    \                   next,a,s,inf,n,budget);\n        }\n    }\n\n    constexpr\
    \ I n = 210000;\n    std::vector<I> next(n);\n    std::iota(next.begin(),next.end(),I{1});\n\
    \    std::vector<U> values(n,2);\n    ForwardJumpSequence chain(next,values,std::plus<U>{},U{0});\n\
    \    auto full = chain.walk(0,inf);\n    assert(full.destination == n && full.steps\
    \ == n && full.last_source == n-1);\n    assert(full.aggregate == 2*n);\n    auto\
    \ until = chain.exit(1,n/2);\n    assert(until.last_source == n/2-1 && until.aggregate\
    \ == n-2);\n    chain.set(n/3,n,4);\n    full = chain.exit(0,n/2);\n    assert(full.destination\
    \ == n && full.steps == n/3+1 && full.aggregate == 2*(n/3)+4);\n    auto budget\
    \ = chain.max_prefix(0,[](U s){return s <= 2*(n/3)+3;});\n    assert(budget.destination\
    \ == n/3 && budget.steps == n/3 && budget.last_source == n/3-1);\n    assert(!chain.walk(n,5).last_source);\n\
    \    try { chain.set_next(0,0); assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n    try { (void)chain.max_prefix(0,[](U){return false;}); assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)chain.exit(0,n+1);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n\n    const ForwardJumpSequence\
    \ bool_labels(std::vector<I>{1,2},std::vector<bool>{true,false},\n           \
    \                               std::logical_and<bool>{},true);\n    assert(bool_labels.label(0)\
    \ && !bool_labels.walk(0,2).aggregate);\n}\n"
  dependsOn:
  - daily/data-structure/ForwardJumpSequence.hpp
  isVerificationFile: false
  path: tests/daily_forward_jump_sequence.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_forward_jump_sequence.cpp
layout: document
redirect_from:
- /library/tests/daily_forward_jump_sequence.cpp
- /library/tests/daily_forward_jump_sequence.cpp.html
title: tests/daily_forward_jump_sequence.cpp
---
