'use strict';
const fs=require('node:fs'), path=require('node:path');
const {home,buildings,design,early,faces,art}=require('./grid_layout.cjs');
const {render}=art('studio'),{make,png}=art('finish');
const out=path.join(home,'ModelQA');
const args=process.argv.slice(2);
const selected=buildings.filter(b=>!b.field&&(args.includes(b.id)||args.includes(early.has(b.id)?'early':'later'))&&design(b).slots.length);
const renderViews=args.includes('--render');
const atlas=renderViews?make(false):null;
// Cross-section rays from outside a port to the back of its entry throat.
// Body meshes contain a closed backplate at 96.5 cm. Belts are recessed
// 100 cm to hide the junction; every sample must be clear to that plate.
function inspect(d,m){
 let blocked=0;
 for(const p of d.slots){
  const side=p.yaw===90;
  const sign=side?1:p.s;
  const dep=side?1:0,lat=1-dep;
  const depth=side?p.y:p.x,base=side?p.x:p.y;
  const band=p.fluid?35:75;
  const minZ=p.fluid?150:90,maxZ=p.fluid?210:235;
  const candidates=m.tri.filter(t=>{
   const a=m.v[t[0]],b=m.v[t[1]],c=m.v[t[2]];
   return Math.max(sign*a[dep],sign*b[dep],sign*c[dep])>sign*depth-(p.fluid?45:94)
    && Math.min(a[lat],b[lat],c[lat])<base+band&&Math.max(a[lat],b[lat],c[lat])>base-band
    && Math.min(a[2],b[2],c[2])<maxZ&&Math.max(a[2],b[2],c[2])>minZ;
  });
  let hits=0;
  for(let y=base-band+.15;y<base+band;y+=10)for(let z=minZ+.15;z<maxZ;z+=10){
   for(const [i,j,k] of candidates){
    const a=m.v[i],b=m.v[j],c=m.v[k], u=b[lat]-a[lat],v=c[lat]-a[lat],w=b[2]-a[2],r=c[2]-a[2];
    const det=u*r-v*w;
    if(Math.abs(det)<1e-9)continue;
    const s=((y-a[lat])*r-(z-a[2])*v)/det, t=((z-a[2])*u-(y-a[lat])*w)/det;
    if(s<0||t<0||s+t>1)continue;
    const x=a[dep]*(1-s-t)+b[dep]*s+c[dep]*t;
    if((depth-x)*sign<(p.fluid?45:94)){
     if(hits===0)console.log('Obstruction',d.id,p.pin,[x,y,z],i,j,k);
     hits++; break;
    }
   }
  }
  blocked+=hits;
 }
 return blocked;
}
const W=440,H=184,columns=2;
function sheet(group,pos){
 const img=Buffer.alloc(W*H*4*group.length*columns);
 for(let i=0;i<img.length;i+=4){img[i]=39;img[i+1]=47;img[i+2]=56;img[i+3]=255;}
 for(let row=0;row<group.length;row++){
  const b=group[row],d=design(b);
  const m=JSON.parse(fs.readFileSync(path.join(out,'Raw',d.name+'.json')));
  const blocked=inspect(d,m);
  if(blocked){console.log(d.id,blocked,'obstructed samples');process.exitCode=1;}
  if(!renderViews)continue;
  for(const [col,s] of faces.entries()){
   const view={v:[],n:[],uv:[],tri:[],atlas},ids=new Map();
   function take(i){
    if(!ids.has(i)){
     ids.set(i,view.v.length);view.v.push(m.v[i]);view.n.push(m.n[i]);view.uv.push(m.uv[i]);
    }
    return ids.get(i);
   }
   for(const tri of m.tri)if(tri.every(i=>m.v[i][2]<440&&s*m.v[i][0]>d.length/2-400))view.tri.push(tri.map(take));
   if(!view.v.length)continue;
   for(const sign of faces)view.v.push([s*d.length/2,sign*d.width/2,180]);
   const pixels=render(view,W,[s,-.13,.115],2,.93);
   for(let y=0;y<H;y++)for(let x=0;x<W;x++){
    const a=((y+(W-H)/2)*W+x)*4,b=((row*H+y)*W*columns+x+col*W)*4;
    for(let k=0;k<3;k++)img[b+k]=Math.round(img[b+k]+(pixels[a+k]-img[b+k])*pixels[a+3]/255);
   }
  }
 }
 if(renderViews){
  const name=group[0].id+'-ports.png';
  fs.writeFileSync(path.join(out,name),png(W*columns,H*group.length,img));
  console.log(name,group.map(b=>b.id).join(' '));
 }
}
for(let i=0;i<selected.length;i+=5)sheet(selected.slice(i,i+5),i);
console.log('Inspected',selected.length,'machines');
