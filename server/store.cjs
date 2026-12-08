'use strict';
const {DatabaseSync}=require('node:sqlite');
const {randomBytes,randomUUID,createHash}=require('node:crypto');
const {initial,advance,publicMission,SHOP}=require('./game.cjs');
const digest=token=>createHash('sha256').update(token).digest('hex');
class GameError extends Error {constructor(status,message){super(message);this.status=status;}}
function open(path){
  const db=new DatabaseSync(path);
  db.exec(`PRAGMA foreign_keys=ON; PRAGMA journal_mode=WAL; PRAGMA busy_timeout=5000;
  CREATE TABLE IF NOT EXISTS players(id TEXT PRIMARY KEY, token_hash TEXT UNIQUE NOT NULL, expires INTEGER NOT NULL, state TEXT NOT NULL);
  CREATE TABLE IF NOT EXISTS ledger(player TEXT NOT NULL REFERENCES players(id), event TEXT NOT NULL, credits INTEGER NOT NULL, xp INTEGER NOT NULL, PRIMARY KEY(player,event));
  CREATE TABLE IF NOT EXISTS inventory(player TEXT NOT NULL REFERENCES players(id), item TEXT NOT NULL, PRIMARY KEY(player,item));`);
  const transaction=fn=>{db.exec('BEGIN IMMEDIATE');try{const result=fn();db.exec('COMMIT');return result;}catch(e){db.exec('ROLLBACK');throw e;}};
  function create(){
    const token=randomBytes(32).toString('hex'), id=randomUUID();
    db.prepare('INSERT INTO players VALUES(?,?,?,?)').run(id,digest(token),Date.now()+30*86400000,JSON.stringify(initial()));
    return {token,profile:profile(id)};
  }
  function authenticate(token){
    if(typeof token!=='string'||!/^[a-f0-9]{64}$/.test(token))throw new GameError(401,'Invalid session');
    const p=db.prepare('SELECT id FROM players WHERE token_hash=? AND expires>?').get(digest(token),Date.now());
    if(!p)throw new GameError(401,'Invalid or expired session');
    return p.id;
  }
  function profile(id){
    const row=db.prepare('SELECT state FROM players WHERE id=?').get(id);
    if(!row)throw new GameError(404,'Player not found');
    const state=JSON.parse(row.state);
    const balance=db.prepare('SELECT COALESCE(SUM(credits),0) AS credits, COALESCE(SUM(xp),0) AS xp FROM ledger WHERE player=?').get(id);
    const inventory=db.prepare('SELECT item FROM inventory WHERE player=? ORDER BY item').all(id).map(x=>x.item);
    return {id,...state,...balance,missionInfo:publicMission(state.mission),inventory,shop:SHOP,currency:'fictional credits'};
  }
  function act(id,action){
    return transaction(()=>{
      const current=profile(id);
      if(!Number.isSafeInteger(action.revision)||action.revision!==current.revision)throw new GameError(409,'Stale revision; refresh profile');
      const {mission,step,trace,linked,revision}=current;
      let result;
      try{result=advance({mission,step,trace,linked,revision},action);}catch(e){throw new GameError(400,e.message);}
      if(result.award)db.prepare('INSERT INTO ledger VALUES(?,?,?,?)').run(id,result.award.id,result.award.credits,result.award.xp);
      db.prepare('UPDATE players SET state=? WHERE id=?').run(JSON.stringify(result.state),id);
      return profile(id);
    });
  }
  function buy(id,item){
    return transaction(()=>{
      if(typeof item!=='string'||!Object.hasOwn(SHOP,item))throw new GameError(400,'Unknown item');
      const p=profile(id);
      if(p.inventory.includes(item))return p;
      if(p.credits<SHOP[item].price)throw new GameError(409,'Insufficient credits');
      db.prepare('INSERT INTO inventory VALUES(?,?)').run(id,item);
      db.prepare('INSERT INTO ledger VALUES(?,?,?,0)').run(id,'purchase:'+item,-SHOP[item].price);
      return profile(id);
    });
  }
  return {create,authenticate,profile,act,buy,close:()=>db.close()};
}
module.exports={open,GameError};
