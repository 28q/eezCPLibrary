---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/weighted_interval_overlap.cpp
    title: benchmarks/weighted_interval_overlap.cpp
  - icon: ':warning:'
    path: tests/weighted_interval_overlap.cpp
    title: tests/weighted_interval_overlap.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/WeightedIntervalOverlap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/WeightedIntervalOverlap.hpp
  bundledCode: "#line 2 \"fast/optimization/WeightedIntervalOverlap.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/WeightedIntervalOverlap.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nnamespace weighted_overlap {\nusing\
    \ Coord = std::int64_t;\nusing Wide = __int128_t;\nusing Id = std::size_t;\ninline\
    \ constexpr Id no_record = std::numeric_limits<Id>::max();\nstruct Interval {\
    \ Coord l, r; };  // half-open\nstruct WeightedInterval { Coord l, r, weight;\
    \ };\nstruct Result {\n    Wide score;\n    Id record;\n    Interval overlap;\
    \  // [0,0) when score is zero\n};\n\nnamespace detail {\ninline void consider(Result&\
    \ best, std::span<const WeightedInterval> a, Interval q, Id id) {\n    if (id\
    \ == no_record) return;\n    const auto& v = a[id];\n    const Interval overlap{std::max(v.l,q.l),std::min(v.r,q.r)};\n\
    \    if (overlap.l >= overlap.r || !v.weight) return;\n    const Wide score =\
    \ (Wide(overlap.r)-overlap.l)*v.weight;\n    if (score > best.score || (score\
    \ == best.score && id < best.record))\n        best={score,id,overlap};\n}\n\n\
    struct Line {\n    Id id=no_record;\n    int slope=0;  // -1, 0, +1, times the\
    \ record's weight\n};\n\n// No intercepts, no coordinate negation. Even outside\
    \ applicable intervals,\n// each anchored product fits Wide over the entire signed\
    \ 64-bit domain.\nclass LineMax {\n    std::vector<Coord> x_;\n    std::vector<Line>\
    \ tree_;\n    std::span<const WeightedInterval> a_;\n    Wide value(Line f,Coord\
    \ x) const {\n        const auto& r=a_[f.id];\n        return Wide(r.weight)*(f.slope<0\
    \ ? Wide(r.r)-x :\n               f.slope>0 ? Wide(x)-r.l : Wide(r.r)-r.l);\n\
    \    }\n    bool better(Line a,Line b,Coord x) const {\n        if(a.id==no_record)\
    \ return false;\n        if(b.id==no_record) return true;\n        const Wide\
    \ u=value(a,x), v=value(b,x);\n        return u!=v ? u>v : a.id<b.id;\n    }\n\
    \    void full(Id p,Id l,Id r,Line x) {\n        if(tree_[p].id==no_record) {\
    \ tree_[p]=x; return; }\n        const Id mid=l+(r-l)/2;\n        const bool left=better(x,tree_[p],x_[l]),\
    \ middle=better(x,tree_[p],x_[mid]);\n        if(middle) std::swap(x,tree_[p]);\n\
    \        if(r-l==1) return;\n        if(left!=middle) full(2*p,l,mid,x);\n   \
    \     else if(better(x,tree_[p],x_[r-1])) full(2*p+1,mid,r,x);\n    }\n    void\
    \ add(Id p,Id l,Id r,Id lo,Id hi,Line x) {\n        if(lo<=l && r<=hi) { full(p,l,r,x);\
    \ return; }\n        const Id mid=l+(r-l)/2;\n        if(lo<mid) add(2*p,l,mid,lo,hi,x);\n\
    \        if(hi>mid) add(2*p+1,mid,r,lo,hi,x);\n    }\npublic:\n    LineMax(std::span<const\
    \ WeightedInterval> a,std::vector<Coord> x):x_(std::move(x)),a_(a) {\n       \
    \ std::sort(x_.begin(),x_.end());\n        x_.erase(std::unique(x_.begin(),x_.end()),x_.end());\n\
    \        if(x_.size()>tree_.max_size()/4) throw std::length_error(\"weighted overlap\
    \ index size\");\n        tree_.resize(4*x_.size());\n    }\n    Id rank(Coord\
    \ x) const {\n        return std::lower_bound(x_.begin(),x_.end(),x)-x_.begin();\n\
    \    }\n    Id size() const { return x_.size(); }\n    void add(Id l,Id r,Line\
    \ x) { if(l<r) add(1,0,x_.size(),l,r,x); }\n    Id query(Coord at) const {\n \
    \       const Id idx=rank(at);\n        Line best;\n        for(Id p=1,l=0,r=x_.size();;)\
    \ {\n            if(better(tree_[p],best,at)) best=tree_[p];\n            if(r-l==1)\
    \ return best.id;\n            const Id mid=l+(r-l)/2;\n            if(idx<mid)\
    \ { p*=2; r=mid; }\n            else { p=2*p+1; l=mid; }\n        }\n    }\n};\n\
    \ninline void sweep(std::span<const WeightedInterval> a,std::span<const Interval>\
    \ q,\n                  std::vector<Id>& records,std::vector<Id>& questions,std::vector<Result>&\
    \ out,\n                  bool by_right) {\n    std::vector<Coord> coords;\n \
    \   coords.reserve(questions.size());\n    for(Id i:questions) coords.push_back(by_right?q[i].l:q[i].r);\n\
    \    LineMax tree(a,std::move(coords));\n    std::sort(records.begin(),records.end(),[&](Id\
    \ i,Id j) { return by_right?a[i].r<a[j].r:a[i].l>a[j].l; });\n    std::sort(questions.begin(),questions.end(),[&](Id\
    \ i,Id j) { return by_right?q[i].r<q[j].r:q[i].l>q[j].l; });\n    Id t=0;\n  \
    \  for(Id i:questions) {\n        while(t<records.size() && (by_right?a[records[t]].r<=q[i].r:a[records[t]].l>=q[i].l))\
    \ {\n            const Id j=records[t++];\n            const Id l=tree.rank(a[j].l),\
    \ r=tree.rank(a[j].r);\n            if(by_right) {\n                tree.add(0,l,{j,0});\n\
    \                tree.add(l,r,{j,-1});\n            } else {\n               \
    \ tree.add(l,r,{j,1});\n                tree.add(r,tree.size(),{j,0});\n     \
    \       }\n        }\n        consider(out[i],a,q[i],tree.query(by_right?q[i].l:q[i].r));\n\
    \    }\n}\n\ninline long double sweep_work(Id a,Id q) {\n    const long double\
    \ lg=std::bit_width(q);\n    return 4*lg*(a*lg+q) + 4.L*q*std::bit_width(a);\n\
    }\n\ninline void cover(std::span<const WeightedInterval> a,std::span<const Interval>\
    \ q,\n                  std::vector<Id>& records,std::vector<Id>& questions,std::vector<Result>&\
    \ out) {\n    std::vector<Coord> ends;\n    ends.reserve(records.size());\n  \
    \  for(Id i:records) ends.push_back(a[i].r);\n    std::sort(ends.begin(),ends.end());\n\
    \    ends.erase(std::unique(ends.begin(),ends.end()),ends.end());\n    auto rank=[&](Coord\
    \ x) -> Id { return ends.end()-std::lower_bound(ends.begin(),ends.end(),x); };\n\
    \    auto best=[&](Id x,Id y) {\n        if(x==no_record) return y;\n        if(y==no_record)\
    \ return x;\n        if(a[x].weight!=a[y].weight) return a[x].weight>a[y].weight?x:y;\n\
    \        return std::min(x,y);\n    };\n    std::vector<Id> tree(ends.size()+1,no_record);\n\
    \    std::sort(records.begin(),records.end(),[&](Id x,Id y) { return a[x].l<a[y].l;\
    \ });\n    std::sort(questions.begin(),questions.end(),[&](Id x,Id y) { return\
    \ q[x].l<q[y].l; });\n    Id at=0;\n    for(Id i:questions) {\n        while(at<records.size()\
    \ && a[records[at]].l<=q[i].l) {\n            const Id j=records[at++];\n    \
    \        for(Id p=rank(a[j].r);p<tree.size();p+=p&(~p+1)) tree[p]=best(tree[p],j);\n\
    \        }\n        Id candidate=no_record;\n        for(Id p=rank(q[i].r);p;p&=p-1)\
    \ candidate=best(candidate,tree[p]);\n        consider(out[i],a,q[i],candidate);\n\
    \    }\n}\n}  // namespace detail\n\n// For each query, maximize weight * length(record\
    \ intersect query).\n// Ties for positive maxima go to the earliest record. Empty\
    \ results have no witness.\ninline std::vector<Result> maximum(std::span<const\
    \ WeightedInterval> records,\n                                   std::span<const\
    \ Interval> queries) {\n    std::vector<Result> ans(queries.size(),Result{0,no_record,{0,0}});\n\
    \    std::vector<Id> a,q;\n    for(Id i=0;i<records.size();++i) {\n        const\
    \ auto& r=records[i];\n        if(r.l>r.r || r.weight<0) throw std::invalid_argument(\"\
    invalid weighted interval\");\n        if(r.l!=r.r && r.weight) a.push_back(i);\n\
    \    }\n    for(Id i=0;i<queries.size();++i) {\n        if(queries[i].l>queries[i].r)\
    \ throw std::invalid_argument(\"invalid overlap query\");\n        if(queries[i].l!=queries[i].r)\
    \ q.push_back(i);\n    }\n    if(a.empty() || q.empty()) return ans;\n    const\
    \ long double dense=static_cast<long double>(a.size())*q.size();\n    if(dense<=detail::sweep_work(a.size(),q.size()))\
    \ {\n        for(Id i:q) for(Id j:a) detail::consider(ans[i],records,queries[i],j);\n\
    \    } else {\n        detail::sweep(records,queries,a,q,ans,true);\n        detail::sweep(records,queries,a,q,ans,false);\n\
    \        detail::cover(records,queries,a,q,ans);\n    }\n    return ans;\n}\n\n\
    // Each query must be a subrange of [0,heights.size()). The witness record is\n\
    // an index attaining the minimum height of the selected rectangle.\ninline std::vector<Result>\
    \ histogram(std::span<const Coord> heights,\n                                \
    \     std::span<const Interval> queries) {\n    const Id n=heights.size();\n \
    \   if(n>Id(std::numeric_limits<Coord>::max())) throw std::length_error(\"histogram\
    \ size\");\n    long double cells=0;\n    Id active=0;\n    for(const auto& q:queries)\
    \ {\n        if(q.l<0 || q.l>q.r || static_cast<std::uint64_t>(q.r)>n)\n     \
    \       throw std::out_of_range(\"histogram query\");\n        if(q.l!=q.r) {\
    \ cells+=q.r-q.l; ++active; }\n    }\n    for(Coord h:heights) if(h<0) throw std::invalid_argument(\"\
    negative histogram height\");\n    if(cells<=std::min(static_cast<long double>(n)*active,detail::sweep_work(n,active)))\
    \ {\n        // For short ranges (or very few queries), don't build the global\
    \ solver.\n        std::vector<Result> out;\n        out.reserve(queries.size());\n\
    \        std::vector<Id> stack;\n        for(const auto& q:queries) {\n      \
    \      const Id end=Id(q.r), start=Id(q.l);\n            Result best{0,no_record,{0,0}};\n\
    \            stack.clear();\n            for(Id i=start;;++i) {\n            \
    \    while(!stack.empty() && (i==end || heights[stack.back()]>heights[i])) {\n\
    \                    const Id j=stack.back(); stack.pop_back();\n            \
    \        const Id low=stack.empty()?start:stack.back()+1;\n                  \
    \  const Wide score=Wide(i-low)*heights[j];\n                    if(score>best.score\
    \ || (score && score==best.score && j<best.record))\n                        best={score,j,{Coord(low),Coord(i)}};\n\
    \                }\n                if(i==end) break;\n                stack.push_back(i);\n\
    \            }\n            out.push_back(best);\n        }\n        return out;\n\
    \    }\n    std::vector<WeightedInterval> a(n);\n    std::vector<Id> stack;\n\
    \    for(Id i=0;i<n;++i) {\n        while(!stack.empty() && heights[stack.back()]>=heights[i])\
    \ stack.pop_back();\n        a[i]={stack.empty()?0:Coord(stack.back())+1,Coord(n),heights[i]};\n\
    \        stack.push_back(i);\n    }\n    stack.clear();\n    for(Id i=n;i--;)\
    \ {\n        while(!stack.empty() && heights[stack.back()]>=heights[i]) stack.pop_back();\n\
    \        if(!stack.empty()) a[i].r=Coord(stack.back());\n        stack.push_back(i);\n\
    \    }\n    auto answer=maximum(a,queries);\n    // A clipped span can omit its\
    \ original bar, even though some bar inside\n    // still attains its minimum\
    \ (or else the rectangle is not optimal).\n    std::vector<Id> min_at;\n    if(n>min_at.max_size()/2)\
    \ throw std::length_error(\"histogram witness size\");\n    min_at.resize(2*n);\n\
    \    auto best=[&](Id x,Id y) {\n        if(x==no_record) return y;\n        if(y==no_record)\
    \ return x;\n        if(heights[x]!=heights[y]) return heights[x]<heights[y]?x:y;\n\
    \        return std::min(x,y);\n    };\n    for(Id i=0;i<n;++i) min_at[n+i]=i;\n\
    \    for(Id i=n;i-- > 1;) min_at[i]=best(min_at[2*i],min_at[2*i+1]);\n    for(auto&\
    \ v:answer) if(v.score) {\n        Id l=Id(v.overlap.l)+n,r=Id(v.overlap.r)+n;\n\
    \        Id i=no_record;\n        for(;l<r;l/=2,r/=2) {\n            if(l&1) i=best(i,min_at[l++]);\n\
    \            if(r&1) i=best(i,min_at[--r]);\n        }\n        v.record=i;\n\
    \    }\n    return answer;\n}\n}  // namespace weighted_overlap\n}  // namespace\
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/WeightedIntervalOverlap.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/WeightedIntervalOverlap.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\nnamespace weighted_overlap {\nusing\
    \ Coord = std::int64_t;\nusing Wide = __int128_t;\nusing Id = std::size_t;\ninline\
    \ constexpr Id no_record = std::numeric_limits<Id>::max();\nstruct Interval {\
    \ Coord l, r; };  // half-open\nstruct WeightedInterval { Coord l, r, weight;\
    \ };\nstruct Result {\n    Wide score;\n    Id record;\n    Interval overlap;\
    \  // [0,0) when score is zero\n};\n\nnamespace detail {\ninline void consider(Result&\
    \ best, std::span<const WeightedInterval> a, Interval q, Id id) {\n    if (id\
    \ == no_record) return;\n    const auto& v = a[id];\n    const Interval overlap{std::max(v.l,q.l),std::min(v.r,q.r)};\n\
    \    if (overlap.l >= overlap.r || !v.weight) return;\n    const Wide score =\
    \ (Wide(overlap.r)-overlap.l)*v.weight;\n    if (score > best.score || (score\
    \ == best.score && id < best.record))\n        best={score,id,overlap};\n}\n\n\
    struct Line {\n    Id id=no_record;\n    int slope=0;  // -1, 0, +1, times the\
    \ record's weight\n};\n\n// No intercepts, no coordinate negation. Even outside\
    \ applicable intervals,\n// each anchored product fits Wide over the entire signed\
    \ 64-bit domain.\nclass LineMax {\n    std::vector<Coord> x_;\n    std::vector<Line>\
    \ tree_;\n    std::span<const WeightedInterval> a_;\n    Wide value(Line f,Coord\
    \ x) const {\n        const auto& r=a_[f.id];\n        return Wide(r.weight)*(f.slope<0\
    \ ? Wide(r.r)-x :\n               f.slope>0 ? Wide(x)-r.l : Wide(r.r)-r.l);\n\
    \    }\n    bool better(Line a,Line b,Coord x) const {\n        if(a.id==no_record)\
    \ return false;\n        if(b.id==no_record) return true;\n        const Wide\
    \ u=value(a,x), v=value(b,x);\n        return u!=v ? u>v : a.id<b.id;\n    }\n\
    \    void full(Id p,Id l,Id r,Line x) {\n        if(tree_[p].id==no_record) {\
    \ tree_[p]=x; return; }\n        const Id mid=l+(r-l)/2;\n        const bool left=better(x,tree_[p],x_[l]),\
    \ middle=better(x,tree_[p],x_[mid]);\n        if(middle) std::swap(x,tree_[p]);\n\
    \        if(r-l==1) return;\n        if(left!=middle) full(2*p,l,mid,x);\n   \
    \     else if(better(x,tree_[p],x_[r-1])) full(2*p+1,mid,r,x);\n    }\n    void\
    \ add(Id p,Id l,Id r,Id lo,Id hi,Line x) {\n        if(lo<=l && r<=hi) { full(p,l,r,x);\
    \ return; }\n        const Id mid=l+(r-l)/2;\n        if(lo<mid) add(2*p,l,mid,lo,hi,x);\n\
    \        if(hi>mid) add(2*p+1,mid,r,lo,hi,x);\n    }\npublic:\n    LineMax(std::span<const\
    \ WeightedInterval> a,std::vector<Coord> x):x_(std::move(x)),a_(a) {\n       \
    \ std::sort(x_.begin(),x_.end());\n        x_.erase(std::unique(x_.begin(),x_.end()),x_.end());\n\
    \        if(x_.size()>tree_.max_size()/4) throw std::length_error(\"weighted overlap\
    \ index size\");\n        tree_.resize(4*x_.size());\n    }\n    Id rank(Coord\
    \ x) const {\n        return std::lower_bound(x_.begin(),x_.end(),x)-x_.begin();\n\
    \    }\n    Id size() const { return x_.size(); }\n    void add(Id l,Id r,Line\
    \ x) { if(l<r) add(1,0,x_.size(),l,r,x); }\n    Id query(Coord at) const {\n \
    \       const Id idx=rank(at);\n        Line best;\n        for(Id p=1,l=0,r=x_.size();;)\
    \ {\n            if(better(tree_[p],best,at)) best=tree_[p];\n            if(r-l==1)\
    \ return best.id;\n            const Id mid=l+(r-l)/2;\n            if(idx<mid)\
    \ { p*=2; r=mid; }\n            else { p=2*p+1; l=mid; }\n        }\n    }\n};\n\
    \ninline void sweep(std::span<const WeightedInterval> a,std::span<const Interval>\
    \ q,\n                  std::vector<Id>& records,std::vector<Id>& questions,std::vector<Result>&\
    \ out,\n                  bool by_right) {\n    std::vector<Coord> coords;\n \
    \   coords.reserve(questions.size());\n    for(Id i:questions) coords.push_back(by_right?q[i].l:q[i].r);\n\
    \    LineMax tree(a,std::move(coords));\n    std::sort(records.begin(),records.end(),[&](Id\
    \ i,Id j) { return by_right?a[i].r<a[j].r:a[i].l>a[j].l; });\n    std::sort(questions.begin(),questions.end(),[&](Id\
    \ i,Id j) { return by_right?q[i].r<q[j].r:q[i].l>q[j].l; });\n    Id t=0;\n  \
    \  for(Id i:questions) {\n        while(t<records.size() && (by_right?a[records[t]].r<=q[i].r:a[records[t]].l>=q[i].l))\
    \ {\n            const Id j=records[t++];\n            const Id l=tree.rank(a[j].l),\
    \ r=tree.rank(a[j].r);\n            if(by_right) {\n                tree.add(0,l,{j,0});\n\
    \                tree.add(l,r,{j,-1});\n            } else {\n               \
    \ tree.add(l,r,{j,1});\n                tree.add(r,tree.size(),{j,0});\n     \
    \       }\n        }\n        consider(out[i],a,q[i],tree.query(by_right?q[i].l:q[i].r));\n\
    \    }\n}\n\ninline long double sweep_work(Id a,Id q) {\n    const long double\
    \ lg=std::bit_width(q);\n    return 4*lg*(a*lg+q) + 4.L*q*std::bit_width(a);\n\
    }\n\ninline void cover(std::span<const WeightedInterval> a,std::span<const Interval>\
    \ q,\n                  std::vector<Id>& records,std::vector<Id>& questions,std::vector<Result>&\
    \ out) {\n    std::vector<Coord> ends;\n    ends.reserve(records.size());\n  \
    \  for(Id i:records) ends.push_back(a[i].r);\n    std::sort(ends.begin(),ends.end());\n\
    \    ends.erase(std::unique(ends.begin(),ends.end()),ends.end());\n    auto rank=[&](Coord\
    \ x) -> Id { return ends.end()-std::lower_bound(ends.begin(),ends.end(),x); };\n\
    \    auto best=[&](Id x,Id y) {\n        if(x==no_record) return y;\n        if(y==no_record)\
    \ return x;\n        if(a[x].weight!=a[y].weight) return a[x].weight>a[y].weight?x:y;\n\
    \        return std::min(x,y);\n    };\n    std::vector<Id> tree(ends.size()+1,no_record);\n\
    \    std::sort(records.begin(),records.end(),[&](Id x,Id y) { return a[x].l<a[y].l;\
    \ });\n    std::sort(questions.begin(),questions.end(),[&](Id x,Id y) { return\
    \ q[x].l<q[y].l; });\n    Id at=0;\n    for(Id i:questions) {\n        while(at<records.size()\
    \ && a[records[at]].l<=q[i].l) {\n            const Id j=records[at++];\n    \
    \        for(Id p=rank(a[j].r);p<tree.size();p+=p&(~p+1)) tree[p]=best(tree[p],j);\n\
    \        }\n        Id candidate=no_record;\n        for(Id p=rank(q[i].r);p;p&=p-1)\
    \ candidate=best(candidate,tree[p]);\n        consider(out[i],a,q[i],candidate);\n\
    \    }\n}\n}  // namespace detail\n\n// For each query, maximize weight * length(record\
    \ intersect query).\n// Ties for positive maxima go to the earliest record. Empty\
    \ results have no witness.\ninline std::vector<Result> maximum(std::span<const\
    \ WeightedInterval> records,\n                                   std::span<const\
    \ Interval> queries) {\n    std::vector<Result> ans(queries.size(),Result{0,no_record,{0,0}});\n\
    \    std::vector<Id> a,q;\n    for(Id i=0;i<records.size();++i) {\n        const\
    \ auto& r=records[i];\n        if(r.l>r.r || r.weight<0) throw std::invalid_argument(\"\
    invalid weighted interval\");\n        if(r.l!=r.r && r.weight) a.push_back(i);\n\
    \    }\n    for(Id i=0;i<queries.size();++i) {\n        if(queries[i].l>queries[i].r)\
    \ throw std::invalid_argument(\"invalid overlap query\");\n        if(queries[i].l!=queries[i].r)\
    \ q.push_back(i);\n    }\n    if(a.empty() || q.empty()) return ans;\n    const\
    \ long double dense=static_cast<long double>(a.size())*q.size();\n    if(dense<=detail::sweep_work(a.size(),q.size()))\
    \ {\n        for(Id i:q) for(Id j:a) detail::consider(ans[i],records,queries[i],j);\n\
    \    } else {\n        detail::sweep(records,queries,a,q,ans,true);\n        detail::sweep(records,queries,a,q,ans,false);\n\
    \        detail::cover(records,queries,a,q,ans);\n    }\n    return ans;\n}\n\n\
    // Each query must be a subrange of [0,heights.size()). The witness record is\n\
    // an index attaining the minimum height of the selected rectangle.\ninline std::vector<Result>\
    \ histogram(std::span<const Coord> heights,\n                                \
    \     std::span<const Interval> queries) {\n    const Id n=heights.size();\n \
    \   if(n>Id(std::numeric_limits<Coord>::max())) throw std::length_error(\"histogram\
    \ size\");\n    long double cells=0;\n    Id active=0;\n    for(const auto& q:queries)\
    \ {\n        if(q.l<0 || q.l>q.r || static_cast<std::uint64_t>(q.r)>n)\n     \
    \       throw std::out_of_range(\"histogram query\");\n        if(q.l!=q.r) {\
    \ cells+=q.r-q.l; ++active; }\n    }\n    for(Coord h:heights) if(h<0) throw std::invalid_argument(\"\
    negative histogram height\");\n    if(cells<=std::min(static_cast<long double>(n)*active,detail::sweep_work(n,active)))\
    \ {\n        // For short ranges (or very few queries), don't build the global\
    \ solver.\n        std::vector<Result> out;\n        out.reserve(queries.size());\n\
    \        std::vector<Id> stack;\n        for(const auto& q:queries) {\n      \
    \      const Id end=Id(q.r), start=Id(q.l);\n            Result best{0,no_record,{0,0}};\n\
    \            stack.clear();\n            for(Id i=start;;++i) {\n            \
    \    while(!stack.empty() && (i==end || heights[stack.back()]>heights[i])) {\n\
    \                    const Id j=stack.back(); stack.pop_back();\n            \
    \        const Id low=stack.empty()?start:stack.back()+1;\n                  \
    \  const Wide score=Wide(i-low)*heights[j];\n                    if(score>best.score\
    \ || (score && score==best.score && j<best.record))\n                        best={score,j,{Coord(low),Coord(i)}};\n\
    \                }\n                if(i==end) break;\n                stack.push_back(i);\n\
    \            }\n            out.push_back(best);\n        }\n        return out;\n\
    \    }\n    std::vector<WeightedInterval> a(n);\n    std::vector<Id> stack;\n\
    \    for(Id i=0;i<n;++i) {\n        while(!stack.empty() && heights[stack.back()]>=heights[i])\
    \ stack.pop_back();\n        a[i]={stack.empty()?0:Coord(stack.back())+1,Coord(n),heights[i]};\n\
    \        stack.push_back(i);\n    }\n    stack.clear();\n    for(Id i=n;i--;)\
    \ {\n        while(!stack.empty() && heights[stack.back()]>=heights[i]) stack.pop_back();\n\
    \        if(!stack.empty()) a[i].r=Coord(stack.back());\n        stack.push_back(i);\n\
    \    }\n    auto answer=maximum(a,queries);\n    // A clipped span can omit its\
    \ original bar, even though some bar inside\n    // still attains its minimum\
    \ (or else the rectangle is not optimal).\n    std::vector<Id> min_at;\n    if(n>min_at.max_size()/2)\
    \ throw std::length_error(\"histogram witness size\");\n    min_at.resize(2*n);\n\
    \    auto best=[&](Id x,Id y) {\n        if(x==no_record) return y;\n        if(y==no_record)\
    \ return x;\n        if(heights[x]!=heights[y]) return heights[x]<heights[y]?x:y;\n\
    \        return std::min(x,y);\n    };\n    for(Id i=0;i<n;++i) min_at[n+i]=i;\n\
    \    for(Id i=n;i-- > 1;) min_at[i]=best(min_at[2*i],min_at[2*i+1]);\n    for(auto&\
    \ v:answer) if(v.score) {\n        Id l=Id(v.overlap.l)+n,r=Id(v.overlap.r)+n;\n\
    \        Id i=no_record;\n        for(;l<r;l/=2,r/=2) {\n            if(l&1) i=best(i,min_at[l++]);\n\
    \            if(r&1) i=best(i,min_at[--r]);\n        }\n        v.record=i;\n\
    \    }\n    return answer;\n}\n}  // namespace weighted_overlap\n}  // namespace\
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/optimization/WeightedIntervalOverlap.hpp
  requiredBy:
  - tests/weighted_interval_overlap.cpp
  - benchmarks/weighted_interval_overlap.cpp
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/optimization/WeightedIntervalOverlap.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u91CD\u306A\u308A\u306E\u6700\u5927\u5024\u3068\u30D2\
  \u30B9\u30C8\u30B0\u30E9\u30E0\u533A\u9593\u5185\u306E\u6700\u5927\u9577\u65B9\u5F62"
