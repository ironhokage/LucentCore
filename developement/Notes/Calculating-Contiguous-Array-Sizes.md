# Calculating the Size of a Contiguous Array

When allocating a buffer or copying a contiguous collection of elements, calculate the total size with:

```text
size of one element × number of elements
```

In C++:

```cpp
totalBytes = sizeof(ElementType) * elementCount;
```

For a `std::vector<T>`, the element count is available through `.size()`:

```cpp
std::size_t totalBytes = sizeof(T) * elements.size();
```

## Meaning of Each Part

- `sizeof(T)` — returns the byte size of one `T` value.
- `elements.size()` — returns the number of `T` elements in the collection.
- `sizeof(T) * elements.size()` — returns the bytes occupied by all elements together.
- `elements.data()` — provides the pointer to the first element for copying or uploading.

## Mesh Example

A mesh's vertex list and index list can be uploaded to GPU buffers using the same formula:

```cpp
VertBuffDesc.Size = sizeof(Vertex) * meshData.Vertices.size();
IndBuffDesc.Size = sizeof(Diligent::Uint32) * meshData.Indices.size();

VBData.pData = meshData.Vertices.data();
VBData.DataSize = VertBuffDesc.Size;

IBData.pData = meshData.Indices.data();
IBData.DataSize = IndBuffDesc.Size;
```

## Example Calculation

```text
32 bytes per vertex × 24 vertices = 768 bytes
4 bytes per index × 36 indices = 144 bytes
```

## Rule to Remember

> **One element × element count = total bytes**

Generalized:

```cpp
T = sizeof(T) * count;
```

This pattern applies to vectors, arrays, GPU buffers, file records, and any other contiguous sequence of equal-sized elements.
