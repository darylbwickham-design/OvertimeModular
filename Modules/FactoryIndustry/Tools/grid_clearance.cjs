'use strict';
// Preserve the existing moving-part envelopes and add every new upper
// panel, pipe bend and shifted transfer track. Never round a base inwards.
const fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict');
const {buildings,design,home,early}=require('./grid_layout.cjs');
const root=path.join(home,'ModelQA');
const volumes=fs.readFileSync(path.join(home,'baseline-043/FactoryIndustry/Source/FactoryIndustry/Private/WorksVolumes.inl'),'utf8');
function revised(d){
 const header='if(FCString::Strcmp(Key,TEXT("'+d.id+'"))==0){';
 const start=volumes.indexOf(header);
 assert(start>=0,d.id);
 const block=volumes.slice(start,volumes.indexOf('\n}',start));
 const boxes=Array.from(block.matchAll(/Add\(([^)]+)\);/g),m=>m[1].split(',').map(Number));
 const m=JSON.parse(fs.readFileSync(path.join(root,'Raw',d.name+'.json')));
 const updated=boxes.map(b=>b.slice());
 for(const [i,j,k] of m.tri){
  const a=m.v[i],b=m.v[j],c=m.v[k];
  const lo=Math.min(a[2],b[2],c[2])-4,hi=Math.max(a[2],b[2],c[2])+4;
  if(hi<401)continue;
  for(let q=1;q<updated.length;q++){
   const box=updated[q];
   if(hi<box[2]||lo>box[5])continue;
   for(const axis of [0,1]){
    const max=(axis?d.width:d.length)/2-4;
    box[axis]=Math.max(-max,Math.min(box[axis],Math.floor(Math.min(a[axis],b[axis],c[axis]))-4));
    box[axis+3]=Math.min(max,Math.max(box[axis+3],Math.ceil(Math.max(a[axis],b[axis],c[axis]))+4));
   }
  }
 }
 updated[0][1]=4-d.width/2;updated[0][4]=d.width/2-4;
 for(const [i,box] of updated.entries()){
  if(i>0&&box.join()!==boxes[i].join())console.log(d.id,i,boxes[i].join(),'->',box.join(),early.has(d.id)?'early':'');
 }
 return updated;
}
const report={};
for(const b of buildings.filter(b=>!b.field)){
 const d=design(b);
 if(d.slots.length)report[b.id]=revised(d);
}
fs.writeFileSync(path.join(root,'clearance.json'),JSON.stringify(report,null,1)+'\n');
