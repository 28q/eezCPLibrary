---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/dp/IntervalBundleDAG.hpp
    title: "\u9023\u7D9A\u533A\u9593\u9593\u306E\u5168\u70B9\u5BFE\u8FBA\u3092\u6301\
      \u3064 DAG \u306E\u52D5\u7684\u7D4C\u8DEF\u96C6\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/IntervalBundleDAG.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/IntervalBundleDAG.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <map>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Vertices 0..n-1, fixed arc i->i+1 of weight skip,\
    \ plus live handles for\n// complete forward interval pairs. Handles are distinct\
    \ even when overlapping.\n// Each evaluation sweeps the current compressed endpoints\
    \ from scratch.\ntemplate<class Semiring>\nclass IntervalBundleDAG {\npublic:\n\
    \    using T = typename Semiring::value_type;\n    using Interval = std::pair<long\
    \ long,long long>;\n    struct Seed { long long l,r; T value; };\n\nprivate:\n\
    \    static_assert(!std::is_same_v<T,bool>, \"use an integer or wrapper for Boolean\
    \ values\");\n    struct Bundle { long long l,r,s,t; T weight; };\n    // For\
    \ incoming dp x and a uniform additive input y over a segment,\n    // last =\
    \ x*p + y*s ; sum = x*t + y*d. Multiplication is ordered.\n    struct Transfer\
    \ { T p,t,s,d; };\n    struct Event { int l,r,next_begin,next_end; T weight; };\n\
    \    static constexpr int limit = INT_MAX/16;\n    long long n_;\n    Semiring\
    \ op_;\n    T skip_;\n    std::map<int,Bundle> edges_;\n\n    void interval(long\
    \ long l, long long r) const {\n        if (l < 0 || r < 0 || l > n_ || r > n_)\
    \ throw std::out_of_range(\"bundle interval\");\n        if (l > r) throw std::invalid_argument(\"\
    bundle order\");\n    }\n    Transfer join(const Transfer& a, const Transfer&\
    \ b) const {\n        return {\n            op_.mul(a.p,b.p),\n            op_.add(a.t,op_.mul(a.p,b.t)),\n\
    \            op_.add(op_.mul(a.s,b.p),b.s),\n            op_.add(op_.add(a.d,op_.mul(a.s,b.t)),b.d)\n\
    \        };\n    }\n    // Only addition is commutative; no subtraction is assumed.\n\
    \    class SumTree {\n        int n;\n        const Semiring& op;\n        std::vector<T>\
    \ tree;\n    public:\n        SumTree(int m, const Semiring& rule)\n         \
    \   : n(std::max(m,1)), op(rule), tree(2*n,op.zero()) {}\n        void set(int\
    \ i, const T& value) {\n            tree[i+=n] = value;\n            for (i/=2;\
    \ i; i/=2) tree[i] = op.add(tree[i*2],tree[i*2+1]);\n        }\n        const\
    \ T& all() const { return tree[1]; }\n        T sum(int l, int r) const {\n  \
    \          T z = op.zero();\n            for (l+=n,r+=n; l<r; l/=2,r/=2) {\n \
    \               if (l&1) z = op.add(z,tree[l++]);\n                if (r&1) z\
    \ = op.add(z,tree[--r]);\n            }\n            return z;\n        }\n  \
    \  };\n\npublic:\n    IntervalBundleDAG(long long n, T skip, Semiring op)\n  \
    \      : n_(n), op_(std::move(op)), skip_(std::move(skip)) {\n        if (n <\
    \ 0) throw std::invalid_argument(\"bundle vertex count\");\n    }\n    int size()\
    \ const { return int(edges_.size()); }\n    void set(int id, long long l, long\
    \ long r, long long s, long long t, const T& weight) {\n        interval(l,r);\n\
    \        interval(s,t);\n        if (l == r || s == t || r > s) throw std::invalid_argument(\"\
    bundle direction\");\n        if (size() == limit && !edges_.contains(id)) throw\
    \ std::length_error(\"bundle count\");\n        edges_.insert_or_assign(id,Bundle{l,r,s,t,weight});\n\
    \    }\n    bool erase(int id) { return edges_.erase(id) != 0; }\n\n    std::vector<T>\
    \ evaluate(const std::vector<Seed>& seeds,\n                            const\
    \ std::vector<Interval>& targets) const {\n        if (seeds.size() > limit ||\
    \ targets.size() > limit ||\n            edges_.size()+seeds.size()+targets.size()\
    \ > limit)\n            throw std::length_error(\"bundle evaluation size\");\n\
    \        std::vector<long long> x{0,n_};\n        for (const auto& [id,e] : edges_)\n\
    \            x.insert(x.end(),{e.l,e.r,e.s,e.t});\n        for (const auto& e\
    \ : seeds) {\n            interval(e.l,e.r);\n            x.insert(x.end(),{e.l,e.r});\n\
    \        }\n        for (auto [l,r] : targets) {\n            interval(l,r);\n\
    \            x.insert(x.end(),{l,r});\n        }\n        if (targets.empty())\
    \ return {};\n        std::sort(x.begin(),x.end());\n        x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \        int cells = int(x.size())-1;\n        auto index = [&](long long p) {\n\
    \            return int(std::lower_bound(x.begin(),x.end(),p)-x.begin());\n  \
    \      };\n        std::vector<int> begin(cells+1,-1), end(cells+1,-1);\n    \
    \    std::vector<Event> event;\n        event.reserve(edges_.size()+seeds.size());\n\
    \        auto add = [&](int l, int r, int s, int t, const T& w) {\n          \
    \  if (s == t) return;\n            int id = int(event.size());\n            event.push_back({l,r,begin[s],end[t],w});\n\
    \            begin[s] = end[t] = id;\n        };\n        for (const auto& [id,e]\
    \ : edges_)\n            add(index(e.l),index(e.r),index(e.s),index(e.t),e.weight);\n\
    \        for (const auto& e : seeds) add(-1,-1,index(e.l),index(e.r),e.value);\n\
    \n        T zero = op_.zero(), one = op_.one();\n        std::vector<Transfer>\
    \ power;\n        if (n_) power.push_back({skip_,skip_,one,one});\n        for\
    \ (long long len=n_; len>1; len/=2)\n            power.push_back(join(power.back(),power.back()));\n\
    \        SumTree active(int(event.size()),op_), done(cells,op_);\n        T carry\
    \ = zero;\n        for (int i=0; i<cells; ++i) {\n            for (int j=end[i];\
    \ j>=0; j=event[j].next_end) active.set(j,zero);\n            for (int j=begin[i];\
    \ j>=0; j=event[j].next_begin) {\n                const auto& e = event[j];\n\
    \                // The source range is already final, even if it abuts this cell.\n\
    \                if (e.l < 0) active.set(j,e.weight);\n                else active.set(j,op_.mul(done.sum(e.l,e.r),e.weight));\n\
    \            }\n            long long length = x[i+1]-x[i];\n            int bit\
    \ = 0;\n            while (!(length&1)) {\n                length /= 2;\n    \
    \            ++bit;\n            }\n            Transfer a = power[bit];\n   \
    \         for (length/=2; length; length/=2) {\n                ++bit;\n     \
    \           if (length&1) a = join(a,power[bit]);\n            }\n           \
    \ done.set(i,op_.add(op_.mul(carry,a.t),op_.mul(active.all(),a.d)));\n       \
    \     carry = op_.add(op_.mul(carry,a.p),op_.mul(active.all(),a.s));\n       \
    \ }\n        std::vector<T> answer;\n        answer.reserve(targets.size());\n\
    \        for (auto [l,r] : targets) answer.push_back(done.sum(index(l),index(r)));\n\
    \        return answer;\n    }\n\n    // Sum over source and target vertices;\
    \ include the length-zero path.\n    T fold(long long l, long long r, long long\
    \ s, long long t) const {\n        return evaluate({{l,r,op_.one()}},{{s,t}}).front();\n\
    \    }\n    T path(long long u, long long v) const {\n        if (u < 0 || u >=\
    \ n_ || v < 0 || v >= n_) throw std::out_of_range(\"bundle vertex\");\n      \
    \  return fold(u,u+1,v,v+1);\n    }\n};\n\n} // namespace eez::fast\n#line 2 \"\
    tests/interval_bundle_dag.cpp\"\n#include <array>\n#include <cassert>\n#line 5\
    \ \"tests/interval_bundle_dag.cpp\"\n#include <random>\nstruct Modular {\n   \
    \ using value_type=int;\n    int zero()const{return 0;}\n    int one()const{return\
    \ 1;}\n    int add(int a,int b)const{return (a+b)%997;}\n    int mul(int a,int\
    \ b)const{return a*b%997;}\n    int draw(std::mt19937& r)const{return r()%997;}\n\
    };\nstruct MinPlus {\n    using value_type=int;\n    int zero()const{return 1000000;}\n\
    \    int one()const{return 0;}\n    int add(int a,int b)const{return std::min(a,b);}\n\
    \    int mul(int a,int b)const{return a==zero()||b==zero()?zero():a+b;}\n    int\
    \ draw(std::mt19937& r)const{return int(r()%30)-15;}\n};\nstruct Matrix {\n  \
    \  using value_type=std::array<int,4>;\n    value_type zero()const{return {};}\n\
    \    value_type one()const{return {1,0,0,1};}\n    value_type add(value_type a,value_type\
    \ b)const{\n        for(int i=0;i<4;++i)a[i]=(a[i]+b[i])%11;\n        return a;\n\
    \    }\n    value_type mul(value_type a,value_type b)const{\n        value_type\
    \ c{};\n        for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)\n\
    \            c[2*i+j]=(c[2*i+j]+a[2*i+k]*b[2*k+j])%11;\n        return c;\n  \
    \  }\n    value_type draw(std::mt19937& r)const{return {int(r()%11),int(r()%11),int(r()%11),int(r()%11)};}\n\
    };\ntemplate<class O>\nvoid fuzz(int seed,O ops){\n    using Index=eez::fast::IntervalBundleDAG<O>;\n\
    \    using T=typename O::value_type;\n    struct E{int l,r,s,t; T w;};\n    std::mt19937\
    \ rng(seed);\n    for(int tc=0;tc<125;++tc){\n        int n=2+rng()%24;T skip=tc%5==0?ops.zero():ops.draw(rng);\n\
    \        Index g(n,skip,ops);std::map<int,E> live;\n        for(int q=0;q<10;++q){\n\
    \            int id=int(rng()%13)-6;\n            if(rng()%4==0){assert(g.erase(id)==(live.erase(id)!=0));}\n\
    \            else{\n                int l=rng()%(n-1),r=l+1+rng()%(n-l-1);\n \
    \               int s=r+rng()%(n-r),t=s+1+rng()%(n-s);\n                T w=ops.draw(rng);\n\
    \                live.insert_or_assign(id,E{l,r,s,t,w});g.set(id,l,r,s,t,w);\n\
    \            }\n            assert(g.size()==int(live.size()));\n            std::vector<typename\
    \ Index::Seed> seeds;\n            std::vector<typename Index::Interval> targets{\
    \ {0,n},{0,0},{n,n} };\n            std::vector<T> dp(n,ops.zero());\n       \
    \     for(int z=0;z<5;++z){\n                int l=rng()%(n+1),r=l+rng()%(n+1-l);auto\
    \ v=ops.draw(rng);\n                seeds.push_back({l,r,v});\n              \
    \  for(int i=l;i<r;++i)dp[i]=ops.add(dp[i],v);\n                int s=rng()%(n+1),t=s+rng()%(n+1-s);targets.emplace_back(s,t);\n\
    \            }\n            for(int i=0;i<n;++i){\n                if(i+1<n)dp[i+1]=ops.add(dp[i+1],ops.mul(dp[i],skip));\n\
    \                for(const auto& [id0,e]:live){\n                    (void)id0;\n\
    \                    if(e.l<=i&&i<e.r)for(int j=e.s;j<e.t;++j)\n             \
    \           dp[j]=ops.add(dp[j],ops.mul(dp[i],e.w));\n                }\n    \
    \        }\n            auto got=g.evaluate(seeds,targets);\n            for(size_t\
    \ j=0;j<targets.size();++j){\n                auto [l,r]=targets[j];T want=ops.zero();\n\
    \                for(int i=int(l);i<r;++i)want=ops.add(want,dp[i]);\n        \
    \        assert(want==got[j]);\n            }\n        }\n    }\n}\nint main(){\n\
    \    fuzz(441,Modular{});fuzz(442,MinPlus{});fuzz(443,Matrix{});\n    using I=eez::fast::IntervalBundleDAG<Modular>;\n\
    \    I zero(0,1,{});\n    assert(zero.evaluate({},{}).empty()&&zero.fold(0,0,0,0)==0);\n\
    \    const long long n=LLONG_MAX;\n    I chain(n,1,{});\n    assert(chain.path(0,n-1)==1&&chain.path(n-1,0)==0);\n\
    \    assert(chain.fold(0,n,0,n)==int((__int128_t(n)*( __int128_t(n)+1)/2)%997));\n\
    \    I huge(n,0,{});\n    auto mid=n/2;huge.set(7,0,mid,mid,n,13);\n    assert(huge.fold(0,mid,mid,n)==int((mid%997)*((n-mid)%997)*13%997));\n\
    \    int rejected=0;\n    try{huge.set(7,0,mid,1,8,1);}catch(const std::invalid_argument&){++rejected;}\n\
    \    try{(void)huge.path(-1,0);}catch(const std::out_of_range&){++rejected;}\n\
    \    try{(void)huge.fold(3,2,0,3);}catch(const std::invalid_argument&){++rejected;}\n\
    \    try{(void)I(-1,0,{});}catch(const std::invalid_argument&){++rejected;}\n\
    \    assert(rejected==4 && huge.path(3,n-1)==13);\n}\n"
  code: "#include \"../fast/dp/IntervalBundleDAG.hpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <map>\n#include <random>\nstruct Modular {\n    using value_type=int;\n\
    \    int zero()const{return 0;}\n    int one()const{return 1;}\n    int add(int\
    \ a,int b)const{return (a+b)%997;}\n    int mul(int a,int b)const{return a*b%997;}\n\
    \    int draw(std::mt19937& r)const{return r()%997;}\n};\nstruct MinPlus {\n \
    \   using value_type=int;\n    int zero()const{return 1000000;}\n    int one()const{return\
    \ 0;}\n    int add(int a,int b)const{return std::min(a,b);}\n    int mul(int a,int\
    \ b)const{return a==zero()||b==zero()?zero():a+b;}\n    int draw(std::mt19937&\
    \ r)const{return int(r()%30)-15;}\n};\nstruct Matrix {\n    using value_type=std::array<int,4>;\n\
    \    value_type zero()const{return {};}\n    value_type one()const{return {1,0,0,1};}\n\
    \    value_type add(value_type a,value_type b)const{\n        for(int i=0;i<4;++i)a[i]=(a[i]+b[i])%11;\n\
    \        return a;\n    }\n    value_type mul(value_type a,value_type b)const{\n\
    \        value_type c{};\n        for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int\
    \ k=0;k<2;++k)\n            c[2*i+j]=(c[2*i+j]+a[2*i+k]*b[2*k+j])%11;\n      \
    \  return c;\n    }\n    value_type draw(std::mt19937& r)const{return {int(r()%11),int(r()%11),int(r()%11),int(r()%11)};}\n\
    };\ntemplate<class O>\nvoid fuzz(int seed,O ops){\n    using Index=eez::fast::IntervalBundleDAG<O>;\n\
    \    using T=typename O::value_type;\n    struct E{int l,r,s,t; T w;};\n    std::mt19937\
    \ rng(seed);\n    for(int tc=0;tc<125;++tc){\n        int n=2+rng()%24;T skip=tc%5==0?ops.zero():ops.draw(rng);\n\
    \        Index g(n,skip,ops);std::map<int,E> live;\n        for(int q=0;q<10;++q){\n\
    \            int id=int(rng()%13)-6;\n            if(rng()%4==0){assert(g.erase(id)==(live.erase(id)!=0));}\n\
    \            else{\n                int l=rng()%(n-1),r=l+1+rng()%(n-l-1);\n \
    \               int s=r+rng()%(n-r),t=s+1+rng()%(n-s);\n                T w=ops.draw(rng);\n\
    \                live.insert_or_assign(id,E{l,r,s,t,w});g.set(id,l,r,s,t,w);\n\
    \            }\n            assert(g.size()==int(live.size()));\n            std::vector<typename\
    \ Index::Seed> seeds;\n            std::vector<typename Index::Interval> targets{\
    \ {0,n},{0,0},{n,n} };\n            std::vector<T> dp(n,ops.zero());\n       \
    \     for(int z=0;z<5;++z){\n                int l=rng()%(n+1),r=l+rng()%(n+1-l);auto\
    \ v=ops.draw(rng);\n                seeds.push_back({l,r,v});\n              \
    \  for(int i=l;i<r;++i)dp[i]=ops.add(dp[i],v);\n                int s=rng()%(n+1),t=s+rng()%(n+1-s);targets.emplace_back(s,t);\n\
    \            }\n            for(int i=0;i<n;++i){\n                if(i+1<n)dp[i+1]=ops.add(dp[i+1],ops.mul(dp[i],skip));\n\
    \                for(const auto& [id0,e]:live){\n                    (void)id0;\n\
    \                    if(e.l<=i&&i<e.r)for(int j=e.s;j<e.t;++j)\n             \
    \           dp[j]=ops.add(dp[j],ops.mul(dp[i],e.w));\n                }\n    \
    \        }\n            auto got=g.evaluate(seeds,targets);\n            for(size_t\
    \ j=0;j<targets.size();++j){\n                auto [l,r]=targets[j];T want=ops.zero();\n\
    \                for(int i=int(l);i<r;++i)want=ops.add(want,dp[i]);\n        \
    \        assert(want==got[j]);\n            }\n        }\n    }\n}\nint main(){\n\
    \    fuzz(441,Modular{});fuzz(442,MinPlus{});fuzz(443,Matrix{});\n    using I=eez::fast::IntervalBundleDAG<Modular>;\n\
    \    I zero(0,1,{});\n    assert(zero.evaluate({},{}).empty()&&zero.fold(0,0,0,0)==0);\n\
    \    const long long n=LLONG_MAX;\n    I chain(n,1,{});\n    assert(chain.path(0,n-1)==1&&chain.path(n-1,0)==0);\n\
    \    assert(chain.fold(0,n,0,n)==int((__int128_t(n)*( __int128_t(n)+1)/2)%997));\n\
    \    I huge(n,0,{});\n    auto mid=n/2;huge.set(7,0,mid,mid,n,13);\n    assert(huge.fold(0,mid,mid,n)==int((mid%997)*((n-mid)%997)*13%997));\n\
    \    int rejected=0;\n    try{huge.set(7,0,mid,1,8,1);}catch(const std::invalid_argument&){++rejected;}\n\
    \    try{(void)huge.path(-1,0);}catch(const std::out_of_range&){++rejected;}\n\
    \    try{(void)huge.fold(3,2,0,3);}catch(const std::invalid_argument&){++rejected;}\n\
    \    try{(void)I(-1,0,{});}catch(const std::invalid_argument&){++rejected;}\n\
    \    assert(rejected==4 && huge.path(3,n-1)==13);\n}\n"
  dependsOn:
  - fast/dp/IntervalBundleDAG.hpp
  isVerificationFile: false
  path: tests/interval_bundle_dag.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/interval_bundle_dag.cpp
layout: document
redirect_from:
- /library/tests/interval_bundle_dag.cpp
- /library/tests/interval_bundle_dag.cpp.html
title: tests/interval_bundle_dag.cpp
---
