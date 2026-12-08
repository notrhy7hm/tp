CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror

LABS = lab02 lab03 lab04 lab05

.PHONY: all clean $(LABS)

all: $(LABS)

$(LABS):
	mkdir -p build
	$(CXX) $(CXXFLAGS) $@/main.cpp -o build/$@.a

run: all
	@for lab in $(LABS); do \
		echo "--- &&lab ---"; \
		./build/$$lab.a || exit 1; \
		echo ""; \
	done

clean:
	rm -rf build
