'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const assets=process.argv[2]||__dirname;
const q=require(path.resolve(assets,'queries.js')),c=require(path.resolve(assets,'code-output.js'));
const scratch=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-walk-coordinate-'));
try {
  for (const [variables,rows] of [['n m','7 3\n0 0\n3 0'],['m n','3 7\n0 0\n0 3']]) {
    const r=q.run('sum(C(n,k)*bounded_walk(k,3,0,m),k,0,n)',{mode:'queries',variables,queries:rows});
    assert.ok(r.choices.some(p=>p.id==='weighted-stay-binomial-walk'&&p.proven));
    const generated=c.queries(r,'weighted-stay-binomial-walk','queries',true,'walk_by_coordinate');
    const source=path.join(scratch,'main.cpp'),exe=path.join(scratch,'main');
    fs.writeFileSync(source,generated.code);
    for(const dialect of ['c++17','gnu++17']){
      cp.execFileSync(process.env.CXX||'g++',['-std='+dialect,'-O1',source,'-o',exe],{timeout:40000});
      const stdout=cp.execFileSync(exe,{input:'3\n'+rows+'\n',encoding:'utf8',timeout:2000});
      assert.equal(stdout.trim(),'106\n1\n4');
    }
  }
  console.log('PASS weighted stay walk: legacy n,m and reversed order compile and run under C++17 and GNU++17');
} finally {fs.rmSync(scratch,{recursive:true,force:true});}
