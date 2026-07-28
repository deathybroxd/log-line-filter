/* LogLineFilter.hpp */

#ifndef LOGLINEFILTER_HPP
#define LOGLINEFILTER_HPP

#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <ranges>

class LogLineFilter {
public:
    struct LogEntry {
        std::string timestamp, severity, message;

        explicit LogEntry(std::string ts, std::string s, std::string msg);

        friend std::ostream& operator<<(std::ostream& out, const LogEntry& log);
    };

    // default constructor
    LogLineFilter();

    void SetNewFilename();
    
    // parses the file into m_lines
    void ParseFile();

// (for compile reasons)
private:
    // filterlines
    // helper for parsefile to prioritize warnings
    // returns filter 
    auto FilterLines();

public:

    // prints the warnings/errors
    void PrintFiltered();

    // print everything unfiltered
    void PrintAll();

private:

    std::ifstream m_file;
    std::vector<LogEntry> m_unfilteredLines;
    std::vector<LogEntry> m_filteredLines;
    
};



#endif