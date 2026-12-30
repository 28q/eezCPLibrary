---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_02.cpp
    title: tests/sequence_text2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/BlockRewritesAndMirrors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/BlockRewritesAndMirrors.hpp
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
    \ false;\n        }\n        return true;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BlockRewritesAndMirrors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/BlockRewritesAndMirrors.hpp.html\n\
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
    \ false;\n        }\n        return true;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/BlockRewritesAndMirrors.hpp
  requiredBy:
  - tests/sequence_text2_02.cpp
  timestamp: '2026-12-27 02:03:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/BlockRewritesAndMirrors.hpp
layout: document
title: "\u62EC\u5F27\u5217\u30FB\u5BFE\u79F0\u4F4D\u7F6E\u30FB\u533A\u9593\u53CD\u8EE2\
  \u3068\u6587\u5B57\u5217\u5909\u63DB"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-sibling-dyck-max"></a>

## 隣接する平衡二進区間の交換による辞書順最大列

1を開き、0を閉じとする正則列に対し、隣接する非空正則部分列（連続区間）を交換して得られる辞書順最大の列を求める。

- **API:** `maximize_sibling_dyck_blocks(bits)`。不正な列は invalid_argument。
- **根拠:** 原始正則ブロックを木の子とみなす。隣接する正則区間の交換では同じ親の連続する子だけが入れ替わり、兄弟は任意順にできる。子を内部から正規化して降順に置けば最大。原始ブロック同士に真の接頭辞関係はない。
- **計算量:** $O(N^2\log(N+2))$ 時間、$O(N)$ 空間。

<a id="text-nested-parenthesis-reverse"></a>

## 括弧の内側を内から順に反転

整合した丸括弧を含むバイト列に対し、各括弧の中身を内側から反転して括弧を除いた列を求める。

- **API:** `nested_parenthesis_reverse(s)`。不整合な括弧は invalid_argument。
- **根拠:** 対応する括弧に飛ぶたびに走査方向を反転すれば、各深さで必要な向きの本文を1回だけ書き出せる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-cross-palindrome-cut"></a>

## 一方の接頭辞と他方の接尾辞を同位置で連結する回文判定

等長の二語に対し、一方の接頭辞ともう一方の同じ位置からの接尾辞を連結して回文となる向きと切断点を求める。

- **API:** `cross_palindrome_cut(a,b)`。結果の exchange_sources が真なら b の接頭辞を使用。長さ不一致は invalid_argument。
- **根拠:** 両端から別々の語を比較して一致する外枠を外す。最初の不一致より内側はどちらか一方の語だけで回文にならなければならず、その区間を丸ごと残す切れ目で十分。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-closed-letter-blocks"></a>

## 内部の文字の全出現を含む非交差区間の最大選択数

全ての中身の文字について同じ文字の全出現を含む非空区間を、互いに交わらず最多個選び、同数なら総長を最小化する。

- **API:** `closed_letter_blocks(s)`。入力は任意バイト。全文を覆う必要はなく、選ばなかった隙間を残せる。
- **根拠:** 候補左端はある文字の初出。内部にある文字の最終出現まで右へ伸ばし、左外に漏れる候補を捨てる。残った最小閉包同士は入れ子か素で、包含極小のものを選ぶと個数最大かつ最短。終了位置順、同じなら短い順で貪欲に取ればよい。
- **計算量:** アルファベットの大きさを $A$ として $O(AN+A\log(A+1))$ 時間、$O(A)$ 補助空間（バイトでは $A=256$）。

<a id="text-fixed-gap-distinct-deletions"></a>

## 固定長の区間を1回削除した相異なる列

バイト列と削除長に対し、連続した指定長をちょうど1回消して得られる各結果の代表開始位置を求める。

- **API:** `fixed_erase_representatives(s,k)`。k が長さを超えると空。k=0 では位置0が唯一の代表。
- **根拠:** 開始位置 $i<j$ の削除結果は、$i\le t<j$ の全てで $s_t=s_{t+k}$ のとき、かつそのときだけ等しい。よって不一致を跨ぐごとに新しい同値類が始まる。
- **計算量:** $O(N)$ 時間、出力以外は $O(1)$ 空間。

<a id="text-break-palindrome-lex"></a>

## 回文を一文字だけ置換して最小の非回文にする

英小文字の回文に対し、ちょうど1文字を変えた非回文のうち辞書順最小のものを求める。

