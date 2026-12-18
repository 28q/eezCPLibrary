#include "../daily/string/MinimalAbsentWords.hpp"
#include <cassert>
#include <random>
#include <set>
#include <string>

using namespace eez::daily;

static void check(const std::string& s,const std::string& alphabet) {
    std::set<std::string> factors={""},want,got;
    for(std::size_t i=0;i<s.size();++i)
        for(std::size_t len=1;len<=s.size()-i;++len) factors.insert(s.substr(i,len));
    for(const auto& w:factors) for(char c:alphabet) {
        auto x=w+c;
        if(!factors.contains(x)&&factors.contains(x.substr(1))) want.insert(x);
    }
    const auto emit=[&](MinimalAbsentWord w) {
        assert(w.begin<=s.size()&&w.prefix_length<=s.size()-w.begin);
        assert(got.insert(s.substr(w.begin,w.prefix_length)+static_cast<char>(w.last)).second);
    };
    for_each_minimal_absent_word(s,alphabet,emit);
    assert(got==want);
    got.clear();
    for(auto w:minimal_absent_words(s,alphabet)) emit(w);
    assert(got==want);
}

int main() {
    check("","");
    check("","abc");
    check("aba","abcabc");
    for(unsigned mask=1;mask<2048;++mask) {
        std::string s;
        for(unsigned x=mask;x>1;x>>=1) s.push_back((x&1)?'a':'b');
        check(s,"abc");
    }
    std::mt19937 rng(82015);
    std::string bytes;
    for(unsigned c:{0U,1U,127U,128U,253U,255U}) bytes.push_back(static_cast<char>(c));
    for(int k=0;k<12000;++k) {
        std::string s;
        const unsigned n=rng()%21, alphabet=1+rng()%bytes.size();
        for(unsigned j=0;j<n;++j) s.push_back(bytes[rng()%alphabet]);
        check(s,bytes);
    }
    const std::string repeat(180000,'x');
    const auto unary=minimal_absent_words(repeat,"x");
    assert(unary.size()==1 && unary[0].begin==0 && unary[0].prefix_length==repeat.size());
    bool threw=false;
    try { (void)minimal_absent_words("abcd","abc"); }
    catch(const std::invalid_argument&) {threw=true;}
    assert(threw);
}
