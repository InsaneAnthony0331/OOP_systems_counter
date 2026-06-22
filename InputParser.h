#ifndef BASE_ADDITION_INPUT_PARSER_HPP
#define BASE_ADDITION_INPUT_PARSER_HPP

#include <string>

struct NumberRecord {
    int base;
    std::string value;
};

struct AdditionRequest {
    NumberRecord left;
    NumberRecord right;
    int result_base;
};

AdditionRequest read_request_from_file(const std::string& path);
void write_result_to_file(const std::string& path, int base, const std::string& value);

#endif
