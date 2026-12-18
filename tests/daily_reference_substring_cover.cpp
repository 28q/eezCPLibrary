#include "../daily/string/ReferenceSubstringCover.hpp"
#include <cassert>
#include <random>
#include <string>
#include <vector>
using namespace eez::daily;

void check(const ReferenceSubstringCover& index,const std::vector<std::string_view>& docs,
           std::string_view target,bool reverse) {
    const auto n=target.size();
    std::vector<std::size_t> dp(n+1,n+1);
    dp[0]=0;
    std::vector<std::string> rev;
    if (reverse) for (auto d:docs) rev.emplace_back(d.rbegin(),d.rend());
    auto can=[&](std::string_view p) {
        for (auto d:docs) if (d.find(p)!=std::string_view::npos) return true;
        for (const auto& d:rev) if (d.find(p)!=std::string::npos) return true;
        return false;
    };
    for (std::size_t i=0;i<=n;++i) {
        auto got=index.longest_prefix(target.substr(i));
        std::size_t longest=0;
        for (auto r=i+1;r<=n;++r) if (can(target.substr(i,r-i))) {
            dp[r]=std::min(dp[r],dp[i]+1);
            longest=r-i;
        }
        assert(bool(got)==(longest>0) && (!got || got->end-got->begin==longest));
    }
    const auto answer=index.decompose(target);
    assert(bool(answer)==(dp[n]<=n));
    if (!answer) return;
    assert(answer->size()==dp[n]);
    std::string result;
    for (auto [doc,l,r,back]:*answer) {
        assert(doc<docs.size() && l<r && r<=docs[doc].size());
        assert(!back || reverse);
        const auto s=docs[doc].substr(l,r-l);
        if (back) result.append(s.rbegin(),s.rend());
        else result.append(s);
    }
    assert(result==target);
}
int main() {
    const std::string_view lines[]={"abc","aaabrytaaa","ami"};
    const std::string_view targets[]={"cbaabc","ayrat","no"};
    for (int i=0;i<3;++i) {
        std::vector<std::string_view> docs{lines[i]};
        const ReferenceSubstringCover index(docs,true);
        check(index,docs,targets[i],true);
        auto r=index.decompose(targets[i]);
        if (i<2) assert(r && r->size()==std::size_t(i+2));
        else assert(!r);
    }
    std::mt19937 rng(2802);
    const unsigned char characters[]={0,31,127,128,255};
    for (int t=0;t<4300;++t) {
        std::vector<std::string> input(rng()%7);
        for (auto& s:input) {
            s.resize(rng()%14);
            for (auto& c:s) c=static_cast<char>(characters[rng()%5]);
            if (&s!=input.data() && rng()%6==0) s=input.front();
        }
        const std::vector<std::string_view> docs(input.begin(),input.end());
        std::string target(rng()%27,'\0');
        for (auto& c:target) c=static_cast<char>(characters[rng()%5]);
        for (bool rev:{false,true}) check(ReferenceSubstringCover(docs,rev),docs,target,rev);
    }
    const std::string main(200000,'a'),target(250001,'a');
    const std::string_view docs[]={main,"ba",""};
    const ReferenceSubstringCover fast(docs,true);
    const auto r=fast.decompose(target);
    assert(r && r->size()==2 && (*r)[0].end-(*r)[0].begin==200000);
}
