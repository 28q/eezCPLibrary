#include "../daily/string/StreamingSubsequenceDictionary.hpp"
#include <cassert>
#include <random>
#include <string>
#include <vector>
using M=eez::daily::StreamingSubsequenceDictionary;
using Z=std::size_t;
std::optional<std::vector<Z>> oracle(std::string_view word,std::string_view prefix) {
    std::vector<Z> out;
    Z i=0;
    for (auto c:word) {
        auto p=prefix.find(c,i);
        if (p==std::string_view::npos) return std::nullopt;
        out.push_back(p);
        i=p+1;
    }
    return out;
}
void check(const std::vector<std::string_view>& w,std::string_view text) {
    M index(w);
    for (int iter=0;iter<2;++iter) {
        index.reset();
        std::vector<bool> done(w.size());
        for (Z i=0;i<w.size();++i) {
            done[i]=w[i].empty();
            assert(index.embedding(i)==oracle(w[i],""));
        }
        for (Z l=0;l<text.size();++l) {
            auto got=index.push(static_cast<unsigned char>(text[l]));
            std::vector<Z> expected;
            Z count=0;
            for (Z i=0;i<w.size();++i) {
                const auto e=oracle(w[i],text.substr(0,l+1));
                if (e && !done[i]) expected.push_back(i);
                done[i]=bool(e);
                count+=done[i];
                assert(index.embedding(i)==e);
                if (e) assert(index.completion(i)==(e->empty()?0:e->back()+1));
                else assert(!index.completion(i));
            }
            std::sort(got.begin(),got.end());
            assert(got==expected && count==index.matched() && index.processed()==l+1);
        }
        assert(index.matched()==Z(std::count(done.begin(),done.end(),true)));
    }
}
int main() {
    const std::vector<std::string_view> a={"a","bb","acd","ace"},b={"ahjpjau","ja","ahbwzgqnuk","tnmlanowax"};
    check(a,"abcde"); check(b,"dsahjpjauf");
    auto count=[](auto w,std::string_view s) {
        M i(w);
        for (unsigned char c:s) i.push(c);
        return i.matched();
    };
    assert(count(a,"abcde")==3 && count(b,"dsahjpjauf")==2);
    std::mt19937 rng(135);
    const unsigned char alphabet[]={0,19,97,129,255};
    for (int i=0;i<3200;++i) {
        std::vector<std::string> patterns(rng()%18);
        for (auto& w:patterns) {
            w.resize(rng()%12);
            for (auto& c:w) c=static_cast<char>(alphabet[rng()%5]);
            if (&w!=patterns.data() && rng()%5==0) w=patterns.front();
        }
        std::vector<std::string_view> w(patterns.begin(),patterns.end());
        std::string text(rng()%65,'\0');
        for (auto& c:text) c=static_cast<char>(alphabet[rng()%5]);
        check(w,text);
    }
    const std::string long_word(160000,'x');
    const std::string_view words[]={long_word,long_word,long_word,""};
    M deep(words);
    for (int i=0;i<159999;++i) assert(deep.push('x').empty());
    auto hits=deep.push('x');
    assert(hits.size()==3 && deep.matched()==4);
    const auto witness=deep.embedding(2);
    assert(witness && witness->size()==160000 && witness->front()==0 && witness->back()==159999);
    deep.reset();
    assert(deep.matched()==1 && !deep.embedding(0));
}
