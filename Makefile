CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic
PYTHON ?= python3

student_grade_calculator: main.cpp Student.cpp Student.h StudentSort.h
	$(CXX) $(CXXFLAGS) main.cpp Student.cpp -o $@

build/grade_report_tests: tests/grade_reports.cpp Student.cpp Student.h StudentSort.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/grade_reports.cpp Student.cpp -o $@

.PHONY: test clean
test: student_grade_calculator build/grade_report_tests
	./build/grade_report_tests
	$(PYTHON) scripts/check.py ./student_grade_calculator
clean:
	rm -f student_grade_calculator build/grade_report_tests
