// Exercise 6: the function is correct; you write the tests.
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int passes = 0;
int failures = 0;
void check(bool condition, const std::string& message) {
    std::cout << (condition ? "  PASS  " : "  FAIL  ") << message << '\n';
    if (condition) ++passes; else ++failures;
}

// Given and correct: where a staged copy of a project file is stored.
fs::path stageFile(const fs::path& root, const std::string& name) {
    return root / ".minigit" / "stage" / name;
}

int main() {
    const fs::path root = "course/repo";

    // 1. A top-level file goes straight into the stage folder.
    check(stageFile(root, "notes.txt") == root / ".minigit" / "stage" / "notes.txt",
          "top-level file is staged in .minigit/stage");

    // 2. A file in a sub-folder keeps its sub-folder inside the stage.
    check(stageFile(root, "docs/notes.txt") == root / ".minigit" / "stage" / "docs" / "notes.txt",
          "sub-folder file keeps its folder inside the stage");

    // 3. The staged copy keeps the file's own name.
    check(stageFile(root, "docs/notes.txt").filename() == "notes.txt",
          "filename() of the staged path is the file's own name");

    if (passes < 3) {
        std::cout << "  FAIL  write at least three passing checks (you have " << passes << ")\n";
        ++failures;
    }
    return failures == 0 ? 0 : 1;
}
