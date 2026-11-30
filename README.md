# BronksGL

Tiny C++ graphics library based on OpenGL, inspired by https://learnopengl.com/.

## Screenshots

| Model loading (Assimp) | Lighting (point lights, textured containers) |
| --- | --- |
| ![Model loading](docs/images/model-loading.png) | ![Lighting](docs/images/lighting.png) |

## Compilation (for Debian)

> Tested with Kubuntu 22.04 and 24.04 LTS

### Requirements

- TODO

### Compilation steps

```sh
git submodule update --init --recursive
./bootstrap.sh
cd build/
make -j $(nproc)
```

Test executables are in the directory `build/test/`.

## Run `cppcheck` on BronksGL

You first need ton install [cppcheck](https://www.cppcheck.com).

For Debian :

```sh
apt install cppcheck
```

You can configure cppcheck by editing `.cppcheck` at project's root.

Then go to `project/reports` and execute the bash script :

```sh
cd project/reports
./cppcheck.sh
```

The report is generated in HTML format at `project/reports/report.cppcheck`
