// #############################################################################
// This is the project’s CMakeLists.txt—a configuration file that tells CMake how 
// the PANDA project should be built and linked with Geant4.
//
// Among other things, it defines which C++ standard to use, which Geant4 components 
// are required, where the source code files are located, and how the executable 
// program should be created.
// #############################################################################

#----------------------------------------------------------------------------
# Setup the project
#----------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.10)
project(panda LANGUAGES CXX)

# std::filesystem is used by PANDA output handling.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#----------------------------------------------------------------------------
# Find Geant4 package
#----------------------------------------------------------------------------
option(WITH_GEANT4_UIVIS
       "Build example with Geant4 UI and Vis drivers"
       ON)

if(WITH_GEANT4_UIVIS)
    find_package(Geant4 REQUIRED ui_all vis_all)
else()
    find_package(Geant4 REQUIRED)
endif()

#----------------------------------------------------------------------------
# Setup Geant4
#----------------------------------------------------------------------------
include(${Geant4_USE_FILE})

#----------------------------------------------------------------------------
# Locate sources and headers
#----------------------------------------------------------------------------
file(GLOB_RECURSE sources CONFIGURE_DEPENDS
    ${PROJECT_SOURCE_DIR}/src/*.cpp
)

file(GLOB_RECURSE headers CONFIGURE_DEPENDS
    ${PROJECT_SOURCE_DIR}/include/*.h
    ${PROJECT_SOURCE_DIR}/src/*.h
)

#----------------------------------------------------------------------------
# Include directories (include/ + every folder under src/ that has headers)
#----------------------------------------------------------------------------
set(header_dirs "")
foreach(header ${headers})
    get_filename_component(dir ${header} DIRECTORY)
    list(APPEND header_dirs ${dir})
endforeach()
list(REMOVE_DUPLICATES header_dirs)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${header_dirs}
)

#----------------------------------------------------------------------------
# Add executable
#----------------------------------------------------------------------------
add_executable(test_main
    test_main.cpp
    ${sources}
    ${headers}
)

target_link_libraries(test_main
    ${Geant4_LIBRARIES}
)

#----------------------------------------------------------------------------
# Install executable
#----------------------------------------------------------------------------
install(TARGETS test_main
    RUNTIME DESTINATION ${PROJECT_SOURCE_DIR}/bin
)