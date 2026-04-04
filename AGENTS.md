# AGENTS

## Build Instructions (CMake)

This project should be built using CMake, with all build commands executed from the `build` directory workflow.

### Configure
From the project root (`demo`), run:

```/dev/null/cmd.sh#L1-1
cmake -S . -B build
```

### Build
Then build from the generated build directory:

```/dev/null/cmd.sh#L1-1
cmake --build build -j4
```

## Build Output Path

The `interactive_trader` executable is generated at:

```/dev/null/path.txt#L1-1
demo/bin/interactive_trader
```

(Absolute path in this environment: `/home/zhangchao/work/demo/bin/interactive_trader`)

## Notes

- Keep using CMake for incremental builds.
- If CMake cache or toolchain changes, re-run the configure step before building.
- Recommended clean rebuild flow:

```/dev/null/cmd.sh#L1-3
rm -rf build
cmake -S . -B build
cmake --build build -j4
```
