# Master Roadmap

> Living plan. Update priorities as implementation and learning progress.

## Current focus: complete the reusable mesh path

- [ ] Implement and validate the primitive generators declared in `engine/mesh/BasicMeshPrimitives.h`.
- [ ] Use the `Mesh` abstraction from the scene-rendering path instead of relying only on the hardcoded cube buffers.
- [ ] Verify vertex layout, index format, winding, normals, and texture coordinates for each primitive.
- [ ] Add a small scene or test that demonstrates more than one mesh.

## Candidate next systems

- Mesh instancing and per-instance data.
- Texture arrays and material/resource binding.
- Asset loading and import workflow.
- Rendering and resource-management foundations, including safe opportunities for multithreading.
- Camera and editor usability improvements.

## Longer-term research

- Rendering architecture and profiling.
- Lighting, reflections, and global-illumination research.
- Tools that make the engine easier to inspect, extend, and use.

## Progress notes

Record completed milestones with links to relevant commits, pull requests, experiments, or documentation. Keep exploratory ideas separate from committed scope.
