# Systems Inventory

Use this page to maintain a high-level inventory of engine systems. Update the status as implementation changes.

| System | Current location | Status |
| --- | --- | --- |
| Application loop | `main/` | Implemented foundation |
| Window and events | `engine/window/` | Implemented foundation |
| Input | `engine/input/` | Implemented foundation |
| Graphics device and swap chain | `engine/graphics/` | Implemented foundation |
| Camera | `engine/scene/` | Basic first-person camera |
| Scene renderer | `engine/scene/` | Basic scene pipeline |
| Shader loading | `engine/shaders/` | Basic source loading |
| Texture loading | `engine/texture/` | Basic file loading |
| Mesh GPU buffers | `engine/mesh/` | Initial implementation |
| Primitive generation | `engine/mesh/` | Declared; generator implementations incomplete |
| Instancing, asset pipeline, and editor tooling | — | Planned / not yet represented as complete systems |

These statuses are intentionally broad. Use source code and tests to verify details before relying on the table.
