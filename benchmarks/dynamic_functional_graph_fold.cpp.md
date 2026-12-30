---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DynamicFunctionalGraph.hpp
    title: "\u884C\u304D\u5148\u3092\u66F4\u65B0\u3067\u304D\u308B\u95A2\u6570\u30B0\
      \u30E9\u30D5 (DynamicFunctionalGraph)"
  - icon: ':warning:'
    path: daily/graph/FunctionalGraph.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u9589\u8DEF\u5206\u89E3\u30FB\u30B8\
      \u30E3\u30F3\u30D7\u30FB\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/graph/FunctionalGraphFold.hpp
    title: "\u95A2\u6570\u30B0\u30E9\u30D5\u306E\u30B8\u30E3\u30F3\u30D7\u30FB\u9806\
      \u5E8F\u4ED8\u304D\u96C6\u7D04\u30FB\u5230\u9054\u5468\u671F"
  - icon: ':warning:'
    path: fast/graph/DynamicFunctionalGraphFold.hpp
    title: "\u52D5\u7684\u95A2\u6570\u30B0\u30E9\u30D5\u306E k \u30B9\u30C6\u30C3\u30D7\
      \u5148\u30FB\u7D4C\u8DEF\u30E2\u30CE\u30A4\u30C9\u7A4D"
  - icon: ':warning:'
    path: tests/dynamic_functional_graph_reference.hpp
    title: tests/dynamic_functional_graph_reference.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/DynamicFunctionalGraphFold.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/DynamicFunctionalGraphFold.hpp.html\n\
    #line 2 \"daily/graph/DynamicFunctionalGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct DynamicFunctionalOrbit { int entry,tail_length,cycle_length;\
    \ };\n\nnamespace detail {\n\nstruct EmptyFunctionalGraphFold {};\n\n// A rooted\
    \ forest with one omitted outgoing edge per functional cycle.\n// Augmentation\
    \ sees only the two auxiliary children, never virtual children.\ntemplate<class\
    \ Augmentation>\nclass DynamicFunctionalGraphCore {\nprotected:\n    [[no_unique_address]]\
    \ Augmentation augmentation_;\n    struct Node { int child[2]{},parent = 0,size\
    \ = 1; };\n    std::vector<Node> node;\n    std::vector<int> extra, successor;\
    \ // internal IDs start at 1; zero is absent.\n\n    static std::size_t checked(std::size_t\
    \ n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"functional graph too large\");\n      \
    \  return n+1;\n    }\n    int index(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= successor.size())\n            throw std::out_of_range(\"dynamic functional\
    \ graph vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        node[x].size\
    \ = 1+node[node[x].child[0]].size+node[node[x].child[1]].size;\n        if constexpr\
    \ (!std::is_same_v<Augmentation,EmptyFunctionalGraphFold>)\n            augmentation_.pull(x,node[x].child[0],node[x].child[1]);\n\
    \    }\n    void rotate(int x) {\n        const int p = node[x].parent,g = node[p].parent,d\
    \ = node[p].child[1] == x;\n        const int b = node[x].child[1-d];\n      \
    \  if (!aux_root(p)) node[g].child[node[g].child[1] == p] = x;\n        node[x].parent\
    \ = g;\n        node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d]\
    \ = b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n\
    \    void splay(int x) {\n        while (!aux_root(x)) {\n            const int\
    \ p = node[x].parent,g = node[p].parent;\n            if (!aux_root(p)) {\n  \
    \              const bool zigzig = (node[p].child[1] == x) == (node[g].child[1]\
    \ == p);\n                rotate(zigzig ? p : x);\n            }\n           \
    \ rotate(x);\n        }\n    }\n    int access(int x) {\n        int last = 0;\n\
    \        for (int y = x; y; y = node[y].parent) {\n            splay(y);\n   \
    \         node[y].child[1] = last;\n            if (last) node[last].parent =\
    \ y;\n            pull(y); last = y;\n        }\n        splay(x);\n        return\
    \ last;\n    }\n    int select(int x,int k) {\n        for (;;) {\n          \
    \  const int l = node[x].child[0], m = node[l].size;\n            if (k < m) x\
    \ = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1]; }\n    \
    \        else { splay(x); return x; }\n        }\n    }\n    int root(int x) {\
    \ access(x); return select(x,0); }\n    int depth(int x) const { return node[node[x].child[0]].size;\
    \ } // after access(x)\n    void link_root(int x,int y) { access(x); node[x].parent\
    \ = y; }\n    void cut_parent(int x) {\n        access(x);\n        node[node[x].child[0]].parent\
    \ = 0;\n        node[x].child[0] = 0;\n        pull(x);\n    }\n    void attach(int\
    \ x,int y) {\n        if (root(y) == x) extra[x] = y;\n        else link_root(x,y);\n\
    \    }\n\npublic:\n    explicit DynamicFunctionalGraphCore(std::span<const int>\
    \ next,Augmentation augmentation)\n        : augmentation_(std::move(augmentation)),\n\
    \          node(checked(next.size())),extra(node.size()),successor(next.begin(),next.end())\
    \ {\n        node[0].size = 0;\n        for (int v : next) index(v);\n       \
    \ for (std::size_t u = 0; u < next.size(); ++u) attach(static_cast<int>(u)+1,index(next[u]));\n\
    \    }\n    int size() const { return static_cast<int>(successor.size()); }\n\
    \    int next(int u) const { return successor[index(u)-1]; }\n    void set_next(int\
    \ u,int v) {\n        const int x = index(u), y = index(v);\n        if (successor[u]\
    \ == v) return;\n        const int r = root(x), cycle_head = extra[r];\n     \
    \   if (x == r) {\n            extra[r] = 0;\n        } else {\n            cut_parent(x);\n\
    \            if (root(cycle_head) == x) {\n                // The cut opened the\
    \ old cycle. Its omitted edge is now a tree edge.\n                extra[r] =\
    \ 0;\n                link_root(r,cycle_head);\n            }\n        }\n   \
    \     attach(x,y);\n        successor[u] = v;\n    }\n    int jump(int v,std::uint64_t\
    \ steps) {\n        const int x = index(v);\n        access(x);\n        const\
    \ int d = depth(x);\n        if (steps <= static_cast<std::uint64_t>(d)) return\
    \ select(x,d-static_cast<int>(steps))-1;\n        const int r = select(x,0), h\
    \ = extra[r];\n        access(h);\n        const int cycle = depth(h)+1;\n   \
    \     const int step = static_cast<int>((steps-static_cast<std::uint64_t>(d))%cycle);\n\
    \        return (step ? select(h,cycle-step) : r)-1;\n    }\n    DynamicFunctionalOrbit\
    \ orbit(int v) {\n        const int x = index(v), h = extra[root(x)];\n      \
    \  access(x);\n        const int d = depth(x);\n        const int entry = access(h);\n\
    \        const int cycle = depth(h)+1;\n        access(entry);\n        return\
    \ {entry-1,d-depth(entry),cycle};\n    }\n};\n\n} // namespace detail\n\nclass\
    \ DynamicFunctionalGraph : private detail::DynamicFunctionalGraphCore<detail::EmptyFunctionalGraphFold>\
    \ {\n    using Core=detail::DynamicFunctionalGraphCore<detail::EmptyFunctionalGraphFold>;\n\
    public:\n    explicit DynamicFunctionalGraph(std::span<const int> next) : Core(next,{})\
    \ {}\n\n    int size() const { return Core::size(); }\n    int next(int u) const\
    \ { return Core::next(u); }\n    void set_next(int u,int v) { Core::set_next(u,v);\
    \ }\n    int jump(int v,std::uint64_t steps) { return Core::jump(v,steps); }\n\
    \    DynamicFunctionalOrbit orbit(int v) { return Core::orbit(v); }\n};\n\n} //\
    \ namespace eez::daily\n#line 4 \"fast/graph/DynamicFunctionalGraphFold.hpp\"\n\
    #include <algorithm>\n#line 13 \"fast/graph/DynamicFunctionalGraphFold.hpp\"\n\
    \nnamespace eez::fast {\n\nnamespace detail {\n\ntemplate<class T,class Combine>\n\
    struct DynamicFunctionalLabels {\n    T identity;\n    [[no_unique_address]] Combine\
    \ combine;\n    std::vector<T> value,reverse;\n\n    static std::size_t checked(std::size_t\
    \ n,std::size_t labels) {\n        if (n!=labels) throw std::invalid_argument(\"\
    functional graph needs one label per vertex\");\n        if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"functional graph too large\");\n      \
    \  return n+1;\n    }\n\n    DynamicFunctionalLabels(std::size_t n,std::span<const\
    \ T> labels,T id,Combine operation)\n        : identity(std::move(id)),combine(std::move(operation)),\n\
    \          value(checked(n,labels.size()),identity),reverse(value) {\n       \
    \ std::copy(labels.begin(),labels.end(),value.begin()+1);\n        std::copy(labels.begin(),labels.end(),reverse.begin()+1);\n\
    \    }\n\n    static decltype(auto) read(std::vector<T>& data,int x) {\n     \
    \   // vector<bool> stores bits, but a generic Combine must see bool,\n      \
    \  // not its storage proxy. Keep direct references for ordinary T.\n        if\
    \ constexpr (std::is_same_v<T,bool>) return static_cast<bool>(data[x]);\n    \
    \    else return (data[x]);\n    }\n\n    decltype(auto) edge(int x) { return\
    \ read(value,x); }\n    decltype(auto) aggregate(int x) { return read(reverse,x);\
    \ }\n\n    void pull(int x,int l,int r) {\n        // The auxiliary in-order path\
    \ points from the root toward x.\n        // A functional walk goes in the opposite\
    \ order.\n        reverse[x]=combine(combine(aggregate(r),edge(x)),aggregate(l));\n\
    \    }\n};\n\n} // namespace detail\n\ntemplate<class T,class Combine>\nclass\
    \ DynamicFunctionalGraphFold\n    : private eez::daily::detail::DynamicFunctionalGraphCore<detail::DynamicFunctionalLabels<T,Combine>>\
    \ {\n    using Labels=detail::DynamicFunctionalLabels<T,Combine>;\n    using Core=eez::daily::detail::DynamicFunctionalGraphCore<Labels>;\n\
    \    using U=std::uint64_t;\n\n    T repeat(T base,U count) {\n        auto& f=this->augmentation_;\n\
    \        T ans=f.identity;\n        while (count) {\n            if (count&1)\
    \ ans=f.combine(ans,base);\n            count>>=1;\n            if (count) base=f.combine(base,base);\n\
    \        }\n        return ans;\n    }\n\npublic:\n    struct Walk { int endpoint;\
    \ T aggregate; };\n\n    DynamicFunctionalGraphFold(std::span<const int> successor,std::span<const\
    \ T> labels,\n                               T identity,Combine combine)\n   \
    \     : Core(successor,Labels(successor.size(),labels,std::move(identity),std::move(combine)))\
    \ {}\n\n    int size() const { return Core::size(); }\n    int next(int u) const\
    \ { return Core::next(u); }\n    void set_next(int u,int v) { Core::set_next(u,v);\
    \ }\n    int jump(int v,U steps) { return Core::jump(v,steps); }\n    eez::daily::DynamicFunctionalOrbit\
    \ orbit(int v) { return Core::orbit(v); }\n\n    T label(int v) const { return\
    \ this->augmentation_.value[this->index(v)]; }\n\n    void set_label(int v,T x)\
    \ {\n        const int i=this->index(v);\n        this->access(i);\n        this->augmentation_.value[i]=std::move(x);\n\
    \        this->pull(i);\n    }\n\n    Walk fold_and_jump(int v,U steps) {\n  \
    \      const int x=this->index(v);\n        auto& f=this->augmentation_;\n   \
    \     auto& node=this->node;\n        if (!steps) return {v,f.identity};\n   \
    \     this->access(x);\n        const int d=this->depth(x);\n        if (steps<=static_cast<U>(d))\
    \ {\n            const int y=this->select(x,d-static_cast<int>(steps));\n    \
    \        return {y-1,f.aggregate(node[y].child[1])};\n        }\n\n        const\
    \ int r=this->select(x,0),h=this->extra[r];\n        // The tail stops at r: its\
    \ omitted outgoing edge is not in ans.\n        T ans=f.aggregate(node[r].child[1]);\n\
    \        steps-=static_cast<U>(d);\n        this->access(h);\n        const int\
    \ cycle=this->depth(h)+1;\n        const U laps=steps/static_cast<U>(cycle);\n\
    \        const int rem=static_cast<int>(steps%static_cast<U>(cycle));\n      \
    \  int auxiliary_root=h;\n        if (laps) {\n            auxiliary_root=this->select(h,0);\n\
    \            T one=f.combine(f.edge(r),f.aggregate(node[auxiliary_root].child[1]));\n\
    \            ans=f.combine(ans,repeat(std::move(one),laps));\n        }\n    \
    \    if (!rem) return {r-1,std::move(ans)};\n        const int y=this->select(auxiliary_root,cycle-rem);\n\
    \        return {y-1,f.combine(ans,f.combine(f.edge(r),f.aggregate(node[y].child[1])))};\n\
    \    }\n\n    T fold(int v,U steps) { return fold_and_jump(v,steps).aggregate;\
    \ }\n};\n\n} // namespace eez::fast\n#line 2 \"daily/graph/FunctionalGraphFold.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraphFold.hpp.html\n\
    #line 2 \"daily/graph/FunctionalGraph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/FunctionalGraph.hpp.html\n\
    #line 10 \"daily/graph/FunctionalGraph.hpp\"\n\nnamespace eez::daily {\nclass\
    \ FunctionalGraph {\n    template<class, class> friend class FunctionalGraphFold;\n\
    \    using U = std::uint64_t;\n    using Size = std::size_t;\n    struct Vertex\
    \ { int depth = 0, jump = 0, cycle = -1, pos = 0; };\n    std::vector<int> next_,\
    \ cyclic_;\n    std::vector<Vertex> data_;\n    std::vector<std::pair<int, int>>\
    \ cycles_; // (offset, length) in successor order.\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<Size>(v) >= next_.size())\n            throw\
    \ std::out_of_range(\"functional graph vertex outside graph\");\n    }\n\n   \
    \ template<class Visit>\n    int tail(int v, int target, Visit visit) const {\n\
    \        while (data_[v].depth > target) {\n            const int up = data_[v].jump;\n\
    \            bool block = data_[up].depth >= target;\n            visit(v, block);\n\
    \            v = block ? up : next_[v];\n        }\n        return v;\n    }\n\
    \    template<class BuildBlock>\n    FunctionalGraph(std::span<const int> successor,\
    \ BuildBlock build) {\n        if (successor.size() > static_cast<Size>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many functional graph vertices\");\n\
    \        const int n = static_cast<int>(successor.size());\n        next_.assign(successor.begin(),\
    \ successor.end());\n        data_.resize(n);\n        std::vector<int> indegree(n),\
    \ peeled;\n        peeled.reserve(n);\n        for (int w : successor) { check(w);\
    \ ++indegree[w]; }\n        for (int v = 0; v < n; ++v) if (!indegree[v]) peeled.push_back(v);\n\
    \        for (Size i = 0; i < peeled.size(); ++i) {\n            const int w =\
    \ next_[peeled[i]];\n            if (--indegree[w] == 0) peeled.push_back(w);\n\
    \        }\n        for (int v = 0; v < n; ++v) {\n            if (!indegree[v]\
    \ || data_[v].cycle != -1) continue;\n            const int c = static_cast<int>(cycles_.size()),\
    \ off = static_cast<int>(cyclic_.size());\n            int w = v;\n          \
    \  do {\n                data_[w] = {0, w, c, static_cast<int>(cyclic_.size())\
    \ - off};\n                cyclic_.push_back(w);\n                w = next_[w];\n\
    \            } while (w != v);\n            cycles_.emplace_back(off, static_cast<int>(cyclic_.size())\
    \ - off);\n        }\n        for (auto it = peeled.rbegin(); it != peeled.rend();\
    \ ++it) {\n            const int v = *it, p = next_[v], a = data_[p].jump, b =\
    \ data_[a].jump;\n            data_[v] = {data_[p].depth + 1, p, data_[p].cycle,\
    \ data_[p].pos};\n            // Merge equal adjacent tail blocks (lengths 1,\
    \ 3, 7, ...).\n            if (data_[p].depth - data_[a].depth == data_[a].depth\
    \ - data_[b].depth) {\n                data_[v].jump = b;\n                build(v,\
    \ p, a, true);\n            } else build(v, p, a, false);\n        }\n    }\n\
    public:\n    explicit FunctionalGraph(std::span<const int> successor)\n      \
    \  : FunctionalGraph(successor, [](int,int,int,bool){}) {}\n    int size() const\
    \ { return static_cast<int>(next_.size()); }\n    int cycle_count() const { return\
    \ static_cast<int>(cycles_.size()); }\n    int cycle_id(int v) const { check(v);\
    \ return data_[v].cycle; }\n    int depth(int v) const { check(v); return data_[v].depth;\
    \ }\n    int entry(int v) const {\n        check(v); const auto& d = data_[v];\n\
    \        return cyclic_[cycles_[d.cycle].first + d.pos];\n    }\n    std::span<const\
    \ int> cycle(int id) const {\n        const auto [off,len] = cycles_.at(id);\n\
    \        return std::span<const int>(cyclic_).subspan(off,len);\n    }\n    int\
    \ jump(int v, U steps) const {\n        check(v);\n        const U depth = data_[v].depth;\n\
    \        if (steps < depth) return tail(v, static_cast<int>(depth - steps), [](int,bool){});\n\
    \        const auto& d = data_[v];\n        const auto [start, length] = cycles_[d.cycle];\n\
    \        return cyclic_[start + (U(d.pos) + (steps - depth) % length) % length];\n\
    \    }\n\n    // First time at target; -1 if unreachable.\n    int distance(int\
    \ from, int target) const {\n        check(from); check(target);\n        const\
    \ auto& a = data_[from]; const auto& b = data_[target];\n        if (a.cycle !=\
    \ b.cycle) return -1;\n        if (b.depth) {\n            if (a.depth < b.depth\
    \ || tail(from, b.depth, [](int,bool){}) != target) return -1;\n            return\
    \ a.depth - b.depth;\n        }\n        const U len = cycles_[a.cycle].second;\n\
    \        return static_cast<int>(U(a.depth) + (U(b.pos) + len - a.pos) % len);\n\
    \    }\n};\n} // namespace eez::daily\n#line 7 \"daily/graph/FunctionalGraphFold.hpp\"\
    \n#include <optional>\n#line 12 \"daily/graph/FunctionalGraphFold.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T, class Combine>\nclass FunctionalGraphFold\
    \ {\n    using U = std::uint64_t;\n    using Size = std::size_t;\n    std::vector<T>\
    \ label_, aggregate_, seg_;\n    Size base_ = 1;\n    T id_;\n    Combine combine_;\n\
    \n    FunctionalGraph graph_;\n\n    T range(Size l, Size r) const {\n       \
    \ T left = id_, right = id_;\n        for (l += base_, r += base_; l < r; l /=\
    \ 2, r /= 2) {\n            if (l % 2) left = combine_(left, seg_[l++]);\n   \
    \         if (r % 2) right = combine_(seg_[--r], right);\n        }\n        return\
    \ combine_(left, right);\n    }\n\n    T cyclic_fold(int start, int end, int at,\
    \ int steps) const {\n        if (steps <= end - at) return range(at, at + steps);\n\
    \        return combine_(range(at, end), range(start, start + (steps - (end -\
    \ at))));\n    }\n\npublic:\n    struct Occurrences { U first, period; };\n\n\
    \    FunctionalGraphFold(std::span<const int> successor, std::span<const T> labels,\n\
    \                        T identity, Combine combine)\n        : label_(labels.begin(),\
    \ successor.size() == labels.size() ? labels.end() :\n                 throw std::invalid_argument(\"\
    functional graph needs one label per vertex\")),\n          aggregate_(labels.size(),\
    \ identity),\n          id_(std::move(identity)), combine_(std::move(combine)),\n\
    \          graph_(successor,\n                 [&](int v, int p, int a, bool block)\
    \ {\n                     if (block) aggregate_[v] = combine_(combine_(label_[v],\
    \ aggregate_[p]), aggregate_[a]);\n                     else aggregate_[v] = label_[v];\n\
    \                 }) {\n        // No padded cycle is needed for queries; power-of-two\
    \ padding only backs the segment tree.\n        if (graph_.cyclic_.size() > seg_.max_size()\
    \ / 4)\n            throw std::length_error(\"functional graph cycle table too\
    \ large\");\n        while (base_ < graph_.cyclic_.size()) base_ *= 2;\n     \
    \   seg_.assign(2 * base_, id_);\n        for (Size i = 0; i < graph_.cyclic_.size();\
    \ ++i) seg_[base_ + i] = label_[graph_.cyclic_[i]];\n        for (Size i = base_;\
    \ --i;) seg_[i] = combine_(seg_[2 * i], seg_[2 * i + 1]);\n    }\n\n    int jump(int\
    \ v, U steps) const { return graph_.jump(v, steps); }\n\n    T fold(int v, U steps)\
    \ const {\n        graph_.check(v);\n        const U depth = graph_.data_[v].depth;\n\
    \        T result = id_;\n        auto visit = [&](int w, bool block) {\n    \
    \        result = combine_(result, block ? aggregate_[w] : label_[w]);\n     \
    \   };\n        if (steps <= depth) {\n            graph_.tail(v, static_cast<int>(depth\
    \ - steps), visit);\n            return result;\n        }\n        graph_.tail(v,\
    \ 0, visit);\n        const auto& d = graph_.data_[v];\n        const auto [start,\
    \ length] = graph_.cycles_[d.cycle];\n        U laps = (steps - depth) / length;\n\
    \        const int rem = static_cast<int>((steps - depth) % length), at = start\
    \ + d.pos;\n        if (laps) {\n            T lap = cyclic_fold(start, start\
    \ + length, at, length);\n            while (laps) {\n                if (laps\
    \ & 1) result = combine_(result, lap);\n                laps >>= 1;\n        \
    \        if (laps) lap = combine_(lap, lap);\n            }\n        }\n     \
    \   return rem ? combine_(result, cyclic_fold(start, start + length, at, rem))\
    \ : result;\n    }\n\n    std::optional<Occurrences> occurrences(int from, int\
    \ target) const {\n        int first = graph_.distance(from, target);\n      \
    \  if (first < 0) return std::nullopt;\n        const auto& b = graph_.data_[target];\n\
    \        return Occurrences{U(first), b.depth ? U(0) : U(graph_.cycles_[b.cycle].second)};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/dynamic_functional_graph_reference.hpp\"\
    \n// Frozen pre-refactor topology implementation, used only by compatibility tests\
    \ and benchmarks.\n// https://28q.github.io/eezCPLibrary/daily/graph/DynamicFunctionalGraph.hpp.html\n\
    #line 10 \"tests/dynamic_functional_graph_reference.hpp\"\n\nnamespace eez::dynamic_functional_reference\
    \ {\n\nstruct DynamicFunctionalOrbit { int entry,tail_length,cycle_length; };\n\
    \nclass DynamicFunctionalGraph {\n    struct Node { int child[2]{},parent = 0,size\
    \ = 1; };\n    std::vector<Node> node;\n    std::vector<int> extra, successor;\
    \ // internal IDs start at 1; zero is absent.\n\n    static std::size_t checked(std::size_t\
    \ n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"functional graph too large\");\n      \
    \  return n+1;\n    }\n    int index(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= successor.size())\n            throw std::out_of_range(\"dynamic functional\
    \ graph vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        node[x].size\
    \ = 1+node[node[x].child[0]].size+node[node[x].child[1]].size;\n    }\n    void\
    \ rotate(int x) {\n        const int p = node[x].parent,g = node[p].parent,d =\
    \ node[p].child[1] == x;\n        const int b = node[x].child[1-d];\n        if\
    \ (!aux_root(p)) node[g].child[node[g].child[1] == p] = x;\n        node[x].parent\
    \ = g;\n        node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d]\
    \ = b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n\
    \    void splay(int x) {\n        while (!aux_root(x)) {\n            const int\
    \ p = node[x].parent,g = node[p].parent;\n            if (!aux_root(p)) {\n  \
    \              const bool zigzig = (node[p].child[1] == x) == (node[g].child[1]\
    \ == p);\n                rotate(zigzig ? p : x);\n            }\n           \
    \ rotate(x);\n        }\n    }\n    int access(int x) {\n        int last = 0;\n\
    \        for (int y = x; y; y = node[y].parent) {\n            splay(y);\n   \
    \         node[y].child[1] = last;\n            if (last) node[last].parent =\
    \ y;\n            pull(y); last = y;\n        }\n        splay(x);\n        return\
    \ last;\n    }\n    int select(int x,int k) {\n        for (;;) {\n          \
    \  const int l = node[x].child[0], m = node[l].size;\n            if (k < m) x\
    \ = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1]; }\n    \
    \        else { splay(x); return x; }\n        }\n    }\n    int root(int x) {\
    \ access(x); return select(x,0); }\n    int depth(int x) const { return node[node[x].child[0]].size;\
    \ } // after access(x)\n    void link_root(int x,int y) { access(x); node[x].parent\
    \ = y; }\n    void cut_parent(int x) {\n        access(x);\n        node[node[x].child[0]].parent\
    \ = 0;\n        node[x].child[0] = 0;\n        pull(x);\n    }\n    void attach(int\
    \ x,int y) {\n        if (root(y) == x) extra[x] = y;\n        else link_root(x,y);\n\
    \    }\n\npublic:\n    explicit DynamicFunctionalGraph(std::span<const int> next)\n\
    \        : node(checked(next.size())),extra(node.size()),successor(next.begin(),next.end())\
    \ {\n        node[0].size = 0;\n        for (int v : next) index(v);\n       \
    \ for (std::size_t u = 0; u < next.size(); ++u) attach(static_cast<int>(u)+1,index(next[u]));\n\
    \    }\n    int size() const { return static_cast<int>(successor.size()); }\n\
    \    int next(int u) const { return successor[index(u)-1]; }\n    void set_next(int\
    \ u,int v) {\n        const int x = index(u), y = index(v);\n        if (successor[u]\
    \ == v) return;\n        const int r = root(x), cycle_head = extra[r];\n     \
    \   if (x == r) {\n            extra[r] = 0;\n        } else {\n            cut_parent(x);\n\
    \            if (root(cycle_head) == x) {\n                // The cut opened the\
    \ old cycle. Its omitted edge is now a tree edge.\n                extra[r] =\
    \ 0;\n                link_root(r,cycle_head);\n            }\n        }\n   \
    \     attach(x,y);\n        successor[u] = v;\n    }\n    int jump(int v,std::uint64_t\
    \ steps) {\n        const int x = index(v);\n        access(x);\n        const\
    \ int d = depth(x);\n        if (steps <= static_cast<std::uint64_t>(d)) return\
    \ select(x,d-static_cast<int>(steps))-1;\n        const int r = select(x,0), h\
    \ = extra[r];\n        access(h);\n        const int cycle = depth(h)+1;\n   \
    \     const int step = static_cast<int>((steps-static_cast<std::uint64_t>(d))%cycle);\n\
    \        return (step ? select(h,cycle-step) : r)-1;\n    }\n    DynamicFunctionalOrbit\
    \ orbit(int v) {\n        const int x = index(v), h = extra[root(x)];\n      \
    \  access(x);\n        const int d = depth(x);\n        const int entry = access(h);\n\
    \        const int cycle = depth(h)+1;\n        access(entry);\n        return\
    \ {entry-1,d-depth(entry),cycle};\n    }\n};\n\n} // namespace eez::dynamic_functional_reference\n\
    #line 5 \"benchmarks/dynamic_functional_graph_fold.cpp\"\n#include <array>\n#include\
    \ <chrono>\n#line 8 \"benchmarks/dynamic_functional_graph_fold.cpp\"\n#include\
    \ <cstdlib>\n#include <iostream>\n#line 12 \"benchmarks/dynamic_functional_graph_fold.cpp\"\
    \n#include <random>\n#include <tuple>\n#include <string_view>\n#line 17 \"benchmarks/dynamic_functional_graph_fold.cpp\"\
    \n\nusing U=std::uint64_t;\nusing F=std::array<unsigned char,5>;\nconstexpr F\
    \ id{0,1,2,3,4};\nstruct Compose {\n    F operator()(F a,F b) const {\n      \
    \  F c{};\n        for(unsigned i=0;i<c.size();++i)c[i]=b[a[i]];\n        return\
    \ c;\n    }\n};\nconst Compose op{};\nstruct Answer {\n    int endpoint;\n   \
    \ F fold;\n    bool operator==(const Answer&) const = default;\n};\nF power(F\
    \ a,U k){\n    F o=id;\n    while(k){\n       if(k&1)o=op(o,a);\n       k>>=1;\n\
    \       if(k)a=op(a,a);\n    }\n    return o;\n}\nusing Dynamic=eez::fast::DynamicFunctionalGraphFold<F,Compose>;\n\
    class Direct {\n    const std::vector<int>& to;\n    const std::vector<F>& w;\n\
    \    std::vector<int> stamp,pos,path;\n    int timer=0;\n    F sub(int l,int r)const{\n\
    \      F o=id;for(int i=l;i<r;++i)o=op(o,w[path[i]]);return o;\n    }\npublic:\n\
    \    Direct(const std::vector<int>& to0,const std::vector<F>& w0):to(to0),w(w0),stamp(to.size()),pos(to.size()){}\n\
    \    Answer fold(int v,U k){\n      ++timer;path.clear();\n      while(k>path.size()&&stamp[v]!=timer){\n\
    \         stamp[v]=timer;pos[v]=path.size();\n         path.push_back(v);v=to[v];\n\
    \      }\n      const int n=path.size();if(k==path.size())return {v,sub(0,n)};\n\
    \      const int d=pos[v],C=n-d,rem=(k-d)%C;const U laps=(k-d)/C;\n      return\
    \ {path[d+rem],op(op(sub(0,d),power(sub(d,n),laps)),sub(d,d+rem))};\n    }\n};\n\
    struct Event{int type,x,y;U k;F w;};\nF random_map(std::mt19937_64& r){\n    F\
    \ w=id;\n    if(r()%2)std::shuffle(w.begin(),w.end(),r);\n    else for(auto& x:w)x=r()%w.size();\n\
    \    return w;\n}\nstd::vector<Answer> run(std::vector<int> to,std::vector<F>w,const\
    \ std::vector<Event>& ev,int mode){\n   std::vector<Answer> out;out.reserve(ev.size());\n\
    \   if(mode==1){\n      Dynamic d(to,w,id,op);\n      for(const auto& e:ev){\n\
    \          if(e.type==0){auto a=d.fold_and_jump(e.x,e.k);out.push_back({a.endpoint,a.aggregate});}\n\
    \          else if(e.type==1)d.set_next(e.x,e.y);\n          else d.set_label(e.x,e.w);\n\
    \      }\n   }else if(mode==0){\n      Direct d(to,w);\n      for(const auto&\
    \ e:ev){\n          if(e.type==0)out.push_back(d.fold(e.x,e.k));\n          else\
    \ if(e.type==1)to[e.x]=e.y;\n          else w[e.x]=e.w;\n      }\n   }else{\n\
    \      std::optional<eez::daily::FunctionalGraphFold<F, Compose>> d;\n      bool\
    \ dirty=true;\n      for(const auto& e:ev){\n          if(e.type==0){\n      \
    \       if(dirty){d.emplace(to,w,id,op);dirty=false;}\n             out.push_back({d->jump(e.x,e.k),d->fold(e.x,e.k)});\n\
    \          }else if(e.type==1){dirty|=to[e.x]!=e.y;to[e.x]=e.y;}\n          else{dirty|=w[e.x]!=e.w;w[e.x]=e.w;}\n\
    \      }\n   }\n   return out;\n}\ntemplate<class Topology>\nstd::vector<std::array<int,3>>\
    \ topology_run(const std::vector<int>& next,const std::vector<Event>& e){\n  \
    \ Topology g(next);\n   std::vector<std::array<int,3>> out;\n   for(const auto\
    \ x:e){\n      if(x.type==1)g.set_next(x.x,x.y);\n      else if(x.type==0)out.push_back({0,g.jump(x.x,x.k),0});\n\
    \      else if(x.type==2){auto v=g.orbit(x.x);out.push_back({v.entry,v.tail_length,v.cycle_length});}\n\
    \      else out.push_back({1,g.next(x.x),0});\n   }\n   return out;\n}\n\nvoid\
    \ topology_bench(std::mt19937_64& rng) {\n   using Old=eez::dynamic_functional_reference::DynamicFunctionalGraph;\n\
    \   using New=eez::daily::DynamicFunctionalGraph;\n   std::cout<<\"original/shared\
    \ unweighted object sizes \"<<sizeof(Old)<<\" \"<<sizeof(New)<<\" bytes\"<<std::endl;\n\
    \   constexpr int n=55000,q=75000;\n   for(int shape=0;shape<2;++shape){\n   \
    \    std::vector<int> a(n);for(int i=0;i<n;++i)a[i]=shape?int(rng()%n):(i+1)%n;\n\
    \       std::vector<Event> e;\n       for(int i=0;i<q;++i){\n           int x=int(rng()%n);\n\
    \           e.push_back({i%4,shape||i%4!=1?x:n-1,shape?int(rng()%n):int(rng()%23),rng(),id});\n\
    \       }\n       std::vector<double> ms[2];\n       std::vector<double> ratios;\n\
    \       for(int i=0;i<13;++i){\n           std::vector<std::array<int,3>> out[2];\n\
    \           for(int j=0;j<2;++j){\n               int p=(i+j)%2;auto st=std::chrono::steady_clock::now();\n\
    \               out[p]=p?topology_run<New>(a,e):topology_run<Old>(a,e);\n    \
    \           ms[p].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-st).count());\n\
    \           }\n           if(out[0]!=out[1])std::abort();\n           ratios.push_back(ms[1].back()/ms[0].back());\n\
    \       }\n       for(auto& d:ms)std::sort(d.begin(),d.end());\n       std::sort(ratios.begin(),ratios.end());\n\
    \       std::cout<<\"unweighted \"<<n<<\" / \"<<q<<\" shape=\"<<shape<<\" old/shared\
    \ median \"\n                <<ms[0][6]<<\" / \"<<ms[1][6]<<\" ms, median paired\
    \ ratio \"<<ratios[6]<<std::endl;\n   }\n}\nint main(int argc,char** argv){\n\
    \   std::mt19937_64 r(221216);\n   if(argc>1&&std::string_view(argv[1])==\"topology\"\
    ){\n       topology_bench(r);\n       return 0;\n   }\n   std::size_t checked=0;\n\
    \   for(int it=0;it<3600;++it){\n       const int n=1+r()%28;\n       std::vector<int>a(n);std::vector<F>w(n);\n\
    \       for(auto& x:a)x=r()%n;\n       for(auto& x:w)x=random_map(r);\n      \
    \ std::vector<Event> e(1+r()%120);\n       for(auto& x:e){x={int(r()%3),int(r()%n),int(r()%n),r()%3==0?r():r()%150,random_map(r)};}\n\
    \       if(it<200)e.insert(e.end(),{{0,0,0,0,id},{0,0,0,~U(0),id},{1,0,0,0,id},{2,0,0,0,{3,1,4,0,2}},{0,0,0,~U(0),id}});\n\
    \       auto gold=run(a,w,e,0);\n       if(run(a,w,e,1)!=gold||run(a,w,e,2)!=gold)std::abort();\n\
    \       checked+=gold.size();\n   }\n   std::cout<<\"3600 mutable graph sequences,\
    \ \"<<checked<<\" exact finite-function + endpoint results match direct and static\
    \ rebuild\"<<std::endl;\n   if(argc>1)return 0;\n   topology_bench(r);\n   for(auto\
    \ [n,q,shape]:std::vector<std::tuple<int,int,int>>{\n       {11000,2400,0},{24000,3300,0},{24000,3300,1},{80000,42000,2},{24000,15000,3}\n\
    \   }){\n       std::vector<int>a(n);\n       for(int i=0;i<n;++i)a[i]=shape==1?i:shape==2?int(r()%n):(i+1)%n;\n\
    \       std::vector<F>w(n);for(auto& x:w)x=random_map(r);\n       std::vector<Event>\
    \ e;\n       for(int i=0;i<q;++i){\n           int x=r()%n;\n           if(shape!=2&&i%3==1)e.push_back({1,shape==1?x:n-1,shape==1?(x^1):int(r()%20),0,id});\n\
    \           if(shape!=2&&i%3==2)e.push_back({2,x,0,0,random_map(r)});\n      \
    \     e.push_back({0,int(r()%n),0,shape==1||shape==3?r()%4:r(),id});\n       }\n\
    \       std::vector<double> ms[3];\n       for(int iter=0;iter<3;++iter){\n  \
    \         std::vector<Answer> got[3];\n           for(int j=0;j<3;++j){\n    \
    \           const int mode=(iter+j)%3;const auto st=std::chrono::steady_clock::now();\n\
    \               got[mode]=run(a,w,e,mode);\n               ms[mode].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-st).count());\n\
    \           }\n           if(got[0]!=got[1]||got[0]!=got[2])std::abort();\n  \
    \     }\n       for(auto& x:ms)std::sort(x.begin(),x.end());\n       std::cout<<n<<\"\
    \ / \"<<q<<\" shape=\"<<shape<<\" direct/LCT/static rebuild medians \"<<ms[0][1]<<\"\
    \ \"<<ms[1][1]<<\" \"<<ms[2][1]<<std::endl;\n   }\n}\n"
  code: "#include \"../fast/graph/DynamicFunctionalGraphFold.hpp\"\n#include \"../daily/graph/FunctionalGraphFold.hpp\"\
    \n#include \"../tests/dynamic_functional_graph_reference.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <chrono>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <iostream>\n#include <limits>\n#include <optional>\n#include <random>\n\
    #include <tuple>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    \nusing U=std::uint64_t;\nusing F=std::array<unsigned char,5>;\nconstexpr F id{0,1,2,3,4};\n\
    struct Compose {\n    F operator()(F a,F b) const {\n        F c{};\n        for(unsigned\
    \ i=0;i<c.size();++i)c[i]=b[a[i]];\n        return c;\n    }\n};\nconst Compose\
    \ op{};\nstruct Answer {\n    int endpoint;\n    F fold;\n    bool operator==(const\
    \ Answer&) const = default;\n};\nF power(F a,U k){\n    F o=id;\n    while(k){\n\
    \       if(k&1)o=op(o,a);\n       k>>=1;\n       if(k)a=op(a,a);\n    }\n    return\
    \ o;\n}\nusing Dynamic=eez::fast::DynamicFunctionalGraphFold<F,Compose>;\nclass\
    \ Direct {\n    const std::vector<int>& to;\n    const std::vector<F>& w;\n  \
    \  std::vector<int> stamp,pos,path;\n    int timer=0;\n    F sub(int l,int r)const{\n\
    \      F o=id;for(int i=l;i<r;++i)o=op(o,w[path[i]]);return o;\n    }\npublic:\n\
    \    Direct(const std::vector<int>& to0,const std::vector<F>& w0):to(to0),w(w0),stamp(to.size()),pos(to.size()){}\n\
    \    Answer fold(int v,U k){\n      ++timer;path.clear();\n      while(k>path.size()&&stamp[v]!=timer){\n\
    \         stamp[v]=timer;pos[v]=path.size();\n         path.push_back(v);v=to[v];\n\
    \      }\n      const int n=path.size();if(k==path.size())return {v,sub(0,n)};\n\
    \      const int d=pos[v],C=n-d,rem=(k-d)%C;const U laps=(k-d)/C;\n      return\
    \ {path[d+rem],op(op(sub(0,d),power(sub(d,n),laps)),sub(d,d+rem))};\n    }\n};\n\
    struct Event{int type,x,y;U k;F w;};\nF random_map(std::mt19937_64& r){\n    F\
    \ w=id;\n    if(r()%2)std::shuffle(w.begin(),w.end(),r);\n    else for(auto& x:w)x=r()%w.size();\n\
    \    return w;\n}\nstd::vector<Answer> run(std::vector<int> to,std::vector<F>w,const\
    \ std::vector<Event>& ev,int mode){\n   std::vector<Answer> out;out.reserve(ev.size());\n\
    \   if(mode==1){\n      Dynamic d(to,w,id,op);\n      for(const auto& e:ev){\n\
    \          if(e.type==0){auto a=d.fold_and_jump(e.x,e.k);out.push_back({a.endpoint,a.aggregate});}\n\
    \          else if(e.type==1)d.set_next(e.x,e.y);\n          else d.set_label(e.x,e.w);\n\
    \      }\n   }else if(mode==0){\n      Direct d(to,w);\n      for(const auto&\
    \ e:ev){\n          if(e.type==0)out.push_back(d.fold(e.x,e.k));\n          else\
    \ if(e.type==1)to[e.x]=e.y;\n          else w[e.x]=e.w;\n      }\n   }else{\n\
    \      std::optional<eez::daily::FunctionalGraphFold<F, Compose>> d;\n      bool\
    \ dirty=true;\n      for(const auto& e:ev){\n          if(e.type==0){\n      \
    \       if(dirty){d.emplace(to,w,id,op);dirty=false;}\n             out.push_back({d->jump(e.x,e.k),d->fold(e.x,e.k)});\n\
    \          }else if(e.type==1){dirty|=to[e.x]!=e.y;to[e.x]=e.y;}\n          else{dirty|=w[e.x]!=e.w;w[e.x]=e.w;}\n\
    \      }\n   }\n   return out;\n}\ntemplate<class Topology>\nstd::vector<std::array<int,3>>\
    \ topology_run(const std::vector<int>& next,const std::vector<Event>& e){\n  \
    \ Topology g(next);\n   std::vector<std::array<int,3>> out;\n   for(const auto\
    \ x:e){\n      if(x.type==1)g.set_next(x.x,x.y);\n      else if(x.type==0)out.push_back({0,g.jump(x.x,x.k),0});\n\
    \      else if(x.type==2){auto v=g.orbit(x.x);out.push_back({v.entry,v.tail_length,v.cycle_length});}\n\
    \      else out.push_back({1,g.next(x.x),0});\n   }\n   return out;\n}\n\nvoid\
    \ topology_bench(std::mt19937_64& rng) {\n   using Old=eez::dynamic_functional_reference::DynamicFunctionalGraph;\n\
    \   using New=eez::daily::DynamicFunctionalGraph;\n   std::cout<<\"original/shared\
    \ unweighted object sizes \"<<sizeof(Old)<<\" \"<<sizeof(New)<<\" bytes\"<<std::endl;\n\
    \   constexpr int n=55000,q=75000;\n   for(int shape=0;shape<2;++shape){\n   \
    \    std::vector<int> a(n);for(int i=0;i<n;++i)a[i]=shape?int(rng()%n):(i+1)%n;\n\
    \       std::vector<Event> e;\n       for(int i=0;i<q;++i){\n           int x=int(rng()%n);\n\
    \           e.push_back({i%4,shape||i%4!=1?x:n-1,shape?int(rng()%n):int(rng()%23),rng(),id});\n\
    \       }\n       std::vector<double> ms[2];\n       std::vector<double> ratios;\n\
    \       for(int i=0;i<13;++i){\n           std::vector<std::array<int,3>> out[2];\n\
    \           for(int j=0;j<2;++j){\n               int p=(i+j)%2;auto st=std::chrono::steady_clock::now();\n\
    \               out[p]=p?topology_run<New>(a,e):topology_run<Old>(a,e);\n    \
    \           ms[p].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-st).count());\n\
    \           }\n           if(out[0]!=out[1])std::abort();\n           ratios.push_back(ms[1].back()/ms[0].back());\n\
    \       }\n       for(auto& d:ms)std::sort(d.begin(),d.end());\n       std::sort(ratios.begin(),ratios.end());\n\
    \       std::cout<<\"unweighted \"<<n<<\" / \"<<q<<\" shape=\"<<shape<<\" old/shared\
    \ median \"\n                <<ms[0][6]<<\" / \"<<ms[1][6]<<\" ms, median paired\
    \ ratio \"<<ratios[6]<<std::endl;\n   }\n}\nint main(int argc,char** argv){\n\
    \   std::mt19937_64 r(221216);\n   if(argc>1&&std::string_view(argv[1])==\"topology\"\
    ){\n       topology_bench(r);\n       return 0;\n   }\n   std::size_t checked=0;\n\
    \   for(int it=0;it<3600;++it){\n       const int n=1+r()%28;\n       std::vector<int>a(n);std::vector<F>w(n);\n\
    \       for(auto& x:a)x=r()%n;\n       for(auto& x:w)x=random_map(r);\n      \
    \ std::vector<Event> e(1+r()%120);\n       for(auto& x:e){x={int(r()%3),int(r()%n),int(r()%n),r()%3==0?r():r()%150,random_map(r)};}\n\
    \       if(it<200)e.insert(e.end(),{{0,0,0,0,id},{0,0,0,~U(0),id},{1,0,0,0,id},{2,0,0,0,{3,1,4,0,2}},{0,0,0,~U(0),id}});\n\
    \       auto gold=run(a,w,e,0);\n       if(run(a,w,e,1)!=gold||run(a,w,e,2)!=gold)std::abort();\n\
    \       checked+=gold.size();\n   }\n   std::cout<<\"3600 mutable graph sequences,\
    \ \"<<checked<<\" exact finite-function + endpoint results match direct and static\
    \ rebuild\"<<std::endl;\n   if(argc>1)return 0;\n   topology_bench(r);\n   for(auto\
    \ [n,q,shape]:std::vector<std::tuple<int,int,int>>{\n       {11000,2400,0},{24000,3300,0},{24000,3300,1},{80000,42000,2},{24000,15000,3}\n\
    \   }){\n       std::vector<int>a(n);\n       for(int i=0;i<n;++i)a[i]=shape==1?i:shape==2?int(r()%n):(i+1)%n;\n\
    \       std::vector<F>w(n);for(auto& x:w)x=random_map(r);\n       std::vector<Event>\
    \ e;\n       for(int i=0;i<q;++i){\n           int x=r()%n;\n           if(shape!=2&&i%3==1)e.push_back({1,shape==1?x:n-1,shape==1?(x^1):int(r()%20),0,id});\n\
    \           if(shape!=2&&i%3==2)e.push_back({2,x,0,0,random_map(r)});\n      \
    \     e.push_back({0,int(r()%n),0,shape==1||shape==3?r()%4:r(),id});\n       }\n\
    \       std::vector<double> ms[3];\n       for(int iter=0;iter<3;++iter){\n  \
    \         std::vector<Answer> got[3];\n           for(int j=0;j<3;++j){\n    \
    \           const int mode=(iter+j)%3;const auto st=std::chrono::steady_clock::now();\n\
    \               got[mode]=run(a,w,e,mode);\n               ms[mode].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-st).count());\n\
    \           }\n           if(got[0]!=got[1]||got[0]!=got[2])std::abort();\n  \
    \     }\n       for(auto& x:ms)std::sort(x.begin(),x.end());\n       std::cout<<n<<\"\
    \ / \"<<q<<\" shape=\"<<shape<<\" direct/LCT/static rebuild medians \"<<ms[0][1]<<\"\
    \ \"<<ms[1][1]<<\" \"<<ms[2][1]<<std::endl;\n   }\n}\n"
  dependsOn:
  - fast/graph/DynamicFunctionalGraphFold.hpp
  - daily/graph/DynamicFunctionalGraph.hpp
  - daily/graph/FunctionalGraphFold.hpp
  - daily/graph/FunctionalGraph.hpp
  - tests/dynamic_functional_graph_reference.hpp
  isVerificationFile: false
  path: benchmarks/dynamic_functional_graph_fold.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/dynamic_functional_graph_fold.cpp
layout: document
redirect_from:
- /library/benchmarks/dynamic_functional_graph_fold.cpp
- /library/benchmarks/dynamic_functional_graph_fold.cpp.html
title: benchmarks/dynamic_functional_graph_fold.cpp
---