---

## 問題

重み $w_i\ge0$ を持つ半開区間 $[a_i,b_i)$ の集合が与えられる。各クエリ $[l,r)$ に対して、最も大きい重み付き重なり

$$
\max_i w_i\max\bigl(0,\min(b_i,r)-\max(a_i,l)\bigr)
$$

を求める。最大値が正なら、元の区間の番号と実際の重なりも返す。

幅1の棒の高さが与えられた場合は、任意の部分区間に入る最大長方形をまとめて求める用途にも使える。高さの種類数に制約はない。入力・クエリがすべて先に分かっている場合を扱う。

## 使用例

```cpp
#include "fast/optimization/WeightedIntervalOverlap.hpp"
#include <cassert>
#include <vector>

int main() {
    namespace W = eez::fast::weighted_overlap;
    std::vector<W::WeightedInterval> a{ {0,5,2}, {3,9,4} };
    std::vector<W::Interval> q{ {2,6}, {9,11} };
    auto ans = W::maximum(a,q);
    assert(ans[0].score == 12 && ans[0].record == 1);
    assert(ans[0].overlap.l == 3 && ans[0].overlap.r == 6);
    assert(ans[1].score == 0 && ans[1].record == W::no_record);
    std::vector<W::Coord> heights{ 2,1,4,4 };
    auto areas = W::histogram(heights,std::vector<W::Interval>{ {1,4} });
    assert(areas[0].score == 8);
}
```

