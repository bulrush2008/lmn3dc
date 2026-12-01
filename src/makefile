CXX = mpicxx
ARCH_FLAGS ?= -march=native
CXXFLAGS = -O3 $(ARCH_FLAGS) -fopenmp-simd -std=c++17 -pedantic-errors -ffp-contract=off -DOMPI_SKIP_MPICXX
CPPFLAGS =
LDFLAGS =
SOURCES = $(wildcard *.cpp)
OBJECTS = $(SOURCES:%.cpp=build/%.o)
DEPS = $(OBJECTS:.o=.d)

# The thermal kernel only uses the value of sqrt. Allow vector square roots
# without changing floating-point contraction or reassociating sums.
build/kcf.o: CXXFLAGS += -fno-math-errno

.PHONY: all clean
all: lmn3d

lmn3d: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ -o $@

build/%.o: %.cpp makefile
	@mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build lmn3d

-include $(DEPS)
