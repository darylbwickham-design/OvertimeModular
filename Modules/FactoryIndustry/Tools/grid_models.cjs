'use strict';
// Rebuild complete pieces from the original CAD routines. Match by triangle
// so a coincident point on a stationary component never moves with a port.
const fs=require('node:fs'), path=require('node:path'), assert=require('node:assert/strict');
const {art,buildings,design,early,home,original,faces,layout}=require('./grid_layout.cjs');
const M=art('mesh'), H=art('hardware'), {box,plate,cyl,place,X,Y,Z,PI,extract,sub,add,cross,dot,len}=M;
const out=path.join(home,'ModelQA'), rawDir=path.join(out,'Raw');
const key=v=>v.map(x=>Math.round(x*100+.0001)).join(',');
const triKey=a=>a.sort().join(';');
const rounded=v=>v.map(x=>+x.toFixed(5));
const bank=layout.bank;

function emit(b,slots,site,isBank){
 layout.bank=(model,s)=>model.id===b.id?slots.filter(p=>p.s===s):bank(model,s);
 try{
  return extract(()=>{
   if(isBank){
    for(const s of faces){
     const row=slots.filter(p=>p.s===s);
     const wet=row.filter(p=>p.fluid).length;
     H.bank(b,s,row.length-wet,wet);
     if(b.district && wet){
      const x=s*(b.l/2-234);
      for(const [j,p] of row.filter(p=>p.fluid).entries()){
       // Keep the upper risers inside the narrower service-deck envelope.
       // A common cast header under the roof feeds the outermost pipe.
       const y=p.pin&&b.id==='DPMechanicalAssembler'?Math.min(800,p.y):p.y, rise=480+17*(j%3);
       if(y!==p.y)box(x,(y+p.y)/2,339,80,p.y-y+62,48,2,6);
       M.pipe([[x,y,340],[x,y,rise],[s*416,y,rise],[s*416,y,308]],15,j%2?2:4);
       H.collar([x,y,431],Z,27,13,6,2);
      }
     }
     if(b.district && row.length>1){
      const x=s*(b.l/2-327),span=row[0].pin?row.length*400-96:row.length*275;
      box(x,0,190,67,span,287,1,7);
      box(x+2*s,0,302,74,span+8,36,b.id==='DPMechanicalAssembler'?8:6,3);
     }
    }
   }else if(site){
    // Each industrial bed sets its own manifold reach and riser bends.
    // Supply the new sockets when the bed hands off to its apron.
    art('district/foundations')({b,key:b.id.slice(2),controls(){},carrier(){},work(){},
     set site(value){this.apron={...value,sockets:slots};},get site(){return this.apron;}});
   }else{
    const group=({
     ...Object.fromEntries('Breaker Hearth Rollstand Toolbench Fittingtable Shaker Alloypot Gantry Castingwheel'.split(' ').map(id=>[id,'metal6'])),
     ...Object.fromEntries('Kiln Melttower Still Mixer Washdeck Cylindermill Settler Preheater Fractionator Reactor'.split(' ').map(id=>[id,'process6'])),
     ...Object.fromEntries('Cleanbench Wetassembly RidgeRotor HighMast Filler OilMill Accelerator Transmuter Imprinter'.split(' ').map(id=>[id,'field6'])),
     Boiler:'steam-foot',SteamTurbine:'steam-foot',Ropeway:'rope-foot'})[b.id];
    const i=buildings.indexOf(b);
    const lift=i>=19?204:[175,156,175,168,187,192,188,220,193,221,186,216,203,176,207,181,227][i]||0;
    art(group)(b,lift);
   }
  });
 }finally{layout.bank=bank;}
}

// The raised transfer tracks lie above the port caps. Translate each whole
// track and its animated cargo together. The skids use a separate crossfeed.
function shiftCarriers(d,old,after){
 const b=buildings.find(b=>b.id===d.id);
 const site=art('district/siting')(b);
 const sample=extract(()=>{
  const sockets=faces.map(s=>({s,x:s*d.length/2,y:0,fluid:false,yaw:s<0?180:0}));
  art('district/apron')({b,site:{...site,sockets},controls(){},carrier(){},work(){}},300,0);
 });
 const start=(m,s,y)=>{
  const first=extract(()=>box(s*(d.length/2-186),y,362,311,142,26,2,6)).v;
  const i=m.v.findIndex(v=>key(v)===key(first[0]));
  assert(i>=0&&first.every((p,j)=>key(m.v[i+j])===key(p)),d.id+' carrier boundary');
  return i;
 };
 const size=sample.v.length-start(sample,1,0);
 assert.equal(start(sample,-1,0)+size,start(sample,1,0));
 for(const s of faces){
  const ports=d.slots.filter(p=>p.s===s&&!p.fluid);
  if(ports.length<1) continue;
  const y=-137.5*(ports.length-1),dy=ports[0].y-y;
  if(!dy)continue;
  const first=start(old,s,y);
  for(let i=first;i<first+size;i++)after.v[i]=add(old.v[i],[0,dy,0]);
 }
}