## API

- `maximum(records, queries)`：`WeightedInterval{l,r,weight}` と `Interval{l,r}` を受け取り、クエリ順に `Result` を返す。座標・重みは符号付き64ビット整数。幅0・重み0は有効、負の重み・逆順の端点は `std::invalid_argument`。
- `Result::score` は符号付き128ビット整数。正なら `record` は元の入力の 0-indexed 番号で、同値なら最小番号。`overlap` は実際の共通部分。正の候補がなければ `{0,no_record,{0,0}}`。
- `histogram(heights,queries)`：すべての高さは非負、クエリは $[0,N)$ の範囲内の半開区間。返る `overlap` は最適な長方形の底辺、正の面積なら `record` は底辺内で最低高さを与える棒の番号。最適な底辺が複数ある場合はどれか一つを返す。

積は $(2^{64}-1)(2^{63}-1) < 2^{127}$ に収まるよう、座標を引く前に128ビットへ拡張する。

## 解法と計算量

1. $b_i\le r$ なら、クエリ右端の昇順に区間を入れる。左端 $l$ に対し、全区間が入る範囲では定数、左側が切れる範囲では $w_i(b_i-l)$ なので、区間追加に対応する Li Chao 木で最大を求める。
2. $a_i\ge l$ なら、左端の降順に対称な処理を行う。右端 $r$ に対して $w_i(r-a_i)$ と定数の区間を追加する。
3. 残りは区間がクエリを覆う。$a_i\le l$ を満たす順に追加し、$b_i\ge r$ の最大重みを逆順の Fenwick 木で求める。結果に $r-l$ を掛ける。

