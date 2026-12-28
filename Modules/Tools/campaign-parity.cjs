// Run from repository root after staging the pinned provider trees.
const fs=require('node:fs'), cp=require('node:child_process'), crypto=require('node:crypto'), assert=require('node:assert/strict');
const root='Modules/Overtime/', dir='Source/Highwater/Private/', sdk='.stage/sdk/Mods/';
const classic=process.argv[2]||'../Overtime 8.2.6', tag='e031c01ca17ce8fbae11e83bf51c296d13fef128';
const git=(...a)=>cp.execFileSync('git',a,{encoding:'utf8',maxBuffer:32e6}).trimEnd();
const read=p=>fs.readFileSync(p,'utf8').replaceAll('\r','').trimEnd();
const baseline=f=>git('-C',classic,'show',tag+':'+dir+f).replaceAll('\r','');
const pins=JSON.parse(read('MODULE-REPOS.json'));
const items=JSON.parse(git('show',pins.find(p=>p.name==='FactoryParts').sha+':Developer/items.json')).items;
const legacy={}, names={};
for(const i of items){
 const key='U'+i.legacy.split('.')[1],kind='U'+i.classPath.split('.')[1];
 names[key]=names[kind]=i.id;legacy[kind]=key;
}
const bindings=Object.fromEntries([...read(root+dir+'CampaignRecipeBindings.inl').matchAll(/IndustryBindings.Add\(TEXT\("([^"]+)"\),(\w+)/g)].map(m=>[m[1],names[m[2]]||m[2]]));
for(const i of items)bindings[i.alias||i.id]=i.id;
const contracts={}, fixtures={}, findings=[];
function add(key,a,b,from){
 assert(!contracts[key],key);
 const status=a==null?'added':b==null?'missing':JSON.stringify(a)===JSON.stringify(b)?'exact':'divergent';
 contracts[key]={status,from,classic:a,current:b};
 if(status==='missing'||status==='divergent')findings.push(key);
}
const catalogue=baseline('WorksCatalog.cpp'), current=read(root+dir+'WorksCatalog.cpp');
const ingredients=s=>[...s.matchAll(/FItemAmount\((\w+)(?:::StaticClass\(\))?,\s*(\d+)\)/g)].map(([,k,v])=>[names[k]||k,+v]);
const industry=sdk+'FactoryIndustry/Source/FactoryIndustry/Private/';
for(const line of read(industry+'IndustryEquipmentValues.inl').split('\n')){
 const id=line.match(/TEXT\("(\w+)"\)/)[1], data=line.split('"), ').at(-1).split(', ').map(Number);
 fixtures['AHWPlant'+id]={powerMW:data[3],ports:data.slice(4,8)};
}
const def=fs.existsSync(root+dir+'CampaignRecipes.inl')?read(root+dir+'CampaignRecipes.inl'):read(industry+'IndustryRecipeValues.inl');
const recipes={};
for(const m of def.matchAll(/\{TEXT\("FactoryIndustry.Recipe.(\w+)"\),TEXT\("(.*?)"\),\{(.*?)\}(?<=\}\}),\{(?=\{|})(.*?)\},([\d.]+)f,\{(.*?)\}\},/g)){
 const [,id,title,needs,goods,seconds,producers]=m;
 const amounts=s=>[...s.matchAll(/\{TEXT\("([^"]+)"\),(\d+)\}/g)].map(([,k,n])=>[bindings[k]||k,+n]);
 assert(!recipes[id],id);
 recipes[id]={title,inputs:amounts(needs),outputs:amounts(goods),seconds:+seconds,producers:[...producers.matchAll(/TEXT\("([^"]+)"\)/g)].map(x=>bindings[x[1]]||x[1])};
}
const variants=new Set();
for(const m of catalogue.matchAll(/GetMutableDefault<UHWMake(\w+)>\(\)->Setup\(TEXT\("(.*?)"\),\{(.*?)\},\{(.*?)\},([\d.]+)f?,(.*)\);/g)){
 const [,id,title,a,b,t,p]=m;variants.add(id);
 add('recipe.'+id,{title,inputs:ingredients(a),outputs:ingredients(b),seconds:+t,producers:[...p.matchAll(/(AHWPlant\w+)::/g)].map(m=>m[1])},recipes[id],'WorksCatalog.cpp → CampaignRecipes.inl');
}
assert.equal(variants.size,838);assert.equal(Object.keys(recipes).length,838);
const norm=s=>s.replace(/\bUFP(?:Material|Product)_\w+/g,c=>legacy[c]||c).replaceAll('::StaticClass()','').replace(/\s+/g,' ').trim();
function rows(source){
 const result={};
 for(const line of source.split('\n')){
  const m=line.match(/GetMutableDefault<(UHW\w+)>\(\)->Setup\((.+)\);/)||line.match(/StockChanges\.(\w+)\(TEXT\("([^"]+)"\)(.*)\);/);
  if(!m||/^UHW(Make|Product|Part|Cassiterite)/.test(m[1]))continue;
  const k=(m[3]!==undefined?'native.'+m[1]+'.'+m[2]:m[1]);
  result[k]=norm(m[3]??m[2]);
 }
 return result;
}
const before=rows(catalogue),after=rows(current);
for(const k of new Set([...Object.keys(before),...Object.keys(after)]))add('definition.'+k,before[k],after[k],'WorksCatalog.cpp');
for(const f of ['ExpeditionSteps.inl','ExpeditionVoice.inl','WorksVoice.inl','RiftTiers.inl','RiftReward.inl','Journey.inl','WorksRoutes.inl','WorkshopOrders.inl','Industry.inl','Dispatch.inl']){
 add('table.'+f,norm(baseline(f)),norm(read(root+dir+f)),f);
}
const hardwareIssues=[];
for(const [id,r] of Object.entries(recipes)){
 assert(r.seconds>0&&r.outputs.length&&r.producers.length,id);
 const need=[0,0,0,0];
 for(const [side,amounts] of [r.inputs,r.outputs].entries())for(const [item,n] of amounts){
  assert(item&&n>0,id);
  const form=items.find(i=>i.id===item)?.form;
  const pipe=form?form!=='SOLID':/Water|Crudeoil|NitrogenGas/.test(item);
  need[side+(pipe?2:0)]++;
 }
 for(const p of r.producers){
  const machine=fixtures[p];
  if(!machine||(!p.startsWith('AHWPlantField')&&need.some((n,i)=>n>machine.ports[i])))hardwareIssues.push({id,p,need,machine});
 }
}
const report={classic:tag,pins,items,fixtures,portOrder:['beltIn','beltOut','pipeIn','pipeOut'],contracts,hardwareIssues,findings};
if(fs.existsSync('.stage/capture/route.json')){
 const capture=report.effective=JSON.parse(read('.stage/capture/effective.json'));
 report.route=JSON.parse(read('.stage/capture/route.json'));
 const native={BaseCrudeoil:'Desc_LiquidOil_C',BaseWater:'Desc_Water_C',BaseHardDrive:'Desc_HardDrive_C'};
 for(const [id,recipe] of Object.entries(recipes)){
  const path='/Script/Highwater.HWMake'+id;
  const cdo=capture.definitions[path];
  assert(cdo&&cdo.kind==='recipe',id);
  assert.equal(cdo.seconds,recipe.seconds,id);
  assert.deepEqual(cdo.producers.map(p=>'A'+p.split('.').at(-1)).sort(),[...recipe.producers].sort(),id);
  for(const [expected,actual] of [[recipe.inputs,cdo.ingredients],[recipe.outputs,cdo.products]]){
   assert.equal(expected.length,actual.length,id);
   for(const [i,[key,n]] of expected.entries()){
    const part=items.find(x=>x.id===key), row=actual[i];
    if(part){
     assert.equal(row.item,part.classPath,id);
     assert.equal(row.form,{SOLID:1,LIQUID:2,GAS:3}[part.form],id);
    }else assert.equal(row.item.split('.').at(-1),native[key]||key.replace(/^Base/,''),id);
    assert.equal(row.amount,n,id);
   }
  }
  contracts['recipe.'+id].effective=path;
 }
 assert.equal(report.route.checkpoints.length,33);
 assert(report.route.checkpoints.every(r=>!r.missing.length&&!r.unbought.length));
 const sphere='/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C';
 const assembly=baseline('Expedition.cpp'), trials=baseline('Journey.inl').split('default:return')[0];
 const payments={};
 function compareBill(id,line,actual,file){
  const expected={[sphere]:1};
  for(const [,key,n] of line.matchAll(/(UHW\w+)::StaticClass\(\),\s*(\d+)/g)){
   const item=items.find(i=>i.legacy==='/Script/Highwater.'+key.slice(1));
   assert(item,key);
   expected[item.classPath]=Number(n);
  }
  const effective=Object.fromEntries(actual.map(x=>[x.item,x.amount]));
  assert.equal(Object.keys(effective).length,actual.length,id);
  assert.deepEqual(effective,expected,id);
  payments[id]={status:'exact',from:file,classicAsParts:expected,effective};
 }
 const commission=assembly.split('GetMutableDefault<UHWRiftCommission>()->Setup(')[1].split(');')[0];
 assert(commission.includes('{Sphere,1}'));
 compareBill('Highwater.Commission',commission,capture.definitions['/Script/Highwater.HWRiftCommission'].cost,'Expedition.cpp');
 const slots=[1,2,3,20,4,24,26,5];
 for(const [i,slot] of slots.entries()){
  const native=slot<6, entry=capture.shipments[i];
  const line=(native?catalogue:trials).split('\n').find(x=>x.includes(native?'AdaptPhase('+slot+',':'case '+slot+':'));
  assert(line,entry.id);
  compareBill(entry.id,line,entry.bill,native?'WorksCatalog.cpp and Expedition.cpp':'Journey.inl and Expedition.cpp');
  Object.assign(payments[entry.id],{movement:entry.movement,terminal:entry.ending,slot});
 }
 report.payments=payments;
}
const totals={};for(const x of Object.values(contracts))totals[x.status]=(totals[x.status]||0)+1;
console.log({totals,issues:hardwareIssues.length,examples:hardwareIssues.slice(0,2),findings:findings.slice(0,10)});
fs.mkdirSync('QA/Campaign',{recursive:true});
fs.writeFileSync('QA/Campaign/parity.json',JSON.stringify(report,null,1)+'\n');
fs.writeFileSync('QA/Campaign/Parity.md','# Classic 8.2.6 source comparison\n\n'+
 'Classic '+tag+'. Source comparisons cover authored data. No runtime result is implied. See parity.json for each side, item forms, producer power and port counts.\n\n'+
 Object.entries(totals).map(([k,v])=>k+' '+v).join(' · ')+' · incompatible routes '+hardwareIssues.length+'\n\n'+
 Object.entries(contracts).map(([id,r])=>'- '+r.status+' `'+id+'`').join('\n')+'\n');
if(hardwareIssues.length||findings.some(k=>k.startsWith('recipe.')))process.exitCode=1;