function relayout(d,b,raw){
 const site=art('district/siting')(b), isBank=(b.district&&!site)||b.id==='MineHead';
 const before=emit(b,d.old,site,isBank), after=emit(b,d.slots,site,isBank);
 if(b.id==='Fittingtable'){
  // Recut the indexing comb underneath the rotor. Each old blade was
  // spaced at 274 cm, leaving the tips inside the new belt throats.
  const comb=wide=>extract(()=>{
   box(-615,0,24,262,wide?1480:1102,40,2,8);
   box(-565,0,327,151,wide?1479:1101,58,2,8);
   box(-460,0,388,236,1081,69,1,9);
   for(let i=-2;i<=2;i++){
    const y=wide?Math.max(-730,Math.min(730,i*400)):i*274;
    box(-608,y,173,203,17,287,2,6);
    box(-648,y,344,45,27,30,6,4);
   }
  });
  M.merge(before,comb(false));
  M.merge(after,comb(true));
 }
 // A tighter pipe bend may require a cast elbow instead of a sweep.
 // Compare complete faces if the number of pieces has changed.
 const variable=!isBank && (before.v.length!==after.v.length||before.tri.length!==after.tri.length);
 if(!isBank&&!variable){
  assert.equal(before.v.length,after.v.length,b.id+' topology');
  assert.equal(before.tri.length,after.tri.length,b.id+' triangles');
  if(site)shiftCarriers(d,before,after);
 }
 const originalKeys=raw.v.map(key), known=new Set(originalKeys);
 const cache=new Map();
 function resolve(v){
  const k=key(v);
  if(known.has(k))return k;
  if(cache.has(k))return cache.get(k);
  const [x,y,z]=k.split(',').map(Number);
  let best=null,dist=Infinity;
  for(let i=x-1;i<=x+1;i++)for(let j=y-1;j<=y+1;j++)for(let q=z-1;q<=z+1;q++){
   const t=i+','+j+','+q;
   if(!known.has(t))continue;
   const score=len(sub(v,[i/100,j/100,q/100]));
   if(score<dist){best=t;dist=score;}
  }
  assert(best,b.id+' missing '+k);
  cache.set(k,best);return best;
 }
 const remove=new Set(), addFaces=[];
 const identity=(mesh,t)=>triKey(t.map(i=>rounded(mesh.v[i]).join(',')));
 const kept=variable?new Set(after.tri.map(t=>identity(after,t))):null;
 const shared=new Set();
 for(const t of before.tri){
  if(variable){
   const k=identity(before,t);
   if(kept.has(k)){shared.add(k);continue;}
  }else if(!isBank && !t.some(i=>len(sub(before.v[i],after.v[i]))>.0001))continue;
  remove.add(triKey(t.map(i=>resolve(before.v[i]))));
  if(!isBank&&!variable) addFaces.push(t);
 }
 if(isBank)for(const t of after.tri)addFaces.push(t);
 if(variable)for(const t of after.tri)if(!shared.has(identity(after,t)))addFaces.push(t);
 const found=new Set();
 raw.tri=raw.tri.filter(t=>{
  const k=triKey(t.map(i=>originalKeys[i]));
  if(!remove.has(k))return true;
  found.add(k);return false;
 });
 if(found.size!==remove.size){
  const missing=[...remove].filter(k=>!found.has(k));
  throw Error(b.id+' missing '+missing.length+'/'+remove.size+' faces '+JSON.stringify(missing.slice(0,2)));
 }
 // Keep all artist-authored detail on the plant, including both UV sets.
 const result={v:[],n:[],uv:[],uv1:[],tri:[]};
 function insert(mesh,triangles,remap=false){
  const indices=new Map();
  function vertex(i){
   if(indices.has(i))return indices.get(i);
   const j=result.v.length;
   indices.set(i,j);
   let uv=mesh.uv[i];
   if(remap){
    const tag=Math.floor(uv[0]*8)+Math.floor(uv[1]*8)*8;
    const newTag=({8:2,9:6,10:3,11:4})[tag];
    if(newTag!==undefined)uv=[uv[0]+((newTag%8)-(tag%8))/8,uv[1]+((newTag>>3)-(tag>>3))/8];
   }
   result.v.push(rounded(mesh.v[i]));result.n.push(mesh.n[i]);
   result.uv.push(uv);result.uv1.push(mesh.uv1?.[i]||uv);
   return j;
  }
  for(const t of triangles)result.tri.push(t.map(vertex));
 }
 insert(raw,raw.tri);
 insert(after,addFaces,!b.district);
 const jacket=fascia(d,b,site,isBank);
 insert(jacket,jacket.tri);
 return [result,found.size,addFaces.length,jacket.tri.length];
}

