In Windows builds, you must explicitly include the C++ `<array>` header in the source file. This is especially important for MSVC, which may not expose `std::array`.

For example, `BasicMeshPrimitives.cpp` should include:

```cpp
#include "BasicMeshPrimitives.h"
#include "BasicTypes.h"
#include "MeshData.h"

#include "glm/ext/vector_float3.hpp"

#include <array>
#include <vector>
```

You can then define and use `std::array` normally:

```cpp
static constexpr std::array<glm::vec3, NumFaces> FaceNormals{
    glm::vec3{+1, 0, 0},
    glm::vec3{-1, 0, 0},
    glm::vec3{0, +1, 0},
    glm::vec3{0, -1, 0},
    glm::vec3{0, 0, +1},
    glm::vec3{0, 0, -1},
};
```

Without `<array>`, MSVC reports errors similar to:

```text
LucentCore\engine\geometry\BasicMeshPrimitives.cpp(68):
error C2027: use of undefined type 'std::array<glm::vec3,6>'
```

Its follow-up error:

```text
error C2676: binary '[': 'const std::array<glm::vec3,6>'
does not define this operator
```

appears because the compiler never received a complete definition of `std::array`.

Prefer standard library angle brackets for standard headers:

```cpp
#include <array>
#include <vector>
```

Project and third-party headers should keep their existing quoting style:

```cpp
#include "BasicMeshPrimitives.h"
#include "glm/ext/vector_float3.hpp"
```

This behavior is not strictly limited to Windows 11, although, this specific error was only observed on a Windows build. C++ headers must include every standard header they use directly. The Linux toolchain may happen to provide the same type indirectly, while MSVC correctly requires the explicit `<array>` include.