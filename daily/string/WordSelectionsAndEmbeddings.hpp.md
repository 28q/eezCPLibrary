---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_text2_14.cpp
    title: tests/sequence_text2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/WordSelectionsAndEmbeddings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSelectionsAndEmbeddings.hpp
  bundledCode: "#line 2 \"daily/string/WordSelectionsAndEmbeddings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/WordSelectionsAndEmbeddings.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    namespace eez::daily {\nstruct MajorityWordSubset {std::optional<unsigned char>\
    \ majority;std::vector<std::size_t> indices;};\ninline MajorityWordSubset largest_strict_majority_word_subset(const\
    \ std::vector<std::string>& a){\n    using I=std::int64_t;\n    std::array<bool,256>\
    \ used{};std::size_t total=0;\n    for(auto& s:a){if(s.size()>std::uint64_t(std::numeric_limits<I>::max())-total)throw\
    \ std::length_error(\"input too long\");total+=s.size();for(unsigned char c:s)used[c]=true;}\n\
    \    MajorityWordSubset best;\n    for(std::size_t c=0;c<256;++c)if(used[c]){\n\
    \        std::vector<std::pair<I,std::size_t>> b;for(std::size_t i=0;i<a.size();++i){\n\
    \            I good=std::count(a[i].begin(),a[i].end(),static_cast<char>(static_cast<unsigned\
    \ char>(c)));\n            b.emplace_back(good-(I(a[i].size())-good),i);}\n  \
    \      std::sort(b.begin(),b.end(),[](const auto& l,const auto& r){return l.first!=r.first?l.first>r.first:l.second<r.second;});\n\
    \        I sum=0;std::size_t i=0;for(;i<b.size();++i){sum+=b[i].first;if(sum<=0)break;}\n\
    \        if(i>best.indices.size()){best.majority=static_cast<unsigned char>(c);best.indices.clear();for(std::size_t\
    \ j=0;j<i;++j)best.indices.push_back(b[j].second);}\n    }\n    return best;\n\
    }\ninline std::uint64_t alternating_completable_substring_count(std::string_view\
    \ s){\n    using U=std::uint64_t;std::array<std::size_t,2> last{};U ans=0;\n \
    \   for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c!='?'&&c!='0'&&c!='1')throw\
    \ std::invalid_argument(\"binary wildcard word required\");\n        if(c!='?')last[(c-'0')^(i%2)]=i+1;\n\
    \        U add=i+1-std::min(last[0],last[1]);\n        if(ans>std::numeric_limits<U>::max()-add)throw\
    \ std::overflow_error(\"substring count\");\n        ans+=add;\n    }return ans;\n\
    }\ninline std::uint32_t sum_embeddings_over_wildcard_fillings(std::string_view\
    \ s,std::string_view target,std::string_view alphabet,\n                     \
    \                                       char hole='?',std::uint32_t mod=1'000'000'007){\n\
    \    if(!mod||alphabet.empty())throw std::invalid_argument(\"positive modulus\
    \ and nonempty alphabet required\");\n    std::array<bool,256> used{};for(unsigned\
    \ char c:alphabet){if(used[c]||c==static_cast<unsigned char>(hole))throw std::invalid_argument(\"\
    ambiguous alphabet\");used[c]=true;}\n    std::vector<std::uint32_t> dp(target.size()+1);dp[0]=1%mod;\n\
    \    for(char c:s){if(c!=hole&&!used[static_cast<unsigned char>(c)])throw std::invalid_argument(\"\
    literal outside alphabet\");\n        std::uint64_t copies=c==hole?alphabet.size():1;\n\
    \        for(std::size_t j=target.size();j>0;--j){\n            bool match=c==hole?used[static_cast<unsigned\
    \ char>(target[j-1])]:c==target[j-1];\n            dp[j]=static_cast<std::uint32_t>((copies*dp[j]+(match?dp[j-1]:0))%mod);\n\
    \        }\n        dp[0]=static_cast<std::uint32_t>(copies*dp[0]%mod);\n    }return\
    \ dp.back();\n}\ninline std::uint64_t most_pair_embeddings_after_changes(std::string_view\
    \ s,char a,char b,std::size_t k,\n                                           \
    \              std::size_t cell_cap=2'000'000){\n    using I=std::int64_t;\n \
    \   auto n=s.size();k=std::min(k,n);\n    if(n>std::size_t(std::numeric_limits<std::int32_t>::max()))throw\
    \ std::length_error(\"word length\");\n    if(a==b){auto z=std::min(n,std::size_t(std::count(s.begin(),s.end(),a))+k);return\
    \ z?std::uint64_t(z)*(z-1)/2:0;}\n    if((n+1)>cell_cap/(k+1))throw std::length_error(\"\
    pair DP budget\");\n    std::vector<I> dp((n+1)*(k+1),-1),next(dp);auto idx=[&](std::size_t\
    \ i,std::size_t j){return i*(n+1)+j;};dp[0]=0;\n    for(std::size_t i=0;i<n;++i){std::fill(next.begin(),next.end(),-1);\n\
    \        for(std::size_t cost=0;cost<=k;++cost)for(std::size_t cnt=0;cnt<=i;++cnt)if(auto\
    \ value=dp[idx(cost,cnt)];value>=0){\n            for(char c:{s[i],a,b})if(cost+std::size_t(c!=s[i])<=k){\n\
    \                I& v=next[idx(cost+(c!=s[i]),cnt+(c==a))];v=std::max(v,value+(c==b?I(cnt):0));}}\n\
    \        dp.swap(next);\n    }return static_cast<std::uint64_t>(*std::max_element(dp.begin(),dp.end()));\n\
    }\nstruct WindowReversalSweep {std::size_t width;std::string result;};\ninline\
    \ WindowReversalSweep least_word_after_window_reversal_sweep(std::string_view\
    \ s){\n    if(s.empty())return {0,{}};\n    std::size_t n=s.size(),best=1;auto\
    \ at=[&](std::size_t k,std::size_t i){auto shift=k-1,front=n-shift;\n        if(i<front)return\
    \ static_cast<unsigned char>(s[i+shift]);\n        return static_cast<unsigned\
    \ char>(s[front%2?k-2-(i-front):i-front]);};\n    for(std::size_t k=2;k<=n;++k)for(std::size_t\
    \ i=0;i<n;++i){auto x=at(k,i),y=at(best,i);if(x!=y){if(x<y)best=k;break;}}\n \
    \   std::string w(n,' ');for(std::size_t i=0;i<n;++i)w[i]=static_cast<char>(at(best,i));return\
    \ {best,std::move(w)};\n}\nstruct InventoryInsertion {std::vector<std::size_t>\
    \ original_at;std::vector<std::size_t> supplied_at;};\ninline std::optional<InventoryInsertion>\
    \ expand_with_letter_inventory(std::string_view s,std::string_view goal,std::string_view\
    \ supply){\n    std::array<std::size_t,256> bag{};for(unsigned char c:supply)++bag[c];\n\
    \    std::size_t p=0;InventoryInsertion plan;for(std::size_t j=0;j<goal.size();++j){\n\
    \        auto c=static_cast<unsigned char>(goal[j]);if(p<s.size()&&s[p]==goal[j]){plan.original_at.push_back(j);++p;}\n\
    \        else if(bag[c]){--bag[c];plan.supplied_at.push_back(j);}else return {};\n\
    \    }\n    if(p==s.size())return plan;\n    return {};\n}\nstruct VowelStanza\
    \ {std::size_t left1,right1,left2,right2;};\ninline std::vector<VowelStanza> maximum_vowel_pair_quartets(const\
    \ std::vector<std::string>& words,std::string_view vowels=\"aeiou\"){\n    std::array<bool,256>\
    \ v{};for(unsigned char c:vowels)v[c]=true;\n    using Id=std::size_t;using P=std::pair<Id,Id>;\n\
    \    std::map<std::pair<Id,int>,std::vector<Id>> groups;\n    for(Id i=0;i<words.size();++i){Id\
    \ count=0;int last=-1;for(unsigned char c:words[i])if(v[c]){++count;last=c;}\n\
    \        if(!count)throw std::invalid_argument(\"each word must contain a vowel\"\
    );\n        groups[{count,last}].push_back(i);}\n    std::vector<P> strong,weak;std::map<Id,Id>\
    \ unmatched;\n    for(auto& [key,ids]:groups){while(ids.size()>=2){auto b=ids.back();ids.pop_back();auto\
    \ a=ids.back();ids.pop_back();strong.emplace_back(a,b);}\n        if(!ids.empty()){auto\
    \ [it,added]=unmatched.emplace(key.first,ids.back());if(!added){weak.emplace_back(it->second,ids.back());unmatched.erase(it);}}}\n\
    \    std::vector<VowelStanza> out;while(!strong.empty()){\n        auto [r1,r2]=strong.back();strong.pop_back();P\
    \ l;\n        if(!weak.empty()){l=weak.back();weak.pop_back();}else if(!strong.empty()){l=strong.back();strong.pop_back();}else\
    \ break;\n        out.push_back({l.first,r1,l.second,r2});\n    }\n    return\
    \ out;\n}\ninline std::uint64_t count_adjacent_pair_separator_pair(std::string_view\
    \ s,char doubled='v',char separator='o'){\n    if(doubled==separator)throw std::invalid_argument(\"\
    distinct symbols required\");\n    using U=std::uint64_t;constexpr U max=std::numeric_limits<U>::max();\n\
    \    U pairs=0;for(std::size_t i=1;i<s.size();++i)pairs+=s[i-1]==doubled&&s[i]==doubled;\n\
    \    U left=0,ans=0;for(std::size_t i=0;i<s.size();++i){if(i&&s[i-1]==doubled&&s[i]==doubled)++left;\n\
    \        if(s[i]==separator){if(left&&pairs-left>(max-ans)/left)throw std::overflow_error(\"\
    pattern count\");ans+=left*(pairs-left);}}\n    return ans;\n}\ninline std::optional<std::string>\
    \ rearrange_without_consecutive_letters(std::string_view s){\n    std::array<std::string,2>\
    \ b;for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase only\"\
    );b[(c-'a')%2]+=c;}\n    if(b[0].empty()||b[1].empty())return std::string(s);\n\
    \    std::array<std::array<std::size_t,26>,2> at;for(auto& t:at)t.fill(s.npos);\n\
    \    for(std::size_t i=0;i<2;++i)for(std::size_t j=0;j<b[i].size();++j)at[i][b[i][j]-'a']=j;\n\
    \    for(int x=0;x<26;x+=2)for(int y=1;y<26;y+=2)if(x+1!=y&&y+1!=x&&at[0][x]!=s.npos&&at[1][y]!=s.npos){\n\
    \        std::swap(b[0][at[0][x]],b[0].back());std::swap(b[1][at[1][y]],b[1].front());return\
    \ b[0]+b[1];}\n    return {};\n}\ninline std::string midpoint_alphabet_words(std::string_view\
    \ x,std::string_view y){\n    if(x.size()!=y.size())throw std::invalid_argument(\"\
    length mismatch\");\n    std::string out(x.size(),'a');int carry=0;for(std::size_t\
    \ i=x.size();i-- >0;){\n        if(x[i]<'a'||x[i]>'z'||y[i]<'a'||y[i]>'z')throw\
    \ std::invalid_argument(\"lowercase only\");\n        int z=(x[i]-'a')+(y[i]-'a')+carry;out[i]=char('a'+z%26);carry=z/26;}\n\
    \    for(char& c:out){int v=carry*26+(c-'a');c=char('a'+v/2);carry=v%2;}\n   \
    \ return out;\n}\n}\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/WordSelectionsAndEmbeddings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/WordSelectionsAndEmbeddings.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <optional>\n#include <stdexcept>\n\
    #include <string>\n#include <string_view>\n#include <utility>\n#include <vector>\n\
    namespace eez::daily {\nstruct MajorityWordSubset {std::optional<unsigned char>\
    \ majority;std::vector<std::size_t> indices;};\ninline MajorityWordSubset largest_strict_majority_word_subset(const\
    \ std::vector<std::string>& a){\n    using I=std::int64_t;\n    std::array<bool,256>\
    \ used{};std::size_t total=0;\n    for(auto& s:a){if(s.size()>std::uint64_t(std::numeric_limits<I>::max())-total)throw\
    \ std::length_error(\"input too long\");total+=s.size();for(unsigned char c:s)used[c]=true;}\n\
    \    MajorityWordSubset best;\n    for(std::size_t c=0;c<256;++c)if(used[c]){\n\
    \        std::vector<std::pair<I,std::size_t>> b;for(std::size_t i=0;i<a.size();++i){\n\
    \            I good=std::count(a[i].begin(),a[i].end(),static_cast<char>(static_cast<unsigned\
    \ char>(c)));\n            b.emplace_back(good-(I(a[i].size())-good),i);}\n  \
    \      std::sort(b.begin(),b.end(),[](const auto& l,const auto& r){return l.first!=r.first?l.first>r.first:l.second<r.second;});\n\
    \        I sum=0;std::size_t i=0;for(;i<b.size();++i){sum+=b[i].first;if(sum<=0)break;}\n\
    \        if(i>best.indices.size()){best.majority=static_cast<unsigned char>(c);best.indices.clear();for(std::size_t\
    \ j=0;j<i;++j)best.indices.push_back(b[j].second);}\n    }\n    return best;\n\
    }\ninline std::uint64_t alternating_completable_substring_count(std::string_view\
    \ s){\n    using U=std::uint64_t;std::array<std::size_t,2> last{};U ans=0;\n \
    \   for(std::size_t i=0;i<s.size();++i){char c=s[i];if(c!='?'&&c!='0'&&c!='1')throw\
    \ std::invalid_argument(\"binary wildcard word required\");\n        if(c!='?')last[(c-'0')^(i%2)]=i+1;\n\
    \        U add=i+1-std::min(last[0],last[1]);\n        if(ans>std::numeric_limits<U>::max()-add)throw\
    \ std::overflow_error(\"substring count\");\n        ans+=add;\n    }return ans;\n\
    }\ninline std::uint32_t sum_embeddings_over_wildcard_fillings(std::string_view\
    \ s,std::string_view target,std::string_view alphabet,\n                     \
    \                                       char hole='?',std::uint32_t mod=1'000'000'007){\n\
    \    if(!mod||alphabet.empty())throw std::invalid_argument(\"positive modulus\
    \ and nonempty alphabet required\");\n    std::array<bool,256> used{};for(unsigned\
    \ char c:alphabet){if(used[c]||c==static_cast<unsigned char>(hole))throw std::invalid_argument(\"\
    ambiguous alphabet\");used[c]=true;}\n    std::vector<std::uint32_t> dp(target.size()+1);dp[0]=1%mod;\n\
    \    for(char c:s){if(c!=hole&&!used[static_cast<unsigned char>(c)])throw std::invalid_argument(\"\
    literal outside alphabet\");\n        std::uint64_t copies=c==hole?alphabet.size():1;\n\
    \        for(std::size_t j=target.size();j>0;--j){\n            bool match=c==hole?used[static_cast<unsigned\
    \ char>(target[j-1])]:c==target[j-1];\n            dp[j]=static_cast<std::uint32_t>((copies*dp[j]+(match?dp[j-1]:0))%mod);\n\
    \        }\n        dp[0]=static_cast<std::uint32_t>(copies*dp[0]%mod);\n    }return\
    \ dp.back();\n}\ninline std::uint64_t most_pair_embeddings_after_changes(std::string_view\
    \ s,char a,char b,std::size_t k,\n                                           \
    \              std::size_t cell_cap=2'000'000){\n    using I=std::int64_t;\n \
    \   auto n=s.size();k=std::min(k,n);\n    if(n>std::size_t(std::numeric_limits<std::int32_t>::max()))throw\
    \ std::length_error(\"word length\");\n    if(a==b){auto z=std::min(n,std::size_t(std::count(s.begin(),s.end(),a))+k);return\
    \ z?std::uint64_t(z)*(z-1)/2:0;}\n    if((n+1)>cell_cap/(k+1))throw std::length_error(\"\
    pair DP budget\");\n    std::vector<I> dp((n+1)*(k+1),-1),next(dp);auto idx=[&](std::size_t\
    \ i,std::size_t j){return i*(n+1)+j;};dp[0]=0;\n    for(std::size_t i=0;i<n;++i){std::fill(next.begin(),next.end(),-1);\n\
    \        for(std::size_t cost=0;cost<=k;++cost)for(std::size_t cnt=0;cnt<=i;++cnt)if(auto\
    \ value=dp[idx(cost,cnt)];value>=0){\n            for(char c:{s[i],a,b})if(cost+std::size_t(c!=s[i])<=k){\n\
    \                I& v=next[idx(cost+(c!=s[i]),cnt+(c==a))];v=std::max(v,value+(c==b?I(cnt):0));}}\n\
    \        dp.swap(next);\n    }return static_cast<std::uint64_t>(*std::max_element(dp.begin(),dp.end()));\n\
    }\nstruct WindowReversalSweep {std::size_t width;std::string result;};\ninline\
    \ WindowReversalSweep least_word_after_window_reversal_sweep(std::string_view\
    \ s){\n    if(s.empty())return {0,{}};\n    std::size_t n=s.size(),best=1;auto\
    \ at=[&](std::size_t k,std::size_t i){auto shift=k-1,front=n-shift;\n        if(i<front)return\
    \ static_cast<unsigned char>(s[i+shift]);\n        return static_cast<unsigned\
    \ char>(s[front%2?k-2-(i-front):i-front]);};\n    for(std::size_t k=2;k<=n;++k)for(std::size_t\
    \ i=0;i<n;++i){auto x=at(k,i),y=at(best,i);if(x!=y){if(x<y)best=k;break;}}\n \
    \   std::string w(n,' ');for(std::size_t i=0;i<n;++i)w[i]=static_cast<char>(at(best,i));return\
    \ {best,std::move(w)};\n}\nstruct InventoryInsertion {std::vector<std::size_t>\
    \ original_at;std::vector<std::size_t> supplied_at;};\ninline std::optional<InventoryInsertion>\
    \ expand_with_letter_inventory(std::string_view s,std::string_view goal,std::string_view\
    \ supply){\n    std::array<std::size_t,256> bag{};for(unsigned char c:supply)++bag[c];\n\
    \    std::size_t p=0;InventoryInsertion plan;for(std::size_t j=0;j<goal.size();++j){\n\
    \        auto c=static_cast<unsigned char>(goal[j]);if(p<s.size()&&s[p]==goal[j]){plan.original_at.push_back(j);++p;}\n\
    \        else if(bag[c]){--bag[c];plan.supplied_at.push_back(j);}else return {};\n\
    \    }\n    if(p==s.size())return plan;\n    return {};\n}\nstruct VowelStanza\
    \ {std::size_t left1,right1,left2,right2;};\ninline std::vector<VowelStanza> maximum_vowel_pair_quartets(const\
    \ std::vector<std::string>& words,std::string_view vowels=\"aeiou\"){\n    std::array<bool,256>\
    \ v{};for(unsigned char c:vowels)v[c]=true;\n    using Id=std::size_t;using P=std::pair<Id,Id>;\n\
    \    std::map<std::pair<Id,int>,std::vector<Id>> groups;\n    for(Id i=0;i<words.size();++i){Id\
    \ count=0;int last=-1;for(unsigned char c:words[i])if(v[c]){++count;last=c;}\n\
    \        if(!count)throw std::invalid_argument(\"each word must contain a vowel\"\
    );\n        groups[{count,last}].push_back(i);}\n    std::vector<P> strong,weak;std::map<Id,Id>\
    \ unmatched;\n    for(auto& [key,ids]:groups){while(ids.size()>=2){auto b=ids.back();ids.pop_back();auto\
    \ a=ids.back();ids.pop_back();strong.emplace_back(a,b);}\n        if(!ids.empty()){auto\
    \ [it,added]=unmatched.emplace(key.first,ids.back());if(!added){weak.emplace_back(it->second,ids.back());unmatched.erase(it);}}}\n\
    \    std::vector<VowelStanza> out;while(!strong.empty()){\n        auto [r1,r2]=strong.back();strong.pop_back();P\
    \ l;\n        if(!weak.empty()){l=weak.back();weak.pop_back();}else if(!strong.empty()){l=strong.back();strong.pop_back();}else\
    \ break;\n        out.push_back({l.first,r1,l.second,r2});\n    }\n    return\
    \ out;\n}\ninline std::uint64_t count_adjacent_pair_separator_pair(std::string_view\
    \ s,char doubled='v',char separator='o'){\n    if(doubled==separator)throw std::invalid_argument(\"\
    distinct symbols required\");\n    using U=std::uint64_t;constexpr U max=std::numeric_limits<U>::max();\n\
    \    U pairs=0;for(std::size_t i=1;i<s.size();++i)pairs+=s[i-1]==doubled&&s[i]==doubled;\n\
    \    U left=0,ans=0;for(std::size_t i=0;i<s.size();++i){if(i&&s[i-1]==doubled&&s[i]==doubled)++left;\n\
    \        if(s[i]==separator){if(left&&pairs-left>(max-ans)/left)throw std::overflow_error(\"\
    pattern count\");ans+=left*(pairs-left);}}\n    return ans;\n}\ninline std::optional<std::string>\
    \ rearrange_without_consecutive_letters(std::string_view s){\n    std::array<std::string,2>\
    \ b;for(char c:s){if(c<'a'||c>'z')throw std::invalid_argument(\"lowercase only\"\
    );b[(c-'a')%2]+=c;}\n    if(b[0].empty()||b[1].empty())return std::string(s);\n\
    \    std::array<std::array<std::size_t,26>,2> at;for(auto& t:at)t.fill(s.npos);\n\
    \    for(std::size_t i=0;i<2;++i)for(std::size_t j=0;j<b[i].size();++j)at[i][b[i][j]-'a']=j;\n\
    \    for(int x=0;x<26;x+=2)for(int y=1;y<26;y+=2)if(x+1!=y&&y+1!=x&&at[0][x]!=s.npos&&at[1][y]!=s.npos){\n\
    \        std::swap(b[0][at[0][x]],b[0].back());std::swap(b[1][at[1][y]],b[1].front());return\
    \ b[0]+b[1];}\n    return {};\n}\ninline std::string midpoint_alphabet_words(std::string_view\
    \ x,std::string_view y){\n    if(x.size()!=y.size())throw std::invalid_argument(\"\
    length mismatch\");\n    std::string out(x.size(),'a');int carry=0;for(std::size_t\
    \ i=x.size();i-- >0;){\n        if(x[i]<'a'||x[i]>'z'||y[i]<'a'||y[i]>'z')throw\
    \ std::invalid_argument(\"lowercase only\");\n        int z=(x[i]-'a')+(y[i]-'a')+carry;out[i]=char('a'+z%26);carry=z/26;}\n\
    \    for(char& c:out){int v=carry*26+(c-'a');c=char('a'+v/2);carry=v%2;}\n   \
    \ return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/WordSelectionsAndEmbeddings.hpp
  requiredBy:
  - tests/sequence_text2_14.cpp
  timestamp: '2026-12-27 02:50:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/WordSelectionsAndEmbeddings.hpp
