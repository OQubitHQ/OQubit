CC=clang
SRC = $(wildcard src/*.c)
LDLIBS = -lm
CFLAGS = -I include -Wall -Wextra
CXX=clang++
CXXFLAGS= -std=c++17 -Wall -Wextra -Wpedantic
LLVM_COMP=llvm-ar rcs build/oqubit_cpp.a build/c/*.o
C_BUILD:
	@mkdir -p build/c
	@for f in src/*.c; do \
		name=$$(basename "$${f%.c}"); \
		clang -std=c11 -O2 -Wall -Wextra -Wpedantic \
			-I include -c "$$f" -o "build/c/$$name.o" || exit 1; \
	done
	@ar rcs build/oqubit_c.a build/c/*.o
CXX_build:
	@mkdir -p build/c build/cpp
	@for f in src/*.c; do \
		name=$$(basename "$${f%.c}"); \
		clang -std=c99 -I include -c "$$f" -o "build/c/$$name.o" || exit 1; \
	done
	$(LLVM_COMP)
	@for f in OQubit-Bindings/C++/src/*.cpp; do \
		name=$$(basename "$${f%.cpp}"); \
		$(CXX) $(CXXFLAGS) -I include -I OQubit-Bindings/C++/include \
			-c "$$f" -o "build/cpp/$$name.o" || exit 1; \
	done
python:
	python -m pip install -e .
build:
	python -m build
clean:
	rm -f *.o
	rm -f *.so
	rm -f *.pyd
	rm -rf build dist *.egg-info
	find . -type d -name "__pycache__" -exec rm -rf {} +
	find . -type f \( -name "*.so" -o -name "*.pyd" \) -delete