okey so the main approaches i think of are: either making two circles, one top and one bottom or, using the cube cube so i one, control the height and two subidvide in such a way i get a cylinder

we need the slice count plus 2, because we have 2 cylinder caps, and we need one extra middle vertex to fill each end cap

when making a cylinder we first approch it by making a circle, a circle is made by adding the contour vertex, the resoution and a single center vertex that fils the circle.

then we use another for loop to make 2 circles, switch (FaceIndex) 
            {
                case 0:
                    Pos = {x,y,0.0f};
                    Normals = {0.0f,0.0f,-1.0f};
                    break;
                case 1:
                    Pos = {x,y,height};
                    Normals = {0.0f,0.0f,+1.0f};
                    break;
            }

            CylinderVertex.push_back({ Pos, {NormalU,NormalV}, Normals}); this is the ,main idea, we use face index to count the 2 faces, in case 0 we have the top face, in case 1, we have the bottom one.

then we need to first push the indices for each cap of the cylinder, the circles, then we have to use a for loop to connect With 32 slices:

Bottom rim: indices 0–31; bottom center: 32
Top rim starts at 32 + 1 = 33 and occupies 33–64
Top center: 33 + 32 = 65 (equivalently 32 + 1 + 32)
So the +1 skips the bottom center to reach the start of the top rim; the next +32 skips the top rim to reach its center.

the normals are axial for the caps +1 and -1 and for side walls we have radial normals, (cos(r), sin(r), 0).


