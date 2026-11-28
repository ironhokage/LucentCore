# Third-Party Notices

LucentCore includes third-party libraries. Their source files and license notices are retained in `thirdparty/`. The MIT license at the repository root applies to LucentCore's own work; it does not replace the licenses of bundled dependencies or their nested components.

## Direct dependencies

| Dependency | License | License file |
| --- | --- | --- |
| DiligentCore | Apache License 2.0 | `thirdparty/DiligentCore/License.txt` |
| DiligentTools | Apache License 2.0 | `thirdparty/DiligentTools/License.txt` |
| DiligentFX | Apache License 2.0 | `thirdparty/DiligentFX/License.txt` |
| Jolt Physics | MIT | `thirdparty/JoltPhysics/LICENSE` |
| EnTT | MIT | `thirdparty/entt/LICENSE` |
| GLM | Happy Bunny License or MIT License | `thirdparty/glm/copying.txt` |
| GLFW 3 | zlib/libpng license | A copy is retained at `thirdparty/DiligentTools/ThirdParty/imgui/examples/libs/glfw/COPYING.txt`; the build currently discovers GLFW as a system package. |

## Nested third-party components

DiligentCore, DiligentTools, and Jolt Physics contain additional third-party code and assets. Those components may use different licenses. Their individual notices are kept alongside the corresponding files in the vendored dependency directories.

Do not remove, overwrite, or assume the root MIT license supersedes these component notices. When updating a vendored dependency, preserve its license and notice files and update this inventory if the set of direct dependencies changes.
