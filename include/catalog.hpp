#pragma once
#include <istream>
#include <string>
#include <vector>

namespace curriculum {
struct Course {
    std::string code;
    std::string title;
    std::vector<std::string> prerequisites;
};
class Catalog {
public:
    // A failed load leaves the previously loaded catalog intact.
    void load(std::istream& input);
    const std::vector<Course>& courses() const noexcept { return courses_; }
    const Course* find(const std::string& code) const;
    std::vector<std::string> all_prerequisites(const std::string& code) const;
private:
    std::vector<Course> courses_;
};
std::string canonical_code(std::string value);
}
