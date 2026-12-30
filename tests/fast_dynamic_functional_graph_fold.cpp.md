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
    #line 5 \"tests/fast_dynamic_functional_graph_fold.cpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <concepts>\n#line 9 \"tests/fast_dynamic_functional_graph_fold.cpp\"\
    \n#include <iostream>\n#include <functional>\n#line 12 \"tests/fast_dynamic_functional_graph_fold.cpp\"\
    \n#include <random>\n#line 17 \"tests/fast_dynamic_functional_graph_fold.cpp\"\
    \n\nusing U=std::uint64_t;\nusing Function=std::array<unsigned char,5>;\nconstexpr\
    \ Function identity{0,1,2,3,4};\n\nstruct Compose {\n    Function operator()(Function\
    \ first,Function second) const noexcept {\n        Function out{};\n        for\
    \ (unsigned i=0;i<out.size();++i) out[i]=second[first[i]];\n        return out;\n\
    \    }\n};\nconst Compose compose{};\nusing Graph=eez::fast::DynamicFunctionalGraphFold<Function,Compose>;\n\
    \nstruct Result {\n    int endpoint;\n    Function aggregate;\n};\n\n// Independent\
    \ exponent oracle: walk each input of the finite function\n// until its own (at\
    \ most five-state) orbit repeats.\nstatic Function repeat(Function f,U steps)\
    \ {\n    Function out{};\n    for (unsigned s=0;s<f.size();++s) {\n        std::array<int,5>\
    \ visited{};\n        visited.fill(-1);\n        std::vector<unsigned> orbit;\n\
    \        unsigned x=s;\n        while (visited[x]<0) {\n            visited[x]=static_cast<int>(orbit.size());\n\
    \            orbit.push_back(x); x=f[x];\n        }\n        const U tail=static_cast<U>(visited[x]);\n\
    \        const auto pos=steps<orbit.size()?steps:tail+(steps-tail)%(orbit.size()-tail);\n\
    \        out[s]=static_cast<unsigned char>(orbit[pos]);\n    }\n    return out;\n\
    }\n\nstatic Result brute(const std::vector<int>& next,const std::vector<Function>&\
    \ labels,int start,U k) {\n    std::vector<int> order,first(next.size(),-1);\n\
    \    int x=start;\n    while (first[x]<0) {\n        first[x]=static_cast<int>(order.size());order.push_back(x);\n\
    \        x=next[x];\n    }\n    const auto span=[&](std::size_t a,std::size_t\
    \ b) {\n        auto ans=identity;\n        for (std::size_t i=a;i<b;++i) ans=compose(ans,labels[order[i]]);\n\
    \        return ans;\n    };\n    if (k<order.size()) return {order[k],span(0,static_cast<std::size_t>(k))};\n\
    \    const U tail=static_cast<U>(first[x]),cycle=order.size()-tail;\n    const\
    \ U rem=(k-tail)%cycle;\n    auto ans=span(0,tail);\n    ans=compose(ans,repeat(span(tail,order.size()),(k-tail)/cycle));\n\
    \    ans=compose(ans,span(tail,tail+rem));\n    return {order[tail+rem],ans};\n\
    }\n\nstatic Function random_map(std::mt19937_64& rng) {\n    Function f=identity;\n\
    \    if (rng()%3==0) std::shuffle(f.begin(),f.end(),rng);\n    else for (auto&\
    \ x:f) x=static_cast<unsigned char>(rng()%f.size());\n    return f;\n}\n\nstatic\
    \ void compare(Graph& graph,const std::vector<int>& next,const std::vector<Function>&\
    \ labels,\n                    int x,U k) {\n    const auto e=brute(next,labels,x,k);\n\
    \    const auto a=graph.fold_and_jump(x,k);\n    assert(a.endpoint==e.endpoint&&a.aggregate==e.aggregate);\n\
    \    if (k%7==0) {\n        assert(graph.jump(x,k)==e.endpoint);\n        assert(graph.fold(x,k)==e.aggregate);\n\
    \    }\n}\n\nstatic void api_controls() {\n    const int next[]{1,2,1};\n    const\
    \ Function labels[]{ {1,2,0,4,3}, {4,1,3,0,2}, {2,4,1,0,3} };\n    const std::vector<int>\
    \ a(std::begin(next),std::end(next));\n    const std::vector<Function> w(std::begin(labels),std::end(labels));\n\
    \    Graph g(next,labels,identity,compose);\n    assert(g.size()==3&&g.next(0)==1&&g.label(0)==labels[0]);\n\
    \    const auto oz=g.orbit(0);\n    assert(oz.entry==1&&oz.tail_length==1&&oz.cycle_length==2);\n\
    \    for (U k:{U(0),U(1),U(2),U(3),U(4),std::numeric_limits<U>::max()}) compare(g,a,w,0,k);\n\
    \    assert(g.fold(0,1)==labels[0]); // Label belongs to the source, not to the\
    \ arrival.\n\n    {\n        Graph empty(std::span<const int>{},std::span<const\
    \ Function>{},identity,compose);\n        assert(empty.size()==0);\n        try\
    \ { (void)empty.fold_and_jump(0,0); assert(false); }\n        catch (const std::out_of_range&)\
    \ {}\n    }\n    try { Graph bad(next,std::span<const Function>(labels,1),identity,compose);\
    \ (void)bad; assert(false); }\n    catch (const std::invalid_argument&) {}\n \
    \   {\n        const int bad_next[]{1,2,3};\n        try { Graph bad(bad_next,labels,identity,compose);\
    \ (void)bad; assert(false); }\n        catch (const std::out_of_range&) {}\n \
    \   }\n    try { (void)g.fold_and_jump(-1,0); assert(false); }\n    catch (const\
    \ std::out_of_range&) {}\n    try { g.set_next(0,3); assert(false); }\n    catch\
    \ (const std::out_of_range&) {}\n    try { g.set_label(3,identity); assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n    try { (void)g.label(-1); assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n\n    struct NonDefault {\n    \
    \    Function value;\n        NonDefault()=delete;\n        explicit NonDefault(Function\
    \ f) : value(f) {}\n    };\n    const NonDefault v[]{NonDefault(labels[0]),NonDefault(labels[1]),NonDefault(labels[2])};\n\
    \    const auto f=[](const NonDefault& x,const NonDefault& y) noexcept {\n   \
    \     return NonDefault(compose(x.value,y.value));\n    };\n    eez::fast::DynamicFunctionalGraphFold<NonDefault,decltype(f)>\
    \ t(next,v,NonDefault(identity),f);\n    assert(t.fold(0,3).value==compose(compose(labels[0],labels[1]),labels[2]));\n\
    \n    const bool enabled[]{true,true,false};\n    eez::fast::DynamicFunctionalGraphFold\
    \ switches(\n        std::span<const int>(next),std::span<const bool>(enabled),true,std::logical_and<bool>());\n\
    \    assert(!switches.label(2)&&!switches.fold(0,3));\n    switches.set_label(2,true);\n\
    \    assert(switches.label(2)&&switches.fold(0,std::numeric_limits<U>::max()));\n\
    \n    // A merely convertible vector<bool> proxy does not satisfy a constrained\n\
    \    // generic callable. Exercise tail, full cycle, remainder and rewiring.\n\
    \    const auto parity=[]<std::same_as<bool> B>(B x,B y) noexcept { return x!=y;\
    \ };\n    eez::fast::DynamicFunctionalGraphFold bits(\n        std::span<const\
    \ int>(next),std::span<const bool>(enabled),false,parity);\n    const U M=std::numeric_limits<U>::max();\n\
    \    assert(bits.label(0)&&!bits.label(2));\n    assert(!bits.fold(0,0)&&bits.fold(0,1)&&!bits.fold(0,2));\n\
    \    const auto long_walk=bits.fold_and_jump(0,M-1);\n    assert(long_walk.endpoint==2&&!long_walk.aggregate);\n\
    \    bits.set_label(2,true);\n    assert(bits.fold(0,M));\n    bits.set_next(2,0);\n\
    \    const auto rewired=bits.fold_and_jump(0,M);\n    assert(rewired.endpoint==0&&rewired.aggregate);\n\
    }\n\nstatic void cycle_stress() {\n    const int n=45000;\n    std::vector<int>\
    \ next(n);\n    std::vector<Function> labels(n,identity);\n    for (int i=0;i<n;++i)\
    \ next[i]=(i+1)%n;\n    labels.back()={1,2,3,4,0};\n    Graph graph(next,labels,identity,compose);\n\
    \    std::mt19937_64 rng(262040);\n    for (int i=0;i<3500;++i) {\n        const\
    \ int x=static_cast<int>(rng()%n);\n        const U k=i%13==0?std::numeric_limits<U>::max():rng();\n\
    \        const auto forward=__uint128_t(k)+x;\n        const auto endpoint=static_cast<int>(forward%n);\n\
    \        const auto passes=static_cast<U>(forward/n);\n        const auto got=graph.fold_and_jump(x,k);\n\
    \        assert(got.endpoint==endpoint&&got.aggregate==repeat(labels.back(),passes));\n\
    \    }\n    // Break a represented cycle edge, join a self-loop component, and\n\
    \    // update the label of the edge that may be the omitted cycle edge.\n   \
    \ next[n-2]=n-2;graph.set_next(n-2,n-2);\n    labels[n-2]={3,0,2,1,4};graph.set_label(n-2,labels[n-2]);\n\
    \    compare(graph,next,labels,0,std::numeric_limits<U>::max());\n    next[n-2]=0;graph.set_next(n-2,0);\n\
    \    compare(graph,next,labels,n-1,std::numeric_limits<U>::max()-1);\n    next[n-1]=n-1;graph.set_next(n-1,n-1);\n\
    \    compare(graph,next,labels,n-1,100);\n    compare(graph,next,labels,n-3,1000000);\n\
    }\n\nstatic void topology_compatibility() {\n    using Old=eez::dynamic_functional_reference::DynamicFunctionalGraph;\n\
    \    using New=eez::daily::DynamicFunctionalGraph;\n    static_assert(std::is_same_v<decltype(&New::size),int\
    \ (New::*)() const>);\n    static_assert(std::is_same_v<decltype(&New::next),int\
    \ (New::*)(int) const>);\n    static_assert(std::is_same_v<decltype(&New::set_next),void\
    \ (New::*)(int,int)>);\n    static_assert(std::is_same_v<decltype(&New::jump),int\
    \ (New::*)(int,U)>);\n    static_assert(std::is_same_v<decltype(&New::orbit),eez::daily::DynamicFunctionalOrbit\
    \ (New::*)(int)>);\n    std::mt19937_64 rng(538216);\n    std::size_t checked=0;\n\
    \    for (int rep=0;rep<1700;++rep) {\n        const int n=1+static_cast<int>(rng()%67);\n\
    \        std::vector<int> next(n);\n        for (auto& x:next) x=static_cast<int>(rng()%n);\n\
    \        New g(next);\n        Old h(next);\n        assert(g.size()==h.size()&&g.size()==n);\n\
    \        for (int j=0;j<85;++j) {\n            const int x=static_cast<int>(rng()%n),y=static_cast<int>(rng()%n);\n\
    \            const U k=rng()%3 ? rng() : std::numeric_limits<U>::max();\n    \
    \        if (j%4==0) {\n                // Includes documented no-op reassignment\
    \ and reassignment\n                // across previously distinct components.\n\
    \                const int z=j%16==0?next[x]:y;\n                g.set_next(x,z);h.set_next(x,z);next[x]=z;\n\
    \            } else if (j%4==1) {\n                assert(g.next(x)==h.next(x)&&g.next(x)==next[x]);\n\
    \            } else if (j%4==2) {\n                assert(g.jump(x,k)==h.jump(x,k));\n\
    \            } else {\n                const auto a=g.orbit(x);\n            \
    \    const auto b=h.orbit(x);\n                assert(a.entry==b.entry&&a.tail_length==b.tail_length&&a.cycle_length==b.cycle_length);\n\
    \            }\n            ++checked;\n        }\n    }\n    {\n        New g(std::span<const\
    \ int>{});Old h(std::span<const int>{});\n        assert(g.size()==0&&h.size()==0);\n\
    \        auto bad=[](auto& t,int mode) {\n            try {\n                if\
    \ (mode==0) (void)t.next(0);\n                if (mode==1) t.set_next(0,0);\n\
    \                if (mode==2) (void)t.jump(0,0);\n                if (mode==3)\
    \ (void)t.orbit(0);\n            } catch (const std::out_of_range&) { return true;\
    \ }\n            return false;\n        };\n        for (int i=0;i<4;++i) assert(bad(g,i)&&bad(h,i));\n\
    \        const int invalid[]{1};\n        const auto constructor=[]<class T>(std::span<const\
    \ int> a) {\n            try { T t(a);(void)t; }\n            catch (const std::out_of_range&)\
    \ { return true; }\n            return false;\n        };\n        assert(constructor.template\
    \ operator()<New>(invalid));\n        assert(constructor.template operator()<Old>(invalid));\n\
    \    }\n    std::cout<<checked<<\" topology operations match frozen prior public\
    \ implementation\"<<std::endl;\n}\n\nint main() {\n    api_controls();\n    topology_compatibility();\n\
    \    std::size_t checked=0;\n    const auto M=std::numeric_limits<U>::max();\n\
    \    // Enumerate every complete topology through four vertices and exercise\n\
    \    // reattachment even when the removed edge is the stored cycle edge.\n  \
    \  for (int n=1,count=1;n<=4;++n) {\n        count=1;\n        for (int i=0;i<n;++i)\
    \ count*=n;\n        for (int e=0;e<count;++e) {\n            int key=e;\n   \
    \         std::vector<int> to(n);\n            std::vector<Function> labels(n,identity);\n\
    \            for (int i=0;i<n;++i) {to[i]=key%n;key/=n;std::rotate(labels[i].begin(),labels[i].begin()+i,labels[i].end());}\n\
    \            Graph f(to,labels,identity,compose);\n            for (int i=0;i<n;++i)\
    \ {\n                for (int j=0;j<n;++j) {\n                    to[i]=j;f.set_next(i,j);\n\
    \                    for (int x=0;x<n;++x) { compare(f,to,labels,x,M-(i+j+x));++checked;\
    \ }\n                }\n            }\n        }\n    }\n    std::mt19937_64 rng(221216);\n\
    \    for (int e=0;e<3700;++e) {\n        const int n=1+static_cast<int>(rng()%31);\n\
    \        std::vector<int> next(n);\n        std::vector<Function> labels(n);\n\
    \        for (int i=0;i<n;++i) { next[i]=static_cast<int>(rng()%n);labels[i]=random_map(rng);\
    \ }\n        Graph g(next,labels,identity,compose);\n        for (int j=0;j<90;++j)\
    \ {\n            const int x=static_cast<int>(rng()%n),y=static_cast<int>(rng()%n);\n\
    \            const int kind=static_cast<int>(rng()%5);\n            if (kind==0)\
    \ { next[x]=y;g.set_next(x,y);assert(g.next(x)==y); }\n            else if (kind==1)\
    \ { labels[x]=random_map(rng);g.set_label(x,labels[x]);assert(g.label(x)==labels[x]);\
    \ }\n            else {\n                const auto k=(kind==2 ? rng()%100 : kind==3\
    \ ? rng() : M);\n                compare(g,next,labels,x,k);\n               \
    \ if (e<45&&j%7==0) {\n                    const eez::daily::FunctionalGraphFold\
    \ legacy(std::span<const int>(next),\n                        std::span<const\
    \ Function>(labels),identity,compose);\n                    const auto res=g.fold_and_jump(x,k);\n\
    \                    assert(res.endpoint==legacy.jump(x,k)&&res.aggregate==legacy.fold(x,k));\n\
    \                }\n                ++checked;\n            }\n        }\n   \
    \ }\n    cycle_stress();\n    std::cout<<checked<<\" independent exact dynamic\
    \ noncommutative fold+endpoint comparisons, plus 3500 long cycles\"<<std::endl;\n\
    }\n"
  code: "#include \"../fast/graph/DynamicFunctionalGraphFold.hpp\"\n#include \"../daily/graph/FunctionalGraphFold.hpp\"\
    \n#include \"dynamic_functional_graph_reference.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <concepts>\n#include <cstdint>\n\
    #include <iostream>\n#include <functional>\n#include <limits>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <type_traits>\n#include <vector>\n\
    \nusing U=std::uint64_t;\nusing Function=std::array<unsigned char,5>;\nconstexpr\
    \ Function identity{0,1,2,3,4};\n\nstruct Compose {\n    Function operator()(Function\
    \ first,Function second) const noexcept {\n        Function out{};\n        for\
    \ (unsigned i=0;i<out.size();++i) out[i]=second[first[i]];\n        return out;\n\
    \    }\n};\nconst Compose compose{};\nusing Graph=eez::fast::DynamicFunctionalGraphFold<Function,Compose>;\n\
    \nstruct Result {\n    int endpoint;\n    Function aggregate;\n};\n\n// Independent\
    \ exponent oracle: walk each input of the finite function\n// until its own (at\
    \ most five-state) orbit repeats.\nstatic Function repeat(Function f,U steps)\
    \ {\n    Function out{};\n    for (unsigned s=0;s<f.size();++s) {\n        std::array<int,5>\
    \ visited{};\n        visited.fill(-1);\n        std::vector<unsigned> orbit;\n\
    \        unsigned x=s;\n        while (visited[x]<0) {\n            visited[x]=static_cast<int>(orbit.size());\n\
    \            orbit.push_back(x); x=f[x];\n        }\n        const U tail=static_cast<U>(visited[x]);\n\
    \        const auto pos=steps<orbit.size()?steps:tail+(steps-tail)%(orbit.size()-tail);\n\
    \        out[s]=static_cast<unsigned char>(orbit[pos]);\n    }\n    return out;\n\
    }\n\nstatic Result brute(const std::vector<int>& next,const std::vector<Function>&\
    \ labels,int start,U k) {\n    std::vector<int> order,first(next.size(),-1);\n\
    \    int x=start;\n    while (first[x]<0) {\n        first[x]=static_cast<int>(order.size());order.push_back(x);\n\
    \        x=next[x];\n    }\n    const auto span=[&](std::size_t a,std::size_t\
    \ b) {\n        auto ans=identity;\n        for (std::size_t i=a;i<b;++i) ans=compose(ans,labels[order[i]]);\n\
    \        return ans;\n    };\n    if (k<order.size()) return {order[k],span(0,static_cast<std::size_t>(k))};\n\
    \    const U tail=static_cast<U>(first[x]),cycle=order.size()-tail;\n    const\
    \ U rem=(k-tail)%cycle;\n    auto ans=span(0,tail);\n    ans=compose(ans,repeat(span(tail,order.size()),(k-tail)/cycle));\n\
    \    ans=compose(ans,span(tail,tail+rem));\n    return {order[tail+rem],ans};\n\
    }\n\nstatic Function random_map(std::mt19937_64& rng) {\n    Function f=identity;\n\
    \    if (rng()%3==0) std::shuffle(f.begin(),f.end(),rng);\n    else for (auto&\
    \ x:f) x=static_cast<unsigned char>(rng()%f.size());\n    return f;\n}\n\nstatic\
    \ void compare(Graph& graph,const std::vector<int>& next,const std::vector<Function>&\
    \ labels,\n                    int x,U k) {\n    const auto e=brute(next,labels,x,k);\n\
    \    const auto a=graph.fold_and_jump(x,k);\n    assert(a.endpoint==e.endpoint&&a.aggregate==e.aggregate);\n\
    \    if (k%7==0) {\n        assert(graph.jump(x,k)==e.endpoint);\n        assert(graph.fold(x,k)==e.aggregate);\n\
    \    }\n}\n\nstatic void api_controls() {\n    const int next[]{1,2,1};\n    const\
    \ Function labels[]{ {1,2,0,4,3}, {4,1,3,0,2}, {2,4,1,0,3} };\n    const std::vector<int>\
    \ a(std::begin(next),std::end(next));\n    const std::vector<Function> w(std::begin(labels),std::end(labels));\n\
    \    Graph g(next,labels,identity,compose);\n    assert(g.size()==3&&g.next(0)==1&&g.label(0)==labels[0]);\n\
    \    const auto oz=g.orbit(0);\n    assert(oz.entry==1&&oz.tail_length==1&&oz.cycle_length==2);\n\
    \    for (U k:{U(0),U(1),U(2),U(3),U(4),std::numeric_limits<U>::max()}) compare(g,a,w,0,k);\n\
    \    assert(g.fold(0,1)==labels[0]); // Label belongs to the source, not to the\
    \ arrival.\n\n    {\n        Graph empty(std::span<const int>{},std::span<const\
    \ Function>{},identity,compose);\n        assert(empty.size()==0);\n        try\
    \ { (void)empty.fold_and_jump(0,0); assert(false); }\n        catch (const std::out_of_range&)\
    \ {}\n    }\n    try { Graph bad(next,std::span<const Function>(labels,1),identity,compose);\
    \ (void)bad; assert(false); }\n    catch (const std::invalid_argument&) {}\n \
    \   {\n        const int bad_next[]{1,2,3};\n        try { Graph bad(bad_next,labels,identity,compose);\
    \ (void)bad; assert(false); }\n        catch (const std::out_of_range&) {}\n \
    \   }\n    try { (void)g.fold_and_jump(-1,0); assert(false); }\n    catch (const\
    \ std::out_of_range&) {}\n    try { g.set_next(0,3); assert(false); }\n    catch\
    \ (const std::out_of_range&) {}\n    try { g.set_label(3,identity); assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n    try { (void)g.label(-1); assert(false);\
    \ }\n    catch (const std::out_of_range&) {}\n\n    struct NonDefault {\n    \
    \    Function value;\n        NonDefault()=delete;\n        explicit NonDefault(Function\
    \ f) : value(f) {}\n    };\n    const NonDefault v[]{NonDefault(labels[0]),NonDefault(labels[1]),NonDefault(labels[2])};\n\
    \    const auto f=[](const NonDefault& x,const NonDefault& y) noexcept {\n   \
    \     return NonDefault(compose(x.value,y.value));\n    };\n    eez::fast::DynamicFunctionalGraphFold<NonDefault,decltype(f)>\
    \ t(next,v,NonDefault(identity),f);\n    assert(t.fold(0,3).value==compose(compose(labels[0],labels[1]),labels[2]));\n\
    \n    const bool enabled[]{true,true,false};\n    eez::fast::DynamicFunctionalGraphFold\
    \ switches(\n        std::span<const int>(next),std::span<const bool>(enabled),true,std::logical_and<bool>());\n\
    \    assert(!switches.label(2)&&!switches.fold(0,3));\n    switches.set_label(2,true);\n\
    \    assert(switches.label(2)&&switches.fold(0,std::numeric_limits<U>::max()));\n\
    \n    // A merely convertible vector<bool> proxy does not satisfy a constrained\n\
    \    // generic callable. Exercise tail, full cycle, remainder and rewiring.\n\
    \    const auto parity=[]<std::same_as<bool> B>(B x,B y) noexcept { return x!=y;\
    \ };\n    eez::fast::DynamicFunctionalGraphFold bits(\n        std::span<const\
    \ int>(next),std::span<const bool>(enabled),false,parity);\n    const U M=std::numeric_limits<U>::max();\n\
    \    assert(bits.label(0)&&!bits.label(2));\n    assert(!bits.fold(0,0)&&bits.fold(0,1)&&!bits.fold(0,2));\n\
    \    const auto long_walk=bits.fold_and_jump(0,M-1);\n    assert(long_walk.endpoint==2&&!long_walk.aggregate);\n\
    \    bits.set_label(2,true);\n    assert(bits.fold(0,M));\n    bits.set_next(2,0);\n\
    \    const auto rewired=bits.fold_and_jump(0,M);\n    assert(rewired.endpoint==0&&rewired.aggregate);\n\
    }\n\nstatic void cycle_stress() {\n    const int n=45000;\n    std::vector<int>\
    \ next(n);\n    std::vector<Function> labels(n,identity);\n    for (int i=0;i<n;++i)\
    \ next[i]=(i+1)%n;\n    labels.back()={1,2,3,4,0};\n    Graph graph(next,labels,identity,compose);\n\
    \    std::mt19937_64 rng(262040);\n    for (int i=0;i<3500;++i) {\n        const\
    \ int x=static_cast<int>(rng()%n);\n        const U k=i%13==0?std::numeric_limits<U>::max():rng();\n\
    \        const auto forward=__uint128_t(k)+x;\n        const auto endpoint=static_cast<int>(forward%n);\n\
    \        const auto passes=static_cast<U>(forward/n);\n        const auto got=graph.fold_and_jump(x,k);\n\
    \        assert(got.endpoint==endpoint&&got.aggregate==repeat(labels.back(),passes));\n\
    \    }\n    // Break a represented cycle edge, join a self-loop component, and\n\
    \    // update the label of the edge that may be the omitted cycle edge.\n   \
    \ next[n-2]=n-2;graph.set_next(n-2,n-2);\n    labels[n-2]={3,0,2,1,4};graph.set_label(n-2,labels[n-2]);\n\
    \    compare(graph,next,labels,0,std::numeric_limits<U>::max());\n    next[n-2]=0;graph.set_next(n-2,0);\n\
    \    compare(graph,next,labels,n-1,std::numeric_limits<U>::max()-1);\n    next[n-1]=n-1;graph.set_next(n-1,n-1);\n\
    \    compare(graph,next,labels,n-1,100);\n    compare(graph,next,labels,n-3,1000000);\n\
    }\n\nstatic void topology_compatibility() {\n    using Old=eez::dynamic_functional_reference::DynamicFunctionalGraph;\n\
    \    using New=eez::daily::DynamicFunctionalGraph;\n    static_assert(std::is_same_v<decltype(&New::size),int\
    \ (New::*)() const>);\n    static_assert(std::is_same_v<decltype(&New::next),int\
    \ (New::*)(int) const>);\n    static_assert(std::is_same_v<decltype(&New::set_next),void\
    \ (New::*)(int,int)>);\n    static_assert(std::is_same_v<decltype(&New::jump),int\
    \ (New::*)(int,U)>);\n    static_assert(std::is_same_v<decltype(&New::orbit),eez::daily::DynamicFunctionalOrbit\
    \ (New::*)(int)>);\n    std::mt19937_64 rng(538216);\n    std::size_t checked=0;\n\
    \    for (int rep=0;rep<1700;++rep) {\n        const int n=1+static_cast<int>(rng()%67);\n\
    \        std::vector<int> next(n);\n        for (auto& x:next) x=static_cast<int>(rng()%n);\n\
    \        New g(next);\n        Old h(next);\n        assert(g.size()==h.size()&&g.size()==n);\n\
    \        for (int j=0;j<85;++j) {\n            const int x=static_cast<int>(rng()%n),y=static_cast<int>(rng()%n);\n\
    \            const U k=rng()%3 ? rng() : std::numeric_limits<U>::max();\n    \
    \        if (j%4==0) {\n                // Includes documented no-op reassignment\
    \ and reassignment\n                // across previously distinct components.\n\
    \                const int z=j%16==0?next[x]:y;\n                g.set_next(x,z);h.set_next(x,z);next[x]=z;\n\
    \            } else if (j%4==1) {\n                assert(g.next(x)==h.next(x)&&g.next(x)==next[x]);\n\
    \            } else if (j%4==2) {\n                assert(g.jump(x,k)==h.jump(x,k));\n\
    \            } else {\n                const auto a=g.orbit(x);\n            \
    \    const auto b=h.orbit(x);\n                assert(a.entry==b.entry&&a.tail_length==b.tail_length&&a.cycle_length==b.cycle_length);\n\
    \            }\n            ++checked;\n        }\n    }\n    {\n        New g(std::span<const\
    \ int>{});Old h(std::span<const int>{});\n        assert(g.size()==0&&h.size()==0);\n\
    \        auto bad=[](auto& t,int mode) {\n            try {\n                if\
    \ (mode==0) (void)t.next(0);\n                if (mode==1) t.set_next(0,0);\n\
    \                if (mode==2) (void)t.jump(0,0);\n                if (mode==3)\
    \ (void)t.orbit(0);\n            } catch (const std::out_of_range&) { return true;\
    \ }\n            return false;\n        };\n        for (int i=0;i<4;++i) assert(bad(g,i)&&bad(h,i));\n\
    \        const int invalid[]{1};\n        const auto constructor=[]<class T>(std::span<const\
    \ int> a) {\n            try { T t(a);(void)t; }\n            catch (const std::out_of_range&)\
    \ { return true; }\n            return false;\n        };\n        assert(constructor.template\
    \ operator()<New>(invalid));\n        assert(constructor.template operator()<Old>(invalid));\n\
    \    }\n    std::cout<<checked<<\" topology operations match frozen prior public\
    \ implementation\"<<std::endl;\n}\n\nint main() {\n    api_controls();\n    topology_compatibility();\n\
    \    std::size_t checked=0;\n    const auto M=std::numeric_limits<U>::max();\n\
    \    // Enumerate every complete topology through four vertices and exercise\n\
    \    // reattachment even when the removed edge is the stored cycle edge.\n  \
    \  for (int n=1,count=1;n<=4;++n) {\n        count=1;\n        for (int i=0;i<n;++i)\
    \ count*=n;\n        for (int e=0;e<count;++e) {\n            int key=e;\n   \
    \         std::vector<int> to(n);\n            std::vector<Function> labels(n,identity);\n\
    \            for (int i=0;i<n;++i) {to[i]=key%n;key/=n;std::rotate(labels[i].begin(),labels[i].begin()+i,labels[i].end());}\n\
    \            Graph f(to,labels,identity,compose);\n            for (int i=0;i<n;++i)\
    \ {\n                for (int j=0;j<n;++j) {\n                    to[i]=j;f.set_next(i,j);\n\
    \                    for (int x=0;x<n;++x) { compare(f,to,labels,x,M-(i+j+x));++checked;\
    \ }\n                }\n            }\n        }\n    }\n    std::mt19937_64 rng(221216);\n\
    \    for (int e=0;e<3700;++e) {\n        const int n=1+static_cast<int>(rng()%31);\n\
    \        std::vector<int> next(n);\n        std::vector<Function> labels(n);\n\
    \        for (int i=0;i<n;++i) { next[i]=static_cast<int>(rng()%n);labels[i]=random_map(rng);\
    \ }\n        Graph g(next,labels,identity,compose);\n        for (int j=0;j<90;++j)\
    \ {\n            const int x=static_cast<int>(rng()%n),y=static_cast<int>(rng()%n);\n\
    \            const int kind=static_cast<int>(rng()%5);\n            if (kind==0)\
    \ { next[x]=y;g.set_next(x,y);assert(g.next(x)==y); }\n            else if (kind==1)\
    \ { labels[x]=random_map(rng);g.set_label(x,labels[x]);assert(g.label(x)==labels[x]);\
    \ }\n            else {\n                const auto k=(kind==2 ? rng()%100 : kind==3\
    \ ? rng() : M);\n                compare(g,next,labels,x,k);\n               \
    \ if (e<45&&j%7==0) {\n                    const eez::daily::FunctionalGraphFold\
    \ legacy(std::span<const int>(next),\n                        std::span<const\
    \ Function>(labels),identity,compose);\n                    const auto res=g.fold_and_jump(x,k);\n\
    \                    assert(res.endpoint==legacy.jump(x,k)&&res.aggregate==legacy.fold(x,k));\n\
    \                }\n                ++checked;\n            }\n        }\n   \
    \ }\n    cycle_stress();\n    std::cout<<checked<<\" independent exact dynamic\
    \ noncommutative fold+endpoint comparisons, plus 3500 long cycles\"<<std::endl;\n\
    }\n"
  dependsOn:
  - fast/graph/DynamicFunctionalGraphFold.hpp
  - daily/graph/DynamicFunctionalGraph.hpp
  - daily/graph/FunctionalGraphFold.hpp
  - daily/graph/FunctionalGraph.hpp
  - tests/dynamic_functional_graph_reference.hpp
  isVerificationFile: false
  path: tests/fast_dynamic_functional_graph_fold.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/fast_dynamic_functional_graph_fold.cpp
layout: document
redirect_from:
- /library/tests/fast_dynamic_functional_graph_fold.cpp
- /library/tests/fast_dynamic_functional_graph_fold.cpp.html
title: tests/fast_dynamic_functional_graph_fold.cpp
---
