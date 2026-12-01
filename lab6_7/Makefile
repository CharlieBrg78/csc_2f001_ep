.SUFFIXES:         # remove all implicit rules (avoid conflicts with our own rules)
.SECONDARY:        # keep intermediates (object files)
.PHONY: all clean  # these targets are not real files

LDFLAGS  =
LIBS     =
CXX      = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror -g

BINS = bank monster

all: $(BINS)

bank: main.o
	$(CXX) $(LDFLAGS) -o $@ $^ $(LIBS)

monster: monster.o
	$(CXX) $(LDFLAGS) -o $@ $^ $(LIBS)

main.o: main.cpp treemap.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

monster.o: monster.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(BINS) *.o *~
