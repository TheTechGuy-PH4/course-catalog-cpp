#include "catalog.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
void load(curriculum::Catalog& catalog, const std::string& filename) {
    std::ifstream input(filename);
    if (!input) throw std::runtime_error("Cannot open catalog: " + filename);
    catalog.load(input);
}
void print(const curriculum::Course& c) {
    std::cout << c.code << " | " << c.title << "\n  Direct prerequisites: ";
    if (c.prerequisites.empty()) std::cout << "None";
    for (std::size_t i = 0; i < c.prerequisites.size(); ++i) std::cout << (i ? ", " : "") << c.prerequisites[i];
    std::cout << '\n';
}
void show(curriculum::Catalog& catalog, const std::string& code, bool total) {
    const auto* c = catalog.find(code);
    if (!c) throw std::invalid_argument("Course not found.");
    print(*c);
    if (total) {
        const auto all = catalog.all_prerequisites(code);
        std::cout << "  All unique prerequisites, including prerequisite chains: " << all.size() << '\n';
        for (const auto& key : all) std::cout << "    " << key << '\n';
    }
}
}
int main(int argc, char* argv[]) {
    curriculum::Catalog catalog;
    try {
        if (argc > 1) {
            std::string filename = "data/Curriculum.csv", action, code;
            for (int i = 1; i < argc; ++i) {
                const std::string arg = argv[i];
                if (arg == "--help") { std::cout << "course-catalog [--file PATH] --list | --course CODE | --prerequisites CODE\nRun without arguments for the interactive menu.\n"; return 0; }
                if (arg == "--file" && i + 1 < argc) filename = argv[++i];
                else if (action.empty() && arg == "--list") action = arg;
                else if (action.empty() && (arg == "--course" || arg == "--prerequisites") && i + 1 < argc) { action = arg; code = argv[++i]; }
                else throw std::invalid_argument("Unknown, repeated or incomplete argument. Use --help.");
            }
            if (action.empty()) throw std::invalid_argument("Choose --list, --course or --prerequisites.");
            load(catalog, filename);
            if (action == "--list") for (const auto& c : catalog.courses()) print(c);
            else show(catalog, code, action == "--prerequisites");
            return 0;
        }
        std::string choice, value;
        while (true) {
            std::cout << "\nCourse catalog\n1 Load catalog\n2 Find course\n3 List courses\n4 Prerequisite counts\n0 Exit\nChoice: ";
            if (!std::getline(std::cin, choice) || choice == "0") break;
            try {
                if (choice == "1") {
                    std::cout << "CSV path [data/Curriculum.csv]: ";
                    if (!std::getline(std::cin, value)) break;
                    load(catalog, value.empty() ? "data/Curriculum.csv" : value);
                    std::cout << "Loaded " << catalog.courses().size() << " courses.\n";
                } else if (choice == "3") {
                    if (catalog.courses().empty()) std::cout << "Load a catalog first.\n";
                    for (const auto& c : catalog.courses()) print(c);
                } else if (choice == "2" || choice == "4") {
                    std::cout << "Course code: "; if (!std::getline(std::cin, value)) break;
                    show(catalog, value, choice == "4");
                } else std::cout << "Choose a listed menu option.\n";
            } catch (const std::exception& error) { std::cout << "Error: " << error.what() << '\n'; }
        }
        std::cout << "Goodbye.\n";
    } catch (const std::exception& error) { std::cerr << "Error: " << error.what() << '\n'; return 2; }
}
