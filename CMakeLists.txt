cmake_minimum_required(VERSION 3.8)
project(P5c)

set(CMAKE_CXX_STANDARD 11)

# P5c modular header files
set(P5C_HEADERS
    P5c.h
    P5c_platform.h
    P5c_types.h
    P5c_math.h
    P5c_path.h
    P5c_globals.h
    P5c_input.h
    P5c_graphics.h
    P5c_image.h
    P5c_text.h
    P5c_window.h
    P5c_main.h
    stb_image.h
)

set(SOURCE_FILES main.cpp ${P5C_HEADERS})
add_executable(p5c_app ${SOURCE_FILES})

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
#find_package(IL REQUIRED)

FIND_PATH(IL_INCLUDE_DIRS il.h PATH_SUFFIXES include IL DOC "The path the the directory that contains il.h")
FIND_LIBRARY(IL_LIBRARIES NAMES IL DEVIL PATH_SUFFIXES lib64 lib lib32 DOC "The file that corresponds to the base il library.")

FIND_LIBRARY(ILUT_LIBRARIES NAMES ILUT PATH_SUFFIXES lib64 lib lib32 DOC "The file that corresponds to the il (system?) utility library.")
FIND_LIBRARY(ILU_LIBRARIES NAMES ILU PATH_SUFFIXES lib64 lib lib32 DOC "The file that corresponds to the il utility library.")

include_directories(${OPENGL_INCLUDE_DIRS}  ${GLUT_INCLUDE_DIRS} ${LIBPNG_INCLUDE_DIRS} ${IL_INCLUDE_DIRS})

target_link_libraries(p5c_app ${OPENGL_LIBRARIES} ${GLUT_LIBRARY} ${LIBPNG_LIBRARIES} ${IL_LIBRARIES} ${ILU_LIBRARIES} ${ILUT_LIBRARIES})