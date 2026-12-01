CXX = mpicxx
ARCH_FLAGS ?= -march=native
CXXFLAGS = -O3 $(ARCH_FLAGS) -fopenmp-simd -std=c++17 -pedantic-errors -ffp-contract=off -DOMPI_SKIP_MPICXX
CPPFLAGS =
LDFLAGS =
# LAPACK supplies the 1-D tridiagonal eigensystem and the 4-by-4 history fit.
ifeq ($(shell $(CXX) -print-file-name=liblapack.so),liblapack.so)
ifneq ($(shell $(CXX) -print-file-name=liblapack.so.3),liblapack.so.3)
LAPACK_LIBS ?= -l:liblapack.so.3
endif
endif
LAPACK_LIBS ?= -llapack
SOURCES = $(wildcard *.cpp)
OBJECTS = $(SOURCES:%.cpp=build/%.o)
DEPS = $(OBJECTS:.o=.d)

# The thermal kernel only uses the value of sqrt. Allow vector square roots
# without changing floating-point contraction or reassociating sums.
build/kcf.o: CXXFLAGS += -fno-math-errno
build/spectral_inverse.o build/spectral_pressure.o: CXXFLAGS += -ffp-contract=fast

.PHONY: all clean
all: lmn3d

lmn3d: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ $(LAPACK_LIBS) -o $@

build/%.o: %.cpp makefile
	@mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build lmn3d

-include $(DEPS)
