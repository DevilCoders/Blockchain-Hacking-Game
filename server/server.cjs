'use strict';
const http=require('node:http');
const fs=require('node:fs');
const path=require('node:path');
const {open,GameError}=require('./store.cjs');
function createServer(store){
  const limits=new Map();
  const client=fs.readFileSync(path.join(__dirname,'client.html'));
  const script=fs.readFileSync(path.join(__dirname,'client.js'));
  const styles=fs.readFileSync(path.join(__dirname,'client.css'));
  function json(res,status,body){res.writeHead(status,{'Content-Type':'application/json; charset=utf-8','Cache-Control':'no-store'});res.end(JSON.stringify(body));}
  async function body(req){
    if(!/^application\/json(?:;|$)/i.test(req.headers['content-type']||''))throw new GameError(415,'Expected JSON');
    let chunks=[],size=0;
    for await(const c of req){size+=c.length;if(size>4096)throw new GameError(413,'Request too large');chunks.push(c);}
    try{const x=JSON.parse(Buffer.concat(chunks).toString());if(!x||typeof x!=='object'||Array.isArray(x))throw Error();return x;}catch{throw new GameError(400,'Invalid JSON');}
  }
  return http.createServer({requestTimeout:10000,headersTimeout:5000,keepAliveTimeout:5000},async(req,res)=>{
    res.setHeader('X-Content-Type-Options','nosniff');
    res.setHeader('Referrer-Policy','no-referrer');
    res.setHeader('Content-Security-Policy',"default-src 'none'; script-src 'self'; style-src 'self'; connect-src 'self'; frame-ancestors 'none'; base-uri 'none'");
    try{
      // This alpha is intentionally loopback-only. Reject unexpected hosts and
      // cross-origin requests rather than permitting DNS rebinding or browser CSRF.
      const host=req.headers.host||'';
      const localPort=req.socket.localPort;
      const allowed=new Set(['127.0.0.1:'+localPort,'localhost:'+localPort]);
      if(localPort===80){allowed.add('127.0.0.1');allowed.add('localhost');}
      if(!allowed.has(host))throw new GameError(403,'Local host required');
      if(req.headers.origin && req.headers.origin!=='http://'+host)throw new GameError(403,'Cross-origin request rejected');
      if(!req.url.startsWith('/')||req.url.startsWith('//'))throw new GameError(400,'Invalid request target');
      const url=new URL(req.url,'http://'+host);
      if(req.method==='GET' && url.pathname==='/'){res.writeHead(200,{'Content-Type':'text/html; charset=utf-8'});return res.end(client);}
      if(req.method==='GET' && url.pathname==='/client.js'){res.writeHead(200,{'Content-Type':'text/javascript; charset=utf-8'});return res.end(script);}
      if(req.method==='GET' && url.pathname==='/client.css'){res.writeHead(200,{'Content-Type':'text/css; charset=utf-8'});return res.end(styles);}
      if(req.method==='GET' && url.pathname==='/health')return json(res,200,{status:'ok',mode:'local-simulation'});
      const now=Date.now(), key=req.socket.remoteAddress||'unknown';
      for(const [k,v] of limits)if(v.until<=now)limits.delete(k);
      const entry=limits.get(key)||{until:now+60000,count:0};entry.count++;limits.set(key,entry);
      if(entry.count>120)throw new GameError(429,'Too many requests');
      if(req.method==='POST' && url.pathname==='/api/session'){await body(req);return json(res,201,store.create());}
      const token=/^Bearer ([a-f0-9]{64})$/.exec(req.headers.authorization||'')?.[1];
      const id=store.authenticate(token);
      if(req.method==='GET' && url.pathname==='/api/profile')return json(res,200,store.profile(id));
      if(req.method==='POST' && url.pathname==='/api/action')return json(res,200,store.act(id,await body(req)));
      if(req.method==='POST' && url.pathname==='/api/purchase'){const data=await body(req);return json(res,200,store.buy(id,data.item));}
      throw new GameError(404,'Not found');
    }catch(e){if(!res.headersSent)json(res,e.status||500,{error:e.status?e.message:'Internal error'});else res.end();}
  });
}
if(require.main===module){
  const store=open(process.env.HACKERS_DB||path.join(__dirname,'hackers.sqlite'));
  const port=Number(process.env.PORT||8787);
  const server=createServer(store);
  server.listen(port,'127.0.0.1',()=>console.log('HACKERS local alpha: http://127.0.0.1:'+port));
  const stop=()=>server.close(()=>{store.close();process.exit(0);});
  process.on('SIGINT',stop);process.on('SIGTERM',stop);
}
module.exports={createServer};
