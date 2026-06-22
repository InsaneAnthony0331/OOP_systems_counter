#include "InputParser.h"

#include "BigInteger.h"

#include <cctype>
#include <cstddef>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace {

    std::string trim(const std::string& text) {
        size_t first = 0;
        while (first < text.size() && std::isspace(static_cast<unsigned char>(text[first]))) {
            ++first;
        }

        size_t last = text.size();
        while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1]))) {
            --last;
        }

        return text.substr(first, last - first);
    }

    bool parse_int(const std::string& text, int& value) {
        const std::string stripped = trim(text);
        if (stripped.empty()) {
            return false;
        }

        int result = 0;
        for (char ch : stripped) {
            if (!std::isdigit(static_cast<unsigned char>(ch))) {
                return false;
            }
            result = result * 10 + (ch - '0');
            if (result > 36) {
                return false;
            }
        }

        value = result;
        return true;
    }

    bool is_valid_base(int base) {
        return base >= 2 && base <= 36;
    }

    std::string strip_quotes(const std::string& text) {
        const std::string stripped = trim(text);
        if (stripped.size() >= 2 && stripped.front() == '"' && stripped.back() == '"') {
            return stripped.substr(1, stripped.size() - 2);
        }
        return stripped;
    }

    bool try_parse_number_record(const std::string& line, NumberRecord& record) {
        const size_t colon = line.find(':');
        if (colon == std::string::npos) {
            return false;
        }

        int base = 0;
        if (!parse_int(line.substr(0, colon), base) || !is_valid_base(base)) {
            return false;
        }

        const std::string value = strip_quotes(line.substr(colon + 1));
        try {
            BigInteger::from_base_string(value, base);
        }
        catch (const std::exception&) {
            return false;
        }

        record = NumberRecord{ base, value };
        return true;
    }

}

AdditionRequest read_request_from_file(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        throw std::runtime_error("Cannot open input file");
    }

    std::vector<NumberRecord> numbers;
    int result_base = 0;
    bool has_result_base = false;

    std::string line;
    while (std::getline(input, line)) {
        const std::string stripped = trim(line);
        if (stripped.empty()) {
            continue;
        }

        if (numbers.size() < 2) {
            NumberRecord record{};
            if (try_parse_number_record(stripped, record)) {
                numbers.push_back(record);
            }
            continue;
        }

        int parsed_base = 0;
        if (parse_int(stripped, parsed_base) && is_valid_base(parsed_base)) {
            result_base = parsed_base;
            has_result_base = true;
            break;
        }
    }

    if (numbers.size() < 2 || !has_result_base) {
        throw std::runtime_error("Input file does not contain two valid numbers and a result base");
    }

    return AdditionRequest{ numbers[0], numbers[1], result_base };
}

void write_result_to_file(const std::string& path, int base, const std::string& value) {
    std::ofstream output(path);
    if (!output) {
        throw std::runtime_error("Cannot open output file");
    }
    output << base << ": \"" << value << "\"\n";
}
