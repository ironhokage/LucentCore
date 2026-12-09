# What I Learned from Cubes

## 1. Getting the Size of a Type or Variable

`sizeof` is a compile-time operator that returns the size, in bytes, of a type or variable.

```cpp
const Diligent::Uint32 VertexSize =
    sizeof(LucentCore::Vertex);
```

## 2. Converting Types with `static_cast`

`static_cast` explicitly converts a value from one type to another:

```cpp
const float NormalV =
    static_cast<float>(y) / NumSubdivisions;
```

Here, `y` is converted to `float` before division. Without this conversion, integer division would occur if both operands were integers.

`static_cast` can also perform other conversions, such as:

```cpp
const int Value = static_cast<int>(3.14f);
```

However, converting a floating-point value to an integer may discard its fractional part.

## 3. Adding Elements to a Vector

`std::vector::push_back()` adds an element to the end of a vector:

```cpp
Vertices.push_back(Vertex);
```

The vector automatically increases its storage capacity when necessary.

## 4. Using a Normals Array

Face normals can be stored in a `std::array`:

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

The `<array>` header must be included:

```cpp
#include <array>
```

Each element represents the normal direction of one cube face. The array does not calculate or assign normals automatically; the face index identifies the normal associated with the generated face.

```cpp
const glm::vec3 Normal = FaceNormals[FaceIndex];
```

## 5. Cube Vertices and Indices

A commonly generated cube uses:

- **24 vertices**
- **36 indices**

A cube has 6 faces, and each face is made from 2 triangles:

```text
6 faces × 2 triangles × 3 indices = 36 indices
```

There are 24 vertices because each face needs 4 independent vertices for its 2 triangles. The 8 geometric corners are also duplicated when adjacent faces require different normals or texture coordinates.

For example:

```text
Cube position:        8 corners
Face-specific vertices: 6 faces × 4 vertices = 24 vertices
Face indices:           6 faces × 6 indices = 36 indices
```

It is possible to share vertices between faces in other cube representations, but this implementation uses face-specific vertices.

## 6. Iterating Through an Array

An element can be accessed using the `[]` operator and an index:

```cpp
const glm::vec3 Normal = FaceNormals[FaceIndex];
```

Here:

- `FaceIndex` selects an element.
- `FaceNormals[FaceIndex]` returns the normal at that index.
- `Normal` stores the returned value.

Valid indices range from `0` to `std::array::size() - 1`. For this array, the valid range is `0` through `5`.

### Iterating with an index

```cpp
for (std::size_t FaceIndex = 0;
     FaceIndex < FaceNormals.size();
     ++FaceIndex)
{
    const glm::vec3 Normal = FaceNormals[FaceIndex];

    // Process the normal.
}
```

### Iterating through every element

A range-based `for` loop reads each element directly:

```cpp
for (const glm::vec3& Normal : FaceNormals)
{
    // Process the normal.
}
```

This form is preferable when the face index is not needed.

The `[]` operator does not perform bounds checking. `std::array::at()` does perform bounds checking, but `[]` is preferred for performance when the index is known to be valid.

## 7. Nested Loop Organization

In a nested loop, the inner loop is executed completely for each iteration of the outer loop:

```cpp
for (int y = 0; y < Height; ++y)
{
    for (int x = 0; x < Width; ++x)
    {
        // Process (x, y).
    }
}
```

With this layout:

1. The first `y` iteration begins.
2. The `x` loop runs across the entire row.
3. The next `y` iteration begins.
4. The process continues until every row has been processed.

This is useful for row-major data because the inner `x` loop can access consecutively stored elements:

```cpp
FaceBaseVertex + y * (NumSubdivisions + 1) + x;
```

Here:

- `y * (NumSubdivisions + 1)` moves to the beginning of a row.
- Adding `x` moves horizontally across that row.

Making `y` the outer loop and `x` the inner loop is generally cache-friendly when the generated data is stored in row-major order. It is not guaranteed to improve performance for every data structure, so profiling is useful for performance-critical code.

## 8. Planning Before Implementation

Before implementing cube generation, it was useful to research the topic and plan the geometry on paper.

## 9. Using Regions in Visual Studio

Visual Studio regions can be created using `#pragma region` and `#pragma endregion`:

```cpp
#pragma region CreateCubeImplementation

// Cube implementation code

#pragma endregion
```

Regions help organize code in the editor. They do not change how the compiler executes or processes the code.