#pragma once
#include "GradeRecord.hpp"
#include <string>
#include <vector>

struct GradeLoader{
    std::vector<GradeRecord> load_file(const std::string &filename);
};