layout: document
title: "\u6587\u5B57\u5217\u306E\u9078\u629E\u30FB\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\
  \u30C9\u88DC\u5B8C\u30FB\u90E8\u5206\u5217\u51FA\u73FE\u6570"
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-subset-with-majority-letter"></a>

## 連結後に厳密過半数を占める文字が存在する最大文字列部分集合

語の列に対し、選んだ語の総文字数の半分を超えて現れる文字が存在するように、選ぶ語数を最大化する。

- **API:** `largest_strict_majority_word_subset(words)`。バイト列。どれも選べない場合は majority が空。
- **根拠:** 候補文字の個数を $a$、その他を $b$ とし、各語の利得 $a-b$ を降順に並べる。上位 $k$ 個の和は同数の任意の選択以上なので、和が正の最長接頭辞が最適。文字ごとに比較する。
- **計算量:** 出現文字数 $A$、総長 $T$、語数 $M$ に対し $O(A(T+M\log M))$ 時間、$O(M+256)$ 空間。

<a id="text-count-alternating-fillable-factors"></a>

## 交互列に補完できる部分文字列を数える

0・1・疑問符からなる語に対し、疑問符を埋めて隣り合う文字が異なるようにできる部分文字列の添字区間数を求める。

- **API:** `alternating_completable_substring_count(s)`。補完方法が複数でも区間は1回だけ数える。64ビットを超える結果は overflow_error。
- **根拠:** 位置の偶奇と文字の XOR を位相とする。固定文字で両位相が現れる区間だけ不可能。各終点について、両位相の最終出現の早い方を越えた始点を全て足す。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-sum-embeddings-all-wildcard-assignments"></a>

