#ifndef CONFIG_READER_H
#define CONFIG_READER_H

#include <string>
#include <map>
#include <fstream>
#include <sstream>

class ConfigReader {
private:
    std::map<std::string, std::map<std::string, std::string>> data;

    std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, last - first + 1);
    }

public:
    ConfigReader() {}

    bool load(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        std::string currentSection = "";
        std::string line;

        while (std::getline(file, line)) {
            line = trim(line);

            // Skip empty lines and comments
            if (line.empty() || line[0] == '#' || line[0] == ';') {
                continue;
            }

            // Check for section
            if (line[0] == '[' && line[line.length() - 1] == ']') {
                currentSection = line.substr(1, line.length() - 2);
                continue;
            }

            // Parse key=value
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = trim(line.substr(0, pos));
                std::string value = trim(line.substr(pos + 1));
                data[currentSection][key] = value;
            }
        }

        file.close();
        return true;
    }

    std::string get(const std::string& section, const std::string& key, const std::string& defaultValue = "") {
        if (data.find(section) != data.end()) {
            if (data[section].find(key) != data[section].end()) {
                return data[section][key];
            }
        }
        return defaultValue;
    }

    int getInt(const std::string& section, const std::string& key, int defaultValue = 0) {
        std::string value = get(section, key);
        if (value.empty()) {
            return defaultValue;
        }
        try {
            return std::stoi(value);
        } catch (...) {
            return defaultValue;
        }
    }

    bool getBool(const std::string& section, const std::string& key, bool defaultValue = false) {
        std::string value = get(section, key);
        if (value.empty()) {
            return defaultValue;
        }
        // Convert to lowercase for comparison
        for (char& c : value) {
            c = std::tolower(c);
        }
        return (value == "true" || value == "1" || value == "yes" || value == "on");
    }
};

#endif // CONFIG_READER_H
