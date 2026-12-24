from pathlib import Path
import subprocess, json
root=Path(__file__).resolve().parents[4]
work=root/'tmp/OTDrill'
art=work/'Mods/Highwater'
cooked=art/'Saved/Cooked/Windows'
metadata=cooked/'FactoryGame/Mods/Highwater/Metadata'
out=root/'tmp/OutpostDrill'
out.mkdir(exist_ok=True)
assets=set(json.loads((work/'meshes.json').read_text()))-{'M_OutpostPaint','M_OutpostTravel'}
rsp=out/'drill.rsp'
rows=[r for r in (work/'rift.rsp').read_text().splitlines() if Path(r.split('"')[1]).stem in assets]
assert {Path(r.split('"')[1]).stem for r in rows}==assets
rsp.write_text('\n'.join(rows)+'\n')
cmd=out/'drill.io'
base='HighwaterDrillFactoryGame-Windows'
toc=out/(base+'.utoc')
cmd.write_text(f'-Output="{toc}" -ContainerName={base} -ResponseFile="{rsp}"\n')
subprocess.run(['D:/UECSS87/Engine/Binaries/Win64/UnrealPak.exe',f"-CreateDLCContainer={art/'Highwater.uplugin'}",f"-PackageStoreManifest={metadata/'packagestore.manifest'}",f"-CookedDirectory={cooked}",f"-ScriptObjects={metadata/'scriptobjects.bin'}",f"-Commands={cmd}",f"-BasedOnReleaseVersionPath={work/'Releases/HWBase/Windows'}","-compressionformats=Oodle","-compressmethod=Kraken","-compresslevel=4","-WriteBackMetadataToAssetRegistry=Disabled"],check=True)
data=toc.read_bytes()
assert all(x.encode() in data for x in assets) and b'M_Outpost' not in data
