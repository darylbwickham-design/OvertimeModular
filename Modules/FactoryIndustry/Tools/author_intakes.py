"""Apply the input-only vertex maps to private Factory Industry editor assets."""
import json
from math import floor
from pathlib import Path

import unreal as ue


def position_key(x, y, z):
    return tuple(floor(a * 100 + 0.5001) for a in (x, y, z))


def read_positions(mesh):
    _, positions, gaps = ue.GeometryScript_MeshQueries.get_all_vertex_positions(mesh, False)
    if gaps:
        raise ValueError("Unexpected gaps in the source mesh")
    return ue.GeometryScript_List.convert_vector_list_to_array(positions)


def prepare(name, rows):
    asset = ue.EditorAssetLibrary.load_asset('/FactoryIndustry/Works/' + name)
    if not asset:
        raise ValueError(f'Missing machine body {name}')
    mesh = ue.DynamicMesh()
    options = ue.GeometryScriptCopyMeshFromAssetOptions()
    options.apply_build_settings = False
    _, result = ue.GeometryScript_AssetUtils.copy_mesh_from_static_mesh(
        asset, mesh, options, ue.GeometryScriptMeshReadLOD())
    if result != ue.GeometryScriptOutcomePins.SUCCESS:
        raise ValueError(f'Cannot read {name}')
    vertices = read_positions(mesh)
    original = {tuple(row[:3]): row[3:] for row in rows}
    targets = {position_key(*v) for v in original.values()}
    indices = {}
    for index, v in enumerate(vertices):
        if v.x < 0:
            indices.setdefault(position_key(v.x, v.y, v.z), []).append(index)

    # Float32 positions can round to either adjacent hundredth of a cm.
    def resolve(key):
        if key in indices:
            return key
        x, y, z = key
        nearby = [(a, b, c) for a in range(x-1, x+2) for b in range(y-1, y+2)
                  for c in range(z-1, z+2) if (a, b, c) in indices]
        return nearby[0] if len(nearby) == 1 else None

    if all(resolve(key) is not None for key in targets):
        return None
    touched = set()
    for key, point in original.items():
        actual = resolve(key)
        if actual is None or actual in touched or point[0] >= 0:
            raise ValueError(f'{name} has unexpected input geometry at {key}')
        touched.add(actual)
        for index in indices[actual]:
            vertices[index] = ue.Vector(*point)
    data = ue.GeometryScript_List.convert_array_to_vector_list(vertices)
    ue.GeometryScript_MeshEdits.set_all_mesh_vertex_positions(mesh, data)
    updated = read_positions(mesh)
    if len(updated) != len(vertices) or any(
            position_key(a.x, a.y, a.z) != position_key(b.x, b.y, b.z)
            for a, b in zip(updated, vertices)):
        raise ValueError(f'Failed input geometry check for {name}')
    return asset, mesh


def apply_layout():
    maps = json.loads(Path(__file__).with_name('intake_positions.json').read_text())
    # Validate every source before saving any mesh. Retain the original UVs,
    # material slots, topology, collision settings and output coordinates.
    pending = [job for name, rows in maps.items() if (job := prepare(name, rows))]
    options = ue.GeometryScriptCopyMeshToAssetOptions()
    options.enable_recompute_tangents = True
    options.replace_materials = False
    for asset, mesh in pending:
        _, result = ue.GeometryScript_AssetUtils.copy_mesh_to_static_mesh(
            mesh, asset, options, ue.GeometryScriptMeshWriteLOD())
        if result != ue.GeometryScriptOutcomePins.SUCCESS or not ue.EditorAssetLibrary.save_loaded_asset(asset):
            raise ValueError(f'Cannot write {asset.get_name()}')
    ue.log(f'Factory Industry intake geometry verified: {len(maps)} bodies, {len(pending)} updated')


apply_layout()
