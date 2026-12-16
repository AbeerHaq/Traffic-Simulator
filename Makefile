CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
LIBS = -lsfml-graphics -lsfml-window -lsfml-system
SOURCES = $(wildcard src/*.cpp)

TrafficSimulator: $(SOURCES) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o TrafficSimulator $(LIBS)

clean:
	rm -f TrafficSimulator