function fascia(d,b,site,isBank){
 return extract(()=>{
  // End flanges for separate utility headers carry the same bolted straps
  // as the end panels. The level indicators and central isolator stay clear.
  for(const p of d.slots.filter(p=>p.yaw===90)){
   for(const a of faces){
    box(p.x+a*124,p.y-127,176,17,109,201,2,4);
    box(p.x+a*124,p.y-65,176,17,23,131,3,3);
    for(const z of [128,224])cyl([p.x+a*124,p.y-51,z],5,7,1,Y,6);
   }
  }
  for(const s of faces){
   const row=d.slots.filter(p=>p.s===s&&p.yaw!==90).sort((a,b)=>a.y-b.y);
   if(!row.length)continue;
   const span=row.at(-1).y-row[0].y;
   const hot=/Kiln|Hearth|Alloy|Furnace|Boiler/.test(b.id);
   const tint=hot?6:site?3:2;
   // Recessed crossmembers, independent folded skirts, return flanges
   // and bolted access panels. Nothing crosses an open belt or pipe bore.
   place([s*b.l/2,0,0],Z,s<0?PI:0,()=>{
    if(row.length>1&&!isBank){
     box(-172,0,23,110,span+250,18,2,4);
     box(-108,0,20,22,span+246,19,3,4);
    }
    for(let j=1;j<row.length;j++){
     const y=s*(row[j-1].y+row[j].y)/2;
     if(isBank){
      for(const sign of faces){
       box(-96,y+sign*51,163,138,52,257,2,6);
       box(-21,y+sign*51,164,15,47,241,1,4);
       for(const z of [60,270])cyl([-11,y+sign*51,z],5,7,3,X,6);
      }
      continue;
     }
     box(-160,y,156,120,126,264,1,10);
     box(-91,y,165,30,111,246,2,7);
     box(-71,y,163,15,89,204,1,4);
     for(const k of faces){
      box(-83,y+55*k,156,48,12,272,tint,3);
      for(const z of [54,263])cyl([-57,y+55*k,z],4.5,7,3,X,6);
     }
     for(let i=0;i<6;i++)box(-61,y,125+i*17,11,72,7,3,2);
     box(-96,y,294,119,130,16,tint,4);
     plate([-62,y,88],Y,Z,65,15,hot?24:32);
    }
    if(!isBank&&row.length===1&&!row[0].fluid){
     for(const a of faces){
      box(-79,a*149,64,108,24,73,2,4);
      box(-60,a*149,106,70,24,12,tint,2);
      cyl([-22,a*149,64],6,8,3,X,6);
     }
    }
   });
  }
 });
}

function check(d,m){
 const pts=new Set(m.v.map(key));
 for(const p of d.slots.filter(p=>!p.fluid)){
  for(const sign of faces) assert(pts.has(key([p.x-p.s*5,p.y+sign*95.677,259.384])),d.id+' rim '+p.y);
 }
 for(const [i,j,k] of m.tri){
  const normal=cross(sub(m.v[j],m.v[i]),sub(m.v[k],m.v[i]));
  assert(len(normal)>.0000001,d.id+' degenerate face '+[i,j,k]);
  assert(dot(normal,add(add(m.n[i],m.n[j]),m.n[k]))<0,d.id+' reversed face '+[i,j,k]+' @'+[m.v[i],m.v[j],m.v[k],m.n[i]]);
 }
 const bounds=M.bounds(m);
 assert(Math.max(-bounds.lo[1],bounds.hi[1])<=d.width/2+4,d.id+' width '+JSON.stringify(bounds));
 return bounds;
}

function build(b){
 const d=design(b);
 if(!d.slots.length)return;
 const raw=JSON.parse(fs.readFileSync(path.join(original,d.name+'.json')));
 const [m,removed,added,newTrim]=relayout(d,b,raw);
 const bounds=check(d,m);
 const info={name:d.name,id:b.id,removed,added,newTrim,vertices:m.v.length,triangles:m.tri.length,bounds};
 fs.writeFileSync(path.join(rawDir,d.name+'.json'),JSON.stringify(m));
 fs.writeFileSync(path.join(out,d.id+'.json'),JSON.stringify(info,null,2));
 console.log(b.id,removed,added,newTrim,m.tri.length);
}
const args=process.argv.slice(2);
for(const b of buildings.filter(b=>!b.field&&(args.includes(b.id)||args.includes(early.has(b.id)?'early':'later')))){
 try{build(b);}catch(e){console.error(b.id,e.message,e.stack.split('\n')[1]);process.exitCode=1;}
}


