"""Build a private subset of the Industry bodies using both original UV sets."""
import hashlib
import json
import os
from pathlib import Path

import unreal as u

base = Path(__file__).resolve().parents[3]
project = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
work = base / "IndustryGrid/ModelQA"
assert project == (base.parent / "tmp/FitSDK").resolve()
library = u.EditorAssetLibrary
editor = u.get_editor_subsystem(u.StaticMeshEditorSubsystem) or u.get_default_object(u.StaticMeshEditorSubsystem)


def update(name):
    package = "/FactoryIndustry/Works/" + name
    asset = library.load_asset(package)
    if not asset:
        raise ValueError("Missing asset " + name)
    target = project / "Mods/FactoryIndustry/Content/Works" / (name + ".uasset")
    if target.resolve() != target or target.stat().st_nlink != 1:
        raise ValueError("Shared asset " + name)
    data = (work / "Raw" / (name + ".json")).read_bytes()
    spec = json.loads(data)
    material = asset.get_material(0)
    lods = editor.get_lod_count(asset)
    body = asset.get_editor_property("body_setup")
    trace = body.get_editor_property("collision_trace_flag")
    buffers = u.GeometryScriptSimpleMeshBuffers()
    buffers.vertices = [u.Vector(*p) for p in spec["v"]]
    buffers.triangles = [u.IntVector(*p) for p in spec["tri"]]
    buffers.normals = [u.Vector(*p) for p in spec["n"]]
    buffers.uv0 = [u.Vector2D(*p) for p in spec["uv"]]
    buffers.uv1 = [u.Vector2D(*p) for p in spec["uv1"]]
    mesh = u.DynamicMesh()
    u.GeometryScript_MeshEdits.append_buffers_to_mesh(mesh, buffers)
    count = mesh.get_triangle_count()
    if count != len(spec["tri"]):
        raise ValueError(f"{name}: {count} vs {len(spec['tri'])} triangles")
    options = u.GeometryScriptCopyMeshToAssetOptions()
    options.enable_recompute_tangents = True
    options.replace_materials = False
    _, status = u.GeometryScript_AssetUtils.copy_mesh_to_static_mesh(
        mesh, asset, options, u.GeometryScriptMeshWriteLOD())
    if status != u.GeometryScriptOutcomePins.SUCCESS:
        raise ValueError("Cannot update " + name)
    if editor.get_lod_count(asset) != lods or asset.get_material(0) != material:
        raise ValueError("LOD or material mismatch " + name)
    if asset.get_editor_property("body_setup").get_editor_property("collision_trace_flag") != trace:
        raise ValueError("Collision mismatch " + name)
    if not library.save_loaded_asset(asset, False):
        raise ValueError("Cannot save " + name)
    record = {"model":hashlib.sha256(data).hexdigest(),"asset":hashlib.sha256(target.read_bytes()).hexdigest(),
              "triangles":count,"lods":lods,"material":material.get_path_name(),"collision":str(trace)}
    (work / (name + ".saved.json")).write_text(json.dumps(record,indent=2))
    u.log(f"Grid model saved {name} {count} triangles {lods} LODs")


for number, body_name in enumerate(os.environ["FI_GRID_BODIES"].split(","), 1):
    update(body_name)
    if number % 4 == 0:
        u.SystemLibrary.collect_garbage()
u.log("Industry grid batch complete")
