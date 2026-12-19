so, from what i could gather, the best sphere type is the cube sphere.

when comparing uv sphere, icosphere and cubesphere we can see that:

- the uv sphere is the default for many engines, be it game engines or render engines
- the uv sphere has issues with pinching around its poles and stretching of the triangles as we approach said poles
- the icosphere, has poor control over the number of vertex and indecies

make a full cube then subdived then push the subdivided vertex and index and normal and tex coords to a struct or cube then subdivison, and like i think each face needs for be subdivided for a cubed sphere

i will start with the cube based approach
