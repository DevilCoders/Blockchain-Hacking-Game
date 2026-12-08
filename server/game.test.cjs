'use strict';
const {test}=require('node:test');
const http=require('node:http');
const assert=require('node:assert/strict');
const {mkdtempSync,rmSync}=require('node:fs');
const {tmpdir}=require('node:os');
const {join}=require('node:path');
const {open}=require('./store.cjs');
const {createServer}=require('./server.cjs');
const {advance,initial,publicMission}=require('./game.cjs');
test('fictional puzzle transitions and hidden solution field',()=>{
  let s=advance(initial(),{type:'link'}).state;
  for(let i=0;i<3;i++)s=advance(s,{type:'node',node:1}).state;
  assert.equal(s.linked,false);assert.equal(s.trace,0);
  assert.throws(()=>advance(s,{type:'node',node:2}));
  assert.equal(Object.hasOwn(publicMission(0),'route'),false);
});
test('persistent ledger, replay defense, inventory and player isolation',()=>{
  const dir=mkdtempSync(join(tmpdir(),'hackers-')),file=join(dir,'db.sqlite');
  let db=open(file);
  try{
    const a=db.create(), b=db.create(), id=db.authenticate(a.token);
    let p=a.profile;
    assert.throws(()=>db.buy(id,'neon-red'),{status:409});
    assert.throws(()=>db.authenticate('bad'),{status:401});
    for(const route of [[2,1,3],[3,2,1],[1,3,2]]){
      p=db.act(id,{type:'link',revision:p.revision});
      const old=p.revision;
      for(const node of route)p=db.act(id,{type:'node',node,revision:p.revision,credits:999999});
      assert.throws(()=>db.act(id,{type:'node',node:3,revision:old}),{status:409});
    }
    assert.equal(p.credits,300);assert.equal(p.xp,150);
    p=db.buy(id,'neon-red');assert.equal(p.credits,200);
    assert.equal(db.buy(id,'neon-red').credits,200);
    assert.throws(()=>db.buy(id,'__proto__'),{status:400});
    assert.equal(db.profile(b.profile.id).credits,0);
    db.close();db=open(file);assert.equal(db.authenticate(a.token),id);
    assert.equal(db.profile(id).credits,200);assert.deepEqual(db.profile(id).inventory,['neon-red']);
  }finally{db.close();rmSync(dir,{recursive:true,force:true});}
});
test('HTTP session, authenticated profile and stale action rejection',async()=>{
  const db=open(':memory:'),server=createServer(db);
  await new Promise(resolve=>server.listen(0,'127.0.0.1',resolve));
  try{
    const root='http://127.0.0.1:'+server.address().port;
    assert.equal((await fetch(root+'/api/profile')).status,401);
    const session=await fetch(root+'/api/session',{method:'POST',headers:{'Content-Type':'application/json'},body:'{}'});
    assert.equal(session.status,201);const {token}=await session.json();
    const headers={Authorization:'Bearer '+token,'Content-Type':'application/json'};
    const action=()=>fetch(root+'/api/action',{method:'POST',headers,body:JSON.stringify({type:'link',revision:0})});
    assert.equal((await action()).status,200);assert.equal((await action()).status,409);
    const p=await (await fetch(root+'/api/profile',{headers})).json();assert.equal(p.linked,true);
    assert.equal((await fetch(root)).status,200);
    assert.equal((await fetch(root+'/client.js')).status,200);
  }finally{await new Promise(resolve=>server.close(resolve));db.close();}
});

test('local boundary and malformed request protection',async()=>{
  const db=open(':memory:'),server=createServer(db);
  await new Promise(resolve=>server.listen(0,'127.0.0.1',resolve));
  try{
    const port=server.address().port,root='http://127.0.0.1:'+port;
    const forged=await new Promise((resolve,reject)=>{
      const req=http.get({hostname:'127.0.0.1',port,path:'/health',headers:{Host:'untrusted.example'}},res=>{res.resume();resolve(res.statusCode);});
      req.on('error',reject);
    });
    assert.equal(forged,403);
    const post=(body,headers={})=>fetch(root+'/api/session',{method:'POST',headers:{'Content-Type':'application/json',...headers},body});
    assert.equal((await post('{}',{Origin:'https://untrusted.example'})).status,403);
    assert.equal((await post('[]')).status,400);
    assert.equal((await post('not json')).status,400);
    assert.equal((await post(JSON.stringify({data:'x'.repeat(5000)}))).status,413);
    assert.equal((await post('{}',{'Content-Type':'text/plain'})).status,415);
    assert.equal((await post('{}',{Origin:root})).status,201);
  }finally{await new Promise(resolve=>server.close(resolve));db.close();}
});
