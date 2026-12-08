'use strict';
const MISSIONS = [
  { id: 'signal', name: 'Signal Breach', nodes: ['Origin','Relay','Archive'], clue: 'Relay before Origin. Archive last.', route:[2,1,3] },
  { id: 'vault', name: 'Neon Vault', nodes: ['Origin','Relay','Shield'], clue: 'Shield first, then Relay, then Origin.', route:[3,2,1] },
  { id: 'ghost', name: 'Ghost Protocol', nodes: ['Origin','Relay','Vault'], clue: 'Wake Origin. Seal Vault. Restore Relay.', route:[1,3,2] }
];
const SHOP = Object.freeze({ 'neon-red':{name:'Crimson Ghost',price:100}, 'neon-cyan':{name:'Ice Circuit',price:150} });
function initial(){ return {mission:0,step:0,trace:0,linked:false,revision:0}; }
function advance(state, action){
  const next={...state};
  if(state.mission>=MISSIONS.length) throw new Error('Campaign complete');
  let award=null;
  if(action.type==='link'){
    next.linked=!state.linked; next.step=0; next.trace=0;
  } else if(action.type==='clear'){
    if(!state.linked) throw new Error('Not linked');
    next.step=0;
  } else if(action.type==='node'){
    if(!state.linked || !Number.isInteger(action.node) || action.node<1 || action.node>3) throw new Error('Invalid node action');
    if(action.node===MISSIONS[state.mission].route[state.step]){
      next.step++;
      if(next.step===3){
        award={id:'mission:'+MISSIONS[state.mission].id,credits:100,xp:50};
        next.mission++; next.step=0; next.trace=0; next.linked=false;
      }
    } else {
      next.step=0; next.trace++;
      if(next.trace===3){next.trace=0;next.linked=false;}
    }
  } else throw new Error('Unknown action');
  next.revision++;
  return {state:next,award};
}
function publicMission(index){
  const m=MISSIONS[index]; if(!m)return null;
  const {route,...rest}=m; return rest;
}
module.exports={MISSIONS,SHOP,initial,advance,publicMission};
