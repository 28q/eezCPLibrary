(function(root){
'use strict';
const F=root.SigmaFastCPP||(typeof require!=='undefined'?require('./fast-cpp.js'):null),C=root.SigmaCPP||(typeof require!=='undefined'?require('./cpp.js'):null),QC=root.SigmaQueryCPP||(typeof require!=='undefined'?require('./query-cpp.js'):null);
const DIRECT_MAX_N=256;
// Only whitespace changes: comments, literals, operators and preprocessor lines
// are single tokens. The same formatter is used for display, copy and download.
function tokens(source){return source.match(/^[ \t]*#[^\r\n]*|\/\/[^\r\n]*|\/\*[\s\S]*?\*\/|"(?:\\[\s\S]|[^"\\])*"|'(?:\\[\s\S]|[^'\\])*'|[A-Za-z_][A-Za-z_0-9]*|\d+(?:\.\d*)?(?:[eE][+-]?\d+)?[A-Za-z_0-9]*|::|->\*|->|\.\*|<<=|>>=|<<|>>|\+\+|--|&&|\|\||[+\-*\/%&|^!=<>]=|[^\s]/gm)||[];}
function format(source){
 const ts=tokens(source),out=[];let line='',indent=0,paren=0,braces=[],angles=0;
 function flush(){if(line.trim())out.push('    '.repeat(Math.max(0,indent))+line.trim());line='';}
 function add(t){if(t==='::'&&line.endsWith(' :')){line+=' ::';return;}const prev=line.at(-1)||'',word=line.match(/[A-Za-z_0-9]+$/)?.[0];const tightParen=t==='('&&!['if','for','while','switch','catch','sizeof'].includes(word);if(line&&![';',',',')',']','[','::','.','->'].includes(t)&&!tightParen&&!['(','[','.'].includes(prev)&&!(prev==='<'&&angles>0)&&!line.endsWith('::')&&!line.endsWith('->'))line+=' ';line+=t;}
 for(let i=0;i<ts.length;i++){let t=ts[i],next=ts[i+1];
  if(t.trimStart().startsWith('#')){flush();out.push(t.trim());continue;}
  if(t==='<'&&/^(vector|array|map|pair|tuple|set|function|static_cast|dynamic_cast|reinterpret_cast|const_cast)$/.test(ts[i-1]||'')){line+='<';angles++;continue;}
  if((t==='>'||t==='>>')&&angles>0){line=line.trimEnd()+t;angles=Math.max(0,angles-t.length);continue;}
  if(t.startsWith('//')||t.startsWith('/*')){flush();add(t);flush();continue;}
  if(t==='{'){add(t);flush();braces.push(paren);indent++;continue;}
  if(t==='}'){flush();indent--;braces.pop();add(t);if(![';',',',')',']','(','else','catch'].includes(next))flush();continue;}
  if(t==='('){add(t);paren++;continue;}
  if(t===')'){paren--;add(t);continue;}
  add(t);
  if(t===';'&&paren<=(braces.at(-1)||0))flush();
  else if(t===','&&line.length>100)flush();
 }
 flush();return out.join('\n')+'\n';
}
function parts(raw){let cut=raw.indexOf('#ifndef SIGMA_NO_MAIN');if(cut<0)cut=raw.lastIndexOf('int main()');if(cut>=0)raw=raw.slice(0,cut);const includes=[...new Set(raw.match(/^#include[^\r\n]*/gm)||[])];return {includes,body:raw.replace(/^#include[^\r\n]*\r?\n/gm,'').replace(/^\/\/[^\r\n]*\r?\n/,'')};}
const SOURCE_URL='https://28q.github.io/eezCPLibrary/';
const reserved=new Set(('alignas alignof and and_eq asm atomic_cancel atomic_commit atomic_noexcept auto bitand bitor bool break case catch char char8_t char16_t char32_t class compl concept const consteval constexpr constinit const_cast continue co_await co_return co_yield decltype default delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long mutable namespace new noexcept not not_eq nullptr operator or or_eq private protected public register reinterpret_cast requires return short signed sizeof static static_assert static_cast struct switch synchronized template this thread_local throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t while xor xor_eq main std sigma_detail Rational Query GridValue EOF NULL SIGMA_NO_MAIN').split(' '));
function identifier(x){return typeof x==='string'&&/^[a-zA-Z][A-Za-z_0-9]*$/.test(x)&&!x.includes('__')&&!reserved.has(x);}
// The public function lives at global scope after the standard includes.
// A C++ identifier can still collide with a typedef or expand as a macro.
const publicHeaderNames=new Set(('size_t ptrdiff_t max_align_t nullptr_t FILE fpos_t time_t clock_t wint_t mbstate_t sig_atomic_t va_list div_t ldiv_t lldiv_t float_t double_t ssize_t errno stdin stdout stderr assert CHAR_BIT MB_LEN_MAX RAND_MAX EXIT_SUCCESS EXIT_FAILURE BUFSIZ FILENAME_MAX FOPEN_MAX L_tmpnam TMP_MAX SEEK_CUR SEEK_END SEEK_SET INFINITY NAN HUGE_VAL HUGE_VALF HUGE_VALL math_errhandling').split(' '));
function isHeaderName(name){
 return publicHeaderNames.has(name)||
  /^(?:u?int(?:_(?:least|fast))?(?:8|16|32|64)_t|u?intptr_t|u?intmax_t)$/.test(name)||
  /^(?:U?INT(?:_(?:LEAST|FAST))?(?:8|16|32|64)|U?INT(?:PTR|MAX)|SIZE|PTRDIFF|SIG_ATOMIC|WCHAR|WINT)_(?:C|MIN|MAX|WIDTH)$/.test(name)||
  /^(?:SCHAR|UCHAR|CHAR|SHRT|USHRT|INT|UINT|LONG|ULONG|LLONG|ULLONG)_(?:MIN|MAX|WIDTH)$/.test(name)||
  /^(?:(?:FLT|DBL|LDBL|FP)_[A-Z0-9_]+|M_(?:E|LOG2E|LOG10E|LN2|LN10|PI|PI_2|PI_4|1_PI|2_PI|2_SQRTPI|SQRT2|SQRT1_2)(?:f|l)?)$/.test(name);
}
function publicName(input){
 if(input==null||typeof input==='string'&&!input.trim())return 'solve';
 if(typeof input!=='string'||!identifier(input.trim())||input.trim().startsWith('eez_sigma_'))throw Error('関数名は予約語を除く半角英数字と _ で指定してください（英字で開始し、__ は不可）。');
 const name=input.trim();
 if(isHeaderName(name))throw Error('標準ヘッダーと衝突する名前です。別の関数名を指定してください。');
 return name;
}
function fields(names,avoidHeaderNames=false){
 const valid=name=>identifier(name)&&(!avoidHeaderNames||!isHeaderName(name));
 const used=new Set(names.filter(valid));
 return names.map((x,i)=>{if(valid(x))return x;let f='argument_'+i;while(used.has(f))f+='_';used.add(f);return f;});
}
// Different names produce disjoint helper types; snippets can coexist in one source.
function symbols(input){const name=publicName(input),keep=name==='solve',prefix='eez_sigma_'+name;
 return {name,ns:keep?'sigma_detail':prefix+'_detail',rational:keep?'Rational':prefix+'_rational',query:keep?'Query':prefix+'_query',grid:keep?'GridValue':prefix+'_grid_value'};
}
function commentLine(x){return String(x).replace(/[\u0000-\u001f\u007f\u2028\u2029]/g,' ').replace(/(\\|\?\?\/)\s*$/,'$1 [end]');}
function assemble(raw,api,types,bridge,body,main,withMain,forward=''){
 const p=parts(raw),ns=api.symbols.ns;p.includes.push('#include <array>','#include <string>');
 let source='// Source: '+SOURCE_URL+'\n'+api.comment+'\n'+[...new Set(p.includes)].join('\n')+'\n\n'+types+'\n'+forward+'\n';
 if(body){source+='namespace '+ns+' { '+api.returnType+' solve_impl('+api.args+'); }\n\n';source+='// Public API: '+api.description+'\n'+api.signature+' { '+body+' }\n\n';}
 else source+='// Public API: '+api.description+'\n'+api.signature+';\n\n';
 source+='// Algorithm implementation and required helpers.\nnamespace '+ns+' {\n'+p.body+'\n'+bridge+'\n}\n';
 if(!body)source+=api.definition+'\n';
 if(withMain)source+='\n#ifndef SIGMA_NO_MAIN\nint main() { try { '+main+' } catch (const std::exception& error) { std::cerr << error.what() << "\\n"; return 1; } }\n#endif\n';
 return {...api,code:format(source),withMain};
}
function sequence(result,mode='fast-nth',withMain=false,functionName){if(result.mode==='samples'&&mode==='direct')throw Error('データ入力には直接計算する元の式がありません。高速モードまたは専用漸化式を選択してください');
 if(result.modulus&&!['fast-nth','fast-prefix'].includes(mode))throw Error('mod の剰余から厳密値の C++ は生成できません。');
 const modulus=result.modulus??998244353;
 const sym=symbols(functionName),name=sym.name;
 const fast=mode.startsWith('fast-'),prefix=mode==='fast-prefix',start=fast?(result.fast?.start||0):result.start,ret=prefix?'std::vector<int>':fast?'int':sym.rational,args=prefix||!fast?'int n':'long long n',signature=ret+' '+name+'('+args+')';
 const proven=fast?result.fast?.proven:mode==='direct'||result.g?.proven;
 const stride=fast&&result.fast?.kind==='stride-recurrence'?result.fast.stride:null;
 const strideDomain=stride?' Requires n = '+start+' + '+stride+'*k (integer k >= 0); other indices throw.':'';
 const directRange=mode==='direct'?{start,end:DIRECT_MAX_N}:null;
 const recurrenceEnd=mode==='recurrence'?C.exactRecurrenceEnd(result):null;
 const recurrenceRange=recurrenceEnd!==null&&result.mode==='samples'?{start,end:recurrenceEnd}:null;
 const exactRange=recurrenceRange||directRange;
 const description=prefix?'Returns a(START)..a(n), inclusive. START = '+start+'.':fast?'Returns a(n) modulo '+modulus+'.'+(stride?strideDomain:start?' n must be at least START = '+start+'.':''):'Returns the exact rational a(n). Use .str() for output.'+(exactRange?' Requires '+start+' <= n <= '+exactRange.end+'.':'')+(recurrenceRange?' Unresolved recurrence poles throw.':'');
 const valueDomain=fast&&result.fast?.kind==='rational-values'?F.rationalValueDomain(result.fast):null;
 let exampleN=stride?start:fast||exactRange?Math.max(100,start):100;
 const sampleRecurrence=result.mode==='samples'&&(mode==='recurrence'||(fast&&result.fast?.kind==='p-recursive'));
 if(sampleRecurrence&&result.samplePoints?.length)exampleN=Math.min(exampleN,result.samplePoints.at(-1).n);
 if(valueDomain&&!valueDomain.zero){
  if(prefix)exampleN=0; // The generator rejects a pole at 0 for this mode.
  else if(valueDomain.poleAt(exampleN)){
   const observed=result.samplePoints?.find(({n})=>!valueDomain.poleAt(n));
   // A nonzero polynomial cannot vanish at all degree+1 distinct field points.
   exampleN=observed?.n??Array.from({length:result.fast.B.length},(_,n)=>n).find(n=>!valueDomain.poleAt(n));
  }
 }
 let condition=valueDomain?'\n// Throws if the reduced denominator is zero modulo 998244353 at '+(prefix?'any index in [0, n].':'the requested index.')+
  (prefix&&valueDomain.firstPole!==null&&valueDomain.firstPole>0n?'\n// The prefix must end before n = '+valueDomain.firstPole+'.':''):'';
 const forecastPole=result.search?.recurrenceForecastPoles?.[fast?'modular':'exact'];
 if(sampleRecurrence&&Number.isSafeInteger(forecastPole))condition+='\n// This recurrence cannot advance through the unembedded term n = '+forecastPole+' (zero leading coefficient).';
 if(fast&&result.fast?.kind==='algebraic'&&result.gf?.validation){
  const {train,holdout}=result.gf.validation;
  condition+='\n// Inferred from '+train+' initial terms; checked all '+holdout+' other observed coefficients independently.';
 }
 const comment='// C++17 | '+(fast?'modulo '+modulus:'exact rational arithmetic; Boost headers required')+'\n// '+(proven?'PROVEN: identities / definitions / symbolic verification.':'GUESSED: NOT MATHEMATICALLY PROVEN. Finite checks do not establish an identity.')+'\n// Expression: '+commentLine(result.source)+'\n// '+description+condition;
 const api={symbols:sym,signature,returnType:ret,args,description,comment,directRange,recurrenceRange,example:prefix?'auto values = ::'+name+'('+exampleN+'); // values[i] = a('+start+' + i)':fast?'int answer = ::'+name+'('+exampleN+');':ret+' answer = ::'+name+'('+exampleN+');\nstd::cout << answer.str();'};
 let raw=fast?F.generate(result,prefix?'prefix':'nth'):(C.generateCompact||C.generate)(result,mode),bridge='',body='',types='',forward='',main='';
 if(fast){bridge=ret+' solve_impl('+args+') { if(n < '+start+') throw std::runtime_error("n is before START");';if(prefix)bridge+='auto values = coefficients(n); std::vector<int> answer; answer.reserve(values.size()); for(auto value : values) answer.push_back(value.v); return answer; }';else bridge+='return coefficient(static_cast<u64>(n)).v; }';body='return '+sym.ns+'::solve_impl(n);';}
 else{forward='namespace '+sym.ns+' { struct Q; }\nusing '+ret+' = '+sym.ns+'::Q;';api.definition=signature+' { if(n < '+start+' || n > '+(recurrenceEnd??DIRECT_MAX_N)+') throw std::runtime_error("n outside supported range"); return '+sym.ns+'::'+(mode==='recurrence'?'coefficient(n)':'direct('+sym.ns+'::Q(n))')+'; }';}
 main=args+'; if(!(std::cin >> n)) throw std::runtime_error("expected n");';
 main+=prefix?'auto values = ::'+name+'(n); for(size_t i=0;i<values.size();i++) std::cout << ('+start+'+i) << " " << values[i] << "\\n";':fast?'std::cout << ::'+name+'(n) << "\\n";':'std::cout << ::'+name+'(n).str() << "\\n";';
 return assemble(raw,api,types,bridge,body,main,withMain,forward);
}
function queries(result,id,target='queries',withMain=false,functionName){
 const plan=QC.resolvePlan?QC.resolvePlan(result,id):result.choices.find(p=>p.id===(id||result.choices[0]?.id));if(!plan)throw Error('適用できる高速計算法がありません');
 const sym=symbols(functionName),name=sym.name;
 const raw=QC.generate(result,plan.id,target),names=result.variables,D=names.length,fs=fields(names),grid=target==='grid';
 const ret=grid?'std::vector<'+sym.grid+'>':'std::vector<int>',args=grid?'const std::array<long long, '+D+'>& upper_bounds':(plan.array?'const std::vector<long long>& data, ':'')+'const std::vector<'+sym.query+'>& queries';
 const description=grid?'Returns every coordinate and value in [0, upper_bounds], last coordinate varying fastest.':'Returns answers modulo 998244353 in the same order as queries.';
 const api={symbols:sym,signature:ret+' '+name+'('+args+')',returnType:ret,args,description,comment:'// C++17 | modulo 998244353 | GCC / Clang (__int128)\n// PROVEN under the algorithm conditions below.\n// Expression: '+commentLine(result.source)+'\n// Coordinate order: '+names.join(', '),example:grid?'auto values = ::'+name+'(std::array<long long, '+D+'>{'+Array(D).fill('10').join(', ')+'});':(plan.array?'std::vector<long long> data = {2, 1, 2, 3, 1, 0, 4, 2};\n':'')+'std::vector<'+sym.query+'> queries = {{'+Array(D).fill('2').join(', ')+'}, {'+Array(D).fill('5').join(', ')+'}};\nauto answers = ::'+name+'('+(plan.array?'data, ':'')+'queries);'};
 let types=grid?'struct '+sym.grid+' { std::array<long long, '+D+'> coordinates; int value; };':'struct '+sym.query+' {\n'+fs.map((f,i)=>(f===names[i]?'':'// Expression variable: '+names[i]+'\n')+'long long '+f+';').join('\n')+'\n};';
 let bridge=ret+' solve_impl('+args+') { std::vector<'+sym.ns+'::Query> work;';
 if(grid){bridge+='std::array<long long, '+D+'> stride; long long total=1; for(int d='+D+'-1;d>=0;--d){if(upper_bounds[d]<0||upper_bounds[d]>=1000000||upper_bounds[d]+1>1000000/total)throw std::runtime_error("table limit: 1000000 cells");stride[d]=total;total*=upper_bounds[d]+1;} work.reserve(total);for(long long flat=0;flat<total;++flat)work.push_back({'+fs.map((_,i)=>'(flat/stride['+i+'])%(upper_bounds['+i+']+1)').join(',')+',int(flat)});auto values=solve_queries(work);std::vector<'+sym.grid+'> answer;answer.reserve(values.size());for(size_t flat=0;flat<values.size();++flat)answer.push_back({{'+fs.map((_,i)=>'static_cast<long long>((flat/stride['+i+'])%(upper_bounds['+i+']+1))').join(',')+'},values[flat].v});return answer;}';}
 else{bridge+='if(queries.size()>1000000)throw std::runtime_error("Q exceeds 1000000");work.reserve(queries.size());for(const auto& query:queries)work.push_back({'+fs.map(f=>'query.'+f).join(',')+',0});auto values=solve_queries(work'+(plan.array?',data':'')+');std::vector<int> answer;answer.reserve(values.size());for(auto value:values)answer.push_back(value.v);return answer;}';}
 // Qualify the public Query; the private implementation has its own indexed Query.
 const publicArgs=args.replace('std::vector<'+sym.query+'>','std::vector<::'+sym.query+'>');bridge=bridge.replace(ret+' solve_impl('+args+')',ret+' solve_impl('+publicArgs+')');api.args=publicArgs;
 let main='';
 if(grid)main='std::array<long long, '+D+'> upper_bounds;for(auto& bound:upper_bounds)if(!(std::cin>>bound))throw std::runtime_error("expected upper bounds");for(const auto& row : ::'+name+'(upper_bounds)){for(auto coordinate:row.coordinates)std::cout<<coordinate<<" ";std::cout<<row.value<<"\\n";}';
 else{main=plan.array?'int length;if(!(std::cin>>length)||length<=0||length>=(1<<21))throw std::runtime_error("invalid array length");std::vector<long long> data(length);for(auto& value:data)if(!(std::cin>>value))throw std::runtime_error("expected array value");':'';main+='int count;if(!(std::cin>>count)||count<0||count>1000000)throw std::runtime_error("invalid query count");std::vector<'+sym.query+'> queries(count);for(auto& query:queries)if(!(std::cin>>'+fs.map(f=>'query.'+f).join('>>')+'))throw std::runtime_error("expected query coordinates");for(auto answer : ::'+name+'('+(plan.array?'data, ':'')+'queries))std::cout<<answer<<"\\n";';}
 return assemble(raw,api,types,bridge,'return '+sym.ns+'::solve_impl('+(grid?'upper_bounds':(plan.array?'data, ':'')+'queries')+');',main,withMain);
}
function sampleND(result,withMain=false,functionName){
 const lowRank=result.candidate?.kind==='low-rank', factored=lowRank||result.candidate?.kind==='separable';
 if(result.mode!=='samples-nd'||(!factored&&!Array.isArray(result.polynomialTerms)))throw Error('検算を通った多変数の多項式候補がありません。');
 const names=result.variables;
 if(!Array.isArray(names)||![2,3].includes(names.length)||names.some(n=>!/^[a-zA-Z_][a-zA-Z_0-9]*$/.test(n))||new Set(names).size!==names.length)
  throw Error('多変数データの入力列を確認してください。');
 const O=root.SigmaOptimize||(typeof require!=='undefined'?require('./optimize.js'):null);
 // Preserve labels and order, but a generated C++ parameter cannot
 // use a header macro such as errno. Use the existing collision-safe alias.
 const sym=symbols(functionName),publicFields=fields(names,true),internalFields=names.map((_,i)=>'coordinate'+i);
 const args=publicFields.map(n=>'long long '+n).join(', '),internalArgs=internalFields.map(n=>'long long '+n).join(', ');
 const signature='int '+sym.name+'('+args+')';
 function coefficientMod(x){
  try{return O.residue(x);}
  catch{throw Error('候補の係数の分母が 998244353 で割り切れるため、この法の C++ は生成できません。');}
 }
 const constants='[[maybe_unused]] constexpr long long MOD=998244353LL;\n';
 let body='';
 if(factored){
  const products=lowRank?result.candidate.products:[result.candidate];
  if(!Array.isArray(products)||!products.length||products.length>3||(lowRank&&(names.length!==2||products.length!==result.candidate.rank)))
   throw Error('積の和の候補を確認してください。');
  const terms=products.map(({scale,factors})=>{
   if(!Array.isArray(factors)||factors.length!==names.length||factors.some(p=>!Array.isArray(p)||!p.length||p.length>65))
    throw Error('軸ごとの多項式候補を確認してください。');
   const c=factors.map(p=>{const v=p.map(coefficientMod);while(v.length>1&&!v.at(-1))v.pop();return v;});
   return {scale:coefficientMod(scale),coeffs:c};
  }).filter(t=>t.scale!==0n);
  const varies=names.map((_,i)=>terms.some(t=>t.coeffs[i].length>1));
  body=varies.map((yes,i)=>yes?'const long long base'+i+'=('+internalFields[i]+'%MOD+MOD)%MOD;':'(void)'+internalFields[i]+';').join('\n')+'\n';
  body+='long long answer=0;\n';
  terms.forEach(({scale,coeffs},t)=>{
   const product='product'+t;
   body+='long long '+product+'='+scale+'LL;\n';
   coeffs.forEach((c,i)=>{
    if(c.length===1){
     if(c[0]!==1n)body+=product+'='+product+'*'+c[0]+'LL%MOD;\n';
     return;
    }
    const x='base'+i,v='factor'+t+'_'+i;
    body+='long long '+v+'='+c.at(-1)+'LL;\n';
    for(let j=c.length-2;j>=0;j--)body+=v+'=('+v+'*'+x+(c[j]?'+'+c[j]+'LL':'')+')%MOD;\n';
    body+=product+'='+product+'*'+v+'%MOD;\n';
   });
   body+='answer=(answer+'+product+')%MOD;\n';
  });
 }else{
  const max=names.map(()=>0),terms=[];
  for(const term of result.polynomialTerms){
   const degrees=names.map(name=>Object.hasOwn(term.powers,name)?term.powers[name]:0);
   if(degrees.some(k=>!Number.isInteger(k)||k<0||k>64)||Object.keys(term.powers).some(name=>!names.includes(name)))
    throw Error('生成できない多項式の指数が含まれています。');
   const coefficient=coefficientMod(term.coefficient);
   if(coefficient===0n)continue;
   degrees.forEach((k,i)=>max[i]=Math.max(max[i],k));terms.push({degrees,coefficient});
  }
  const powers=max.map((k,i)=>k?'long long power'+i+'['+(k+1)+']; power'+i+'[0]=1; const long long base'+i+'=('+internalFields[i]+'%MOD+MOD)%MOD; for(int e=1;e<='+k+';++e)power'+i+'[e]=power'+i+'[e-1]*base'+i+'%MOD;':'(void)'+internalFields[i]+';').join('\n');
  const evaluation=terms.map(({coefficient,degrees})=>{
   const expr=degrees.reduce((s,k,i)=>k?'('+s+'*power'+i+'['+k+']%MOD)':s,String(coefficient)+'LL');
   return 'answer=(answer+'+expr+')%MOD;';
  }).join('\n');
  body=powers+'\nlong long answer=0;\n'+evaluation+'\n';
 }
 const fixedAxes=result.fixedAxes??[];
 const domain=fixedAxes.map(({axis,value})=>names[axis]+' = '+value).join(', ');
 // Check signed inputs before reduction: a congruent coordinate outside
 // the observed slice is not an eligible input.
 const guard=fixedAxes.map(({axis,value})=>'if('+internalFields[axis]+'!='+value+'LL) throw std::invalid_argument("fixed sample axis: '+names[axis]+' = '+value+'");\n').join('');
 const bridge='int solve_impl('+internalArgs+'){\n'+guard+constants+body+'return int(answer);\n}';
 const description=lowRank?'Evaluates a low-rank sum of products by Horner evaluation, modulo 998244353.':
  factored?'Evaluates a product of univariate polynomials by Horner evaluation, modulo 998244353.':'Evaluates the inferred polynomial modulo 998244353 at one signed 64-bit coordinate tuple.';
 const checked=result.search?.holdout;
 const comment='// C++17 | modulo 998244353 | no external dependencies\n// GUESSED: NOT MATHEMATICALLY PROVEN. Unseen inputs may give different results.\n'+
  (Number.isSafeInteger(checked)&&checked>0?'// Matched '+checked+' held-out input points.\n':'')+
  '// Input columns: '+names.join(', ')+'\n'+(domain?'// Fixed sample axes (outside this slice is unsupported): '+domain+'\n':'')+'// '+description+(lowRank?'\n// Certified training matrix rank: '+result.candidate.rank+'. Factorization at unseen coordinates is guessed.\n// Cost: O(rank + sum of all factor degrees). Coordinates are signed 64-bit.':
   factored?'\n// Cost: O(number of coordinates + sum of factor degrees). Coordinates are signed 64-bit.':'');
 const exampleCoords=domain?result.samplePoints[result.search.holdoutRows?.[0]??0].coords:names.map((_,i)=>i+1);
 const api={symbols:sym,returnType:'int',args,signature,description,comment,
  example:'int answer = ::'+sym.name+'('+exampleCoords.join(', ')+');'};
 const main=internalFields.map(n=>'long long '+n+';').join(' ')+
  ' if(!(std::cin >> '+internalFields.join(' >> ')+')) throw std::runtime_error("expected one coordinate tuple");'+
  ' std::cout << ::'+sym.name+'('+internalFields.join(', ')+') << "\\n";';
 return assemble('#include <iostream>\n#include <stdexcept>\n',api,'',bridge,
  'return '+sym.ns+'::solve_impl('+publicFields.join(', ')+');',main,withMain);
}
function highlight(source){const escape=s=>s.replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));return source.replace(/\/\/[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|\b(?:int|long|const|auto|return|if|else|for|while|struct|namespace|using|void|bool|throw|try|catch|static|constexpr|template|typename|class|sizeof|false|true)\b|\b\d+(?:ULL|LL)?\b|[&<>]/g,t=>{let kind=t.startsWith('//')?'comment':/^["']/.test(t)?'string':/^\d/.test(t)?'number':/^[a-z]/.test(t)?'keyword':'';return kind?'<span class="syntax-'+kind+'">'+escape(t)+'</span>':escape(t);});}
root.SigmaCodeOutput={sequence,queries,sampleND,format,tokens,highlight,fields,publicName,SOURCE_URL};if(typeof module!=='undefined')module.exports=root.SigmaCodeOutput;
})(typeof globalThis!=='undefined'?globalThis:this);
