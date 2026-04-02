#include "Interpreter7945.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <regex>

Interpreter7945::Interpreter7945() {
    currentDatabasePath = "./database.7945db";
}

bool Interpreter7945::compile7945dToCpp(const std::string& databasePath) {
    try {
        currentDatabasePath = databasePath;
        
        std::string sourcePath = "database.7945d";
        std::string targetHeaderFile = "include/database.hpp";
        std::string targetSourceFile = "src/database.cpp";
        
        std::ifstream inFile(sourcePath);
        if (!inFile.is_open()) {
            std::cerr << "❌ Hata: database.7945d dosyasi bulunamadi!" << std::endl;
            return false;
        }

        std::stringstream buffer;
        buffer << inFile.rdbuf();
        std::string content = buffer.str();
        
        std::cout << "🔧 database.7945d → database.hpp / database.cpp çevriliyor..." << std::endl;
        
        std::string headerCode = convert7945dToCppHeader();
        std::string sourceCode = convert7945dToCppSource(content);
        
        std::ofstream outHeader(targetHeaderFile);
        if (outHeader.is_open()) {
            outHeader << headerCode;
            outHeader.close();
            std::cout << "✅ database.hpp oluşturuldu!" << std::endl;
        }
        
        std::ofstream outSource(targetSourceFile);
        if (outSource.is_open()) {
            outSource << sourceCode;
            outSource.close();
            std::cout << "✅ database.cpp oluşturuldu!" << std::endl;
        }

        return true;
    } catch (const std::exception& e) {
        std::cerr << "❌ Çeviri hatası: " << e.what() << std::endl;
        return false;
    }
}

std::string Interpreter7945::convert7945dToCppHeader() {
    std::string code = R"(#ifndef DATABASE_7945_HPP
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
)";
    return code;
}

