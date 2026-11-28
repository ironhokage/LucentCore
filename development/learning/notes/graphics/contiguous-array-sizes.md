# Calculating the Size of a Contiguous Array

When allocating a buffer or copying a contiguous collection of elements, calculate the total storage size with:

```text
size of one element × number of elements
```

In C++:

```cpp
std::size_t totalBytes = sizeof(ElementType) * elementCount;
```

For a `std::vector<T>`, the element count is available through `.size()`:

```cpp
std::size_t totalBytes = sizeof(T) * elements.size();
```

## Meaning of each part

- `sizeof(T)` returns the size, in bytes, of one `T` object, including any padding in its object representation.
- `elements.size()` returns the number of elements in the collection.
- `elements.data()` provides a pointer to the first element in the contiguous sequence.

Multiplying the element size by the element count gives the number of bytes occupied by the sequence.

## Mesh example

A mesh's vertex list and index list can be uploaded to GPU buffers using the same formula:

```cpp
VertBuffDesc.Size = sizeof(Vertex) * meshData.Vertices.size();
IndBuffDesc.Size = sizeof(Diligent::Uint32) * meshData.Indices.size();

VBData.pData = meshData.Vertices.data();
VBData.DataSize = VertBuffDesc.Size;

IBData.pData = meshData.Indices.data();
IBData.DataSize = IndBuffDesc.Size;
```

## Example calculation

Assuming a vertex occupies 32 bytes and the mesh has 24 vertices:

```text
32 bytes per vertex × 24 vertices = 768 bytes
```

Assuming each index is a 32-bit unsigned integer:

```text
4 bytes per index × 36 indices = 144 bytes
```

The actual vertex size should be checked for the exact vertex type and ABI rather than assumed from the number of fields.

> **Bytes required = size of one element × number of elements.**