## 全ての穴埋めについて指定部分列の出現数を合計する

有限アルファベット、穴のある語、目標語に対し、全完成語に含まれる目標部分列の添字の選び方の総和を指定法で求める。

- **API:** `sum_embeddings_over_wildcard_fillings(s,target,alphabet,hole,mod)`。穴と文字集合は互いに素、法は正の32ビット。空の目標なら補完数。
- **根拠:** 目標の先頭 $j$ 字を作った数を状態とする。穴を使わない遷移は全字の選択肢数倍し、使う遷移は必要な1字だけに限られる。
- **計算量:** 目標長 $M$ に対し $O(NM+N+M)$ 時間、$O(M)$ 空間。

<a id="text-maximize-pair-subsequence-under-replacements"></a>

## 置換予算内で指定2文字部分列の出現数を最大化する

語、2文字からなる目標、置換予算に対し、目標を部分列として選ぶ添字対の個数を最大化する。

- **API:** `most_pair_embeddings_after_changes(s,a,b,k,cell_cap)`。同じ文字2個の目標も可。DP表が上限を超えれば length_error。
- **根拠:** 異字なら処理済み部分の使用予算と第1字の数で最大対数を持つ。次の文字が第2字なら先行する第1字の数を加える。元の字と両目標字以外へ置換する利点はない。同字なら出現数を最大にして二項係数を取る。
- **計算量:** $K=\min(k,N)$ として異字 $O(N^2(K+1))$ 時間、$O(N(K+1))$ 空間。同字は $O(N)$ 時間、$O(1)$ 空間。

