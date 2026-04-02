#ifndef INTERPRETER_7945_HPP
#define INTERPRETER_7945_HPP

#include <string>

class Interpreter7945 {
public:
    Interpreter7945();
    
    /**
     * database.7945d'yi okuyup database.hpp ve database.cpp'ye çevirir
     */
    bool compile7945dToCpp(const std::string& databasePath = "./database.7945db");

private:
    std::string currentDatabasePath;
    
    std::string convert7945dToCppHeader();
    std::string convert7945dToCppSource(const std::string& content);
    
    std::string parse7945dFunctions(const std::string& content);
    std::string extractFunctionName(const std::string& line);
    std::string extractFuncName(const std::string& line);
    std::string convertFuncNameToCpp(const std::string& funcName);
    std::string generateFunctionBody(const std::string& funcName);
};

#endif // INTERPRETER_7945_HPP