クエリ数 $Q\ge2$、区間数 $N$ として $O((N+Q)\log(N+Q)+N\log^2 Q)$ 時間、$O(N+Q)$ 領域。少数クエリでは直積走査も候補とし、概算で選ぶ。

ヒストグラムでは各棒の高さ以上が連続する最大区間をスタックで求め、その高さを重みにする。任意の最適長方形には最低の棒があるので、このどれかをクエリと重ねれば最適値が得られる。対応する最低の棒を返すために区間最小値を使う。準備は $O(N)$、追加の問い合わせは $O(Q\log N)$。クエリの幅の総和が小さい場合は、代わりに各クエリ内だけをスタックで処理する。

## 比較

同じ環境で5回の中央値、入出力データ生成を除く。各結果を比較した上で、準備と計算を含めて測った。GCC 14.2 C++20、`-O3 -DNDEBUG -mno-avx -mno-avx2`。再現用コードは `benchmarks/weighted_interval_overlap.cpp`。

| 入力 | 比較対象 | 比較対象 → 本実装 |
|---|---|---:|
| ランダム区間8,192 / Q=10,000 | 各区間との重なりを直接比較 | 495.9 → 38.3 ms |
| 高さ20,000 / 幅の広いランダム Q=4,500 | 各クエリに対する単調スタック | 416.1 → 24.3 ms |
| 高さ20,000 / 最大幅63の Q=4,500 | 同上 | 1.89 → 2.20 ms |
| ランダム区間128 / Q=4 | 直接比較 | 1.46 → 2.08 µs |

少数・短区間のクエリでは高速化にならない場合がある。動的変更やオンラインクエリは対象外。
