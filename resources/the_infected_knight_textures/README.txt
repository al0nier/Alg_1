Extracted from the_infected_knight.glb

Five materials, four textures each. Material order in GLB:
0 head / face
1 armor
2 arms / boots
3 body
4 virus / knife

Raylib direct support: LoadModel() can load the mesh, but this file uses KHR_materials_pbrSpecularGlossiness. The built-in GLTF loader does not assign diffuse images from that workflow automatically. Attach each *_diffuse.jpg to a model material's MATERIAL_MAP_ALBEDO slot manually. In raylib's GLTF loader, the model material array typically has a default material at index 0, with the GLB's five materials at indices 1..5.

Normal / occlusion / specular_glossiness require compatible shaders and/or PBR conversion; simply attaching maps will not enable all visual effects with the default shader.
