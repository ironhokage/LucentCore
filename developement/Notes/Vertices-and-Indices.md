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

For a cube, vertices commonly represent the cube's corners. However, a corner used by different faces may need multiple vertex entries if it has different normals or UV coordinates.

### Analogy: Places and Addresses

Think of vertices as places on a map:

- Each vertex is a place with a position and extra information.
- Each index is an address that tells the GPU which place to use.

Or compare it to building a structure: vertices are the physical corner positions, while indices are the assembly instructions saying which three corners belong to each triangular panel.

### Analogy: People and Seating Cards

Vertices can be like people sitting at a table, and indices can be like seating-card instructions:

- A vertex is the person and all their attributes.
- An index identifies which person participates in a triangle.
- Repeated indices mean that the same person participates again; it does not create another copy of that person.

Indices also describe the order of connection. Just as a route saying “go from A to B to C” is not merely a list of places, three ordered indices define how to form one triangle.

## Indices

An index is an integer that refers to a vertex by its position in a vertex array.

```cpp
Vertices = {vertex0, vertex1, vertex2};
Indices  = {0, 1, 2};
```

In this example:

- `0` refers to `vertex0`.
- `1` refers to `vertex1`.
- `2` refers to `vertex2`.

Every group of three indices describes a triangle:

```cpp
Indices = {0, 1, 2, 0, 2, 3};
```

This data describes two triangles:

```text
triangle 1: vertices 0, 1, 2
triangle 2: vertices 0, 2, 3
```

The GPU does not need duplicated copies of reused vertices. It can use index values to reference the same vertex multiple times.

## Index Reuse

Repeated indices are useful because they reuse existing vertex data:

```cpp
Vertices = {A, B, C, D};
Indices  = {0, 1, 2, 0, 2, 3};
```

Here, vertex `0` and vertex `2` are reused by both triangles. Removing an index reference is not the same as removing a vertex and may leave the wrong triangle connections.

## Cube Geometry

A cube has 8 geometric corners. It can use:

- 8 shared vertices when all attributes can be shared.
- 24 vertices when separate face normals or UV coordinates require duplicated corners.

A cube normally contains 12 triangles:

```text
6 faces × 2 triangles per face = 12 triangles
```

Therefore, it normally contains:

```text
12 triangles × 3 indices per triangle = 36 indices
```

## Ordering and Winding

The order of indices determines which side of a triangle faces outward. This is called triangle winding.

With back-face culling enabled, triangles that face away from the camera are discarded. Wrong index winding can make a face invisible even though its vertices and GPU data are correct.

## Useful Rule

- **Vertices** contain mesh point data.
- **Indices** reference vertices and define triangle connections.
- **Repeated indices** reuse vertices and reduce vertex duplication.
- **Index count** is the number of entries in the index array.

The relationship is:

```text
index count = number of triangle indices
triangle count = index count / 3
```
