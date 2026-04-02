#include "Interpreter7945.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    std::cout << "--- 7945DB C++ Compiler ---" << std::endl;
    std::string dbPath = "./database.7945db";
    
    Interpreter7945 interpreter;
    if (interpreter.compile7945dToCpp(dbPath)) {
        return 0; // Success
    } else {
        return 1; // Error
    }
}
