#include "GradeLoader.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

static std::string get_string_after(const std::string &block, const std::string &key){
    std::string search = "\"" + key + "\"";
    size_t position = block.find(search);
    if(position == std::string::npos){
        return "";
    }
    size_t colon = block.find(':', position + search.size());
    if(colon == std::string::npos){
        return "";
    }
    size_t first_quote = block.find('"', colon + 1);
    if(first_quote == std::string::npos){
        return "";
    }
    size_t second_quote = block.find('"', first_quote + 1);
    if(second_quote == std::string::npos){
        return "";
    }
    return block.substr(first_quote + 1, second_quote - first_quote - 1);
}

static std::string get_number_after(const std::string &block, const std::string &key){
    std::string search = "\"" + key + "\"";
    size_t position = block.find(search);
    if(position == std::string::npos){
        return "";
    }
    size_t colon = block.find(':', position + search.size());
    if(colon == std::string::npos){
        return "";
    }
    size_t start = colon + 1;
    while((start < block.size()) && ((block[start] == ' ') || (block[start] == '\n') || (block[start] == '\r'))){
        start++;
    }
    if((start >= block.size()) || (block[start] == '"') || (block.substr(start, 4) == "null")){
        return "";
    }
    size_t end = start;
    while((end < block.size()) && (block[end] != ',') && (block[end] != '}') && (block[end] != '\n')){
        end++;
    }
    return block.substr(start, end - start);
}

static std::string get_instructors(const std::string &block){
    std::string result;
    std::string instructors[5] = {"instructor1", "instructor2", "instructor3", "instructor4", "instructor5"};
    for(int i = 0; i < 5; i++){
        std::string name = get_string_after(block, instructors[i]);
        if(!name.empty()){
            if(!result.empty()){
                result += ", ";
            }
            result += name;
        }
    }
    return result;
}

std::vector<GradeRecord> GradeLoader::load_file(const std::string &filename){
    std::vector<GradeRecord> records;
    std::ifstream file(filename);
    std::string text;
    std::string line;
    if(!file.is_open()){
        std::cout << "Failed to open file: " << std::endl;
        return records;
    }
    while(std::getline(file, line)){
        text += line;
        text += '\n';
    }
    size_t pos = 0;
    while(true){
        size_t key_pos = text.find("\"subject_id\"", pos);
        if(key_pos == std::string::npos){
            break;
        }
        size_t start = text.rfind('{', key_pos);
        if(start == std::string::npos){
            start = key_pos;
        }
        size_t next_key = text.find("\"subject_id\"", key_pos + 1);
        size_t end = text.size();
        if(next_key != std::string::npos){
            size_t prev_brace = text.rfind('{', next_key);
            if((prev_brace != std::string::npos) && (prev_brace > start)){
                end = prev_brace;
            }
            else{
                end = next_key;
            }
        }
        GradeRecord rec;
        std::string block = text.substr(start, end - start + 1);
        std::string subject = get_string_after(block, "subject_id");
        std::string number = get_string_after(block, "course_number");
        std::string section = get_string_after(block, "section_number");
        rec.course = subject + " " + number;
        if(!section.empty()){
            rec.course = rec.course + " (" + section + ")";
        }
        rec.title = get_string_after(block, "course_title");
        rec.instructor = get_instructors(block);
        std::string semester = get_string_after(block, "semester");
        std::string year = get_string_after(block, "year");
        if(year.empty()){
            year = get_number_after(block, "year");
        }
        if(year.empty()){
            year = "0";
        }
        rec.term = semester + " " + year;
        std::string gpa = get_number_after(block, "course_gpa");
        if(!gpa.empty()){
            rec.gpa_text = gpa;
        }
        else{
            rec.gpa_text = "No GPA";
        }
        std::string drop = get_number_after(block, "drop_percent");
        if(!drop.empty()){
            rec.drop_text = drop + "%";
        }
        else{
            rec.drop_text = "N/A";
        }
        records.push_back(rec);
        if((records.size() % 1000) == 0){
            std::cout << "Loaded " << records.size() << std::endl;
        }
        if(next_key == std::string::npos){
            break;
        }
        pos = next_key;
    }
    return records;
}