# FORM — 3D Modeler

Professional 3D modeling software foundation in C++20 + OpenGL 4.1.

---

## Architecture

```
FORM/
├── CMakeLists.txt          # Build system
├── src/
│   ├── main.cpp            # Entry point
│   ├── core/
│   │   ├── Application.cpp # Main loop, subsystem ownership
│   │   ├── Window.cpp      # GLFW window + context
│   │   ├── InputManager.cpp# Keyboard + mouse state
│   │   └── Timer.cpp       # Delta time
│   ├── renderer/
│   │   ├── Renderer.cpp    # OpenGL state + draw calls
│   │   ├── Shader.cpp      # GLSL compile/link + uniform cache
│   │   ├── VertexBuffer.cpp# GPU buffer management
│   │   ├── VertexArray.cpp # VAO
│   │   └── Grid.cpp        # Infinite grid (procedural shader)
│   ├── scene/
│   │   ├── Camera.cpp      # Orbital camera (spherical coords)
│   │   └── Scene.cpp       # Scene graph
│   └── ui/
│       ├── UILayer.cpp     # Dear ImGui setup
│       ├── Viewport.cpp    # Viewport overlay (HUD, axes)
│       └── Panels.cpp      # Left/right panels
├── shaders/
│   ├── grid.vert.glsl      # Infinite grid vertex (procedural)
│   ├── grid.frag.glsl      # Infinite grid fragment (LOD, axes)
│   ├── mesh.vert.glsl      # Mesh rendering
│   └── mesh.frag.glsl      # Blinn-Phong shading + tone mapping
└── vendor/
    ├── glad/               # OpenGL function loader
    └── imgui/              # Dear ImGui
```

---

## Dependencies

| Library   | Purpose                        | Install                        |
|-----------|--------------------------------|--------------------------------|
| GLFW 3.3+ | Window + input                 | See below                      |
| GLM       | Math (vectors, matrices)       | Header-only                    |
| GLAD      | OpenGL function loader         | Vendored in vendor/glad/       |
| Dear ImGui| Immediate mode UI              | Vendored in vendor/imgui/      |

---

## Setup & Build

### 1. Install system dependencies

**Linux (Ubuntu/Debian):**
```bash
sudo apt install cmake libglfw3-dev libglm-dev libgl1-mesa-dev
```

**macOS:**
```bash
brew install cmake glfw glm
```

**Windows (vcpkg):**
```powershell
vcpkg install glfw3 glm
```

### 2. Download vendored libraries

**GLAD** (generate at https://glad.dav1d.de):
- Language: C/C++
- Specification: OpenGL
- Profile: Core
- Version: 4.1
- Generate a loader: ✓
- Download and place in `vendor/glad/`

**Dear ImGui:**
```bash
cd vendor
git clone https://github.com/ocornut/imgui.git
```

### 3. Configure and build

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build . --parallel
```

### 4. Run

```bash
./build/bin/FORM
```

---

## Camera Controls

| Input            | Action         |
|------------------|----------------|
| LMB + drag       | Orbit          |
| MMB / RMB + drag | Pan            |
| Scroll           | Zoom           |
| F                | Frame all      |
| Numpad 1         | Front view     |
| Numpad 3         | Side view      |
| Numpad 7         | Top view       |
| Numpad 5         | Perspective    |
| Esc              | Quit           |

---

## Roadmap

- [x] Window + OpenGL context (GLFW + GLAD)
- [x] Orbital camera with spherical coordinates
- [x] Input manager (keyboard + mouse)
- [x] Shader system with uniform cache
- [x] Procedural infinite grid (LOD, axis highlights)
- [x] Blinn-Phong mesh shader
- [ ] Dear ImGui panels (left toolbar, right properties)
- [ ] Bézier curve creation (click to place control points)
- [ ] B-Spline / NURBS curves
- [ ] NURBS surfaces
- [ ] Surface analysis (zebra stripes, curvature)
- [ ] File I/O (OBJ, STEP, IGES)
