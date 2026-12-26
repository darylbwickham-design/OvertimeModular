"""Enable the Nanite shader permutation on the source Highwater strata material."""

import unreal


path = '/Highwater/Works/M_HWStrata'
registry = unreal.AssetRegistryHelpers.get_asset_registry()
registry.scan_paths_synchronous(['/Highwater/Works'], True)
material = unreal.load_object(None, path + '.M_HWStrata')
if not isinstance(material, unreal.Material):
    raise RuntimeError(f'Expected an editable material at {path}')
material.set_editor_property('used_with_nanite', True)
unreal.MaterialEditingLibrary.recompile_material(material)
if not material.get_editor_property('used_with_nanite'):
    raise RuntimeError('Nanite usage did not apply')
if not unreal.EditorAssetLibrary.save_loaded_asset(material, only_if_is_dirty=False):
    raise RuntimeError(f'Could not save {path}')
unreal.log('Highwater strata Nanite usage saved')
