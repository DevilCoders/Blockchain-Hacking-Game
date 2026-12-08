'use strict';
let token=localStorage.getItem('hackers.local.token')||'', profile=null, busy=false;
const el=id=>document.getElementById(id);
function message(text){el('message').textContent='[SYSTEM] '+text;}
async function request(url,data){
  const response=await fetch(url,{method:data===undefined?'GET':'POST',headers:{...(token?{Authorization:'Bearer '+token}:{}),...(data===undefined?{}:{'Content-Type':'application/json'})},body:data===undefined?undefined:JSON.stringify(data)});
  const result=await response.json();
  if(!response.ok){const e=new Error(result.error||'Request failed');e.status=response.status;throw e;}return result;
}
function render(){
  const p=profile,m=p?.missionInfo;
  el('identity').textContent=p?'ID '+p.id.slice(0,8):'Not connected';
  for(const key of ['xp','credits'])el(key).textContent=p?p[key]:'—';
  el('progress').textContent=p?p.mission+'/3':'—';
  el('mission').textContent=m?m.name:p?'Campaign complete':'Awaiting operator';
  el('clue').textContent=m?(p.linked?m.clue:'Establish a link to receive the briefing.'):p?'All three operations cleared.':'Connect to the local game server.';
  el('trace').textContent=p?'TRACE '+p.trace+'/3 · VERIFIED '+p.step+'/3':'TRACE —';
  el('connect').disabled=busy||!!p;el('refresh').disabled=busy||!p;el('link').disabled=busy||!m;el('clear').disabled=busy||!p?.linked;
  el('link').textContent=p?.linked?'DISCONNECT':'ESTABLISH LINK';
  el('nodes').replaceChildren(...(m?.nodes||[]).map((name,i)=>{const b=document.createElement('button');b.textContent=(i+1)+' // '+name;b.disabled=busy||!p.linked;b.onclick=()=>act('node',i+1);return b;}));
  el('shop').replaceChildren(...Object.entries(p?.shop||{}).map(([id,item])=>{const b=document.createElement('button');const owned=p.inventory.includes(id);b.textContent=item.name+' · '+(owned?'OWNED':item.price+' CR');b.disabled=busy||owned||p.credits<item.price;b.onclick=()=>run(async()=>{profile=await request('/api/purchase',{item:id});message('Inventory synchronized.');});return b;}));
}
async function run(fn){if(busy)return;busy=true;render();try{await fn();}catch(e){message(e.message);if(e.status===401){token='';profile=null;localStorage.removeItem('hackers.local.token');}else if(e.status===409&&token){try{profile=await request('/api/profile');}catch{}}}finally{busy=false;render();}}
async function connect(){await run(async()=>{if(token){profile=await request('/api/profile');}else{const r=await request('/api/session',{});token=r.token;localStorage.setItem('hackers.local.token',token);profile=r.profile;}message('Operator connected.');});}
function act(type,node){return run(async()=>{const before=profile.mission;profile=await request('/api/action',{type,node,revision:profile.revision});message(profile.mission>before?'Mission verified. Reward credited.':profile.linked?'Terminal state synchronized.':'Link closed.');});}
el('connect').onclick=connect;el('refresh').onclick=()=>run(async()=>{profile=await request('/api/profile');message('Profile synchronized.');});el('link').onclick=()=>act('link');el('clear').onclick=()=>act('clear');render();if(token)connect();