- **API:** `break_palindrome_once(s)`。入力が回文でないか英小文字以外なら invalid_argument。長さ0・1は不可能。
- **根拠:** 前半で最初の a 以外を a に下げるのが最良。下げられないなら中央を変えても回文のままで、末尾を b に上げるのが最小。
- **計算量:** $O(N)$ 時間、出力以外は $O(1)$ 空間。

<a id="text-ordered-overlap-append"></a>

## 語を入力順に最大重なりで追記する

語列に対し、各語の接頭辞と現本文の接尾辞の最長一致部分を共有して追記した最終文字列を求める。

- **API:** `greedy_overlap_append(words)`。並べ替えない。重なりが0なら全文を追記、全語長が一致すれば追記しない。
- **根拠:** 各語をKMPパターンとし、現在の本文末尾だけを語長まで走査する。最後の状態が共有できる最長接頭辞。
- **計算量:** 総入力長 $L$、語数 $K$、最大語長 $W$ として $O(L+K)$ 時間、出力以外 $O(W)$ 空間。

<a id="text-binary-subsequence-clockwise-rotations"></a>

## 二進部分列を右回転して目標列にする

二つの二進列に対し、選んだ任意の部分列を右へ1つ巡回させる操作の最少回数と操作列を求める。

- **API:** `binary_subsequence_rotation_plan(s,t)`。操作どうしの添字は素で任意順に再生できる。長さ・1の個数が異なれば不可能。非二進は invalid_argument。
- **根拠:** 接頭辞の1の個数差を高さとする。1回の回転は各接頭辞を0または同符号の1だけ変えるので、高さの最大値と最小値の差が下界。単位高さの境を横切る位置をまとめると0と1が交互で、開始・終了高さが0なら各組は偶数長。各組1回でその差分を直す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-cut-reversed-prefix-to-binary-runs"></a>

## 接頭辞反転・末尾移動で固定長の交互同値区間にする全切断位置

二進列と長さを割り切る正整数に対し、空でない接頭辞を反転して末尾へ移した結果が指定長の交互な同色ブロックになる全ての切れ目を求める。

- **API:** `reverse_append_alternating_cuts(s,k)`。接頭辞に全文を選んでもよい。k が0または長さを割り切らなければ invalid_argument。
- **根拠:** 目標は先頭ビットごとに一意。反転した接頭辞と目標末尾の一致は1文字ずつ伸ばす。未反転接尾辞は、先頭k文字以内が同色、以降のk離れた各対が異なることと同値。右から両連続長を更新する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-disjoint-half-palindrome-shuffles"></a>

## 左右各半分の1区間を独立に並べ替える回文判定

偶数長の英小文字列と、左半分・右半分に1つずつある区間に対し、両区間を別々に並べ替えて全文を回文にできるか答える。

- **API:** `TwoHalfPalindromeShuffle(s).possible(a,b,c,d)`。全区間は元列座標で [a,b), [c,d)。空区間可。奇数長・非英小文字は invalid_argument、範囲外は out_of_range。
- **根拠:** 右半分を反転し同じ座標で比較。区間和集合の外の不一致は直せない。片側だけ動ける位置は相手側の固定文字を消費する。両側の残数が非負で一致すれば重なり部分は任意順に同一配置できる。累積不一致数と文字別累積度数で調べる。
- **計算量:** $A=26$ として構築 $O(AN)$ 時間・空間、各クエリ $O(A)$ 時間・$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/string/BlockRewritesAndMirrors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(maximize_sibling_dyck_blocks("11011000")=="11100100");
    assert(nested_parenthesis_reverse("a(b(cd)e)f")=="aecdbf");
    assert(cross_palindrome_cut("ulacfd","jizalu"));
    assert(closed_letter_blocks("adefaddaccc").size()==3);
    assert(fixed_erase_representatives("aaabcc",2).size()==4);
    assert(break_palindrome_once("abccba")=="aaccba");
    std::vector<std::string> words{"aba","bab","abx"};
    assert(greedy_overlap_append(words)=="ababx");
    assert(binary_subsequence_rotation_plan("1100","0011")->size()==2);
    assert(!reverse_append_alternating_cuts("11001100",2).empty());
    assert(TwoHalfPalindromeShuffle("abcabc").possible(1,2,3,6));
}
~~~
