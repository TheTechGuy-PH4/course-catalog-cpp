#include "catalog.hpp"
#include <algorithm>
#include <cctype>
#include <map>
#include <queue>
#include <set>
#include <stdexcept>

namespace curriculum {
namespace {
std::string trim(std::string value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}
std::vector<std::string> fields(const std::string& line) {
    std::vector<std::string> result;
    std::string value;
    bool quoted = false, closed = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (quoted) {
            if (c == '"' && i + 1 < line.size() && line[i + 1] == '"') { value += '"'; ++i; }
            else if (c == '"') { quoted = false; closed = true; }
            else value += c;
        } else if (c == ',') {
            result.push_back(trim(value)); value.clear(); closed = false;
        } else if (c == '"') {
            if (!trim(value).empty() || closed) throw std::invalid_argument("Unexpected quote in CSV field.");
            value.clear(); quoted = true;
        } else {
            if (closed && c != ' ' && c != '\t' && c != '\r') throw std::invalid_argument("Text after closing CSV quote.");
            value += c;
        }
    }
    if (quoted) throw std::invalid_argument("Unclosed CSV quote; multiline fields are not supported.");
    result.push_back(trim(value));
    return result;
}
}
std::string canonical_code(std::string value) {
    value = trim(value);
    for (char& c : value) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if (value.size() < 2 || value.size() > 20 || value[0] < 'A' || value[0] > 'Z' ||
        !std::all_of(value.begin(), value.end(), [](char c) { return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'); }))
        throw std::invalid_argument("Course codes need 2–20 ASCII letters/digits, beginning with a letter.");
    return value;
}
void Catalog::load(std::istream& input) {
    std::vector<Course> pending;
    std::map<std::string, std::size_t> index;
    std::string line;
    std::size_t line_number = 0, bytes = 0;
    while (std::getline(input, line)) {
        ++line_number; bytes += line.size();
        if (bytes > 10 * 1024 * 1024 || line.size() > 65536) throw std::invalid_argument("Catalog input exceeds the size limit.");
        if (line_number == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
        if (trim(line).empty()) continue;
        try {
            const auto row = fields(line);
            if (row.size() < 2 || row.size() > 130 || row[1].empty() || row[1].size() > 200)
                throw std::invalid_argument("Each row needs a code, title and optional prerequisite codes.");
            Course course{canonical_code(row[0]), row[1], {}};
            std::set<std::string> seen;
            for (std::size_t i = 2; i < row.size(); ++i) {
                const auto prerequisite = canonical_code(row[i]);
                if (!seen.insert(prerequisite).second) throw std::invalid_argument("Duplicate prerequisite.");
                course.prerequisites.push_back(prerequisite);
            }
            if (!index.emplace(course.code, pending.size()).second) throw std::invalid_argument("Duplicate course code.");
            pending.push_back(std::move(course));
            if (pending.size() > 10000) throw std::invalid_argument("At most 10000 courses are supported.");
        } catch (const std::invalid_argument& error) {
            throw std::invalid_argument("Line " + std::to_string(line_number) + ": " + error.what());
        }
    }
    if (input.bad()) throw std::runtime_error("Could not read catalog input.");
    if (pending.empty()) throw std::invalid_argument("Catalog contains no courses.");
    std::vector<std::size_t> remaining(pending.size());
    std::vector<std::vector<std::size_t>> dependents(pending.size());
    std::queue<std::size_t> ready;
    for (std::size_t i = 0; i < pending.size(); ++i) {
        remaining[i] = pending[i].prerequisites.size();
        if (remaining[i] == 0) ready.push(i);
        for (const auto& prerequisite : pending[i].prerequisites) {
            const auto found = index.find(prerequisite);
            if (found == index.end()) throw std::invalid_argument("Unknown prerequisite " + prerequisite + " in " + pending[i].code + ".");
            dependents[found->second].push_back(i);
        }
    }
    std::size_t visited = 0;
    while (!ready.empty()) {
        const auto i = ready.front(); ready.pop(); ++visited;
        for (const auto next : dependents[i]) if (--remaining[next] == 0) ready.push(next);
    }
    if (visited != pending.size()) throw std::invalid_argument("Catalog contains a prerequisite cycle.");
    std::sort(pending.begin(), pending.end(), [](const Course& a, const Course& b) { return a.code < b.code; });
    courses_.swap(pending);
}
const Course* Catalog::find(const std::string& code) const {
    const auto key = canonical_code(code);
    const auto it = std::lower_bound(courses_.begin(), courses_.end(), key, [](const Course& c, const std::string& k) { return c.code < k; });
    return it != courses_.end() && it->code == key ? &*it : nullptr;
}
std::vector<std::string> Catalog::all_prerequisites(const std::string& code) const {
    const auto* course = find(code);
    if (!course) throw std::invalid_argument("Course not found.");
    std::set<std::string> result;
    auto pending = course->prerequisites;
    while (!pending.empty()) {
        const auto key = pending.back(); pending.pop_back();
        if (!result.insert(key).second) continue;
        const auto* prerequisite = find(key);
        pending.insert(pending.end(), prerequisite->prerequisites.begin(), prerequisite->prerequisites.end());
    }
    return {result.begin(), result.end()};
}
}
