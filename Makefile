CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
SANITIZE  = -std=c++17 -O1 -g -Wall -Wextra -fsanitize=address,undefined -fno-omit-frame-pointer

SRCS := $(wildcard Generic*.cpp)
BINS := $(patsubst %.cpp,bin/%,$(SRCS))
SAN  := $(patsubst %.cpp,bin/%-asan,$(SRCS))

.PHONY: all run asan clean

all: $(BINS)

bin/%: %.cpp | bin
	$(CXX) $(CXXFLAGS) -o $@ $<

bin/%-asan: %.cpp | bin
	$(CXX) $(SANITIZE) -o $@ $<

bin:
	mkdir -p bin

# Run every demo; any crash, leak or undefined behaviour fails the build
run: $(BINS)
	@for b in $(BINS); do echo "== $$b"; ./$$b || exit 1; done

asan: $(SAN)
	@for b in $(SAN); do echo "== $$b"; ./$$b || exit 1; done

clean:
	rm -rf bin
