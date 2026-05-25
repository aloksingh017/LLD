#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>

// ----------------------
// File Entity
// ----------------------
class File
{
public:
    std::string name;
    std::string extension;
    size_t size; // in bytes

    File(std::string name, std::string extension, size_t size)
        : name(name), extension(extension), size(size) {}
};

// ----------------------
// Strategy Interface
// ----------------------
class SearchStrategy
{
public:
    virtual bool matches(const File &file) const = 0;
    virtual ~SearchStrategy() = default;
};

// ----------------------
// Concrete Strategies
// ----------------------

// 1. Size Strategy
class SizeSearchStrategy : public SearchStrategy
{
private:
    size_t minSize;
    size_t maxSize;

public:
    SizeSearchStrategy(size_t minSize, size_t maxSize)
        : minSize(minSize), maxSize(maxSize) {}

    bool matches(const File &file) const override
    {
        return file.size >= minSize && file.size <= maxSize;
    }
};

// 2. Extension Strategy
class ExtensionSearchStrategy : public SearchStrategy
{
private:
    std::string extension;

public:
    ExtensionSearchStrategy(const std::string &ext)
        : extension(ext) {}

    bool matches(const File &file) const override
    {
        return file.extension == extension;
    }
};

// 3. Name Substring Strategy
class NameSearchStrategy : public SearchStrategy
{
private:
    std::string substring;

public:
    NameSearchStrategy(const std::string &sub)
        : substring(sub) {}

    bool matches(const File &file) const override
    {
        return file.name.find(substring) != std::string::npos;
    }
};

// ----------------------
// File Searcher
// ----------------------
class FileSearcher
{
public:
    std::vector<File> search(const std::vector<File> &files, const SearchStrategy &strategy)
    {
        std::vector<File> result;

        for (const auto &file : files)
        {
            if (strategy.matches(file))
            {
                result.push_back(file);
            }
        }

        return result;
    }
};

// ----------------------
// Demo
// ----------------------
int main()
{
    std::vector<File> files = {
        File("report", "pdf", 1 * 1024 * 1024),
        File("image", "jpg", 3 * 1024 * 1024),
        File("notes", "txt", 500 * 1024),
        File("presentation", "pdf", 5 * 1024 * 1024)};

    FileSearcher searcher;

    // Example 1: Find files < 2MB
    SizeSearchStrategy sizeStrategy(0, 2 * 1024 * 1024);
    auto smallFiles = searcher.search(files, sizeStrategy);

    std::cout << "Files < 2MB:\n";
    for (const auto &f : smallFiles)
    {
        std::cout << f.name << "." << f.extension << "\n";
    }

    // Example 2: Find .pdf files
    ExtensionSearchStrategy pdfStrategy("pdf");
    auto pdfFiles = searcher.search(files, pdfStrategy);

    std::cout << "\nPDF Files:\n";
    for (const auto &f : pdfFiles)
    {
        std::cout << f.name << "." << f.extension << "\n";
    }

    // Example 3: Name contains "rep"
    NameSearchStrategy nameStrategy("rep");
    auto nameFiles = searcher.search(files, nameStrategy);

    std::cout << "\nFiles containing 'rep':\n";
    for (const auto &f : nameFiles)
    {
        std::cout << f.name << "." << f.extension << "\n";
    }

    return 0;
}