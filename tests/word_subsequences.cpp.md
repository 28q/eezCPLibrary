---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/string/WordSubsequences.hpp
    title: "DFA \u304C\u53D7\u7406\u3059\u308B\u7570\u306A\u308B\u90E8\u5206\u5217\
      \u306E\u500B\u6570\u3068\u8F9E\u66F8\u9806\u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/string/WordSubsequences.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/string/WordSubsequences.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <type_traits>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Distinct nonempty subsequence\
    \ words accepted by a weighted deterministic\n// automaton. The representative\
    \ of each word is its greedy embedding.\ntemplate<class S>\nclass WordSubsequences\
    \ {\npublic:\n    using T = std::remove_cvref_t<decltype(std::declval<const S&>().zero())>;\n\
    \    using Count = __uint128_t;\n    struct Profile { Count count; T total; };\n\
    \    struct Step { int to; T weight; }; // -1 means no transition\nprivate:\n\
    \    static constexpr Count cap = Count(1)<<64;\n    struct Node {\n        std::uint64_t\
    \ count;\n        int left, right; // negative left encodes saturation; leaf right\
    \ is pos+1\n    };\n    S op_;\n    int n_, q_, sigma_;\n    std::vector<int>\
    \ letters_, root_;\n    std::vector<Step> step_;\n    std::vector<std::optional<T>>\
    \ final_;\n    std::vector<Node> tree_;\n    std::vector<T> sum_;\n\n    void\
    \ check(int pos,int q) const {\n        if (pos < 0 || pos > n_ || q < 0 || q\
    \ >= q_)\n            throw std::out_of_range(\"WordSubsequences: position or\
    \ state\");\n    }\n    int root(int pos,int q) const { return root_[pos*q_+q];\
    \ }\n    const Step& edge(int q,int a) const { return step_[q*sigma_+a]; }\n \
    \   int left(int v) const { return tree_[v].left < 0 ? ~tree_[v].left : tree_[v].left;\
    \ }\n    Count count(int v) const { return tree_[v].left < 0 ? cap : tree_[v].count;\
    \ }\n    int save(int a,int b,Count c,T value) {\n        int v = int(tree_.size());\n\
    \        tree_.push_back({std::uint64_t(c),c >= cap ? ~a : a,b});\n        sum_.push_back(std::move(value));\n\
    \        return v;\n    }\n    int update(int v,int l,int r,int x,int end,Count\
    \ c,const T& value) {\n        if (r-l == 1) return save(0,end,c,value);\n   \
    \     int m = l+(r-l)/2, a = left(v), b = tree_[v].right;\n        if (x < m)\
    \ a = update(a,l,m,x,end,c,value);\n        else b = update(b,m,r,x,end,c,value);\n\
    \        return save(a,b,count(a)+count(b),op_.add(sum_[a],sum_[b]));\n    }\n\
    \    // Return leaf of coordinate x, adding the number of words beginning\n  \
    \  // with a smaller letter to rank.\n    int locate(int v,int x,Count& rank)\
    \ const {\n        if (x == sigma_) {\n            rank = std::min(cap,rank+count(v));\n\
    \            return 0;\n        }\n        int l = 0, r = sigma_;\n        while\
    \ (r-l > 1) {\n            int m = l+(r-l)/2;\n            if (x < m) v = left(v),\
    \ r = m;\n            else {\n                rank = std::min(cap,rank+count(left(v)));\n\
    \                v = tree_[v].right;\n                l = m;\n            }\n\
    \        }\n        return v;\n    }\n    int code(int c) const {\n        return\
    \ int(std::lower_bound(letters_.begin(),letters_.end(),c)-letters_.begin());\n\
    \    }\n\npublic:\n    // limit separately bounds root slots and tree nodes (including\
    \ node 0).\n    // next(state,symbol) is evaluated once per state and distinct\
    \ symbol.\n    template<class Next>\n    WordSubsequences(const std::vector<int>&\
    \ text,const std::vector<std::optional<T>>& final,\n                     Next\
    \ next,std::size_t limit = 16'000'000,S op = {})\n        : op_(std::move(op))\
    \ {\n        if (final.empty()) throw std::invalid_argument(\"WordSubsequences:\
    \ no states\");\n        limit = std::min(limit,std::size_t(INT_MAX));\n     \
    \   if (text.size() >= limit || final.size() > limit/(text.size()+1))\n      \
    \      throw std::length_error(\"WordSubsequences: root slots\");\n        q_\
    \ = int(final.size());\n        n_ = int(text.size());\n        final_ = final;\n\
    \        letters_ = text;\n        std::sort(letters_.begin(),letters_.end());\n\
    \        letters_.erase(std::unique(letters_.begin(),letters_.end()),letters_.end());\n\
    \        sigma_ = int(letters_.size());\n        std::vector<int> encoded(n_),\
    \ freq(sigma_);\n        for (int i = 0; i < n_; ++i) ++freq[encoded[i] = code(text[i])];\n\
    \        std::vector<int> depth(sigma_,1);\n        for (int x = 0; x < sigma_;\
    \ ++x) {\n            int l = 0, r = sigma_;\n            while (r-l > 1) {\n\
    \                int m = l+(r-l)/2;\n                if (x < m) r = m;\n     \
    \           else l = m;\n                ++depth[x];\n            }\n        }\n\
    \        std::size_t nodes = 1;\n        step_.reserve(sigma_*q_);\n        for\
    \ (int q = 0; q < q_; ++q) for (int x = 0; x < sigma_; ++x) {\n            Step\
    \ e = next(q,letters_[x]);\n            if (e.to < -1 || e.to >= q_) throw std::out_of_range(\"\
    WordSubsequences: transition\");\n            if (e.to >= 0) {\n             \
    \   if (std::size_t(freq[x]) > (limit-nodes)/depth[x])\n                    throw\
    \ std::length_error(\"WordSubsequences: nodes\");\n                nodes += std::size_t(freq[x])*depth[x];\n\
    \            }\n            step_.push_back(std::move(e));\n        }\n      \
    \  tree_.reserve(nodes);\n        sum_.reserve(nodes);\n        root_.resize((n_+1)*q_);\n\
    \        save(0,0,0,op_.zero());\n        for (int i = n_; i-- > 0;) for (int\
    \ q = 0; q < q_; ++q) {\n            int v = root(i+1,q), x = encoded[i];\n  \
    \          const Step& e = edge(q,x);\n            if (e.to >= 0) {\n        \
    \        int u = root(i+1,e.to);\n                const auto& f = final_[e.to];\n\
    \                T tail = f ? op_.add(*f,sum_[u]) : T(sum_[u]);\n            \
    \    v = update(v,0,sigma_,x,i+1,count(u)+int(bool(f)),op_.mul(e.weight,tail));\n\
    \            }\n            root_[i*q_+q] = v;\n        }\n    }\n    Profile\
    \ all(int pos,int q) const {\n        check(pos,q);\n        int v = root(pos,q);\n\
    \        return {count(v),sum_[v]};\n    }\n    Profile prefix(int pos,int q,const\
    \ std::vector<int>& pattern) const {\n        check(pos,q);\n        if (pattern.empty())\
    \ return all(pos,q);\n        T factor = op_.one();\n        Count unused = 0;\n\
    \        for (int c : pattern) {\n            int x = code(c);\n            if\
    \ (x == sigma_ || letters_[x] != c) return {0,op_.zero()};\n            int v\
    \ = locate(root(pos,q),x,unused);\n            if (!v) return {0,op_.zero()};\n\
    \            const Step& e = edge(q,x);\n            factor = op_.mul(factor,e.weight);\n\
    \            q = e.to;\n            pos = tree_[v].right;\n        }\n       \
    \ auto p = all(pos,q);\n        if (final_[q]) {\n            p.count = std::min(cap,p.count+1);\n\
    \            p.total = op_.add(*final_[q],p.total);\n        }\n        p.total\
    \ = op_.mul(factor,p.total);\n        return p;\n    }\n    Count less(int pos,int\
    \ q,const std::vector<int>& pattern) const {\n        check(pos,q);\n        Count\
    \ rank = 0;\n        bool nonempty = false;\n        for (int c : pattern) {\n\
    \            if (nonempty && final_[q]) rank = std::min(cap,rank+1);\n       \
    \     int x = code(c), v = locate(root(pos,q),x,rank);\n            if (!v ||\
    \ letters_[x] != c) break;\n            q = edge(q,x).to;\n            pos = tree_[v].right;\n\
    \            nonempty = true;\n        }\n        return rank;\n    }\n    std::optional<std::vector<int>>\
    \ kth(int pos,int q,std::uint64_t k) const {\n        check(pos,q);\n        Count\
    \ rank = k;\n        int v = root(pos,q);\n        if (count(v) <= rank) return\
    \ std::nullopt;\n        std::vector<int> indices;\n        for (;;) {\n     \
    \       int l = 0, r = sigma_;\n            while (r-l > 1) {\n              \
    \  int m = l+(r-l)/2;\n                Count a = count(left(v));\n           \
    \     if (rank < a) v = left(v), r = m;\n                else rank -= a, v = tree_[v].right,\
    \ l = m;\n            }\n            q = edge(q,l).to;\n            pos = tree_[v].right;\n\
    \            indices.push_back(pos-1);\n            if (final_[q]) {\n       \
    \         if (!rank) return indices;\n                --rank;\n            }\n\
    \            v = root(pos,q);\n        }\n    }\n};\n} // namespace eez::fast\n\
    #line 3 \"tests/word_subsequences.cpp\"\n#include <array>\n#include <cassert>\n\
    #line 6 \"tests/word_subsequences.cpp\"\n#include <iostream>\n#line 8 \"tests/word_subsequences.cpp\"\
    \n#include <random>\n#include <set>\n#line 12 \"tests/word_subsequences.cpp\"\n\
    using namespace std;\nusing eez::fast::WordSubsequences;\nstruct S{\n struct T{array<unsigned,4>a;T()=delete;explicit\
    \ T(array<unsigned,4>r):a(r){}};\n unsigned p;T zero()const{return T({0,0,0,0});}T\
    \ one()const{return T({1,0,0,1});}\n T add(const T&x,const T&y)const{auto z=zero();for(int\
    \ j=0;j<4;++j)z.a[j]=(x.a[j]+y.a[j])%p;return z;}\n T mul(const T&x,const T&y)const{auto\
    \ z=zero();for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)z.a[2*i+j]=(z.a[2*i+j]+x.a[2*i+k]*y.a[2*k+j])%p;return\
    \ z;}\n};\nusing W=WordSubsequences<S>;using T=S::T;\nvoid test(mt19937& g,int\
    \ n,int Q){\n static const vector<int> A{INT32_MIN,-4,3,INT32_MAX};\n S op{g()%2u?2u:6u};auto\
    \ val=[&]{auto r=op.zero();for(auto& x:r.a)x=g()%op.p;return r;};\n vector<optional<T>>\
    \ final(Q);vector<vector<W::Step>> step(Q);\n for(int j=0;j<Q;++j){if(g()%4)final[j]=val();for(size_t\
    \ i=0;i<A.size();++i)step[j].push_back({int(g()%(Q+1))-1,val()});}\n vector<int>\
    \ s(n);for(auto& c:s)c=A[g()%A.size()];\n auto next=[&](int q,int x){return step[q][lower_bound(A.begin(),A.end(),x)-A.begin()];};\n\
    \ W d(s,final,next,1000000,op);\n for(int pos=0;pos<=n;++pos){\n  set<vector<int>>\
    \ words;\n  for(int bits=1;bits<(1<<(n-pos));++bits){vector<int> v;for(int i=pos;i<n;++i)if(bits>>(i-pos)&1)v.push_back(s[i]);words.insert(v);}\n\
    \  for(int start=0;start<Q;++start){\n   vector<pair<vector<int>,T>> acc;T tot=op.zero();\n\
    \   for(const auto& v:words){\n    int q=start;T w=op.one();\n    for(int c:v){auto\
    \ a=next(q,c);q=a.to;if(q<0)break;w=op.mul(w,a.weight);}\n    if(q>=0&&final[q]){w=op.mul(w,*final[q]);tot=op.add(tot,w);acc.push_back({v,w});}\n\
    \   }\n   auto r=d.all(pos,start);assert(r.count==acc.size()&&r.total.a==tot.a);\n\
    \   for(size_t k=0;k<acc.size();++k){\n    auto v=d.kth(pos,start,k);assert(v&&v->size()==acc[k].first.size());\n\
    \    int i=pos;\n    for(size_t j=0;j<v->size();++j){while(s[i]!=acc[k].first[j])++i;assert((*v)[j]==i);++i;}\n\
    \   }\n   assert(!d.kth(pos,start,acc.size())&&!d.kth(pos,start,UINT64_MAX));\n\
    \   vector<vector<int>> pats{{},{INT32_MIN+1},{0},{INT32_MAX},{INT32_MIN}};\n\
    \   for(int j=0;j<12;++j){vector<int> v;for(int k=g()%4;k--;)v.push_back(A[g()%A.size()]);pats.push_back(v);}\n\
    \   if(!acc.empty())pats.push_back(acc[g()%acc.size()].first);\n   for(const auto&\
    \ v:pats){\n    size_t less=0,c=0;T w=op.zero();\n    for(const auto& [a,b]:acc){less+=a<v;if(a.size()>=v.size()&&equal(v.begin(),v.end(),a.begin())){++c;w=op.add(w,b);}}\n\
    \    auto z=d.prefix(pos,start,v);assert(z.count==c&&z.total.a==w.a&&d.less(pos,start,v)==less);\n\
    \   }\n  }\n }\n}\nint main(){\n mt19937 g(5158436);for(int j=0;j<1100;++j)test(g,g()%12,g()%4+1);\n\
    \ S op{6};std::vector<optional<T>> f{op.one()};\n auto next=[&](int,int){return\
    \ W::Step{0,op.one()};};\n auto fail=[]<class E>(auto fn){try{fn();assert(false);}catch(const\
    \ E&){}};\n for(int n:{63,64,65,130}){\n  vector<int> t(n);for(int i=0;i<n;++i)t[i]=i-12;\n\
    \  W w(t,f,next,16000000,op);\n  const auto cap=static_cast<__uint128_t>(1)<<64;\n\
    \  __uint128_t nways=n>=65?cap:(static_cast<__uint128_t>(1)<<n)-1;\n  assert(w.all(0,0).count==nways&&w.less(0,0,{999})==nways);\n\
    \  assert(w.kth(0,0,0)==optional<vector<int>>{{0}});\n  assert(bool(w.kth(0,0,UINT64_MAX))==(n>=65));\n\
    \  auto pref=w.prefix(0,0,{t[0]});\n  assert(pref.count==(n>=65?cap:static_cast<__uint128_t>(1)<<(n-1)));\n\
    \ }\n {\n  W w({},f,next,20,op);\n  assert(!w.kth(0,0,0)&&w.all(0,0).count==0);\n\
    \  fail.operator()<out_of_range>([&]{w.all(1,0);});\n  fail.operator()<out_of_range>([&]{w.prefix(0,1,{});});\n\
    \ }\n fail.operator()<invalid_argument>([&]{W w({}, {},next,20,op);});\n fail.operator()<length_error>([&]{W\
    \ w({1,2,3},f,next,0,op);});\n fail.operator()<out_of_range>([&]{W w({1},f,[&](int,int){return\
    \ W::Step{1,op.one()};},20,op);});\n cout<<\"passed\\n\";\n}\n"
  code: "#include \"../fast/string/WordSubsequences.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <optional>\n#include <random>\n#include <set>\n#include <stdexcept>\n\
    #include <vector>\nusing namespace std;\nusing eez::fast::WordSubsequences;\n\
    struct S{\n struct T{array<unsigned,4>a;T()=delete;explicit T(array<unsigned,4>r):a(r){}};\n\
    \ unsigned p;T zero()const{return T({0,0,0,0});}T one()const{return T({1,0,0,1});}\n\
    \ T add(const T&x,const T&y)const{auto z=zero();for(int j=0;j<4;++j)z.a[j]=(x.a[j]+y.a[j])%p;return\
    \ z;}\n T mul(const T&x,const T&y)const{auto z=zero();for(int i=0;i<2;++i)for(int\
    \ j=0;j<2;++j)for(int k=0;k<2;++k)z.a[2*i+j]=(z.a[2*i+j]+x.a[2*i+k]*y.a[2*k+j])%p;return\
    \ z;}\n};\nusing W=WordSubsequences<S>;using T=S::T;\nvoid test(mt19937& g,int\
    \ n,int Q){\n static const vector<int> A{INT32_MIN,-4,3,INT32_MAX};\n S op{g()%2u?2u:6u};auto\
    \ val=[&]{auto r=op.zero();for(auto& x:r.a)x=g()%op.p;return r;};\n vector<optional<T>>\
    \ final(Q);vector<vector<W::Step>> step(Q);\n for(int j=0;j<Q;++j){if(g()%4)final[j]=val();for(size_t\
    \ i=0;i<A.size();++i)step[j].push_back({int(g()%(Q+1))-1,val()});}\n vector<int>\
    \ s(n);for(auto& c:s)c=A[g()%A.size()];\n auto next=[&](int q,int x){return step[q][lower_bound(A.begin(),A.end(),x)-A.begin()];};\n\
    \ W d(s,final,next,1000000,op);\n for(int pos=0;pos<=n;++pos){\n  set<vector<int>>\
    \ words;\n  for(int bits=1;bits<(1<<(n-pos));++bits){vector<int> v;for(int i=pos;i<n;++i)if(bits>>(i-pos)&1)v.push_back(s[i]);words.insert(v);}\n\
    \  for(int start=0;start<Q;++start){\n   vector<pair<vector<int>,T>> acc;T tot=op.zero();\n\
    \   for(const auto& v:words){\n    int q=start;T w=op.one();\n    for(int c:v){auto\
    \ a=next(q,c);q=a.to;if(q<0)break;w=op.mul(w,a.weight);}\n    if(q>=0&&final[q]){w=op.mul(w,*final[q]);tot=op.add(tot,w);acc.push_back({v,w});}\n\
    \   }\n   auto r=d.all(pos,start);assert(r.count==acc.size()&&r.total.a==tot.a);\n\
    \   for(size_t k=0;k<acc.size();++k){\n    auto v=d.kth(pos,start,k);assert(v&&v->size()==acc[k].first.size());\n\
    \    int i=pos;\n    for(size_t j=0;j<v->size();++j){while(s[i]!=acc[k].first[j])++i;assert((*v)[j]==i);++i;}\n\
    \   }\n   assert(!d.kth(pos,start,acc.size())&&!d.kth(pos,start,UINT64_MAX));\n\
    \   vector<vector<int>> pats{{},{INT32_MIN+1},{0},{INT32_MAX},{INT32_MIN}};\n\
    \   for(int j=0;j<12;++j){vector<int> v;for(int k=g()%4;k--;)v.push_back(A[g()%A.size()]);pats.push_back(v);}\n\
    \   if(!acc.empty())pats.push_back(acc[g()%acc.size()].first);\n   for(const auto&\
    \ v:pats){\n    size_t less=0,c=0;T w=op.zero();\n    for(const auto& [a,b]:acc){less+=a<v;if(a.size()>=v.size()&&equal(v.begin(),v.end(),a.begin())){++c;w=op.add(w,b);}}\n\
    \    auto z=d.prefix(pos,start,v);assert(z.count==c&&z.total.a==w.a&&d.less(pos,start,v)==less);\n\
    \   }\n  }\n }\n}\nint main(){\n mt19937 g(5158436);for(int j=0;j<1100;++j)test(g,g()%12,g()%4+1);\n\
    \ S op{6};std::vector<optional<T>> f{op.one()};\n auto next=[&](int,int){return\
    \ W::Step{0,op.one()};};\n auto fail=[]<class E>(auto fn){try{fn();assert(false);}catch(const\
    \ E&){}};\n for(int n:{63,64,65,130}){\n  vector<int> t(n);for(int i=0;i<n;++i)t[i]=i-12;\n\
    \  W w(t,f,next,16000000,op);\n  const auto cap=static_cast<__uint128_t>(1)<<64;\n\
    \  __uint128_t nways=n>=65?cap:(static_cast<__uint128_t>(1)<<n)-1;\n  assert(w.all(0,0).count==nways&&w.less(0,0,{999})==nways);\n\
    \  assert(w.kth(0,0,0)==optional<vector<int>>{{0}});\n  assert(bool(w.kth(0,0,UINT64_MAX))==(n>=65));\n\
    \  auto pref=w.prefix(0,0,{t[0]});\n  assert(pref.count==(n>=65?cap:static_cast<__uint128_t>(1)<<(n-1)));\n\
    \ }\n {\n  W w({},f,next,20,op);\n  assert(!w.kth(0,0,0)&&w.all(0,0).count==0);\n\
    \  fail.operator()<out_of_range>([&]{w.all(1,0);});\n  fail.operator()<out_of_range>([&]{w.prefix(0,1,{});});\n\
    \ }\n fail.operator()<invalid_argument>([&]{W w({}, {},next,20,op);});\n fail.operator()<length_error>([&]{W\
    \ w({1,2,3},f,next,0,op);});\n fail.operator()<out_of_range>([&]{W w({1},f,[&](int,int){return\
    \ W::Step{1,op.one()};},20,op);});\n cout<<\"passed\\n\";\n}\n"
  dependsOn:
  - fast/string/WordSubsequences.hpp
  isVerificationFile: false
  path: tests/word_subsequences.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/word_subsequences.cpp
layout: document
redirect_from:
- /library/tests/word_subsequences.cpp
- /library/tests/word_subsequences.cpp.html
title: tests/word_subsequences.cpp
---
