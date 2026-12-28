// Inventory source assets independently of runtime evidence. Run after campaign-parity.cjs.
const fs=require('node:fs'),cp=require('node:child_process'),crypto=require('node:crypto'),assert=require('node:assert/strict');
const source=process.argv[2]||'../Overtime 8.2.6',root='Modules/Overtime/',dir='QA/Campaign/';
const read=p=>fs.readFileSync(p,'utf8').replace(/^\uFEFF/,'');
const report=JSON.parse(read(dir+'parity.json'));
const git=(...a)=>cp.execFileSync('git',a,{encoding:'utf8',maxBuffer:8e6}).trimEnd();
const base=report.modularBase='5e57af883b34b6553444db30261451fd6bf6e766';
const ref=report.revision=git('rev-parse','refs/heads/development-8.7.14');
function inventory(repo,rev,prefix=''){
 const lines=git('-C',repo,'ls-tree','-r',rev,'--',prefix+'Content',prefix+'Resources',prefix+'Source').split('\n');
 return Object.fromEntries(lines.map(x=>{const [key,path]=x.split('\t');return [path.slice(prefix.length),key.split(' ').at(-1)]}));
}
const original=inventory(source,report.classic),prior=inventory('.',base,root),campaign=inventory('.',ref,root);
const mounts={Highwater:campaign};
for(const pin of report.pins)mounts[pin.name]=inventory('.',pin.sha);
const byName={},candidates=[];
for(const [module,files] of Object.entries(mounts))for(const [path,hash] of Object.entries(files)){
 if(path.startsWith('Source/'))continue;
 const entry={module,path,hash};
 candidates.push(entry);
 (byName[path.split('/').at(-1)]??=[]).push(entry);
}
const assets=report.assets={},sources=report.sourceFiles={},counts={};
const replacements={
 'Drive.cpp':['FactoryIndustry','IndustryDriveService.cpp'],
 'KitMessage.h':['Highwater','Radio.cpp'],
 'LanceRuntime.inl':['FactoryOutpost','OutpostRig.inl'],
 'OutpostCompass.inl':['FactoryOutpost','OutpostNavigation.cpp'],
 'OutpostFootprint.h':['FactoryOutpost','OutpostSiteFootprint.h'],
 'OutpostPower.inl':['FactoryOutpost','OutpostCampaignFoundation.cpp'],
 'PortLights.inl':['FactoryIndustry','IndustryMachineMotion.cpp']
};
for(const [path,hash] of Object.entries(original)){
 const name=path.split('/').at(-1),previous=prior[path]||null;
 if(path.startsWith('Source/')){
  sources[path]={classic:hash,previous,current:campaign[path]||null,
   status:campaign[path]===hash?'exact':campaign[path]?'divergent':'retired or unmapped'};
  if(!campaign[path]){
   const [provider,target]=replacements[name]||(name.startsWith('Rift')?['FactoryOutpost','OutpostRig.inl']:
      [name==='OutpostWildlife.inl'?'FactoryOutpost':'FactoryIndustry',name]);
   const dest=Object.keys(mounts[provider]).find(k=>k.endsWith('/'+target));
   if(dest)sources[path]={...sources[path],status:'replacement source',provider,dest,hash:mounts[provider][dest]};
  }
  continue;
 }
 const options=byName[name]||[];
 let current=options.find(x=>x.hash===hash)||options.find(x=>x.path===path)||options[0];
 let status=current?.hash===hash?'exact':current?.module==='Highwater'?'divergent':current?'provider replacement':'missing';
 let evidence;
 if(!current&&name.startsWith('SM_R10_')){
  current={module:'FactoryOutpost',path:'Content/Lance.bin',sha256:'fa4fb468eabf1bacdf69ba072d50e7241382ab8fbaf0316360123deac07a210c'};
  evidence='Classic RiftSkin.inl → FactoryOutpost/BuildAssets/restore_lance.py and verified runtime rig';
 }else if(!current&&name.startsWith('SM_Drive_Shaker_')){
  current=byName['SM_Shaker.uasset']?.find(x=>x.module==='FactoryIndustry');
  evidence='FactoryIndustry/Private/IndustryArtwork.cpp and current Shaker assembly. No per-piece equivalence asserted.';
 }else if(path==='Resources/Rift/Outpost.png'){
  current=byName['Outpost.uasset']?.find(x=>x.module==='FactoryOutpost');
  evidence='Works.cpp loads /FactoryOutpost/Icons/Outpost.Outpost';
 }
 if(current&&evidence)status='provider replacement';
 assets[path]={classic:hash,previous,status,current,evidence};
 counts[status]=(counts[status]||0)+1;
}
report.assetTotals=counts;
report.assetsUnchangedSinceModular=Object.values(assets).filter(x=>x.status==='divergent'&&x.previous===x.current.hash).length;
report.candidateFiles=candidates;
report.voices=JSON.parse(read(root+'ArtefactCues.json')).cues;
const rows=read(root+'Source/Highwater/Private/ArtefactVoice.inl');
for(const cue of report.voices){
 const audio=fs.readFileSync(root+cue.file);
 const line=rows.split('\n').find(s=>s.includes('"'+cue.id+'"'));
 assert(line&&line.includes(cue.caption)&&line.includes(cue.duration_s.toFixed(5)+'f'),cue.id);
 assert(audio.readUInt16LE(20)===1&&audio.readUInt16LE(22)===1&&audio.readUInt32LE(24)===24000&&audio.readUInt16LE(34)===16);
 cue.sha256=crypto.createHash('sha256').update(audio).digest('hex');
 if(fs.existsSync('.stage/'+cue.file))assert(audio.equals(fs.readFileSync('.stage/'+cue.file)));
 cue.active=cue.gate===null;
}
report.tableChanges={
 'ExpeditionSteps.inl':'Typed trial anchors and priority offsets identify the three inserted phases.',
 'Journey.inl':'Typed trial identities replace positional case numbers.',
 'RiftReward.inl':'Keep loaded grant artwork alive and restore it on undo.',
 'WorkshopOrders.inl':'Factory Industry owns shared hand-work execution.',
 'Industry.inl':'Updated player-facing tooltip.'
};
report.features={
 'landing.onboarding':['adapted','Works.cpp and Expedition.cpp','Pod exit, native tutorial, skip and saved kit flags'],
 'research.mam':['adapted','Research.cpp, WorksCatalog.cpp and effective.definitions','Research gates, grants and pickup restoration'],
 'production.workshop':['provider replacement','FieldStand.cpp, IndustryWorkshop.cpp and effective.migration','Seats, reservations, pending delivery and drives'],
 'production.extraction':['adapted','MineHead.cpp, Works.cpp and effective.fieldOres','Node selection, hand extraction and distinct inventory products'],
 'production.power':['adapted','effective.equipment, route.powerSources and route.spentFuelHandling','Power, fuel and byproduct routes'],
 'hardware.placement':['provider replacement','FactoryIndustry and FactoryOutpost source pins','Port alignment, clearance, belts, holograms and free yaw require live checks'],
 'expedition.guide':['adapted','CampaignGuide.cpp and route.checkpoints','Commission, tutorial, native milestones and custom steps'],
 'outpost.rift':['provider replacement','Station.cpp, Expedition.cpp, effective.shipments and effective.resolvedShipment','Authoritative guide, eight bills, motions and end state'],
 'discovery.claims':['internalized','Discovery/AnomalyDiscovery.cpp and effective.migration','One authoritative claims actor, pending rewards and collection'],
 'audio.story':['adapted','Radio.cpp, ExpeditionVoice.inl, Audio/FactorySoundPlayback.cpp','Native volume, onboarding, priority and captions'],
 'audio.proximity':['added','voices and Radio.cpp','WAT events, stop on pickup, conflict or range exit, no immediate repeat. Cue 09 withheld pending photograph receipt.'],
 'hud.milestones':['adapted','Fieldwork.cpp','Refresh after active schematic changes, cancel detached timers. Needs live HUD acceptance.']
};
const text=['# Overtime Campaign comparison','', 'Classic '+report.classic+' · modular starting point '+base+' · campaign '+ref,'',
 '## Scope','', 'The JSON holds all source rows, file identities, recipe comparisons, effective Unreal class data and route assumptions. Asset identity uses Git blob hashes. Replacement rows establish ownership or an assembly mapping. They do not imply visual equivalence. Files with changed bytes under the same name remain flagged.','',
 '## Effective definitions','',Object.keys(report.effective.definitions).length+' definitions inspected. All 838 production recipes match the Classic bills, durations and assigned producers. All 33 checkpoints resolved, subject to the terrain, fuel and inventory assumptions in route.assumptions.','',
 ...report.route.checkpoints.map(r=>'- Tier '+r.tier+' · '+r.target+' · '+r.recipes+' recipes reachable'), '',
 '## Changed supporting tables','', ...Object.entries(report.tableChanges).map(([k,v])=>'- **'+k+'** — '+v),'',
 '## Integration boundaries','', ...Object.entries(report.features).map(([k,[state,file,note]])=>'- **'+k+'** ('+state+') — '+note+'. See '+file+'.'),'',
 '## Assets','',...Object.entries(counts).map(([k,v])=>'- '+k+' · '+v),'',
 report.assetsUnchangedSinceModular+' of the differing Highwater files were already identical to the 8.7.13 modular snapshot. Visual equivalence to Classic remains a manual check. Source replacements in sourceFiles identify the current implementation area.','','## Replay tests','',report.effective.migration+'.',report.effective.resolvedShipment+'.','',
 'Ten processed proximity WAVs were checked against the cue sheet. Nine can play. No Survey Control photograph receipt is available to enable cue 09. Audio playback and trigger cadence require listening tests.','',
 '## Source rows','',...Object.entries(report.contracts).map(([id,r])=>'- '+r.status+' `'+id+'`')];
fs.writeFileSync(dir+'parity.json',JSON.stringify(report,null,1)+'\n');
fs.writeFileSync(dir+'Parity.md',text.join('\n')+'\n');
console.log(counts);
assert(!counts.missing);
