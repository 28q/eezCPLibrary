---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/tree/PathActionForest.hpp
    title: "\u52D5\u7684\u68EE\u306E\u30D1\u30B9\u3078\u306E\u4F4D\u7F6E\u4F9D\u5B58\
      \u4F5C\u7528\u30FB\u9806\u5E8F\u4ED8\u304D\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/tree/PathActionForest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/PathActionForest.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Link-cut\
    \ forest. Both endpoints are included. A tag's position 0 is always\n// the first\
    \ vertex u of the exposed u -> v path, even after arbitrary reroots.\ntemplate<class\
    \ Ops>\nclass PathActionForest {\npublic:\n    using T = typename Ops::value_type;\n\
    \    using Tag = typename Ops::tag_type;\n\nprivate:\n    struct Node {\n    \
    \    int parent = -1, child[2] = {-1,-1}, count = 1;\n        int first,last;\n\
    \        bool flip = false;\n        T value,forward,backward;\n        std::optional<Tag>\
    \ lazy;\n        Node(int id, const T& x) : first(id), last(id), value(x), forward(x),\
    \ backward(x) {}\n    };\n    std::vector<Node> t_;\n    std::vector<int> stack_;\n\
    \    Ops op_;\n\n    void check(int x) const {\n        if (x < 0 || x >= size())\
    \ throw std::out_of_range(\"PathActionForest vertex\");\n    }\n    int count(int\
    \ x) const { return x < 0 ? 0 : t_[x].count; }\n    bool root(int x) const {\n\
    \        int p = t_[x].parent;\n        return p < 0 || (t_[p].child[0] != x &&\
    \ t_[p].child[1] != x);\n    }\n    void pull(int x) {\n        Node& v = t_[x];\n\
    \        int l = v.child[0], r = v.child[1];\n        v.count = 1+count(l)+count(r);\n\
    \        v.first = l < 0 ? x : t_[l].first;\n        v.last = r < 0 ? x : t_[r].last;\n\
    \        v.forward = v.backward = v.value;\n        if (l >= 0) {\n          \
    \  v.forward = op_.combine(t_[l].forward,v.forward);\n            v.backward =\
    \ op_.combine(v.backward,t_[l].backward);\n        }\n        if (r >= 0) {\n\
    \            v.forward = op_.combine(v.forward,t_[r].forward);\n            v.backward\
    \ = op_.combine(t_[r].backward,v.backward);\n        }\n    }\n    void reverse(int\
    \ x) {\n        Node& v = t_[x];\n        if (v.count == 1) return;\n        std::swap(v.child[0],v.child[1]);\n\
    \        std::swap(v.first,v.last);\n        std::swap(v.forward,v.backward);\n\
    \        if (v.lazy) v.lazy = op_.reversed(*v.lazy,v.count);\n        v.flip =\
    \ !v.flip;\n    }\n    void stamp(int x, const Tag& tag) {\n        Node& v =\
    \ t_[x];\n        if (v.count == 1) {\n            v.value = v.forward = v.backward\
    \ = op_.apply(tag,v.value,1);\n            return;\n        }\n        v.forward\
    \ = op_.apply(tag,v.forward,v.count);\n        v.backward = op_.apply(op_.reversed(tag,v.count),v.backward,v.count);\n\
    \        v.value = op_.apply(op_.shifted(tag,count(v.child[0])),v.value,1);\n\
    \        if (v.lazy) v.lazy = op_.compose(tag,*v.lazy);\n        else v.lazy =\
    \ tag;\n    }\n    void push(int x) {\n        Node& v = t_[x];\n        int l\
    \ = v.child[0], r = v.child[1];\n        if (v.flip) {\n            if (l >= 0)\
    \ reverse(l);\n            if (r >= 0) reverse(r);\n            v.flip = false;\n\
    \        }\n        if (v.lazy) {\n            if (l >= 0) stamp(l,*v.lazy);\n\
    \            if (r >= 0) stamp(r,op_.shifted(*v.lazy,count(l)+1));\n         \
    \   v.lazy.reset();\n        }\n    }\n    void rotate(int x) {\n        int y\
    \ = t_[x].parent, z = t_[y].parent, d = t_[y].child[1] == x;\n        if (!root(y))\
    \ t_[z].child[t_[z].child[1] == y] = x;\n        t_[x].parent = z;\n        int\
    \ b = t_[x].child[1-d];\n        t_[y].child[d] = b;\n        if (b >= 0) t_[b].parent\
    \ = y;\n        t_[x].child[1-d] = y;\n        t_[y].parent = x;\n        pull(y);\n\
    \        pull(x);\n    }\n    void splay(int x) {\n        stack_.clear();\n \
    \       for (int p=x;; p=t_[p].parent) {\n            stack_.push_back(p);\n \
    \           if (root(p)) break;\n        }\n        while (!stack_.empty()) {\n\
    \            push(stack_.back());\n            stack_.pop_back();\n        }\n\
    \        while (!root(x)) {\n            int y = t_[x].parent;\n            if\
    \ (!root(y)) {\n                int z = t_[y].parent;\n                rotate((t_[z].child[1]==y)\
    \ == (t_[y].child[1]==x) ? y : x);\n            }\n            rotate(x);\n  \
    \      }\n    }\n    void access(int x) {\n        int last = -1;\n        for\
    \ (int y=x; y>=0; y=t_[y].parent) {\n            splay(y);\n            // The\
    \ detached suffix keeps y as its path parent.\n            t_[y].child[1] = last;\n\
    \            pull(y);\n            last = y;\n        }\n        splay(x);\n \
    \   }\n    bool expose(int u, int v) {\n        check(u);\n        check(v);\n\
    \        access(u);\n        reverse(u);\n        access(v);\n        return t_[v].first\
    \ == u;\n    }\n    void path(int u, int v) {\n        if (!expose(u,v)) throw\
    \ std::invalid_argument(\"PathActionForest disconnected\");\n    }\n\npublic:\n\
    \    PathActionForest(std::vector<T> values, Ops op) : op_(std::move(op)) {\n\
    \        if (values.size() > INT_MAX) throw std::length_error(\"PathActionForest\
    \ size\");\n        t_.reserve(values.size());\n        stack_.reserve(values.size());\n\
    \        for (int i=0; i<int(values.size()); ++i) t_.emplace_back(i,values[i]);\n\
    \    }\n    int size() const { return int(t_.size()); }\n    bool connected(int\
    \ u, int v) { return expose(u,v); }\n    bool link(int u, int v) {\n        if\
    \ (expose(u,v)) return false;\n        t_[u].parent = v;\n        return true;\n\
    \    }\n    bool cut(int u, int v) {\n        if (!expose(u,v) || t_[v].count\
    \ != 2) return false;\n        t_[v].child[0] = -1;\n        t_[u].parent = -1;\n\
    \        pull(v);\n        return true;\n    }\n    void set(int v, const T& value)\
    \ {\n        check(v);\n        access(v);\n        t_[v].value = value;\n   \
    \     pull(v);\n    }\n    T get(int v) {\n        check(v);\n        access(v);\n\
    \        return t_[v].value;\n    }\n    int length(int u, int v) { path(u,v);\
    \ return t_[v].count; }\n    T fold(int u, int v) { path(u,v); return t_[v].forward;\
    \ }\n    void apply(int u, int v, const Tag& tag) { path(u,v); stamp(v,tag); }\n\
    \    int kth(int u, int v, int k) {\n        path(u,v);\n        if (k < 0 ||\
    \ k >= t_[v].count) throw std::out_of_range(\"PathActionForest rank\");\n    \
    \    for (int x=v;;) {\n            push(x);\n            int m = count(t_[x].child[0]);\n\
    \            if (k == m) {\n                splay(x);\n                return\
    \ x;\n            }\n            x = t_[x].child[k>m];\n            if (k > m)\
    \ k -= m+1;\n        }\n    }\n    // pred(identity()) must hold and true prefixes\
    \ must form an initial interval.\n    template<class Predicate>\n    int first_failure(int\
    \ u, int v, Predicate pred) {\n        path(u,v);\n        T prefix = op_.identity();\n\
    \        if (!pred(prefix)) throw std::invalid_argument(\"PathActionForest predicate\"\
    );\n        if (pred(t_[v].forward)) return -1;\n        for (int x=v;;) {\n \
    \           push(x);\n            int l = t_[x].child[0];\n            if (l >=\
    \ 0) {\n                auto y = op_.combine(prefix,t_[l].forward);\n        \
    \        if (!pred(y)) {\n                    x = l;\n                    continue;\n\
    \                }\n                prefix = std::move(y);\n            }\n  \
    \          prefix = op_.combine(prefix,t_[x].value);\n            if (!pred(prefix))\
    \ {\n                splay(x);\n                return x;\n            }\n   \
    \         x = t_[x].child[1];\n            if (x < 0) throw std::invalid_argument(\"\
    PathActionForest predicate\");\n        }\n    }\n};\n\n} // namespace eez::fast\n\
    #line 3 \"tests/path_action_forest.cpp\"\n#include <cassert>\n#include <numeric>\n\
    #include <random>\n#line 7 \"tests/path_action_forest.cpp\"\nstatic constexpr\
    \ long long mod=998244353;\nlong long norm(long long x){x%=mod;return x<0?x+mod:x;}\n\
    struct Op{\n using value_type=long long;\n struct tag_type{long long a=1,b=0,d=0;};\n\
    \ long long identity()const{return 0;}\n long long combine(long long a,long long\
    \ b)const{return norm(a+b);}\n tag_type shifted(tag_type t,int s)const{t.b=norm(t.b+t.d*s);return\
    \ t;}\n tag_type reversed(tag_type t,int n)const{t=shifted(t,n-1);t.d=norm(-t.d);return\
    \ t;}\n tag_type compose(tag_type u,tag_type v)const{return {norm(u.a*v.a),norm(u.a*v.b+u.b),norm(u.a*v.d+u.d)};}\n\
    \ long long apply(tag_type t,long long x,int n)const{\n  return norm(t.a*x+norm(t.b*n)+t.d*norm(1LL*n*(n-1)/2));\n\
    \ }\n};\nstruct Sum {\n    using value_type=long long; using tag_type=int;\n \
    \   long long identity()const{return 0;}\n    long long combine(long long a,long\
    \ long b)const{return a+b;}\n    long long apply(int d,long long a,int n)const{return\
    \ a+d*n;}\n    int shifted(int d,int)const{return d;}\n    int reversed(int d,int)const{return\
    \ d;}\n    int compose(int a,int b)const{return a+b;}\n};\nint main(){\n    std::mt19937\
    \ rng(52917);\n    for(int tc=0;tc<200;++tc){\n        int n=1+rng()%30;\n   \
    \     std::vector<long long> a(n);\n        std::vector<std::vector<unsigned char>>\
    \ edges(n,std::vector<unsigned char>(n));\n        for(auto& x:a)x=rng()%mod;\n\
    \        eez::fast::PathActionForest f(a,Op{});\n        auto path=[&](int u,int\
    \ v){\n            std::vector<int> prev(n,-1),q{u},ret;\n            prev[u]=u;\n\
    \            for(size_t i=0;i<q.size();++i)for(int w=0;w<n;++w)\n            \
    \    if(edges[q[i]][w]&&prev[w]<0){prev[w]=q[i];q.push_back(w);}\n           \
    \ if(prev[v]>=0){\n                while(v!=u){ret.push_back(v);v=prev[v];}\n\
    \                ret.push_back(u);std::reverse(ret.begin(),ret.end());\n     \
    \       }\n            return ret;\n        };\n        for(int step=0;step<570;++step){\n\
    \            int u=rng()%n,v=rng()%n;\n            auto p=path(u,v);\n       \
    \     int op=rng()%7;\n            if(op==0){\n                assert(f.link(u,v)==p.empty());\n\
    \                if(p.empty())edges[u][v]=edges[v][u]=1;\n            } else if(op==1){\n\
    \                assert(f.cut(u,v)==bool(edges[u][v]));\n                edges[u][v]=edges[v][u]=0;\n\
    \            } else if(op==2){\n                a[u]=rng()%mod;f.set(u,a[u]);\n\
    \            } else if(op==3||op==4){\n                if(!p.empty()){\n     \
    \               Op::tag_type t{int(rng()%mod),int(rng()%mod),int(rng()%mod)};\n\
    \                    f.apply(u,v,t);\n                    for(int i=0;i<int(p.size());++i)a[p[i]]=norm(t.a*a[p[i]]+t.b+t.d*i);\n\
    \                }\n            } else if(!p.empty()){\n                long long\
    \ expected=0;\n                for(int x:p)expected=norm(expected+a[x]);\n   \
    \             assert(f.length(v,u)==int(p.size())&&f.fold(v,u)==expected);\n \
    \               int k=rng()%p.size();assert(f.kth(v,u,k)==p[p.size()-1-k]);\n\
    \            }\n            assert(f.get(u)==a[u] && f.connected(u,v)==!path(u,v).empty());\n\
    \        }\n    }\n    const int n=100001;\n    eez::fast::PathActionForest deep(std::vector<long\
    \ long>(n,1),Sum{});\n    for(int v=1;v<n;++v)assert(deep.link(v-1,v));\n    deep.apply(n-1,0,2);\n\
    \    for(int k:{0,2,3,300,90001,3*n}){\n        auto ok=[&](long long x){return\
    \ x<=k;};\n        assert(deep.first_failure(0,n-1,ok)==(k==3*n?-1:k/3));\n  \
    \      assert(deep.first_failure(n-1,0,ok)==(k==3*n?-1:n-1-k/3));\n    }\n   \
    \ int bad=0;\n    try { (void)deep.get(-1); } catch(const std::out_of_range&)\
    \ {++bad;}\n    try { (void)deep.kth(0,0,1); } catch(const std::out_of_range&)\
    \ {++bad;}\n    try { (void)deep.first_failure(0,1,[](long long){return false;});\
    \ }\n    catch(const std::invalid_argument&) {++bad;}\n    assert(deep.cut(0,1));\n\
    \    try { (void)deep.fold(0,2); } catch(const std::invalid_argument&) {++bad;}\n\
    \    assert(bad==4);\n}\n"
  code: "#include \"../fast/tree/PathActionForest.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#include <vector>\nstatic\
    \ constexpr long long mod=998244353;\nlong long norm(long long x){x%=mod;return\
    \ x<0?x+mod:x;}\nstruct Op{\n using value_type=long long;\n struct tag_type{long\
    \ long a=1,b=0,d=0;};\n long long identity()const{return 0;}\n long long combine(long\
    \ long a,long long b)const{return norm(a+b);}\n tag_type shifted(tag_type t,int\
    \ s)const{t.b=norm(t.b+t.d*s);return t;}\n tag_type reversed(tag_type t,int n)const{t=shifted(t,n-1);t.d=norm(-t.d);return\
    \ t;}\n tag_type compose(tag_type u,tag_type v)const{return {norm(u.a*v.a),norm(u.a*v.b+u.b),norm(u.a*v.d+u.d)};}\n\
    \ long long apply(tag_type t,long long x,int n)const{\n  return norm(t.a*x+norm(t.b*n)+t.d*norm(1LL*n*(n-1)/2));\n\
    \ }\n};\nstruct Sum {\n    using value_type=long long; using tag_type=int;\n \
    \   long long identity()const{return 0;}\n    long long combine(long long a,long\
    \ long b)const{return a+b;}\n    long long apply(int d,long long a,int n)const{return\
    \ a+d*n;}\n    int shifted(int d,int)const{return d;}\n    int reversed(int d,int)const{return\
    \ d;}\n    int compose(int a,int b)const{return a+b;}\n};\nint main(){\n    std::mt19937\
    \ rng(52917);\n    for(int tc=0;tc<200;++tc){\n        int n=1+rng()%30;\n   \
    \     std::vector<long long> a(n);\n        std::vector<std::vector<unsigned char>>\
    \ edges(n,std::vector<unsigned char>(n));\n        for(auto& x:a)x=rng()%mod;\n\
    \        eez::fast::PathActionForest f(a,Op{});\n        auto path=[&](int u,int\
    \ v){\n            std::vector<int> prev(n,-1),q{u},ret;\n            prev[u]=u;\n\
    \            for(size_t i=0;i<q.size();++i)for(int w=0;w<n;++w)\n            \
    \    if(edges[q[i]][w]&&prev[w]<0){prev[w]=q[i];q.push_back(w);}\n           \
    \ if(prev[v]>=0){\n                while(v!=u){ret.push_back(v);v=prev[v];}\n\
    \                ret.push_back(u);std::reverse(ret.begin(),ret.end());\n     \
    \       }\n            return ret;\n        };\n        for(int step=0;step<570;++step){\n\
    \            int u=rng()%n,v=rng()%n;\n            auto p=path(u,v);\n       \
    \     int op=rng()%7;\n            if(op==0){\n                assert(f.link(u,v)==p.empty());\n\
    \                if(p.empty())edges[u][v]=edges[v][u]=1;\n            } else if(op==1){\n\
    \                assert(f.cut(u,v)==bool(edges[u][v]));\n                edges[u][v]=edges[v][u]=0;\n\
    \            } else if(op==2){\n                a[u]=rng()%mod;f.set(u,a[u]);\n\
    \            } else if(op==3||op==4){\n                if(!p.empty()){\n     \
    \               Op::tag_type t{int(rng()%mod),int(rng()%mod),int(rng()%mod)};\n\
    \                    f.apply(u,v,t);\n                    for(int i=0;i<int(p.size());++i)a[p[i]]=norm(t.a*a[p[i]]+t.b+t.d*i);\n\
    \                }\n            } else if(!p.empty()){\n                long long\
    \ expected=0;\n                for(int x:p)expected=norm(expected+a[x]);\n   \
    \             assert(f.length(v,u)==int(p.size())&&f.fold(v,u)==expected);\n \
    \               int k=rng()%p.size();assert(f.kth(v,u,k)==p[p.size()-1-k]);\n\
    \            }\n            assert(f.get(u)==a[u] && f.connected(u,v)==!path(u,v).empty());\n\
    \        }\n    }\n    const int n=100001;\n    eez::fast::PathActionForest deep(std::vector<long\
    \ long>(n,1),Sum{});\n    for(int v=1;v<n;++v)assert(deep.link(v-1,v));\n    deep.apply(n-1,0,2);\n\
    \    for(int k:{0,2,3,300,90001,3*n}){\n        auto ok=[&](long long x){return\
    \ x<=k;};\n        assert(deep.first_failure(0,n-1,ok)==(k==3*n?-1:k/3));\n  \
    \      assert(deep.first_failure(n-1,0,ok)==(k==3*n?-1:n-1-k/3));\n    }\n   \
    \ int bad=0;\n    try { (void)deep.get(-1); } catch(const std::out_of_range&)\
    \ {++bad;}\n    try { (void)deep.kth(0,0,1); } catch(const std::out_of_range&)\
    \ {++bad;}\n    try { (void)deep.first_failure(0,1,[](long long){return false;});\
    \ }\n    catch(const std::invalid_argument&) {++bad;}\n    assert(deep.cut(0,1));\n\
    \    try { (void)deep.fold(0,2); } catch(const std::invalid_argument&) {++bad;}\n\
    \    assert(bad==4);\n}\n"
  dependsOn:
  - fast/tree/PathActionForest.hpp
  isVerificationFile: false
  path: tests/path_action_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/path_action_forest.cpp
layout: document
redirect_from:
- /library/tests/path_action_forest.cpp
- /library/tests/path_action_forest.cpp.html
title: tests/path_action_forest.cpp
---