std::string Interpreter7945::convert7945dToCppSource(const std::string& content) {
    std::string jsCode = R"CODE(#include "database.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <stdexcept>

Database7945::Database7945() {}

Database7945& Database7945::file(const std::string& filePath) {
    if (filePath.find(".7945db") == std::string::npos) {
        throw std::runtime_error("Geçersiz dosya uzantısı. .7945db dosyası gerekiyor.");
    }
    this->currentFile = filePath;
    std::ifstream f(filePath.c_str());
    if (f.good()) {
        f.close();
        this->loadFromFile(filePath);
    } else {
        this->saveToFile();
    }
    return *this;
}

Database7945& Database7945::add(const json& options) {
    if (this->currentFile.empty()) throw std::runtime_error("Önce database dosyası belirtin");
    
    std::string type = options.value("type", "");
    if (type == "table") {
        this->addTable(options.value("name", ""));
    } else if (type == "variable") {
        this->addVariable(options.value("table", ""), 
                          options.value("name", ""), 
                          options.value("value", ""), 
                          options.value("cstm_value", json("none")));
    }
    this->saveToFile();
    return *this;
}

json Database7945::get(const json& options) {
    std::string table = options.value("table", "");
    std::string name = options.value("name", "");
    if (tables.count(table) && tables[table].variables.count(name)) {
        return tables[table].variables[name].value;
    }
    throw std::runtime_error("Değişken bulunamadı: " + table + "." + name);
}

Database7945& Database7945::set(const std::string& table, const std::string& name, const json& value) {
    if (tables.count(table) && tables[table].variables.count(name)) {
        tables[table].variables[name].value = value;
        this->saveToFile();
        return *this;
    }
    throw std::runtime_error("Değişken bulunamadı: " + table + "." + name);
}

Database7945& Database7945::show() {
    std::cout << "\n=== 7945 DATABASE ===" << std::endl;
    for (const auto& tablePair : tables) {
        std::cout << "\n" << tablePair.first << ":" << std::endl;
        for (const auto& varPair : tablePair.second.variables) {
            std::cout << "  " << varPair.first << ": " << varPair.second.value.dump() << std::endl;
        }
    }
    std::cout << "\n=====================\n" << std::endl;
    return *this;
}

void Database7945::addTable(const std::string& name) {
    if (tables.find(name) == tables.end()) {
        tables[name] = TableData();
    }
}

void Database7945::addVariable(const std::string& table, const std::string& name, const std::string& valueType, const json& customValue) {
    if (tables.find(table) == tables.end()) this->addTable(table);
    
    json value;
    try {
        if (customValue.is_string() && customValue.get<std::string>() == "none") {
            if (valueType == "num") value = 0;
            else if (valueType == "bool") value = false;
            else value = "";
        } else {
            value = customValue;
        }
    } catch (...) {
        value = customValue; // Object/Array etc
    }
    
    VariableData vd;
    vd.value = value;
    vd.type = valueType;
    tables[table].variables[name] = vd;
}

void Database7945::saveToFile() {
    if (this->currentFile.empty()) return;
    
    json data;
    json tablesJson;
    for (const auto& tablePair : tables) {
        json varsObj;
        for (const auto& varPair : tablePair.second.variables) {
            json varInfo;
            varInfo["value"] = varPair.second.value;
            varInfo["type"] = varPair.second.type;
            varsObj[varPair.first] = varInfo;
        }
        json tblInfo;
        tblInfo["variables"] = varsObj;
        tblInfo["created"] = tablePair.second.created;
        tablesJson[tablePair.first] = tblInfo;
    }
    data["tables"] = tablesJson;
    
    std::string jsonStr = data.dump();
    std::string encrypted = encryptData(jsonStr);
    
    std::ofstream out(this->currentFile, std::ios::binary);
    out.write(encrypted.c_str(), encrypted.size());
    out.close();
}

void Database7945::loadFromFile(const std::string& filePath) {
    try {
        std::ifstream in(filePath, std::ios::binary);
        std::stringstream buffer;
        buffer << in.rdbuf();
        std::string encrypted = buffer.str();
        
        if (encrypted.empty()) return;
        
        std::string decrypted = decryptData(encrypted);
        json data = json::parse(decrypted);
        
        tables.clear();
        if (data.contains("tables")) {
            for (auto it = data["tables"].begin(); it != data["tables"].end(); ++it) {
                TableData td;
                if (it.value().contains("created") && it.value()["created"].is_string()) {
                    td.created = it.value()["created"].get<std::string>();
                }
                if (it.value().contains("variables")) {
                    for (auto vit = it.value()["variables"].begin(); vit != it.value()["variables"].end(); ++vit) {
                        VariableData vd;
                        vd.value = vit.value().value("value", json());
                        vd.type = vit.value().value("type", "");
                        td.variables[vit.key()] = vd;
                    }
                }
                tables[it.key()] = td;
            }
        }
    } catch (...) {
        tables.clear();
    }
}

std::string Database7945::encryptData(const std::string& data) {
    const unsigned char key[32] = "7945db-secret-00000000000000000";
    unsigned char iv[16];
    RAND_bytes(iv, sizeof(iv));

    auto ctx_del = [](EVP_CIPHER_CTX* p){ if (p) EVP_CIPHER_CTX_free(p); };
    std::unique_ptr<EVP_CIPHER_CTX, decltype(ctx_del)> ctx(EVP_CIPHER_CTX_new(), ctx_del);
    if (!ctx) throw std::runtime_error("EVP_CIPHER_CTX_new failed");

    EVP_EncryptInit_ex(ctx.get(), EVP_aes_256_cbc(), NULL, key, iv);

    std::string encrypted(data.length() + EVP_CIPHER_block_size(EVP_aes_256_cbc()), '\0');
    int outlen1 = 0, outlen2 = 0;

    EVP_EncryptUpdate(ctx.get(), (unsigned char*)&encrypted[0], &outlen1,
                      (const unsigned char*)data.c_str(), data.length());
    EVP_EncryptFinal_ex(ctx.get(), (unsigned char*)&encrypted[0] + outlen1, &outlen2);

    encrypted.resize(outlen1 + outlen2);
    return std::string((char*)iv, 16) + encrypted;
}

std::string Database7945::decryptData(const std::string& encrypted) {
    if (encrypted.length() < 16) throw std::runtime_error("Database dosyasi okunamiyor");

    const unsigned char key[32] = "7945db-secret-00000000000000000";
    std::string iv_str    = encrypted.substr(0, 16);
    std::string cipher_str = encrypted.substr(16);

    auto ctx_del = [](EVP_CIPHER_CTX* p){ if (p) EVP_CIPHER_CTX_free(p); };
    std::unique_ptr<EVP_CIPHER_CTX, decltype(ctx_del)> ctx(EVP_CIPHER_CTX_new(), ctx_del);
    if (!ctx) throw std::runtime_error("EVP_CIPHER_CTX_new failed");

    EVP_DecryptInit_ex(ctx.get(), EVP_aes_256_cbc(), NULL, key,
                       (const unsigned char*)iv_str.c_str());

    std::string decrypted(cipher_str.length() + EVP_CIPHER_block_size(EVP_aes_256_cbc()), '\0');
    int outlen1 = 0, outlen2 = 0;

    if (EVP_DecryptUpdate(ctx.get(), (unsigned char*)&decrypted[0], &outlen1,
                          (const unsigned char*)cipher_str.c_str(), cipher_str.length()) != 1) {
        throw std::runtime_error("Database dosyasi okunamiyor (decrypt update)");
    }
    if (EVP_DecryptFinal_ex(ctx.get(), (unsigned char*)&decrypted[0] + outlen1, &outlen2) != 1) {
        throw std::runtime_error("Database dosyasi okunamiyor (decrypt final)");
    }

    decrypted.resize(outlen1 + outlen2);
    return decrypted;
}

// === DATABASE.7945d'DEN ÇEVRİLEN FONKSİYONLAR ===

)CODE";

    jsCode += this->parse7945dFunctions(content);
    return jsCode;
}

