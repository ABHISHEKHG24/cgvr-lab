CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
LDFLAGS := -lglut -lGLU -lGL
BUILD_DIR := build
SRCS := $(wildcard Part-A/*.cpp)
BINS := $(patsubst Part-A/%.cpp,$(BUILD_DIR)/%,$(SRCS))

.PHONY: all clean

all: $(BINS)

$(BUILD_DIR)/%: Part-A/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $< $(LDFLAGS) -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)
