# Astronautical-Engineering-Simulator
![alt text](https://github.com/leowhite-goose/Astronautical-Engineering-Simulator/blob/main/data/image_previews/Updated_Lighting.png?raw=true)
## About
This is only really on Github so I can host a website demo to show off; this is a heavy work in progress and was basically just started (for fun). The idea is that, while I learn cool engineering stuff during my mechanical engineering undergrad (e.g., thermodynamics), I can use this as a study guide of sorts by implementing what I learn, here.

## Acknowledgments
This project uses SDL3 and cglm--both pretty cool projects (AES initially used GL4ES too, but doesn't anymore, which is also a cool project you should check out)

## To-do List
0. Standardize conventions (I have no idea what I'm doing; no, I won't use A.I.)
1. ~~Fix multi-touch attempt~~ (done)
2. ~~Actually load object data into some world space (using 128bit integer coordinates; 1fm blocks out to 3.4 * 10^7 LY)~~
3. Fix Swartzchild gravity
4. Gravity simulation using cells (i.e., allow for galaxy/universe-scale gravity; use with n-body at small scales)
5. ~~Fix web demo (web demo is currently behind, as this program is mixed shaders/FFP)~~
6. AABB bounding boxes
7. Culling of objects < 1 pixel or behind camera (using AABB bounding)
8. actual model loading
9. 1D elements (import & new vertex shader) for circuits and springs
10. 2D elements (import)
11. clean-up UI implementation
12. clean-up code (in general)
13. Implement ~O(n) for 1/r gravitational potential / electric field
14. indexed rendering
---
## Using the Program
1. For a "demo", see https://leowhite-goose.github.io/Astronautical-Engineering-Simulator/
2. Executables / applications are located in builds folder in folders by platform
3. Load 3D FEM meshes by generating them first with NetGen or Gmsh in FreeCAD, then export them as "FEM FENICS MESH" into AES's "meshes" folder, then change "char model_file[]" to equal its file name
---
## Compiling and Running the Program (by platform)
    Note: run all commands from main folder (github repo download folder)
### From x86_64 GNU Linux (Fedora)
    0. - build 1-5    - bash ./builds/fedora-x64-build-all.bash
    1. - GNU x64      - gcc src/main/main.c -o ./builds/linux/AES_gnu-x64 -lSDL3 -lGL -lm -O3 -g -Wall
        - requires fedora's "gcc" & "SDL3-devel" or equivalent packages
        - main build
    2. - GNU i686     - gcc src/main/main.c -m32 -o ./builds/linux/AES_gnu-x32 -lSDL3 -lGL -lm -O3 -g
        - see #1's notes
        - 32bit compilation from 64bit may require mesa-ligGL-devel.i686 package (or equivalent)
        - build should work on a 32bit cpu
    3. - Web          - emcc src/main/main.c -o index.js --use-port=sdl3 -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sFULL_ES3 -s INITIAL_MEMORY=1024mb -s TOTAL_STACK=128mb -DSDL_THREADS-ON -pthread -sPTHREAD_POOL_SIZE=navigator.hardwareConcurrency --embed-file data/icon.png --embed-file meshes/TOS-rip-FEMMeshGmsh002.xml --embed-file meshes/TOS-Enterprise-G14.xml --embed-file meshes/Sphere_Diameter=1_Low.xml --embed-file src/graphics/vertex_shader.glsl --embed-file src/graphics/fragment_shader.glsl --embed-file src/graphics/gui_vertex_shader.glsl --embed-file src/graphics/gui_fragment_shader.glsl --embed-file src/graphics/non_lit_fragment_shader.glsl -O3 -g
        - set up emscripten first, then run the command above
        - build command below targets "index.js" and leaves "index.html" untouched; target "index.html" to regenerate all website-related files
        - to run a server to host the generated site: emrun ./index.html // starts server & auto-opens a tab w/ default browser
        - this build is regularly tested
    4. - Win x64      - x86_64-w64-mingw32-gcc src/main/main.c -o ./builds/win-x64/AES_win-x64 -lSDL3 -lopengl32 -lm -O3 -g
        - install mingw64-gcc && mingw64-SDL3
        - this build is only tested via Proton on Linux
    5. - Win32        - i686-w64-mingw32-gcc src/main/main.c -m32 -o ./builds/win-x32/AES_win-x32 -lSDL3 -lopengl32 -lm -O3 -g
        - install "mingw32-gcc.x86_64" && "mingw32-SDL3"
        - this build is only tested via Proton on Linux
### From arm64 GNU Linux (Fedora)
    6. - GNU arm64    - gcc src/main/main.c -o ./builds/linux/AES_gnu-arm64 -lSDL3 -lGL -lm -O3 -g
        - build works in vm
        - compiler for x86_64: aarch64-linux-gnu-gcc
    7. ? Win arm64    ? ___ src/main/main.c -o ./builds/win-arm64/AES_win-arm64 -lSDL3 -lopengl32 -lm -O3 -g
    8. - GNU arm32    - ___ src/main/main.c -o ./builds/linux/AES_gnu-arm32 -lSDL3 -lGL -lm -O3 -g
        - compiler for x86_64: arm-linux-gnu-gcc
    9. ? Win arm32    ? ___ src/main/main.c -o ./builds//win-arm32/AES_win-arm32 -lSDL3 -lopengl32 -lm -O3 -g
    
### From x86_64 BSD (FreeBSD)
   10. - BSD x64      - gcc src/main/main.c -o ./builds/bsd/AES_bsd-x64 -lSDL3 -lGL -lm -O3 -g
        - build works in vm (openGLES worked better then openGL for some reason, in a vm anyway)
   11. ? BSD arm64    ? ___ src/main/main.c -o ./builds/bsd/AES_bsd-arm64 -lSDL3 -lGL -lm -O3 -g

---
## Notes & Contributing (or not)
I just started using Github with this project and am using it to learn programming & mechanical engineering; I probably won't accept pull or merge requests as I don't really know how they work and don't feel like it. Additionally, the project was created entirely without the use of generative A.I. (minor caveat: I didn't know DeepWiki was A.I. generated until recently; I don't remember it being particularly helpful and won't be using it going forward but I did refer to it once in an old code comment); this is evident in that no half-decent chatbot would write code this ~~poorly~~ "creatively" with purely hypothetical guidelines and consistency (the old art of adding one thing at a time, ~randomly, and seeing if everything collapses).

### Using Git (because I forget)
Examples of basic commands:
- git add . <-- adds all changes
- git add example.txt
- git rm example.txt
- git commit -m "removed example.txt"
- git status
- git push origin main
- git config --global user.email "user@domain"
    - check with git config --list
- git remote add origin URL
    - check with git remote -v 
