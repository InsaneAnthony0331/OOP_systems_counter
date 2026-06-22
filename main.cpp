#include "BigInteger.h"
#include "InputParser.h"

#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string input_path;
    std::string output_path;

    if (argc >= 3) {
        input_path = argv[1];
        output_path = argv[2];
    }
    else {
        std::cout << "Input file: ";
        std::getline(std::cin, input_path);
        std::cout << "Output file: ";
        std::getline(std::cin, output_path);
    }

    try {
        const AdditionRequest request = read_request_from_file(input_path);

        BigInteger sum = BigInteger::from_base_string(request.left.value, request.left.base);
        const BigInteger right = BigInteger::from_base_string(request.right.value, request.right.base);
        sum.add(right);

        const std::string answer = sum.to_base_string(request.result_base);
        write_result_to_file(output_path, request.result_base, answer);

        std::cout << "Result written to " << output_path << '\n';
    }
    catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
