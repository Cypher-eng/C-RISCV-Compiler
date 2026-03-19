# Based on https://stackoverflow.com/a/52036564 which is well worth reading!

CXXFLAGS := -std=c++20
CXXFLAGS += -Wall
CXXFLAGS += -Wextra
CXXFLAGS += -Werror
CXXFLAGS += -fsanitize=address -fsanitize-recover=address
CXXFLAGS += -static-libasan
CXXFLAGS += -fsanitize=leak
CXXFLAGS += -fsanitize=undefined
CXXFLAGS += -I include -I build
ifdef DEBUG
CXXFLAGS += -g
CXXFLAGS += -O0
CXXFLAGS += -rdynamic
CXXFLAGS += --coverage
CXXFLAGS += -DDEBUG
else
CXXFLAGS += -O3
endif

SOURCES := $(wildcard src/*.cpp)
DEPENDENCIES := $(patsubst src/%.cpp,build/%.d,$(SOURCES))

OBJECTS := $(patsubst src/%.cpp,build/%.o,$(SOURCES))
OBJECTS += build/parser.tab.o build/lexer.yy.o

.PHONY: default clean coverage

default: build/c_compiler

build/c_compiler: $(OBJECTS)
	@find . -name "*.gcda" -delete
	@mkdir -p build
	g++ $(CXXFLAGS) -o $@ $^

-include $(DEPENDENCIES)
-include build/parser.tab.d build/lexer.yy.d

build/%.o: src/%.cpp Makefile
	@mkdir -p $(@D)
	g++ $(CXXFLAGS) -MMD -MP -c $< -o $@

build/parser.tab.cpp build/parser.tab.hpp: src/parser.y
	@mkdir -p build
	bison -v -d src/parser.y -o build/parser.tab.cpp

build/lexer.yy.cpp: src/lexer.flex build/parser.tab.hpp
	@mkdir -p build
	flex -o build/lexer.yy.cpp src/lexer.flex

build/parser.tab.o: build/parser.tab.cpp
	g++ $(CXXFLAGS) -MMD -MP -c $< -o $@

build/lexer.yy.o: build/lexer.yy.cpp
	g++ $(CXXFLAGS) -MMD -MP -c $< -o $@

ifdef DEBUG
coverage:
	@rm -rf coverage/
	@mkdir -p coverage
	lcov -c --no-external --exclude "`pwd`/src/lexer.*" --exclude "`pwd`/src/parser.*" --exclude "`pwd`/build/*" -d . -o coverage/cov.info
	genhtml coverage/cov.info -o coverage
	@find . -name "*.gcda" -delete
endif

clean:
	@rm -rf coverage/
	@rm -rf build/
