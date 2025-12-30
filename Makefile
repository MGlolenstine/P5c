# P5c Cross-Platform Makefile
# Supports Linux, macOS, and Windows (MinGW)
#
# Dependencies:
#   macOS:   No external dependencies (uses native OpenGL/GLUT frameworks)
#   Linux:   sudo apt-get install freeglut3-dev libgl1-mesa-dev
#   Windows: Install FreeGLUT and add to PATH

# Detect operating system
UNAME_S := $(shell uname -s 2>/dev/null || echo Windows)

# Compiler
CXX := g++
CXXFLAGS := -std=c++11 -Wall -Wextra

# Source files
SOURCES := main.cpp
TARGET := p5c_app

# Platform-specific settings
ifeq ($(UNAME_S),Darwin)
    # macOS - uses native OpenGL and GLUT frameworks
    CXXFLAGS += -Wno-deprecated-declarations
    INCLUDES :=
    LDFLAGS :=
    LIBS := -framework OpenGL -framework GLUT
else ifeq ($(UNAME_S),Linux)
    # Linux - uses FreeGLUT and Mesa OpenGL
    INCLUDES := $(shell pkg-config --cflags gl glu 2>/dev/null)
    LDFLAGS := $(shell pkg-config --libs gl glu 2>/dev/null)
    LIBS := -lglut -lGL -lGLU -lm
else
    # Windows (MinGW)
    INCLUDES :=
    LDFLAGS :=
    LIBS := -lfreeglut -lopengl32 -lglu32
    TARGET := p5c_app.exe
endif

# Build rules
.PHONY: all clean pong

all: $(TARGET)

# P5c header files (modularized)
P5C_HEADERS := P5c.h P5c_platform.h P5c_types.h P5c_math.h P5c_path.h \
               P5c_globals.h P5c_input.h P5c_graphics.h P5c_image.h \
               P5c_text.h P5c_window.h P5c_main.h stb_image.h

$(TARGET): $(SOURCES) $(P5C_HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET) $(LDFLAGS) $(LIBS)

# Build pong example
pong: examples/pong.cpp $(P5C_HEADERS)
ifeq ($(UNAME_S),Windows)
	$(CXX) $(CXXFLAGS) $(INCLUDES) examples/pong.cpp -o pong.exe $(LDFLAGS) $(LIBS)
else
	$(CXX) $(CXXFLAGS) $(INCLUDES) examples/pong.cpp -o pong $(LDFLAGS) $(LIBS)
endif

clean:
ifeq ($(UNAME_S),Windows)
	rm -f $(TARGET) pong.exe *.o
else
	rm -f $(TARGET) pong *.o
endif

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)

# Release build with optimizations
release: CXXFLAGS += -O2 -DNDEBUG
release: $(TARGET)

# Help
help:
	@echo "P5c Makefile Usage:"
	@echo "  make          - Build the main application"
	@echo "  make pong     - Build the pong example"
	@echo "  make debug    - Build with debug symbols"
	@echo "  make release  - Build with optimizations"
	@echo "  make clean    - Remove built files"
	@echo ""
	@echo "Platform detected: $(UNAME_S)"

