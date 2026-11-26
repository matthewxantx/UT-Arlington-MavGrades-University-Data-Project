CXX      = g++
CXXFLAGS = -std=gnu++17 -Wall -Wextra -O2 -MMD -MP $(shell pkg-config --cflags gtkmm-4.0)
LDFLAGS  = $(shell pkg-config --libs gtkmm-4.0)

grades: main.cpp GradeLoader.cpp GradesWindow.cpp GradeLoader.hpp GradeRecord.hpp GradesWindow.hpp
	$(CXX) $(CXXFLAGS) main.cpp GradeLoader.cpp GradesWindow.cpp -o grades $(LDFLAGS)

clean:
	rm -f grades grades.d