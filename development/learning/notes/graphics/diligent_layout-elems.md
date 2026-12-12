so Diligent::LayoutElement is a struct

it has a public enum type named FREQUENCY 

it has 7 public attributes

5 are diligent uint32 (it means unsigned int 32-bit) 

the attributes are:
- InputIndex that is of type uint32 and from what i can understand its and index of the element we use 
, like lets say we haev 4 elements then we can get the first or second and so on element from the array
- BufferSlot is aalso uint32 and its the buffer slot index we are reading the element from, like we have idk 4 buffers, this helps us select the needed buffer
- 