<a id="text-sweep-reverse-all-windows"></a>

## 全固定長区間の順次反転による辞書順最小結果と区間長

語に対し、幅を一つ決め全てのその幅の窓を左から順に反転するとき、結果が辞書順最小になる幅を求める。

- **API:** `least_word_after_window_reversal_sweep(s)`。同点は最小幅、空語には幅0。符号なしバイト順。
- **根拠:** 幅 $k$ では元の $k$ 文字目以降が順番に窓の左端として確定し、先頭 $k-1$ 字だけが移動部分に残る。その向きは反転回数 $N-k+1$ の偶奇で決まる。各候補の文字を直接参照して比較する。
- **計算量:** $O(N^2)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-expand-from-finite-letter-reserve"></a>

## 文字別挿入個数上限付きの目標文字列への到達判定

元文字列、目標文字列、各文字の挿入可能個数が与えられる。元文字列の文字順を保ったまま上限内の文字を挿入し、目標文字列にできるか判定する。

- **API:** `expand_with_letter_inventory(s,goal,supply)`。各在庫は1回まで。重複する文字は同種として扱う。
- **根拠:** 元語を部分列として左詰めに配置する。完全に配置できたなら、残りに必要な各字数はどの配置でも目標頻数と元頻数の差で一定。在庫との照合が必要十分。
- **計算量:** 全入力長 $T$ に対し $O(T)$ 時間、出力を除き $O(256)$ 空間。

