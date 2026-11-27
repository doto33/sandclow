# PhysicsSandbox2D — C++ full source

A 2D cellular sandbox written in C++17 with raylib. This is a complete, self-contained source project intended to be built by GitHub Actions on Windows.

## Features

- 80+ selectable materials: solids, powders, liquids, gases, fire, uranium, ice, lava, acid, metals, wood, glass and more.
- Two-row material picker at the bottom with pages and selected-material highlight.
- Cell-based falling-sand simulation with density-aware displacement, powder/liquid/gas movement, fire lifetime and simple water/acid reactions.
- Tree and stone break into small wood chips / rock shards.
- Free mouse cursor: paint into empty space, grab and drag cells, right-click to break.
- Brush radius adjustment, pause, clear, save/load.
- Pixel-buffer rendering: world is uploaded to one texture each frame instead of issuing a draw call for every cell.
- Fixed 320x180 simulation grid, bounded update work and 30 Hz simulation step.

## Build on GitHub Actions

1. Create a GitHub repository.
2. Upload the contents of this folder to the repository root (including `.github/workflows/build.yml`).
3. Open **Actions** and choose **Build PhysicsSandbox2D Windows**.
4. Click **Run workflow**. Pushes to `main` or `master` also trigger a build.
5. Open the completed run and download the `PhysicsSandbox2D_Windows` artifact.
6. Unzip it and run `PhysicsSandbox2D.exe`.

The workflow uses CMake and downloads raylib 5.5 automatically. No local C++ compiler is required.

## Controls

- Left mouse: paint material in empty area; click an occupied cell to grab and drag it.
- Right mouse: break cells around cursor.
- Mouse wheel: brush radius.
- Ctrl + mouse wheel: material page.
- `+` / `-`: brush radius.
- `PageUp` / `PageDown` or arrow keys: material pages.
- `Space`: pause/resume.
- `C`: clear world.
- `F5`: save to `sandbox_save.txt` in the current working directory.
- `F9`: load `sandbox_save.txt`.

## Notes

This is a sandbox simulation, not a full rigid-body engine. Materials are simulated as grid cells, which makes large scenes much cheaper than treating every pixel as an independent rigid body. The game uses raylib 5.5 through CMake FetchContent.
