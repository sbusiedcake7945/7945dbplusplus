#ifndef DATABASE_7945_HPP
#define DATABASE_7945_HPP

#include <string>
#include <map>
#include <vector>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct VariableData {
    json value;
    std::string type;
};

struct TableData {
    std::string created;
    std::map<std::string, VariableData> variables;
};

class Database7945 {
public:
    Database7945();

    Database7945& file(const std::string& filePath);
    Database7945& add(const json& options);
    
    json get(const json& options);
    Database7945& set(const std::string& table, const std::string& name, const json& value);
    Database7945& show();

    void addTable(const std::string& name);
    void addVariable(const std::string& table, const std::string& name, const std::string& valueType, const json& customValue = "none");

    void saveToFile();
    void loadFromFile(const std::string& filePath);

    // === DATABASE.7945d'DEN ÇEVRİLEN FONKSİYONLAR ===
    json listTables(const json& args = json::object());
    json getTableDetails(const json& args = json::object());
    json readVariable(const json& args = json::object());
    json readWithConditions(const json& args = json::object());
    json listVariables(const json& args = json::object());
    json searchValues(const json& args = json::object());
    json getStatistics(const json& args = json::object());
    json findRelationships(const json& args = json::object());
    json getVariableHistory(const json& args = json::object());
    json analyzeSchema(const json& args = json::object());
    json readBackup(const json& args = json::object());
    json generateSummary(const json& args = json::object());
    json exportData(const json& args = json::object());
    json validateData(const json& args = json::object());

private:
    std::map<std::string, TableData> tables;
    std::string currentFile;

    std::string encryptData(const std::string& data);
    std::string decryptData(const std::string& encrypted);
};

#endif // DATABASE_7945_HPP
