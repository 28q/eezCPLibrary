---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/BlockRewritesAndMirrors.hpp
    title: "\u62EC\u5F27\u5217\u30FB\u5BFE\u79F0\u4F4D\u7F6E\u30FB\u533A\u9593\u53CD\
      \u8EE2\u3068\u6587\u5B57\u5217\u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/BlockRewritesAndMirrors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BlockRewritesAndMirrors.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <functional>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <string>\n\
    #include <string_view>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Return the largest special (1=open, 0=close) word under adjacent Dyck-block\
    \ exchanges.\ninline std::string maximize_sibling_dyck_blocks(std::string_view\
    \ bits) {\n    std::vector<std::vector<std::string>> frames(1);\n    auto flatten=[](std::vector<std::string>&\
    \ w, bool surround) {\n        std::sort(w.begin(),w.end(),std::greater<>());\n\
    \        std::string s; if(surround)s.push_back('1');\n        for(const auto&\
    \ p:w)s+=p;\n        if(surround)s.push_back('0');\n        return s;\n    };\n\
    \    for(char c:bits) {\n        if(c=='1') frames.emplace_back();\n        else\
    \ if(c=='0' && frames.size()>1) {\n            auto w=flatten(frames.back(),true);\
    \ frames.pop_back(); frames.back().push_back(std::move(w));\n        } else throw\
    \ std::invalid_argument(\"not a special binary word\");\n    }\n    if(frames.size()!=1)throw\
    \ std::invalid_argument(\"not a special binary word\");\n    return flatten(frames.front(),false);\n\
    }\n\n// Reverse the text inside each matched parenthesis, inner groups first.\n\
    inline std::string nested_parenthesis_reverse(std::string_view s) {\n    std::vector<std::size_t>\
    \ open,mate(s.size());\n    for(std::size_t i=0;i<s.size();++i) {\n        if(s[i]=='(')open.push_back(i);\n\
    \        else if(s[i]==')') {\n            if(open.empty())throw std::invalid_argument(\"\
    unbalanced parentheses\");\n            mate[i]=open.back(); mate[open.back()]=i;\
    \ open.pop_back();\n        }\n    }\n    if(!open.empty())throw std::invalid_argument(\"\
    unbalanced parentheses\");\n    std::size_t i=0; bool forward=true; std::string\
    \ out;\n    while(i<s.size()) {\n        if(s[i]=='('||s[i]==')') { i=mate[i];\
    \ forward=!forward; }\n        else out+=s[i];\n        if(forward)++i;\n    \
    \    else { if(i==0)break; --i; }\n    }\n    return out;\n}\n\nstruct CrossPalindromeCut\
    \ {bool exchange_sources; std::size_t prefix_length;};\ninline std::optional<CrossPalindromeCut>\
    \ cross_palindrome_cut(std::string_view a,std::string_view b) {\n    if(a.size()!=b.size())throw\
    \ std::invalid_argument(\"equal lengths required\");\n    for(bool exchanged:{false,true})\
    \ {\n        std::size_t i=0,j=a.size();\n        while(j-i>=2 && a[i]==b[j-1])\
    \ {++i;--j;}\n        auto pal=[&](std::string_view s) {\n            auto l=i,r=j;\n\
    \            while(r-l>=2){ if(s[l++]!=s[--r])return false; }\n            return\
    \ true;\n        };\n        if(pal(a))return CrossPalindromeCut{exchanged,j};\n\
    \        if(pal(b))return CrossPalindromeCut{exchanged,i};\n        std::swap(a,b);\n\
    \    }\n    return {};\n}\n\n// Maximum number of disjoint nonempty intervals\
    \ closed under all occurrences\n// of every byte they contain; among optima minimize\
    \ the sum of lengths.\ninline std::vector<std::pair<std::size_t,std::size_t>>\
    \ closed_letter_blocks(std::string_view s) {\n    using Iv=std::pair<std::size_t,std::size_t>;\n\
    \    std::array<std::size_t,256> first,last{}; first.fill(s.size());\n    for(std::size_t\
    \ i=0;i<s.size();++i) {\n        auto c=static_cast<unsigned char>(s[i]); first[c]=std::min(first[c],i);\
    \ last[c]=i;\n    }\n    std::vector<Iv> candidates;\n    for(std::size_t c=0;c<256;++c)\
    \ if(first[c]!=s.size()) {\n        auto l=first[c],r=last[c]; bool good=true;\n\
    \        for(std::size_t i=l;i<=r;++i) {\n            auto v=static_cast<unsigned\
    \ char>(s[i]);\n            if(first[v]<l){good=false;break;}\n            r=std::max(r,last[v]);\n\
    \        }\n        if(good)candidates.emplace_back(l,r+1);\n    }\n    std::sort(candidates.begin(),candidates.end(),[](Iv\
    \ x,Iv y){\n        return x.second!=y.second ? x.second<y.second : x.first>y.first;\n\
    \    });\n    std::vector<Iv> chosen;\n    for(auto p:candidates) if(chosen.empty()\
    \ || p.first>=chosen.back().second)chosen.push_back(p);\n    return chosen;\n\
    }\n\n// One representative start per distinct output after deleting exactly k\
    \ consecutive bytes.\ninline std::vector<std::size_t> fixed_erase_representatives(std::string_view\
    \ s,std::size_t k) {\n    if(k>s.size())return {};\n    std::vector<std::size_t>\
    \ out{0};\n    for(std::size_t i=0;i<s.size()-k;++i)if(s[i]!=s[i+k])out.push_back(i+1);\n\
    \    return out;\n}\n\n// Replace exactly one symbol of a lowercase palindrome\
    \ to get the smallest non-palindrome.\ninline std::optional<std::string> break_palindrome_once(std::string_view\
    \ s) {\n    if(!std::all_of(s.begin(),s.end(),[](char c){return 'a'<=c&&c<='z';})||\n\
    \       !std::equal(s.begin(),s.begin()+s.size()/2,s.rbegin()))throw std::invalid_argument(\"\
    lowercase palindrome required\");\n    if(s.size()<2)return {};\n    std::string\
    \ ans(s);\n    for(std::size_t i=0;i<s.size()/2;++i) if(s[i]!='a'){ans[i]='a';return\
    \ ans;}\n    ans.back()='b';return ans;\n}\n\n// Append each word after eliminating\
    \ its longest prefix matching the current suffix.\ninline std::string greedy_overlap_append(std::span<const\
    \ std::string> words) {\n    std::string out;\n    for(const auto& w:words) {\n\
    \        if(w.empty())continue;\n        std::vector<std::size_t> pi(w.size());\n\
    \        for(std::size_t i=1,j=0;i<w.size();++i) {\n            while(j&&w[i]!=w[j])j=pi[j-1];\n\
    \            j+=w[i]==w[j]; pi[i]=j;\n        }\n        std::size_t j=0;\n  \
    \      for(std::size_t i=out.size()-std::min(w.size(),out.size());i<out.size();++i)\
    \ {\n            while(j&&out[i]!=w[j])j=pi[j-1];\n            j+=out[i]==w[j];\n\
    \        }\n        out.append(w,j,std::string::npos);\n    }\n    return out;\n\
    }\n\n// Rotate any subsequence clockwise by one. Return all optimal rotations\
    \ using\n// original 0-based positions; groups are disjoint and may be applied\
    \ in any order.\ninline std::optional<std::vector<std::vector<std::size_t>>> binary_subsequence_rotation_plan(\n\
    \        std::string_view s,std::string_view t) {\n    for(auto w:{s,t})for(char\
    \ c:w)if(c!='0'&&c!='1')throw std::invalid_argument(\"binary word required\");\n\
    \    if(s.size()!=t.size())return {};\n    // Levels above and below the origin\
    \ are indexed by absolute distance\n    // from zero. A crossing up and a crossing\
    \ down of the same edge alternate.\n    std::vector<std::vector<std::size_t>>\
    \ pos,neg;\n    std::size_t level=0; bool below=false;\n    for(std::size_t i=0;i<s.size();++i)\
    \ if(s[i]!=t[i]) {\n        bool down=s[i]=='0';\n        if(!level)below=down;\n\
    \        auto& group=below?neg:pos;\n        if(down==below) {\n            if(group.size()==level)group.emplace_back();\n\
    \            group[level++].push_back(i);\n        } else group[--level].push_back(i);\n\
    \    }\n    if(level)return {};\n    for(auto& v:neg)pos.push_back(std::move(v));\n\
    \    return pos;\n}\n\n// Move exactly one nonempty prefix, reversed, to the end;\
    \ obtain alternating\n// uniform blocks of k bits. Return all feasible prefix\
    \ lengths in increasing order.\ninline std::vector<std::size_t> reverse_append_alternating_cuts(std::string_view\
    \ s,std::size_t k) {\n    if(!k || s.size()%k)throw std::invalid_argument(\"block\
    \ length must divide word length\");\n    for(char c:s)if(c!='0'&&c!='1')throw\
    \ std::invalid_argument(\"binary word required\");\n    const auto n=s.size();\
    \ std::vector<bool> valid(n+1);\n    for(int start:{0,1}) {\n        auto target=[&](std::size_t\
    \ i){return char('0'+(start^int((i/k)&1u)));};\n        // right[p]: the reversed\
    \ prefix of length p matches the last p target bytes.\n        std::vector<bool>\
    \ right(n+1);right[0]=true;\n        for(std::size_t p=1;p<=n;++p)right[p]=right[p-1]&&s[p-1]==target(n-p);\n\
    \        std::size_t equal_steps=0;\n        // A suffix matches target iff its\
    \ first \u2264 k symbols equal start and\n        // all positions k apart inside\
    \ the suffix differ. Track both lengths.\n        std::size_t leading=0;\n   \
    \     for(std::size_t p=n;;) {\n            if(p&&right[p] && leading>=std::min(k,n-p)\
    \ && equal_steps>=n-p-std::min(k,n-p))\n                valid[p]=true;\n     \
    \       if(!p)break;\n            --p;\n            leading=s[p]==char('0'+start)?leading+1:0;\n\
    \            if(n-p>k)equal_steps=s[p]!=s[p+k]?equal_steps+1:0;\n        }\n \
    \   }\n    std::vector<std::size_t> out;\n    for(std::size_t i=1;i<=n;++i)if(valid[i])out.push_back(i);\n\
    \    return out;\n}\n\nclass TwoHalfPalindromeShuffle {\n    using Counts=std::array<std::size_t,26>;\n\
    \    std::vector<Counts> left_,right_;\n    std::vector<std::size_t> bad_;\n \
    \   std::size_t n_;\npublic:\n    explicit TwoHalfPalindromeShuffle(std::string_view\
    \ s):n_(s.size()) {\n        if(n_%2)throw std::invalid_argument(\"even length\
    \ required\");\n        for(char c:s)if(c<'a'||c>'z')throw std::invalid_argument(\"\
    lowercase required\");\n        const auto h=n_/2;\n        left_.resize(h+1);right_.resize(h+1);bad_.resize(h+1);\n\
    \        for(std::size_t i=0;i<h;++i) {\n            left_[i+1]=left_[i];right_[i+1]=right_[i];\n\
    \            ++left_[i+1][s[i]-'a'];++right_[i+1][s[n_-1-i]-'a'];\n          \
    \  bad_[i+1]=bad_[i]+(s[i]!=s[n_-1-i]);\n        }\n    }\n    // Half-open intervals\
    \ in ORIGINAL coordinates, one per half (possibly empty).\n    bool possible(std::size_t\
    \ a,std::size_t b,std::size_t c,std::size_t d)const {\n        if(a>b||b>n_/2||c<n_/2||c>d||d>n_)throw\
    \ std::out_of_range(\"one interval per half required\");\n        const auto l=n_-d,r=n_-c,\
    \ il=std::max(a,l), ir=std::max(il,std::min(b,r));\n        auto bad=[&](auto\
    \ x,auto y){return bad_[y]-bad_[x];};\n        if(bad(a,b)-bad(il,ir)+bad(l,r)!=bad_.back())return\
    \ false;\n        for(std::size_t x=0;x<26;++x) {\n            auto L=[&](auto\
    \ i,auto j){return left_[j][x]-left_[i][x];};\n            auto R=[&](auto i,auto\
    \ j){return right_[j][x]-right_[i][x];};\n            const auto la=L(a,b),rb=R(l,r),\
    \ needL=R(a,b)-R(il,ir),needR=L(l,r)-L(il,ir);\n            if(la<needL||rb<needR||la-needL!=rb-needR)return\
    \ false;\n        }\n        return true;\n    }\n};\n} // namespace eez::daily\n\
    #line 2 \"tests/sequence_text2_02.cpp\"\n#include <cassert>\n#include <deque>\n\
    #include <iostream>\n#include <map>\n#include <set>\n\nusing namespace eez::daily;\n\
    using S=std::string; using V=std::vector<std::size_t>; using I=std::pair<std::size_t,std::size_t>;\n\
    static std::size_t checks;\ntemplate<class F> static void words(S a,int n,F f,S\
    \ s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\nstatic bool palindrome(const\
    \ S& s){return S(s.rbegin(),s.rend())==s;}\nstatic bool dyck(std::string_view\
    \ s){int d=0;for(char c:s){d+=c=='1'?1:-1;if(d<0)return false;}return d==0;}\n\
    static S dyck_max(S s) {\n    std::set<S> seen{s}; std::deque<S> q{s};\n    while(!q.empty())\
    \ {\n        auto w=q.front();q.pop_front();\n        for(std::size_t i=0;i<w.size();++i)for(std::size_t\
    \ j=i+1;j<w.size();++j)if(dyck(std::string_view(w).substr(i,j-i)))\n         \
    \   for(std::size_t k=j+1;k<=w.size();++k)if(dyck(std::string_view(w).substr(j,k-j)))\
    \ {\n                auto t=w;std::rotate(t.begin()+i,t.begin()+j,t.begin()+k);\n\
    \                if(seen.insert(t).second)q.push_back(t);\n            }\n   \
    \ }\n    return *seen.rbegin();\n}\nstatic void nested() {\n    words(\"10\",10,[](const\
    \ S& s){if(dyck(s)){assert(maximize_sibling_dyck_blocks(s)==dyck_max(s));++checks;}});\n\
    \    words(\"ab()\",8,[](const S& s){\n        S w=s; bool possible=true;\n  \
    \      while(w.find_first_of(\"()\")!=S::npos) {\n            auto r=w.find(')'),l=r==S::npos?S::npos:w.rfind('(',r);\n\
    \            if(l==S::npos){possible=false;break;}\n            auto mid=w.substr(l+1,r-l-1);std::reverse(mid.begin(),mid.end());w.replace(l,r-l+1,mid);\n\
    \        }\n        try {auto got=nested_parenthesis_reverse(s);assert(possible&&w==got);}catch(const\
    \ std::invalid_argument&){assert(!possible);}\n        ++checks;\n    });\n}\n\
    static void palcuts() {\n    words(\"ab\",6,[](const S& s){\n        words(\"\
    ab\",static_cast<int>(s.size()),[&](const S& t){\n            if(s.size()!=t.size())return;\n\
    \            bool yes=false;\n            for(std::size_t i=0;i<=s.size();++i)\n\
    \                yes|=palindrome(s.substr(0,i)+t.substr(i))||palindrome(t.substr(0,i)+s.substr(i));\n\
    \            auto res=cross_palindrome_cut(s,t);assert(bool(res)==yes);\n    \
    \        if(res){auto [e,k]=*res;assert(palindrome((e?t:s).substr(0,k)+(e?s:t).substr(k)));}++checks;\n\
    \        });\n        if(palindrome(s)){\n            std::optional<S> best;\n\
    \            for(std::size_t i=0;i<s.size();++i)for(char c='a';c<='z';++c){\n\
    \                auto w=s;w[i]=c;if(!palindrome(w)&&(!best||w<*best))best=w;\n\
    \            }\n            assert(break_palindrome_once(s)==best);++checks;\n\
    \        }\n    });\n}\nstatic void blocks() {\n    words(\"abc\",7,[](const S&\
    \ s){\n        std::vector<I> all;\n        for(std::size_t l=0;l<s.size();++l)for(std::size_t\
    \ r=l+1;r<=s.size();++r){\n            const auto p=s.substr(l,r-l);bool valid=true;\n\
    \            for(std::size_t j=0;j<s.size();++j)if((j<l||r<=j)&&p.find(s[j])!=S::npos)valid=false;\n\
    \            if(valid)all.emplace_back(l,r);\n        }\n        std::pair<int,int>\
    \ best{0,0};\n        auto solve=[&](auto&& f,std::size_t i,int cnt,int minuslen)->void{\n\
    \            best=std::max(best,{cnt,minuslen});\n            for(auto [l,r]:all)if(i<=l)f(f,r,cnt+1,minuslen-int(r-l));\n\
    \        };\n        solve(solve,0,0,0);\n        const auto got=closed_letter_blocks(s);int\
    \ len=0;std::size_t last=0;\n        for(auto p:got){assert(last<=p.first&&std::find(all.begin(),all.end(),p)!=all.end());len+=int(p.second-p.first);last=p.second;}\n\
    \        assert((best==std::pair<int,int>(int(got.size()),-len)));++checks;\n\
    \        for(std::size_t k=0;k<=s.size()+1;++k){\n            std::map<S,std::size_t>\
    \ rep;\n            for(std::size_t i=0;i+k<=s.size();++i)rep.try_emplace(s.substr(0,i)+s.substr(i+k),i);\n\
    \            V expected;for(const auto& x:rep)expected.push_back(x.second);std::sort(expected.begin(),expected.end());\n\
    \            assert(expected==fixed_erase_representatives(s,k));++checks;\n  \
    \      }\n    });\n    std::vector<S> dict{\"\",\"aa\",\"b\",\"aba\",\"aab\",\"\
    ba\",\"bbb\"};\n    auto check=[&](auto&& f,std::vector<S> w)->void{\n       \
    \ S a;\n        for(const auto& t:w) {\n            auto k=std::min(a.size(),t.size());while(k&&a.substr(a.size()-k)!=t.substr(0,k))--k;a+=t.substr(k);\n\
    \        }\n        assert(greedy_overlap_append(w)==a);++checks;\n        if(w.size()<5)for(const\
    \ auto& x:dict){auto v=w;v.push_back(x);f(f,std::move(v));}\n    };\n    check(check,{});\n\
    }\nstatic void rotate_bits(S& s,const V& pos) {\n    if(pos.empty())return;\n\
    \    auto prev=s[pos.back()];\n    for(auto j:pos)std::swap(prev,s[j]);\n}\nstatic\
    \ void rotates() {\n    for(int n=0;n<=7;++n) {\n        std::vector<S> all;words(\"\
    01\",n,[&](const S& s){if(int(s.size())==n)all.push_back(s);});\n        for(const\
    \ auto& s:all) {\n            std::map<S,std::size_t> dist{{s,0}};std::deque<S>\
    \ q{s};\n            while(!q.empty()) {\n                auto w=q.front();q.pop_front();\n\
    \                for(int m=1;m<1<<n;++m){\n                    auto t=w; V at;for(int\
    \ i=0;i<n;++i)if(m>>i&1)at.push_back(i);\n                    rotate_bits(t,at);if(dist.emplace(t,dist.at(w)+1).second)q.push_back(t);\n\
    \                }\n            }\n            for(const auto& t:all) {\n    \
    \            auto plan=binary_subsequence_rotation_plan(s,t);assert(bool(plan)==dist.contains(t));\n\
    \                if(plan){\n                    auto w=s;assert(plan->size()==dist.at(t));for(auto\
    \ p:*plan){assert(std::is_sorted(p.begin(),p.end()));rotate_bits(w,p);}assert(w==t);\n\
    \                }++checks;\n            }\n        }\n    }\n    words(\"01\"\
    ,13,[](const S& s){\n        for(std::size_t k=1;k<=std::max<std::size_t>(1,s.size());++k)if(s.size()%k==0)\
    \ {\n            V yes;\n            for(std::size_t p=1;p<=s.size();++p) {\n\
    \                auto pref=s.substr(0,p);std::reverse(pref.begin(),pref.end());auto\
    \ t=s.substr(p)+pref;\n                bool good=true;for(std::size_t j=0;j<t.size();++j)good&=t[j]==char('0'+((t[0]-'0')^((j/k)%2)));\n\
    \                if(good)yes.push_back(p);\n            }\n            assert(reverse_append_alternating_cuts(s,k)==yes);++checks;\n\
    \        }\n    });\n}\nstatic void shuffles() {\n    words(\"ab\",8,[](const\
    \ S& s){\n        if(s.size()%2)return;\n        TwoHalfPalindromeShuffle idx(s);\
    \ const auto h=s.size()/2;\n        for(std::size_t a=0;a<=h;++a)for(std::size_t\
    \ b=a;b<=h;++b)\n        for(std::size_t c=h;c<=s.size();++c)for(std::size_t d=c;d<=s.size();++d){\n\
    \            auto x=s.substr(a,b-a),y=s.substr(c,d-c);std::sort(x.begin(),x.end());std::sort(y.begin(),y.end());\n\
    \            auto w=s;bool yes=false;\n            do {w.replace(a,b-a,x);do{w.replace(c,d-c,y);if(palindrome(w))yes=true;}while(std::next_permutation(y.begin(),y.end()));}\n\
    \            while(std::next_permutation(x.begin(),x.end()));\n            assert(idx.possible(a,b,c,d)==yes);++checks;\n\
    \        }\n    });\n}\nint main(){\n    nested();palcuts();blocks();rotates();shuffles();\n\
    \    assert(binary_subsequence_rotation_plan(\"010000\",\"000001\")->size()==1);\n\
    \    assert(binary_subsequence_rotation_plan(\"1111100000\",\"0000011111\")->size()==5);\n\
    \    assert(binary_subsequence_rotation_plan(\"10101010\",\"01010101\")->size()==1);\n\
    \    assert(!binary_subsequence_rotation_plan(\"1111100000\",\"1111100001\"));\n\
    \    assert(!TwoHalfPalindromeShuffle(\"abbcdecbba\").possible(0,3,7,10));\n \
    \   assert(TwoHalfPalindromeShuffle(\"acbcab\").possible(1,3,4,6));\n    for(auto\
    \ [s,n]:std::vector<std::pair<S,std::size_t>>{{\"aaabcc\",4},{\"aaaaaaaaaa\",1},{\"\
    abcdef\",5},{\"abacaba\",3},{\"cccfff\",3},{\"abba\",3},{\"ababa\",1}})\n    \
    \    assert(fixed_erase_representatives(s,2).size()==n);\n    auto s=S(200000,'a');assert(fixed_erase_representatives(s,99999)==V({0}));\n\
    \    std::cout<<\"Independent checks: \"<<checks<<\"\\n\";\n}\n"
  code: "#include \"../daily/string/BlockRewritesAndMirrors.hpp\"\n#include <cassert>\n\
    #include <deque>\n#include <iostream>\n#include <map>\n#include <set>\n\nusing\
    \ namespace eez::daily;\nusing S=std::string; using V=std::vector<std::size_t>;\
    \ using I=std::pair<std::size_t,std::size_t>;\nstatic std::size_t checks;\ntemplate<class\
    \ F> static void words(S a,int n,F f,S s={}){f(s);if(n)for(char c:a)words(a,n-1,f,s+c);}\n\
    static bool palindrome(const S& s){return S(s.rbegin(),s.rend())==s;}\nstatic\
    \ bool dyck(std::string_view s){int d=0;for(char c:s){d+=c=='1'?1:-1;if(d<0)return\
    \ false;}return d==0;}\nstatic S dyck_max(S s) {\n    std::set<S> seen{s}; std::deque<S>\
    \ q{s};\n    while(!q.empty()) {\n        auto w=q.front();q.pop_front();\n  \
    \      for(std::size_t i=0;i<w.size();++i)for(std::size_t j=i+1;j<w.size();++j)if(dyck(std::string_view(w).substr(i,j-i)))\n\
    \            for(std::size_t k=j+1;k<=w.size();++k)if(dyck(std::string_view(w).substr(j,k-j)))\
    \ {\n                auto t=w;std::rotate(t.begin()+i,t.begin()+j,t.begin()+k);\n\
    \                if(seen.insert(t).second)q.push_back(t);\n            }\n   \
    \ }\n    return *seen.rbegin();\n}\nstatic void nested() {\n    words(\"10\",10,[](const\
    \ S& s){if(dyck(s)){assert(maximize_sibling_dyck_blocks(s)==dyck_max(s));++checks;}});\n\
    \    words(\"ab()\",8,[](const S& s){\n        S w=s; bool possible=true;\n  \
    \      while(w.find_first_of(\"()\")!=S::npos) {\n            auto r=w.find(')'),l=r==S::npos?S::npos:w.rfind('(',r);\n\
    \            if(l==S::npos){possible=false;break;}\n            auto mid=w.substr(l+1,r-l-1);std::reverse(mid.begin(),mid.end());w.replace(l,r-l+1,mid);\n\
    \        }\n        try {auto got=nested_parenthesis_reverse(s);assert(possible&&w==got);}catch(const\
    \ std::invalid_argument&){assert(!possible);}\n        ++checks;\n    });\n}\n\
    static void palcuts() {\n    words(\"ab\",6,[](const S& s){\n        words(\"\
    ab\",static_cast<int>(s.size()),[&](const S& t){\n            if(s.size()!=t.size())return;\n\
    \            bool yes=false;\n            for(std::size_t i=0;i<=s.size();++i)\n\
    \                yes|=palindrome(s.substr(0,i)+t.substr(i))||palindrome(t.substr(0,i)+s.substr(i));\n\
    \            auto res=cross_palindrome_cut(s,t);assert(bool(res)==yes);\n    \
    \        if(res){auto [e,k]=*res;assert(palindrome((e?t:s).substr(0,k)+(e?s:t).substr(k)));}++checks;\n\
    \        });\n        if(palindrome(s)){\n            std::optional<S> best;\n\
    \            for(std::size_t i=0;i<s.size();++i)for(char c='a';c<='z';++c){\n\
    \                auto w=s;w[i]=c;if(!palindrome(w)&&(!best||w<*best))best=w;\n\
    \            }\n            assert(break_palindrome_once(s)==best);++checks;\n\
    \        }\n    });\n}\nstatic void blocks() {\n    words(\"abc\",7,[](const S&\
    \ s){\n        std::vector<I> all;\n        for(std::size_t l=0;l<s.size();++l)for(std::size_t\
    \ r=l+1;r<=s.size();++r){\n            const auto p=s.substr(l,r-l);bool valid=true;\n\
    \            for(std::size_t j=0;j<s.size();++j)if((j<l||r<=j)&&p.find(s[j])!=S::npos)valid=false;\n\
    \            if(valid)all.emplace_back(l,r);\n        }\n        std::pair<int,int>\
    \ best{0,0};\n        auto solve=[&](auto&& f,std::size_t i,int cnt,int minuslen)->void{\n\
    \            best=std::max(best,{cnt,minuslen});\n            for(auto [l,r]:all)if(i<=l)f(f,r,cnt+1,minuslen-int(r-l));\n\
    \        };\n        solve(solve,0,0,0);\n        const auto got=closed_letter_blocks(s);int\
    \ len=0;std::size_t last=0;\n        for(auto p:got){assert(last<=p.first&&std::find(all.begin(),all.end(),p)!=all.end());len+=int(p.second-p.first);last=p.second;}\n\
    \        assert((best==std::pair<int,int>(int(got.size()),-len)));++checks;\n\
    \        for(std::size_t k=0;k<=s.size()+1;++k){\n            std::map<S,std::size_t>\
    \ rep;\n            for(std::size_t i=0;i+k<=s.size();++i)rep.try_emplace(s.substr(0,i)+s.substr(i+k),i);\n\
    \            V expected;for(const auto& x:rep)expected.push_back(x.second);std::sort(expected.begin(),expected.end());\n\
    \            assert(expected==fixed_erase_representatives(s,k));++checks;\n  \
    \      }\n    });\n    std::vector<S> dict{\"\",\"aa\",\"b\",\"aba\",\"aab\",\"\
    ba\",\"bbb\"};\n    auto check=[&](auto&& f,std::vector<S> w)->void{\n       \
    \ S a;\n        for(const auto& t:w) {\n            auto k=std::min(a.size(),t.size());while(k&&a.substr(a.size()-k)!=t.substr(0,k))--k;a+=t.substr(k);\n\
    \        }\n        assert(greedy_overlap_append(w)==a);++checks;\n        if(w.size()<5)for(const\
    \ auto& x:dict){auto v=w;v.push_back(x);f(f,std::move(v));}\n    };\n    check(check,{});\n\
    }\nstatic void rotate_bits(S& s,const V& pos) {\n    if(pos.empty())return;\n\
    \    auto prev=s[pos.back()];\n    for(auto j:pos)std::swap(prev,s[j]);\n}\nstatic\
    \ void rotates() {\n    for(int n=0;n<=7;++n) {\n        std::vector<S> all;words(\"\
    01\",n,[&](const S& s){if(int(s.size())==n)all.push_back(s);});\n        for(const\
    \ auto& s:all) {\n            std::map<S,std::size_t> dist{{s,0}};std::deque<S>\
    \ q{s};\n            while(!q.empty()) {\n                auto w=q.front();q.pop_front();\n\
    \                for(int m=1;m<1<<n;++m){\n                    auto t=w; V at;for(int\
    \ i=0;i<n;++i)if(m>>i&1)at.push_back(i);\n                    rotate_bits(t,at);if(dist.emplace(t,dist.at(w)+1).second)q.push_back(t);\n\
    \                }\n            }\n            for(const auto& t:all) {\n    \
    \            auto plan=binary_subsequence_rotation_plan(s,t);assert(bool(plan)==dist.contains(t));\n\
    \                if(plan){\n                    auto w=s;assert(plan->size()==dist.at(t));for(auto\
    \ p:*plan){assert(std::is_sorted(p.begin(),p.end()));rotate_bits(w,p);}assert(w==t);\n\
    \                }++checks;\n            }\n        }\n    }\n    words(\"01\"\
    ,13,[](const S& s){\n        for(std::size_t k=1;k<=std::max<std::size_t>(1,s.size());++k)if(s.size()%k==0)\
    \ {\n            V yes;\n            for(std::size_t p=1;p<=s.size();++p) {\n\
    \                auto pref=s.substr(0,p);std::reverse(pref.begin(),pref.end());auto\
    \ t=s.substr(p)+pref;\n                bool good=true;for(std::size_t j=0;j<t.size();++j)good&=t[j]==char('0'+((t[0]-'0')^((j/k)%2)));\n\
    \                if(good)yes.push_back(p);\n            }\n            assert(reverse_append_alternating_cuts(s,k)==yes);++checks;\n\
    \        }\n    });\n}\nstatic void shuffles() {\n    words(\"ab\",8,[](const\
    \ S& s){\n        if(s.size()%2)return;\n        TwoHalfPalindromeShuffle idx(s);\
    \ const auto h=s.size()/2;\n        for(std::size_t a=0;a<=h;++a)for(std::size_t\
    \ b=a;b<=h;++b)\n        for(std::size_t c=h;c<=s.size();++c)for(std::size_t d=c;d<=s.size();++d){\n\
    \            auto x=s.substr(a,b-a),y=s.substr(c,d-c);std::sort(x.begin(),x.end());std::sort(y.begin(),y.end());\n\
    \            auto w=s;bool yes=false;\n            do {w.replace(a,b-a,x);do{w.replace(c,d-c,y);if(palindrome(w))yes=true;}while(std::next_permutation(y.begin(),y.end()));}\n\
    \            while(std::next_permutation(x.begin(),x.end()));\n            assert(idx.possible(a,b,c,d)==yes);++checks;\n\
    \        }\n    });\n}\nint main(){\n    nested();palcuts();blocks();rotates();shuffles();\n\
    \    assert(binary_subsequence_rotation_plan(\"010000\",\"000001\")->size()==1);\n\
    \    assert(binary_subsequence_rotation_plan(\"1111100000\",\"0000011111\")->size()==5);\n\
    \    assert(binary_subsequence_rotation_plan(\"10101010\",\"01010101\")->size()==1);\n\
    \    assert(!binary_subsequence_rotation_plan(\"1111100000\",\"1111100001\"));\n\
    \    assert(!TwoHalfPalindromeShuffle(\"abbcdecbba\").possible(0,3,7,10));\n \
    \   assert(TwoHalfPalindromeShuffle(\"acbcab\").possible(1,3,4,6));\n    for(auto\
    \ [s,n]:std::vector<std::pair<S,std::size_t>>{{\"aaabcc\",4},{\"aaaaaaaaaa\",1},{\"\
    abcdef\",5},{\"abacaba\",3},{\"cccfff\",3},{\"abba\",3},{\"ababa\",1}})\n    \
    \    assert(fixed_erase_representatives(s,2).size()==n);\n    auto s=S(200000,'a');assert(fixed_erase_representatives(s,99999)==V({0}));\n\
    \    std::cout<<\"Independent checks: \"<<checks<<\"\\n\";\n}\n"
  dependsOn:
  - daily/string/BlockRewritesAndMirrors.hpp
  isVerificationFile: false
  path: tests/sequence_text2_02.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_text2_02.cpp
layout: document
redirect_from:
- /library/tests/sequence_text2_02.cpp
- /library/tests/sequence_text2_02.cpp.html
title: tests/sequence_text2_02.cpp
---
