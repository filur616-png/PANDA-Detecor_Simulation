### Setting Up a Detector Project

Before building a detector simulation, the shared `Common` directories must be copied into the selected detector project.

Copy the entire `Common` directory containing the header files into the project's `include` directory, and the entire `Common` directory containing the source files into the project's `src` directory.

The resulting project structure should be:

```text
DetectorName/
├── bin/
├── CMakeLists.txt
├── test_main.cpp
├── include/
│   ├── Common/
│   └── PANDA/
└── src/
    ├── Common/
    └── PANDA/
```

The detector-specific files remain in the `include` and `src` directories. The shared files must be copied before compiling the project.