std::string Interpreter7945::parse7945dFunctions(const std::string& content) {
    std::string jsFunctions = "";
    std::stringstream ss(content);
    std::string line;
    std::string currentFunc = "";
    bool bodyWritten = false;

    while (std::getline(ss, line)) {
        // Trim whitespace and CR
        auto first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) { line = ""; }
        else { line.erase(0, first); line.erase(line.find_last_not_of(" \t\r\n") + 1); }

        if (line.find("require\"$CURRENT_DATABASE_PATH\"") != std::string::npos) {
            continue;
        }

        // Start of a func block: func.xxx = [
        if (line.find("func.") != std::string::npos &&
            line.find("[")     != std::string::npos &&
            line.find("=")     != std::string::npos &&
            currentFunc.empty()) {
            std::string funcName = this->extractFunctionName(line);
            currentFunc = funcName;
            bodyWritten = false;
            jsFunctions += "json Database7945::" + convertFuncNameToCpp(funcName) + "(const json& args) {\n";
            jsFunctions += "    std::cout << \"🔧 " + funcName + " calistiriliyor...\" << std::endl;\n";
        }

        // name.func line inside a block → write the implementation body
        if (!currentFunc.empty() && line.find("name.func") != std::string::npos) {
            std::string actualFuncName = this->extractFuncName(line);
            jsFunctions += this->generateFunctionBody(actualFuncName);
            bodyWritten = true;
        }

        // End of block: ]; — close the function
        if (line == "];" && !currentFunc.empty()) {
            // If no name.func was found in the block, emit a default return
            if (!bodyWritten) {
                jsFunctions += "    json result;\n";
                jsFunctions += "    result[\"executed\"] = \"" + currentFunc + "\";\n";
                jsFunctions += "    result[\"args\"] = args;\n";
                jsFunctions += "    return result;\n";
            }
            jsFunctions += "}\n\n";
            currentFunc = "";
            bodyWritten = false;
        }
    }

    return jsFunctions;
}

std::string Interpreter7945::extractFunctionName(const std::string& line) {
    std::regex re("func\\.([^\\[\\.=]+(?:\\.[^\\[\\.=]+)*)");
    std::smatch match;
    if (std::regex_search(line, match, re)) {
        std::string name = match[1].str();
        // Remove trailing space if any
        name.erase(name.find_last_not_of(" \t") + 1);
        return name;
    }
    return "unknown";
}

std::string Interpreter7945::extractFuncName(const std::string& line) {
    std::regex re("name\\.func\\s*=\\s*\"([^\"]+)\"");
    std::smatch match;
    if (std::regex_search(line, match, re)) {
        return match[1].str();
    }
    return "unknown";
}

std::string Interpreter7945::convertFuncNameToCpp(const std::string& funcName) {
    std::string result;
    bool capitalizeNext = false;
    for (char c : funcName) {
        if (c == '.') {
            capitalizeNext = true;
        } else {
            if (capitalizeNext) {
                result += std::toupper(c);
                capitalizeNext = false;
            } else {
                result += c;
            }
        }
    }
    return result;
}

std::string Interpreter7945::generateFunctionBody(const std::string& funcName) {
    if (funcName == "list.all.tables") {
        return "    json result = json::array();\n    for (const auto& pair : tables) result.push_back(pair.first);\n    return result;\n";
    } else if (funcName == "get.table.info") {
        return "    std::string tableName = args.value(\"tableName\", \"\");\n    if (tables.find(tableName) == tables.end()) throw std::runtime_error(\"Tablo bulunamadi\");\n    json result;\n    result[\"variableCount\"] = tables[tableName].variables.size();\n    result[\"created\"] = tables[tableName].created.empty() ? \"unknown\" : tables[tableName].created;\n    return result;\n";
    } else if (funcName == "read.variable") {
        return "    return this->get({{\"table\", args.value(\"tableName\", \"\")}, {\"name\", args.value(\"varName\", \"\")}});\n";
    } else if (funcName == "list.table.variables") {
        return "    std::string tableName = args.value(\"tableName\", \"\");\n    if (tables.find(tableName) == tables.end()) throw std::runtime_error(\"Tablo bulunamadi\");\n    json result = json::array();\n    for (const auto& pair : tables[tableName].variables) result.push_back(pair.first);\n    return result;\n";
    } else if (funcName == "search.database") {
        return "    json results = json::array();\n    std::string term = args.value(\"searchTerm\", \"\");\n    for (const auto& t : tables) {\n        for (const auto& v : t.second.variables) {\n            std::string valStr = v.second.value.dump();\n            if (valStr.find(term) != std::string::npos) {\n                json m; m[\"table\"] = t.first; m[\"variable\"] = v.first; m[\"value\"] = v.second.value;\n                results.push_back(m);\n            }\n        }\n    }\n    return results;\n";
    } else if (funcName == "database.statistics") {
        return "    json result;\n    result[\"tableCount\"] = tables.size();\n    size_t vars = 0;\n    for (const auto& t : tables) vars += t.second.variables.size();\n    result[\"totalVariables\"] = vars;\n    return result;\n";
    } else {
        // Default: always return a valid json so generated code has no missing-return warnings
        return "    json result;\n    result[\"executed\"] = \"" + funcName + "\";\n    result[\"args\"] = args;\n    return result;\n";
    }
}
