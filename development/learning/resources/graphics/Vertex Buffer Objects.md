# Vertex Buffer Objects

**Subject:** Graphics

This resource page is a placeholder for notes about vertex buffer objects and the role of vertex data in GPU rendering.

## Questions to explore

- What data does a vertex buffer store?
- How does a vertex-input layout describe the data to the graphics pipeline?
- How do vertex buffers relate to index buffers and draw calls?
- What are the differences between immutable, default, and dynamic buffer usage in the APIs used by LucentCore?

## LucentCore connection

The initial GPU mesh-buffer implementation is in `engine/mesh/Mesh.cpp`. Compare its Diligent buffer descriptors and upload data with the official API documentation.

## References

- [Diligent Engine](https://github.com/DiligentGraphics/DiligentEngine)
- [Vulkan tutorial: vertex input description](https://docs.vulkan.org/tutorial/latest/04_Vertex_buffers/00_Vertex_input_description.html)
