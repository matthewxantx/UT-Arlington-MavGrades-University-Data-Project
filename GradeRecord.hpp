#pragma once
#include <string>
#include <vector>

struct GradeRecord {
    std::string course;
    std::string title;
    std::string instructor;
    std::string term;
    std::string gpa_text;
    std::string drop_text;
    std::string dept;
    std::string number;
    std::vector<std::string> instructors;
    int students = 0;
    bool has_gpa = false;
    double gpa = 0.0;
};