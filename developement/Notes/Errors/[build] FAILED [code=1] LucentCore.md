
[build] /usr/bin/ld: CMakeFiles/LucentCore.dir/engine/window/Window.cpp.o: in function `LucentCore::Window::Window()':

[build] /home/ababeitudoralexandru/LucentCore/engine/window/Window.cpp:45:(.text+0x51): undefined reference to `LucentCore::GraphicsDevice::GraphicsDevice()'

[build] /usr/bin/ld: CMakeFiles/LucentCore.dir/engine/window/Window.cpp.o: in function `LucentCore::Window::~Window()':

[build] /home/ababeitudoralexandru/LucentCore/engine/window/Window.cpp:54:(.text+0x103): undefined reference to `LucentCore::GraphicsDevice::~GraphicsDevice()'

[build] /usr/bin/ld: CMakeFiles/LucentCore.dir/engine/window/Window.cpp.o: in function `LucentCore::Window::CreateWindow(char const*)':

[build] /home/ababeitudoralexandru/LucentCore/engine/window/Window.cpp:89:(.text+0x2b1): undefined reference to `LucentCore::GraphicsDevice::OnResize(GLFWwindow*, int, int)'
