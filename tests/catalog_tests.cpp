#include "catalog.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#define CHECK(x) do { if (!(x)) throw std::runtime_error("Check failed: " #x); } while (false)
void rejects(curriculum::Catalog& c, const std::string& input) {
    const auto old_size = c.courses().size();
    std::istringstream source(input); bool failed = false;
    try { c.load(source); } catch (const std::invalid_argument&) { failed = true; }
    CHECK(failed); CHECK(c.courses().size() == old_size);
}
int main() {
    try {
        curriculum::Catalog c;
        std::istringstream source("CS30,Advanced,CS20,MA10\r\nCS10,\"Intro, computing\"\r\nMA10,Math\r\nCS20,Structures,CS10\r\n\r\n");
        c.load(source);
        CHECK(c.courses().size() == 4); CHECK(c.courses()[0].code == "CS10");
        CHECK(c.find(" cs30 ")->title == "Advanced"); CHECK(c.find("CS10")->title == "Intro, computing");
        CHECK(c.find("XX10") == nullptr); CHECK(c.all_prerequisites("CS30").size() == 3);
        CHECK(c.all_prerequisites("CS30").size() == 3); CHECK(c.all_prerequisites("CS10").empty());
        rejects(c, ""); rejects(c, "CS10\n"); rejects(c, "CS10,\n"); rejects(c, "CS10,A\ncs10,B\n");
        rejects(c, "CS10,A,XX10\n"); rejects(c, "CS10,A,CS10\n");
        rejects(c, "CS10,A,CS20\nCS20,B,CS10\n"); rejects(c, "CS10,A,CS20,CS20\nCS20,B\n");
        rejects(c, "CS10,\"Unclosed\n"); rejects(c, "CS10,\"Closed\"text\n"); rejects(c, "CS10,A,\n");
        CHECK(c.find("CS30") != nullptr);
        std::istringstream diamond("AA,Root\nBB,Left,AA\nCC,Right,AA\nDD,Top,BB,CC\n");
        c.load(diamond); CHECK(c.courses().size() == 4); CHECK(c.all_prerequisites("DD").size() == 3);
        std::istringstream replacement("\xEF\xBB\xBF" "ZZ,\"A \"\"quoted\"\" title\"\n");
        c.load(replacement); CHECK(c.courses().size() == 1); CHECK(c.find("ZZ")->title == "A \"quoted\" title");
        std::cout << "Catalog parser, atomic reload, lookup and prerequisite graph checks passed.\n";
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
