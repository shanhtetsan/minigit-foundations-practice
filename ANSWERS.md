# HW9 Practice Answers

## Exercise 1. Predict the output

| Line | Prediction | Actual (Linux, g++ -std=c++17) | Right? |
|---|---|---|---|
| a | `repo/.minigit/HEAD` | `repo/.minigit/HEAD` | yes |
| b | `/HEAD` | `/HEAD` | yes |
| c | `notes.txt` | `notes.txt` | yes |
| d | `docs` | `docs` | yes |
| e | `1` | `1` | yes |
| f | `.txt` | `.txt` | yes |

Line b is the trap: when the right side of `/` is an absolute path (`"/HEAD"`), it replaces the left side, so `repo` is lost.

## Exercise 2. Lost newlines

`std::getline` reads a line and throws away the `\n`, and the loop never adds it back, so `"a\nb\n"` becomes `"ab"`. Fix: read the whole stream at once, in binary mode so nothing is changed.

```cpp
std::string readAll(const std::filesystem::path& file) {
    std::ifstream input(file, std::ios::binary);
    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}
```

## Exercise 3. Two path mistakes

1. `metadataDirectory` builds the path with a string and `"/.minigit"`. On Windows the separator is `\`, so the result does not compare equal to `root / ".minigit"`. Fix: `return root / ".minigit";`
2. `headFile` appends `"/HEAD"`. That is an absolute path, so `/` replaces everything on the left and the result is just `/HEAD` on every system. Fix: `return metadataDirectory(root) / "HEAD";`

## Exercise 4. Fill in the blanks

```cpp
bool save(const std::filesystem::path& file, const std::string& text) {
    if (file.has_parent_path()) {                              // (1)
        std::filesystem::create_directories(file.parent_path()); // (2)
    }
    std::ofstream output(file);
    if (!output) {                                             // (3)
        return false;
    }
    output << text;
    return static_cast<bool>(output);                          // (4)
}
```
