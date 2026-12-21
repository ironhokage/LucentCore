# Vertices and Indices

## Vertices

A vertex describes a point in a mesh. It can contain a position and additional information such as a normal or texture coordinates.

```cpp
struct Vertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoord;
};
```

- `Position` is the vertex's location in 3D space.
- `Normal` describes the direction perpendicular to a surface.
- `TexCoord` identifies a position on a texture.

A geometric corner may need multiple vertex entries when it has different attributes on different faces. For example, a cube often duplicates its corner positions so each face can have its own normal and UV coordinates.

## Indices

An index is an integer that refers to a vertex by its position in a vertex array.

```text
Vertices = {vertex0, vertex1, vertex2};
Indices  = {0, 1, 2};
```

In this example, index 0 refers to `vertex0`, index 1 to `vertex1`, and index 2 to `vertex2`.

In a triangle-list topology, each group of three indices describes one triangle:

```text
Indices = {0, 1, 2, 0, 2, 3}
```

This describes two triangles: (0, 1, 2) and (0, 2, 3). The GPU can reuse the same vertex data in multiple triangles by referencing it again through its index. Repeating an index does not create another vertex.

## Cube geometry

A cube has 8 geometric corners. It may use 8 vertices when all attributes can be shared, or 24 vertices when each face needs independent normals or texture coordinates.

A typical indexed cube has 12 triangles:

```text
6 faces × 2 triangles per face = 12 triangles
12 triangles × 3 indices per triangle = 36 indices
```

## Winding order

The order of indices determines the orientation of a triangle. This is called its winding order. The rasterizer can use winding to distinguish front-facing from back-facing triangles.

When back-face culling is enabled, triangles facing away from the camera are discarded. Incorrect winding can therefore make a face disappear even when its vertex data is otherwise valid.

for example in BasicMeshPrimitives.cpp in the IndicesGenerator we have MeshIndices.push_back(v00);
                    MeshIndices.push_back(v11);
                    MeshIndices.push_back(v10);
                    
                    MeshIndices.push_back(v00);
                    MeshIndices.push_back(v01);
                    MeshIndices.push_back(v11); this is the correct winding order, if we had a different order, the cube would be distorted.

This is the correct winding order because 

## Connection to LucentCore

The current mesh data definition is in `engine/mesh/BasicMeshPrimitives.h`. The `Mesh` class uploads vertex and index arrays into GPU buffers. Check the current source before relying on this note for exact implementation details.