<a id="text-pair-words-by-vowel-count-and-tail"></a>

## 母音数と末尾母音に制約のある四語組を最大個数作る

語の列に対し、第1・第3語の母音数が等しく第2・第4語は母音数と末尾母音が等しくなる、互いに素な四語組を最大限作る。

- **API:** `maximum_vowel_pair_quartets(words,vowels)`。どの語も指定母音を1個以上含む。返す順は左上・右上・左下・右下。
- **根拠:** 母音数と末尾母音で揃う強い対を最大限先に作る。各母音数グループの残りを弱い対にすれば、そのグループの総対数も最大。強い対数と全対数の半分の小さい方を、強弱または強強の組合せで実現する。
- **計算量:** 総長 $T$、語数 $M$ に対し $O(T+M\log M)$ 時間、$O(M)$ 空間。

<a id="text-doubled-symbol-around-separator"></a>

## 同じ文字の隣接対で区切り字を挟む方法を数える

語と異なる二つの文字に対し、指定の区切り字より前と後で、もう一方の文字の隣接対を一つずつ選ぶ方法の個数を求める。

- **API:** `count_adjacent_pair_separator_pair(s,doubled,separator)`。隣接対の候補同士は重なっていてもよい。64ビットを超える答えは overflow_error。
- **根拠:** 各区切り位置の左にある対と右にある対は独立。その個数の積を全区切り位置で合計する。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-reorder-avoid-alphabet-neighbors"></a>

