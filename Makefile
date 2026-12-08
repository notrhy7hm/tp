CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror

LABS = lab01 lab02 lab03 lab04 lab05

.PHONY: all clean $(LABS)

all: $(LABS)

$(LABS):
	mkdir -p build
	$(CXX) $(CXXFLAGS) $@/main.cpp -o build/$@.a

clean:
	rm -rf build
