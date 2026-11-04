#pragma once

#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

/**
 * @file csv.hpp
 * @brief Small helpers for reading and writing the model's CSV files.
 */

namespace nodmodel {
namespace csv {

/**
 * @brief Read a two-column `name,value` CSV into an ordered list of pairs.
 * @param path Path to the CSV file.
 * @return Pairs in file order.
 * @throws std::runtime_error if the file cannot be opened.
 */
inline std::vector<std::pair<std::string, double>> read_name_value(
    const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }
    std::vector<std::pair<std::string, double>> out;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        const std::size_t comma = line.find(',');
        if (comma == std::string::npos) {
            continue;
        }
        const std::string name = line.substr(0, comma);
        const double value = std::stod(line.substr(comma + 1));
        out.emplace_back(name, value);
    }
    return out;
}

/**
 * @brief Read a `name,value` CSV into a map keyed by name.
 * @param path Path to the CSV file.
 * @return Map from name to value.
 * @throws std::runtime_error if the file cannot be opened.
 */
inline std::map<std::string, double> read_name_value_map(const std::string& path) {
    std::map<std::string, double> out;
    for (const auto& kv : read_name_value(path)) {
        out[kv.first] = kv.second;
    }
    return out;
}

/**
 * @brief Read an `index,value` CSV, ignoring the index column.
 * @param path Path to the CSV file.
 * @return Values in file order.
 * @throws std::runtime_error if the file cannot be opened.
 */
inline std::vector<double> read_index_value(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }
    std::vector<double> out;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        const std::size_t comma = line.find(',');
        if (comma == std::string::npos) {
            continue;
        }
        out.push_back(std::stod(line.substr(comma + 1)));
    }
    return out;
}

/**
 * @brief Read an `index,name,value` CSV into parallel name/value lists.
 * @param path Path to the CSV file.
 * @param[out] names Receives the names in file order.
 * @param[out] values Receives the values in file order.
 * @throws std::runtime_error if the file cannot be opened.
 */
inline void read_index_name_value(const std::string& path,
                                  std::vector<std::string>& names,
                                  std::vector<double>& values) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("cannot open " + path);
    }
    names.clear();
    values.clear();
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        std::stringstream ss(line);
        std::string field;
        std::getline(ss, field, ',');  // index
        std::getline(ss, field, ',');  // name
        names.push_back(field);
        std::getline(ss, field, ',');  // value
        values.push_back(std::stod(field));
    }
}

/**
 * @brief Write parallel name/value lists as a `name,value` CSV.
 * @param path Destination path.
 * @param names Names to write.
 * @param values Values to write; must be the same length as @p names.
 * @throws std::runtime_error if the file cannot be written.
 */
inline void write_name_value(const std::string& path,
                             const std::vector<std::string>& names,
                             const std::vector<double>& values) {
    std::FILE* fp = std::fopen(path.c_str(), "w");
    if (!fp) {
        throw std::runtime_error("cannot write " + path);
    }
    for (std::size_t i = 0; i < names.size(); ++i) {
        std::fprintf(fp, "%s,%.17g\n", names[i].c_str(), values[i]);
    }
    std::fclose(fp);
}

}  // namespace csv
}  // namespace nodmodel
