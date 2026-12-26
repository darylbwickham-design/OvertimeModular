'use strict';
// Offline review of the actual rebuilt LOD0, including static machine
// fittings and home poses of the moving components from WorksMotion.
const fs=require('node:fs'),path=require('node:path');
const {art,home,original,source,design,buildings}=require('./grid_layout.cjs');
const {sub,add,mul,cross,merge,spin,Z}=art('mesh'),{make,png}=art('finish'),{render}=art('studio');
const dir=path.join(home,'ModelQA');
const motion=fs.readFileSync(path.join(source,'WorksMotion.inl'),'utf8').split('\n');
const tracks=fs.readFileSync(path.join(source,'WorksTracks.inl'),'utf8').split('\n');
const atlas=make(false);
function part(m,name,f,norm){
 const file=path.join(original,'SM_'+name+'.json');
 if(!fs.existsSync(file))throw new Error(name);
 const p=JSON.parse(fs.readFileSync(file));
 p.v=p.v.map(f);p.n=p.n.map(norm);
 merge(m,p);
}
const requested=process.argv.slice(2);
const catalog=requested.includes('--catalog');
const selected=catalog?buildings.filter(b=>!b.field&&design(b).slots.length).map(b=>b.id):requested;
for(const id of selected){
 const file=path.join(dir,id+'-assembled.png');
 const back=path.join(dir,id+'-rear.png');
 if(catalog&&fs.existsSync(file)&&fs.existsSync(back))continue;
 const d=design(buildings.find(b=>b.id===id));
 const m=JSON.parse(fs.readFileSync(path.join(dir,'Raw',d.name+'.json')));
 m.atlas=atlas;
 for(const line of motion.filter(line=>line.startsWith('{TEXT("'+id+'")'))){
  const [,model,anchor,kind,first,hardware]=line.match(/TEXT\("\w+"\), TEXT\("(\w+)"\), FVector\(([^)]+)\), (\d+), (\d+), .*?, (true|false), TEXT/);
  const base=anchor.split(',').map(Number);
  if(+kind===40&&hardware==='false')continue;
  if([25,28,34].includes(+kind))continue;
  if([2,4].includes(+kind)){
   part(m,+kind===2?'FieldLens':'FieldGauge',p=>add(p,base),n=>n);
   if(+kind===2)continue;
  }
  const t=tracks[+first+1].match(/-?\d+/g).map(Number);
  if(+kind===4){
   part(m,model,p=>add(p,add(base,[0,-6,0])),n=>n);continue;
  }
  const loc=add(base,mul(t.slice(0,3),1/32));
  const q=mul(t.slice(3,6),1/32767),w=t[6]/32767;
  const rotate=p=>add(p,mul(cross(q,add(cross(q,p),mul(p,w))),2));
  part(m,model,p=>add(loc,rotate(p.map((v,i)=>v*t[7+i]/4096))),rotate);
 }
 for(const port of d.slots){
  const theta=port.yaw*Math.PI/180;
  const rotate=v=>spin(v,Z,theta);
  const anchor=add(port.pin,rotate([port.trim,0,0]));
  for(const name of port.fluid?['FieldSeal','Port5Collar']:['FieldGuide','Port5Lining']){
   part(m,name,p=>add(anchor,rotate(p)),rotate);
  }
 }
 const w=760;
 if(!catalog||!fs.existsSync(file))fs.writeFileSync(file,png(w,w,render(m,w,[-1.7,-.98,.73],2,.931)));
 if(catalog)fs.writeFileSync(back,png(w,w,render(m,w,[1.7,.98,.73],2,.931)));
 console.log(id,m.tri.length);
}
