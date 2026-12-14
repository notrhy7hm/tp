CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror

LABS = lab02 lab03 lab04 lab05 lab06 lab07
ORM_HEADER = .deps/sqlite_orm.h
ORM_URL = https://raw.githubusercontent.com/fnc12/sqlite_orm/v1.9.1/include/sqlite_orm/sqlite_orm.h

.PHONY: all clean run $(LABS)

all: $(LABS)

$(LABS):
	mkdir -p build
	$(CXX) $(CXXFLAGS) $@/main.cpp -o build/$@.a $(LDLIBS)

lab07: CXXFLAGS += -isystem .deps
lab07: LDLIBS += -lsqlite3
lab07: $(ORM_HEADER)

$(ORM_HEADER):
	mkdir -p .deps
	curl -fL $(ORM_URL) -o $@.tmp
	mv $@.tmp $@

run: all
	@for lab in $(LABS); do \
		echo "--- $$lab ---"; \
		./build/$$lab.a || exit 1; \
		echo ""; \
	done

clean:
	rm -rf build