## 隣接2字がアルファベットで隣同士にならないように並べ替える

英小文字列に対し、文字を並べ替えてどの隣接2字の順位差も1でなくできるかを判定し、可能ならその語を求める。

- **API:** `rearrange_without_consecutive_letters(s)`。等しい文字の隣接は可。
- **根拠:** 順位の偶奇ごとに分ける。同一組内は順位差1にならない。両組が非空なら有効な語には必ず安全な異偶奇の境界がある。そのような1対を探し両組の端に置いて連結すればよい。
- **計算量:** $O(N+26^2)$ 時間、$O(N)$ 空間。

<a id="text-midpoint-of-fixed-width-letter-ranks"></a>

## 等長文字列の辞書順位の算術平均に対応する文字列

同じ長さの英小文字列二つに対し、全等長語を辞書順で0から付番したとき、二つの順位の平均を切り捨てた位置の語を求める。

- **API:** `midpoint_alphabet_words(x,y)`。語順は任意。空語二つにも対応する。
- **根拠:** aを0とした26進数として右から加算し、先頭に生じた繰上がりも保持する。左から筆算で2で割れば、桁数が機械整数に収まらない場合も正確。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordSelectionsAndEmbeddings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(largest_strict_majority_word_subset({"aa","b","bb"}).indices.size()==3);
    assert(alternating_completable_substring_count("0?0")==6);
    assert(sum_embeddings_over_wildcard_fillings("a?","ab","ab")==1);
    assert(most_pair_embeddings_after_changes("aaa",'a','b',1)==2);
    assert(least_word_after_window_reversal_sweep("cba").result=="abc");
    assert(expand_with_letter_inventory("ab","aabb","ab")->supplied_at.size()==2);
    assert(maximum_vowel_pair_quartets({"a","e","pe","pa"}).size()==1);
    assert(count_adjacent_pair_separator_pair("vvovvv")==2);
    assert(!rearrange_without_consecutive_letters("ab"));
    assert(midpoint_alphabet_words("az","bb")=="ba");
}
~~~
