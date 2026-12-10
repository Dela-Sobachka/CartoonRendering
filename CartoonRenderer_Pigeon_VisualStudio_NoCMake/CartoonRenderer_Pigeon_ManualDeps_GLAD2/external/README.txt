EXTERNAL LIBRARIES FOR VISUAL STUDIO (NO CMAKE)

The solution is configured to read libraries from this folder. Copy your already-installed dependencies into the following layout. Do not copy the outer archive folder itself; copy the contents indicated below.

1) GLFW 3.x
   external/glfw/include/GLFW/glfw3.h
   external/glfw/lib-vc2026/glfw3.lib
   If your distribution has lib-vc2022 or lib-vc2019 instead, copy that folder as-is; the project searches those folder names too.
   If you use the DLL build, place glfw3.dll beside the .lib file.

2) GLM (header-only)
   external/glm/glm/glm.hpp
   Copy the entire glm folder from your GLM distribution into external/glm.

3) GLAD 2 (OpenGL 3.3 Core)
   external/glad/include/glad/gl.h
   external/glad/include/KHR/khrplatform.h
   external/glad/src/gl.c
   Copy these from your already-generated GLAD 2 package.

4) stb_image (optional for the included pigeon)
   external/stb/stb_image.h
   The included pigeon model uses MTL diffuse colors (Kd) and has no image texture references, so stb_image.h is not required for this model. If you add stb_image.h here, loading map_Kd textures is enabled automatically.

After copying the dependencies, open CartoonRenderer.sln in Visual Studio Community 2026, select x64 and Release (or Debug), then Build > Build Solution.
