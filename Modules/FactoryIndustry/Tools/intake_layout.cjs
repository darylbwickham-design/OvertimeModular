'use strict';
// Reconstruct the input geometry from the frozen catalogue. Only input
// displacements are exported, so UV channels and the original topology survive.
const fs = require('node:fs');
const path = require('node:path');
const assert = require('node:assert/strict');
const root = path.resolve(__dirname, '../../..');
const modular = fs.existsSync(path.join(root,'Recovered-821')) ? root : path.join(root,'../OvertimeModular');
const tools = path.join(modular, 'mods/OvertimeDev/Tools');
process.env.HW_ART6 = path.join(root,'Playtest/IntakeReview');
const {buildings} = require(path.join(tools,'catalog.cjs'));
const art = name => require(path.join(tools,'Art',name+'.cjs'));
const layout = art('port-layout'), mesh = art('mesh'), hardware = art('hardware');
const {extract} = mesh;
const key = v => v.map(a=>Math.round(a*100+0.0001)).join(',');
const patch = {};
const socketPath = path.resolve(__dirname,'../Source/FactoryIndustry/Private/WorksSockets.inl');
let source = fs.readFileSync(socketPath,'utf8');
let total = 0, narrow = 0;

// Compare the two emissions of the same model. Override the input row only
// for this synchronous authoring pass, keeping the frozen source read-only.
// The two skid designs have individual dividers, not a separate apron.
// Keep exactly the original number of webs and fit each between its new neighbours.
function skid(b,row,original){
 const {box,plate,place,across,PI,Y,Z}=mesh;
 const belts=row.filter(p=>!p.fluid);
 for(const p of belts) hardware.port(b,-1,p.j,row.length,false,p);
 const top=belts.length===row.length ? 326 : 367;
 place([-b.l/2,0,0],Z,PI,()=>{
  for(let j=1;j<row.length;j++){
   const k=row.length-j;
   if(original[k].y-original[k-1].y<275) continue;
   const y=-(row[k].y+row[k-1].y)/2;
   const width=j===2 ? 63 : 47;
   const scale=row===original ? 1 : (row[k].y-row[k-1].y-236)/width;
   place([0,y,0],Z,0,()=>across(scale,()=>{
    box(-97,0,top*.5+17,162,47,top-36,2,6);
    box(-16,0,top*.5+27,21,27,top-39,1,5);
    for(const z of [75,top-27]) box(-8,0,z,10,24,34,6,3);
    if(j===2) for(let z=75;z<top;z+=39) box(-4,0,z,7,63,9,3);
   }));
  }
  if(top===367) for(const p of belts){
   box(-107,-p.y,327,187,226,59,2,7);
   plate([-12,-p.y,324],Y,Z,205,44,42);
  }
 });
}

function geometry(b,row,original){
 if(!b.district){
  const bank=layout.bank;
  layout.bank=(model,side)=>model.id===b.id && side<0 ? row : bank(model,side);
  try {return art('plant')(b,buildings.indexOf(b)).base;}
  finally {layout.bank=bank;}
 }
 return extract(()=>{
  const site = art('district/siting')(b);
  if(!site) return skid(b,row,original);
  site.sockets = [...row,...site.sockets.filter(p=>p.s>0)];
  // Only the socket-dependent vertices differ. Drives and controls are separate assets.
  art('district/apron')({b,site,controls(){},carrier(){},work(){}},300,0);
 });
}

for(const b of buildings.filter(b=>!b.field)){
 const original = layout.sockets(b).filter(p=>p.s<0);
 const count = original.filter(p=>!p.fluid).length;
 total += count;
 if(!original.some(p=>!p.fluid && p.scale<1)) continue;
 narrow += original.filter(p=>!p.fluid && p.scale<1).length;
 const pitch = 275;
 const centre = (original.filter(p=>p.yaw===180).length-1)/2;
 const row = original.map(p=>p.fluid ? p : {...p,y:(p.j-centre)*pitch,scale:1,support:b.district ? 1 : .9});
 for(const p of row.filter(p=>!p.fluid)){
  assert(Math.abs(p.y)+116 < b.w/2,b.id);
  for(const q of row) if(q!==p && q.yaw===p.yaw) assert(Math.abs(p.y-q.y)>=254,b.id);
 }
 const before = geometry(b,original,original), after = geometry(b,row,original);
 assert.equal(before.v.length,after.v.length,b.id);
 const name = 'SM_'+layout.body(b);
 const raw = JSON.parse(fs.readFileSync(path.join(modular,'Recovered-821/Raw',name+'.json')));
 const positions = new Set(raw.v.map(key));
 const moves = new Map();
 before.v.forEach((v,i)=>{
  const t=after.v[i];
  if(key(v)===key(t)) return;
  assert(v[0]<0 && t[0]<0,b.id+JSON.stringify([v,t]));
  const id=key(v);
  if(moves.has(id)) assert(key(moves.get(id))===key(t),b.id);
  moves.set(id,t);
 });
 // Recovered coordinates were rounded to millimetre fractions before import.
 // Halfway values can round in either direction after float conversion.
 for(const [id,target] of [...moves]){
  if(positions.has(id)) continue;
  const [x,y,z]=id.split(',').map(Number);
  const matches=[];
  for(let i=x-1;i<=x+1;i++) for(let j=y-1;j<=y+1;j++) for(let k=z-1;k<=z+1;k++){
   const candidate=[i,j,k].join(',');
   if(positions.has(candidate)) matches.push(candidate);
  }
  assert.equal(matches.length,1,b.id+' unmatched '+id);
  moves.delete(id);
  moves.set(matches[0],target);
 }
 const missing=[...moves.keys()].filter(id=>!positions.has(id));
 console.log(b.id,count,moves.size,'missing',missing.length,missing.slice(0,2));
 assert.equal(missing.length,0,b.id);
 const corrected = new Set(raw.v.map(v=>moves.has(key(v))?key(moves.get(key(v))):key(v)));
 for(const p of row.filter(p=>!p.fluid)){
  for(const sign of [-1,1]) assert(corrected.has(key([p.x+5,p.y+sign*95.677,172.384+87])),b.id);
 }
 patch[name] = [...moves].map(([id,y])=>[...id.split(',').map(Number),...y.map(x=>+x.toFixed(5))]);
 const start=source.indexOf('if(FCString::Strcmp(Key,TEXT("'+b.id+'"))==0){');
 assert(start>=0,b.id);
 const end=source.indexOf('\n}',start);
 let block=source.slice(start,end);
 for(const p of row.filter(p=>!p.fluid)){
  const line=block.split('\n').find(l=>l.includes('if(End==0 && Idx=='+p.j+')'));
  assert(line,b.id);
  const y=+p.y.toFixed(6);
  const updated=line.replace(/FVector\(([^,]+),[^,]+,100\)/,'FVector($1,'+y+',100)')
   .replace(/ BeltTrimScales\.Add\(Label,[^)]+\);/,'');
  block=block.replace(line,updated);
 }
 if(!block.includes('UseAuthoredInput') && !block.includes('PreserveInputSpacing'))
  block=block.replace(/\{(\r?\n)/,'{$1 PreserveInputSpacing = !End;$1');
 source=source.slice(0,start)+block+source.slice(end);
}
console.log({total,narrow,models:Object.keys(patch).length});
assert.equal(Object.keys(patch).length,20);
assert(!/End==0 .*BeltTrimScales/.test(source));
if(process.argv.includes('--write')){
 fs.writeFileSync(socketPath,source);
 fs.writeFileSync(path.join(__dirname,'intake_positions.json'),JSON.stringify(patch));
}

