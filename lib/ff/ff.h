#pragma once

#include <cstdio>
#include <cassert>
#include <cstring>
#include <string>
#include <filesystem>

#ifndef FFS_FIO_NULLFH_HANDLER
    #define FF_FIO_NULLFH_HANDLER() \
        assert(fileHandler != nullptr)
#else 
    #define FFS_FIO_NULLFH_HANDLER()
#endif

namespace ff {

class Exception : public std::exception
{
public:
    explicit Exception(int errcode)
    {
        code = errcode;
        info = strerror(errcode);
    }
    Exception(int errcode, std::string_view details) {
        code = errcode;
        info = strerror(errcode);
        info += details;
    }
    Exception(int errcode, std::string&& details) {
        code = errcode;
        info = strerror(errcode);
        info += details;
    }

    [[nodiscard]] const char* what() const noexcept override
    {
        return info.c_str();
    }

    int code = 0;
    std::string info;
private:
};

class File
{
public:

    void open(const std::string& filename, const char* flags) {
        fileHandler = fopen(filename.c_str(), flags);

        if(!fileHandler)
        {
            throw Exception(errno, filename + " (fopen() call failed)");
        }
    }

    void close() const {
        fclose(fileHandler);
    }

    // Note that 'outputBuffer' must be pre-allocated with size of 'requiredUnitsNum'
    template<typename unit_type>
    void readSome(unit_type* outputBuffer, const size_t requiredUnitsNum)
    {
        FF_FIO_NULLFH_HANDLER();

        const size_t readSize = fread(outputBuffer, sizeof(unit_type), requiredUnitsNum, fileHandler);
        if(readSize != requiredUnitsNum)
        {
#ifdef FFS_DEBUG
            printf("ff: Wrong readSize value: (rs)%lu vs (run)%lu\n", readSize, requiredUnitsNum);
#endif
            throw Exception(errno);
        }
    }

    template<typename unit_type>
    void readOne(unit_type& unit)
    {
        unit_type* readPointer = &unit;

        readSome<unit_type>(readPointer, 1);
    }

    template<typename unit_type>
    void writeSome(const unit_type* inputBuffer, const size_t& inputUnitsNum)
    {
        FF_FIO_NULLFH_HANDLER();

        const size_t writtenSize = fwrite(inputBuffer, sizeof(unit_type), inputUnitsNum, fileHandler);
        if(writtenSize != inputUnitsNum)
        {
            throw Exception(errno);
        }
    }

    template<typename unit_type>
    void writeOne(const unit_type unit)
    {
        writeSome<unit_type>(&unit, 1);
    }

    void readChar(char& c)
    {
        readOne<char>(c);
    }

    void writeChar(const char c)
    {
        writeOne<char>(c);
    }

    template<typename string_char_t>
    void writeString(const std::basic_string_view<string_char_t>& str)
    {
        writeSome<string_char_t>(str.data(), str.size());
    }

    void seek(const long offset, const int origin) const {
        if (fseek(fileHandler, offset, origin)) {
            throw Exception(errno);
        }
    }

    [[nodiscard]] long tell() const {
        const long result = ftell(fileHandler);

        if (result == -1L) {
            throw Exception(errno);
        }

        return result;
    }

private:

    FILE* fileHandler = nullptr;
};

// Reading the whole file at once into the std::string output.
inline void readFullFile(const std::string& filename, std::string& output) {
    size_t targetFileSize;

    try
    {
        targetFileSize = std::filesystem::file_size(filename);
    } catch(...)
    {
        throw Exception(errno, filename + " (std::filesystem::file_size() call failed)");
    }

    FILE* targetFileHandler = fopen(filename.c_str(), "rb");

    if(!targetFileHandler)
    {
        throw Exception(errno, filename + " (fopen() call failed)");
    }

    output.resize(targetFileSize);

    const size_t readSize = fread(output.data(), 1, targetFileSize, targetFileHandler);

    if(readSize != targetFileSize)
    {
        throw Exception(errno, filename + " (read and target file size are different)");
    }

    fclose(targetFileHandler);
}

// Writing/rewriting a whole file at once from the std::string output.
inline void writeFullFile(const std::string &filename, std::string_view input) {
    FILE* targetFileHandler = fopen(filename.c_str(), "wb");

    if(!targetFileHandler)
    {
        throw Exception(errno, filename + " (fopen() call failed)");
    }

    const size_t writtenSize = fwrite(input.data(), 1, input.size(), targetFileHandler);

    if(writtenSize != input.size())
    {
        throw Exception(errno, filename + " (written and target file size are different)");
    }

    fclose(targetFileHandler);
}
}
