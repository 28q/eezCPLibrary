---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/ParallelBinaryTraffic.hpp
    title: "\u91CD\u306A\u3089\u306A\u3044\u96A3\u63A510\u306E\u4E00\u658901\u7F6E\
      \u63DB\u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://codeforces.com/problemset/problem/1333/D
  bundledCode: "#line 2 \"daily/string/ParallelBinaryTraffic.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ParallelBinaryTraffic.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Synchronous traffic on a line:\
    \ one round may swap any subset of the \"10\"\n// pairs present at the beginning\
    \ of that round. Minimal number of rounds.\nclass ParallelBinaryTraffic {\n  \
    \  using S=std::size_t;\n    std::vector<S> start_,target_;\n    S rounds_=0;\n\
    \    ParallelBinaryTraffic()=default;\npublic:\n    static std::optional<ParallelBinaryTraffic>\
    \ solve(std::string_view p,std::string_view q) {\n        if (p.size()!=q.size())\
    \ return std::nullopt;\n        ParallelBinaryTraffic h;\n        for (S i=0;i<p.size();++i)\
    \ {\n            if (p[i]=='1') h.start_.push_back(i);\n            else if (p[i]!='0')\
    \ return std::nullopt;\n            if (q[i]=='1') h.target_.push_back(i);\n \
    \           else if (q[i]!='0') return std::nullopt;\n        }\n        const\
    \ S m=h.start_.size();\n        if (m!=h.target_.size()) return std::nullopt;\n\
    \        for (S k=0;k<m;++k) if (h.start_[k]>h.target_[k]) return std::nullopt;\n\
    \n        auto a=[&](S k){return h.start_[k]-k;}; // initial zeros before token\
    \ k\n        std::deque<S> best; S j=0;\n        for (S k=0;k<m;++k) {\n     \
    \       const S b=h.target_[k]-k;\n            while (!best.empty() && best.front()<k)\
    \ best.pop_front();\n            if (j<k) j=k;\n            while (j<m && a(j)<b)\
    \ {\n                // Compare (j-a(j)) to (u-a(u)) without signed subtraction.\n\
    \                while (!best.empty() && j-best.back()>=a(j)-a(best.back())) best.pop_back();\n\
    \                best.push_back(j++);\n            }\n            if (a(k)<b)\
    \ {\n                const S u=best.front();\n                h.rounds_=std::max(h.rounds_,(b-a(u))+(u-k));\n\
    \            }\n        }\n        return h;\n    }\n    std::size_t rounds()\
    \ const { return rounds_; }\n    std::uint64_t unit_swaps() const {\n        std::uint64_t\
    \ sum=0;\n        for (S k=0;k<start_.size();++k) {\n            const auto d=target_[k]-start_[k];\n\
    \            if (d>std::numeric_limits<std::uint64_t>::max()-sum)\n          \
    \      throw std::overflow_error(\"binary traffic unit swap count exceeds uint64\"\
    );\n            sum+=static_cast<std::uint64_t>(d);\n        }\n        return\
    \ sum;\n    }\n    // Exactly ticks nonempty rounds, never inserting idle rounds.\
    \ This comparison\n    // does not sum the full count, so it also works if the\
    \ true total exceeds uint64.\n    bool can_finish_in(std::uint64_t ticks) const\
    \ {\n        if (rounds_>ticks) return false;\n        for (S k=0;k<start_.size();++k)\
    \ {\n            const auto d=target_[k]-start_[k];\n            if (d>=ticks)\
    \ return true;\n            ticks-=static_cast<std::uint64_t>(d);\n        }\n\
    \        return ticks==0;\n    }\n    // Visit (zero-based round, left endpoint\
    \ i of the swap [i,i+1]).\n    // Calls are grouped by round; swaps of one round\
    \ touch disjoint positions.\n    template<class Visit> void for_each_swap(Visit\
    \ visit) const {\n        if (!rounds_) return;\n        auto pos=start_;\n  \
    \      const S m=pos.size();\n        std::vector<S> current,next;\n        std::vector<bool>\
    \ queued(m,false);\n        auto movable=[&](S k) {\n            return pos[k]<target_[k]\
    \ && (k+1==m || pos[k+1]-pos[k]>1);\n        };\n        for (S k=0;k<m;++k) if\
    \ (movable(k)) current.push_back(k);\n        for (S tick=0;!current.empty();++tick)\
    \ {\n            for (auto k:current) { visit(tick,pos[k]); ++pos[k]; }\n    \
    \        next.clear();\n            auto offer=[&](S k) {\n                if\
    \ (!queued[k] && movable(k)) { queued[k]=true; next.push_back(k); }\n        \
    \    };\n            for (auto k:current) {\n                offer(k);\n     \
    \           if (k) offer(k-1); // only a moved right neighbor can release a blocked\
    \ token\n            }\n            for (auto k:next) queued[k]=false;\n     \
    \       current.swap(next);\n        }\n    }\n    // False makes no callbacks.\
    \ Otherwise emits exactly ticks nonempty rounds.\n    template<class Visit> bool\
    \ for_each_swap_in(std::uint64_t ticks,Visit visit) const {\n        if (!can_finish_in(ticks))\
    \ return false;\n        std::uint64_t splits=ticks-static_cast<std::uint64_t>(rounds_),\
    \ out=0;\n        S last=0; bool seen=false;\n        for_each_swap([&](S round,S\
    \ index) {\n            if (seen && round!=last) ++out;\n            else if (seen\
    \ && splits) { ++out; --splits; }\n            visit(out,index);\n           \
    \ last=round; seen=true;\n        });\n        return true;\n    }\n};\n} // namespace\
    \ eez::daily\n#line 3 \"tests/daily_parallel_binary_traffic.cpp\"\n#include <cassert>\n\
    #line 5 \"tests/daily_parallel_binary_traffic.cpp\"\n#include <iostream>\n#include\
    \ <queue>\n#include <sstream>\n#include <random>\n#include <string>\n#line 11\
    \ \"tests/daily_parallel_binary_traffic.cpp\"\nusing eez::daily::ParallelBinaryTraffic;\n\
    using S=std::size_t;\nstd::string bits(int x,int n){\n    std::string s(S(n),'0');\n\
    \    for(int i=0;i<n;++i)if(x>>i&1)s[S(i)]='1';\n    return s;\n}\nstd::uint64_t\
    \ replay(std::string p,const std::string& q,const ParallelBinaryTraffic& plan){\n\
    \    std::vector<S> touched(p.size(),plan.rounds());S nr=0;std::uint64_t total=0;\n\
    \    plan.for_each_swap([&](S t,S i){\n        assert(t==nr || (nr && t==nr-1));assert(i+1<p.size());\n\
    \        assert(touched[i]!=t && touched[i+1]!=t && p[i]=='1' && p[i+1]=='0');\n\
    \        touched[i]=touched[i+1]=t;nr=t+1;++total;std::swap(p[i],p[i+1]);\n  \
    \  });\n    assert(total==plan.unit_swaps() && nr==plan.rounds() && p==q);\n \
    \   return total;\n}\n// Actual CF1333D samples, accepted outputs are nonunique.\
    \ Construct the rows in\n// contest format and feed an independent checker that\
    \ checks each original board snapshot.\nstd::string format_challenge(const std::string&\
    \ board,S ticks) {\n    std::string p=board;\n    for(auto& c:p) c=c=='R'?'1':'0';\n\
    \    auto q=p;std::sort(q.begin(),q.end());\n    auto h=ParallelBinaryTraffic::solve(p,q);\n\
    \    if(!h || !h->can_finish_in(ticks))return \"-1\";\n    std::vector<std::vector<S>>\
    \ rows(ticks);std::ostringstream out;\n    bool ok=h->for_each_swap_in(ticks,[&](std::uint64_t\
    \ t,S i){rows[S(t)].push_back(i+1);});assert(ok);\n    for(const auto& row:rows){out<<row.size();for(auto\
    \ i:row)out<<' '<<i;out<<'\\n';}\n    return out.str();\n}\nvoid judge_challenge(std::string\
    \ board,S ticks,bool expected) {\n    auto output=format_challenge(board,ticks);\n\
    \    if(!expected){assert(output==\"-1\");return;}\n    std::istringstream input(output);\n\
    \    for(S t=0;t<ticks;t++){\n        S count=0;assert(input>>count && count>0\
    \ && count<=board.size()/2);\n        std::vector<bool> used(board.size(),false);auto\
    \ next=board;\n        for(S j=0;j<count;j++){\n            S id=0;assert(input>>id\
    \ && 1<=id && id<board.size());\n            assert(!used[id-1]&&!used[id]&&board[id-1]=='R'&&board[id]=='L');\n\
    \            used[id-1]=used[id]=true;next[id-1]='L';next[id]='R';\n        }\n\
    \        board.swap(next);\n    }\n    std::string extra;assert(!(input>>extra));assert(std::is_sorted(board.begin(),board.end()));\n\
    }\nint main(){\n    std::uint64_t pairs=0,plans=0,swaps=0,exact_plans=0,budget_checks=0;\n\
    \    for(int n=0;n<=9;++n){\n        int count=1<<n;\n        std::vector<std::vector<int>>\
    \ adj(S(count),std::vector<int>{});std::vector<std::string> words;\n        for(int\
    \ s=0;s<count;s++){\n            words.push_back(bits(s,n));\n            int\
    \ available=s & ~(s>>1) & ((1<<std::max(n-1,0))-1);\n            for(int mask=available;mask;mask=(mask-1)&available)\n\
    \                adj[S(s)].push_back(s^mask^(mask<<1)); // choose any subset,\
    \ one whole round\n        }\n        for(int p=0;p<count;p++){\n            std::vector<int>d(S(count),-1);d[S(p)]=0;std::queue<int>\
    \ todo;todo.push(p);\n            while(!todo.empty()){\n                int s=todo.front();todo.pop();\n\
    \                for(int z:adj[S(s)])if(d[S(z)]<0){d[S(z)]=1+d[S(s)];todo.push(z);}\n\
    \            }\n            // Every nonempty simultaneous step strictly increases\
    \ the binary code: a DAG.\n            // Enumerate ALL attained path lengths,\
    \ not just BFS minimum or an inferred range.\n            std::vector<std::uint64_t>\
    \ lengths(S(count),0);lengths[S(p)]=1;\n            for(int v=p;v<count;v++)for(int\
    \ dest:adj[S(v)])lengths[S(dest)]|=lengths[S(v)]<<1;\n            for(int q=0;q<count;q++){\n\
    \                auto h=ParallelBinaryTraffic::solve(words[S(p)],words[S(q)]);++pairs;\n\
    \                assert(bool(h)==(d[S(q)]>=0));if(!h)continue;\n             \
    \   assert(h->rounds()==S(d[S(q)]));swaps+=replay(words[S(p)],words[S(q)],*h);++plans;\n\
    \                for(S ticks=0;ticks<=S(n*n/4+1);ticks++){\n                 \
    \   ++budget_checks;const bool ok=((lengths[S(q)]>>ticks)&1)!=0;\n           \
    \         assert(h->can_finish_in(ticks)==ok);\n                    auto a=words[S(p)];std::vector<S>\
    \ touched(S(n),ticks);S seen=0,ops=0;\n                    bool emitted=h->for_each_swap_in(ticks,[&](std::uint64_t\
    \ t,S i){\n                        assert(t<ticks && (t==seen || (seen && t==seen-1)));\n\
    \                        assert(touched[i]!=t && touched[i+1]!=t && a[i]=='1'\
    \ && a[i+1]=='0');\n                        touched[i]=touched[i+1]=S(t);seen=S(t)+1;++ops;std::swap(a[i],a[i+1]);\n\
    \                    });\n                    assert(emitted==ok);if(ok){++exact_plans;assert(a==words[S(q)]\
    \ && seen==ticks && ops==h->unit_swaps());}\n                    else assert(ops==0);\n\
    \                }\n            }\n        }\n    }\n    {\n        // https://codeforces.com/problemset/problem/1333/D\
    \ , all three official examples.\n        judge_challenge(\"RL\",1,true);judge_challenge(\"\
    LR\",1,false);judge_challenge(\"RLRL\",2,true);\n        assert(!ParallelBinaryTraffic::solve(\"\
    0x10\",\"0010\"));\n        assert(!ParallelBinaryTraffic::solve(\"0\",\"00\"\
    ));\n        assert(!ParallelBinaryTraffic::solve(\"01\",\"10\"));\n        assert(ParallelBinaryTraffic::solve(\"\
    1010\",\"0101\")->rounds()==1);\n        assert(ParallelBinaryTraffic::solve(\"\
    1100\",\"0011\")->rounds()==3);\n    }\n    // Independent time-step dynamics\
    \ with board rescans; stop a token at its goal.\n    std::mt19937_64 rng(483917);\n\
    \    for(int trial=0;trial<1500;++trial){\n        int n=1+int(rng()%110);std::string\
    \ p(S(n),'0');\n        for(auto& c:p)if(rng()%2)c='1';\n        std::string q=p;\n\
    \        for(int step=0;step<3*n;++step)for(int i=n-2;i>=0;--i)\n            if(rng()%4==0\
    \ && q[S(i)]=='1'&&q[S(i+1)]=='0')std::swap(q[S(i)],q[S(i+1)]);\n        auto\
    \ h=ParallelBinaryTraffic::solve(p,q);assert(h);auto goals=q;\n        std::vector<S>\
    \ target;for(S i=0;i<q.size();++i)if(q[i]=='1')target.push_back(i);\n        S\
    \ t=0;\n        while(p!=goals){\n            auto next=p;S k=0;\n           \
    \ for(S i=0;i<p.size();++i)if(p[i]=='1'){\n                if(i<target[k] && p[i+1]=='0')std::swap(next[i],next[i+1]);\n\
    \                ++k;\n            }\n            assert(p!=next);p.swap(next);++t;\n\
    \        }\n        assert(h->rounds()==t);\n    }\n    {\n        constexpr S\
    \ m=100000;std::string p(m,'1'),z(m,'0');auto h=ParallelBinaryTraffic::solve(p+z,z+p);\n\
    \        assert(h && h->rounds()==2*m-1 && h->unit_swaps()==std::uint64_t(m)*m);\n\
    \        assert(h->can_finish_in(10000000000ULL) && !h->can_finish_in(10000000001ULL));\n\
    \        assert(!h->can_finish_in(std::numeric_limits<std::uint64_t>::max()));\n\
    \        // Every round contains only one swap despite 200k positions. Callback\
    \ iteration\n        // must visit the active frontier, not scan the complete\
    \ array in each round.\n        auto tail=ParallelBinaryTraffic::solve(\"1\"+z+p,z+\"\
    1\"+p);\n        assert(tail && tail->rounds()==m);replay(\"1\"+z+p,z+\"1\"+p,*tail);\n\
    \    }\n    std::cout<<pairs<<\" subset-of-disjoint-swaps BFS pairs, \"<<plans<<\"\
    \ shortest replays (\"\n             <<swaps<<\" unit swaps), \"<<budget_checks<<\"\
    \ exact round budget cases, \"<<exact_plans\n             <<\" reconstructed nonempty\
    \ schedules; 3 CF1333D sample inputs, 1500 timestep oracles, 200k stress\\n\"\
    ;\n}\n"
  code: "#include \"../daily/string/ParallelBinaryTraffic.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <queue>\n\
    #include <sstream>\n#include <random>\n#include <string>\n#include <vector>\n\
    using eez::daily::ParallelBinaryTraffic;\nusing S=std::size_t;\nstd::string bits(int\
    \ x,int n){\n    std::string s(S(n),'0');\n    for(int i=0;i<n;++i)if(x>>i&1)s[S(i)]='1';\n\
    \    return s;\n}\nstd::uint64_t replay(std::string p,const std::string& q,const\
    \ ParallelBinaryTraffic& plan){\n    std::vector<S> touched(p.size(),plan.rounds());S\
    \ nr=0;std::uint64_t total=0;\n    plan.for_each_swap([&](S t,S i){\n        assert(t==nr\
    \ || (nr && t==nr-1));assert(i+1<p.size());\n        assert(touched[i]!=t && touched[i+1]!=t\
    \ && p[i]=='1' && p[i+1]=='0');\n        touched[i]=touched[i+1]=t;nr=t+1;++total;std::swap(p[i],p[i+1]);\n\
    \    });\n    assert(total==plan.unit_swaps() && nr==plan.rounds() && p==q);\n\
    \    return total;\n}\n// Actual CF1333D samples, accepted outputs are nonunique.\
    \ Construct the rows in\n// contest format and feed an independent checker that\
    \ checks each original board snapshot.\nstd::string format_challenge(const std::string&\
    \ board,S ticks) {\n    std::string p=board;\n    for(auto& c:p) c=c=='R'?'1':'0';\n\
    \    auto q=p;std::sort(q.begin(),q.end());\n    auto h=ParallelBinaryTraffic::solve(p,q);\n\
    \    if(!h || !h->can_finish_in(ticks))return \"-1\";\n    std::vector<std::vector<S>>\
    \ rows(ticks);std::ostringstream out;\n    bool ok=h->for_each_swap_in(ticks,[&](std::uint64_t\
    \ t,S i){rows[S(t)].push_back(i+1);});assert(ok);\n    for(const auto& row:rows){out<<row.size();for(auto\
    \ i:row)out<<' '<<i;out<<'\\n';}\n    return out.str();\n}\nvoid judge_challenge(std::string\
    \ board,S ticks,bool expected) {\n    auto output=format_challenge(board,ticks);\n\
    \    if(!expected){assert(output==\"-1\");return;}\n    std::istringstream input(output);\n\
    \    for(S t=0;t<ticks;t++){\n        S count=0;assert(input>>count && count>0\
    \ && count<=board.size()/2);\n        std::vector<bool> used(board.size(),false);auto\
    \ next=board;\n        for(S j=0;j<count;j++){\n            S id=0;assert(input>>id\
    \ && 1<=id && id<board.size());\n            assert(!used[id-1]&&!used[id]&&board[id-1]=='R'&&board[id]=='L');\n\
    \            used[id-1]=used[id]=true;next[id-1]='L';next[id]='R';\n        }\n\
    \        board.swap(next);\n    }\n    std::string extra;assert(!(input>>extra));assert(std::is_sorted(board.begin(),board.end()));\n\
    }\nint main(){\n    std::uint64_t pairs=0,plans=0,swaps=0,exact_plans=0,budget_checks=0;\n\
    \    for(int n=0;n<=9;++n){\n        int count=1<<n;\n        std::vector<std::vector<int>>\
    \ adj(S(count),std::vector<int>{});std::vector<std::string> words;\n        for(int\
    \ s=0;s<count;s++){\n            words.push_back(bits(s,n));\n            int\
    \ available=s & ~(s>>1) & ((1<<std::max(n-1,0))-1);\n            for(int mask=available;mask;mask=(mask-1)&available)\n\
    \                adj[S(s)].push_back(s^mask^(mask<<1)); // choose any subset,\
    \ one whole round\n        }\n        for(int p=0;p<count;p++){\n            std::vector<int>d(S(count),-1);d[S(p)]=0;std::queue<int>\
    \ todo;todo.push(p);\n            while(!todo.empty()){\n                int s=todo.front();todo.pop();\n\
    \                for(int z:adj[S(s)])if(d[S(z)]<0){d[S(z)]=1+d[S(s)];todo.push(z);}\n\
    \            }\n            // Every nonempty simultaneous step strictly increases\
    \ the binary code: a DAG.\n            // Enumerate ALL attained path lengths,\
    \ not just BFS minimum or an inferred range.\n            std::vector<std::uint64_t>\
    \ lengths(S(count),0);lengths[S(p)]=1;\n            for(int v=p;v<count;v++)for(int\
    \ dest:adj[S(v)])lengths[S(dest)]|=lengths[S(v)]<<1;\n            for(int q=0;q<count;q++){\n\
    \                auto h=ParallelBinaryTraffic::solve(words[S(p)],words[S(q)]);++pairs;\n\
    \                assert(bool(h)==(d[S(q)]>=0));if(!h)continue;\n             \
    \   assert(h->rounds()==S(d[S(q)]));swaps+=replay(words[S(p)],words[S(q)],*h);++plans;\n\
    \                for(S ticks=0;ticks<=S(n*n/4+1);ticks++){\n                 \
    \   ++budget_checks;const bool ok=((lengths[S(q)]>>ticks)&1)!=0;\n           \
    \         assert(h->can_finish_in(ticks)==ok);\n                    auto a=words[S(p)];std::vector<S>\
    \ touched(S(n),ticks);S seen=0,ops=0;\n                    bool emitted=h->for_each_swap_in(ticks,[&](std::uint64_t\
    \ t,S i){\n                        assert(t<ticks && (t==seen || (seen && t==seen-1)));\n\
    \                        assert(touched[i]!=t && touched[i+1]!=t && a[i]=='1'\
    \ && a[i+1]=='0');\n                        touched[i]=touched[i+1]=S(t);seen=S(t)+1;++ops;std::swap(a[i],a[i+1]);\n\
    \                    });\n                    assert(emitted==ok);if(ok){++exact_plans;assert(a==words[S(q)]\
    \ && seen==ticks && ops==h->unit_swaps());}\n                    else assert(ops==0);\n\
    \                }\n            }\n        }\n    }\n    {\n        // https://codeforces.com/problemset/problem/1333/D\
    \ , all three official examples.\n        judge_challenge(\"RL\",1,true);judge_challenge(\"\
    LR\",1,false);judge_challenge(\"RLRL\",2,true);\n        assert(!ParallelBinaryTraffic::solve(\"\
    0x10\",\"0010\"));\n        assert(!ParallelBinaryTraffic::solve(\"0\",\"00\"\
    ));\n        assert(!ParallelBinaryTraffic::solve(\"01\",\"10\"));\n        assert(ParallelBinaryTraffic::solve(\"\
    1010\",\"0101\")->rounds()==1);\n        assert(ParallelBinaryTraffic::solve(\"\
    1100\",\"0011\")->rounds()==3);\n    }\n    // Independent time-step dynamics\
    \ with board rescans; stop a token at its goal.\n    std::mt19937_64 rng(483917);\n\
    \    for(int trial=0;trial<1500;++trial){\n        int n=1+int(rng()%110);std::string\
    \ p(S(n),'0');\n        for(auto& c:p)if(rng()%2)c='1';\n        std::string q=p;\n\
    \        for(int step=0;step<3*n;++step)for(int i=n-2;i>=0;--i)\n            if(rng()%4==0\
    \ && q[S(i)]=='1'&&q[S(i+1)]=='0')std::swap(q[S(i)],q[S(i+1)]);\n        auto\
    \ h=ParallelBinaryTraffic::solve(p,q);assert(h);auto goals=q;\n        std::vector<S>\
    \ target;for(S i=0;i<q.size();++i)if(q[i]=='1')target.push_back(i);\n        S\
    \ t=0;\n        while(p!=goals){\n            auto next=p;S k=0;\n           \
    \ for(S i=0;i<p.size();++i)if(p[i]=='1'){\n                if(i<target[k] && p[i+1]=='0')std::swap(next[i],next[i+1]);\n\
    \                ++k;\n            }\n            assert(p!=next);p.swap(next);++t;\n\
    \        }\n        assert(h->rounds()==t);\n    }\n    {\n        constexpr S\
    \ m=100000;std::string p(m,'1'),z(m,'0');auto h=ParallelBinaryTraffic::solve(p+z,z+p);\n\
    \        assert(h && h->rounds()==2*m-1 && h->unit_swaps()==std::uint64_t(m)*m);\n\
    \        assert(h->can_finish_in(10000000000ULL) && !h->can_finish_in(10000000001ULL));\n\
    \        assert(!h->can_finish_in(std::numeric_limits<std::uint64_t>::max()));\n\
    \        // Every round contains only one swap despite 200k positions. Callback\
    \ iteration\n        // must visit the active frontier, not scan the complete\
    \ array in each round.\n        auto tail=ParallelBinaryTraffic::solve(\"1\"+z+p,z+\"\
    1\"+p);\n        assert(tail && tail->rounds()==m);replay(\"1\"+z+p,z+\"1\"+p,*tail);\n\
    \    }\n    std::cout<<pairs<<\" subset-of-disjoint-swaps BFS pairs, \"<<plans<<\"\
    \ shortest replays (\"\n             <<swaps<<\" unit swaps), \"<<budget_checks<<\"\
    \ exact round budget cases, \"<<exact_plans\n             <<\" reconstructed nonempty\
    \ schedules; 3 CF1333D sample inputs, 1500 timestep oracles, 200k stress\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/string/ParallelBinaryTraffic.hpp
  isVerificationFile: false
  path: tests/daily_parallel_binary_traffic.cpp
  requiredBy: []
  timestamp: '2026-12-24 01:28:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_parallel_binary_traffic.cpp
layout: document
redirect_from:
- /library/tests/daily_parallel_binary_traffic.cpp
- /library/tests/daily_parallel_binary_traffic.cpp.html
title: tests/daily_parallel_binary_traffic.cpp
---
