#include "../daily/string/DynamicSubsequenceCount.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using V=std::uint32_t;
using U=std::uint64_t;

static V oracle(std::string_view text,std::string_view pattern,V mod) {
    std::vector<V> dp(pattern.size()+1);
    dp[0]=1U%mod;
    for (const auto c:text)
        for (auto j=pattern.size();j;--j)
            if (pattern[j-1]==c) dp[j]=(U(dp[j])+dp[j-1])%mod;
    return dp.back();
}

int main() {
    const std::string_view samples[]{ "chchokudai", "atcoderrr", "chokudaichokudaichokudai" };
    const V expected[]{3,0,45};
    for (int i=0;i<3;++i) {
        const DynamicSubsequenceCount x(samples[i],"chokudai",1000000007);
        assert(x.count(0,x.size())==expected[i]);
    }
    const DynamicSubsequenceCount empty("","",17), no_text("","a",17), no_pattern("br", "",17);
    assert(empty.count(0,0)==1 && no_text.count(0,0)==0 && no_pattern.count(1,2)==1);
    const auto largest=std::numeric_limits<V>::max();
    std::mt19937 rng(57211);
    for (int t=0;t<4100;++t) {
        const auto rnd_byte=[&]() {return static_cast<char>(t%2==0 ? rng()%6 : rng()%256);};
        std::string text(rng()%90,'\0'), pattern(rng()%13,'\0');
        for (auto& c:text) c=rnd_byte();
        for (auto& c:pattern) c=rnd_byte();
        const V mod=t%4==0 ? largest : V(1+rng()%20000);
        DynamicSubsequenceCount index(text,pattern,mod);
        assert(index.size()==text.size() && index.pattern_size()==pattern.size());
        for (int step=0;step<56;++step) {
            if (!text.empty() && step%3==0) {
                const auto pos=rng()%text.size();
                text[pos]=rnd_byte();
                index.set(pos,text[pos]);
            }
            auto l=rng()%(text.size()+1),r=rng()%(text.size()+1);
            auto pl=rng()%(pattern.size()+1),pr=rng()%(pattern.size()+1);
            if (l>r) std::swap(l,r);
            if (pl>pr) std::swap(pl,pr);
            if (step%8==0) {l=0;r=text.size();}
            assert(index.count(l,r,pl,pr)==oracle(std::string_view(text).substr(l,r-l),
                   std::string_view(pattern).substr(pl,pr-pl),mod));
            assert(index.count(l,r)==oracle(std::string_view(text).substr(l,r-l),pattern,mod));
        }
    }
    bool caught=false;
    try { (void) DynamicSubsequenceCount("","",0); } catch (const std::invalid_argument&) { caught=true; }
    assert(caught);
    caught=false;
    try { (void) DynamicSubsequenceCount("",std::string(65,'x'),20); } catch (const std::length_error&) { caught=true; }
    assert(caught);
    caught=false;
    try { (void) no_pattern.count(0,2,0,1); } catch (const std::out_of_range&) { caught=true; }
    assert(caught);
    std::string xt(90,'x'), xp(64,'x');
    DynamicSubsequenceCount x(xt,xp,largest);
    for (int i=0;i<5;++i) {xt[25+i]='y'; x.set(25+i,'y');}
    assert(x.count(0,90)==oracle(xt,xp,largest));
    assert(x.count(3,89,8,63)==oracle(std::string_view(xt).substr(3,86),
        std::string_view(xp).substr(8,55),largest));

    const std::string pat="aaaaaaaa";
    std::string stress(100000,'a');
    DynamicSubsequenceCount big(stress,pat,largest);
    assert(big.count(0,stress.size())==oracle(stress,pat,largest));
    for (std::size_t i=0;i<4096;i+=4) {stress[i]='b';big.set(i,'b');}
    assert(big.count(7,99997)==oracle(std::string_view(stress).substr(7,99990),pat,largest));
}
