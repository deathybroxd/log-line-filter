/* LogLineFilter.cpp */

#include "LogLineFilter.hpp"
#include <format>
#include <cstdlib>

LogLineFilter::LogLineFilter() {
    SetNewFilename();
}

void LogLineFilter::SetNewFilename() {
    const std::string relativePath = "../";
    std::string filename;
    do {
        std::cout << "Enter filename, type \"cancel\" to cancel and \"quit\" to quit: " << std::endl;
        std::cin >> filename;
        if(filename == "quit") {
            std::quick_exit(0); // non error so return 0 not 1
        } else if (filename == "cancel") {
            return;
        }

        m_file.open(relativePath + filename);

        if(m_file.is_open()) {
            std::cout << "File " << filename << " opened successfully " << std::endl;
            ParseFile();
            break;
        }
        m_file.close();
        std::cerr << "ERROR: filename " << filename << " does not exist, please re-enter" << std::endl;
    } while(true);
}

void LogLineFilter::ParseFile() {
    std::string timestamp, severity, message;
    std::vector<LogLineFilter::LogEntry> unfilteredLines;   
    while(getline(m_file, timestamp, ' ')
    && getline(m_file, severity, ' ')
    && getline(m_file, message)) {
        m_unfilteredLines.emplace_back(timestamp, severity, message);
    }
    m_file.close();
}

// private helper
// returns filter_view
auto LogLineFilter::FilterLines() {
    auto filtered = m_unfilteredLines | std::ranges::views::filter([](const LogLineFilter::LogEntry& log) {
        return log.severity == "WARN" || log.severity == "ERROR";
    });
    return filtered;
}

void LogLineFilter::PrintFiltered() {
    auto filtered = FilterLines();
    std::cout << std::endl;
    for(const auto& log : filtered) {
        std::cout << log << std::endl;
    }
}

void LogLineFilter::PrintAll() {
    std::cout << std::endl;
    for(const auto& log : m_unfilteredLines) {
        std::cout << log << std::endl;
    }
}

// logentry stuff
LogLineFilter::LogEntry::LogEntry(std::string ts, std::string s, std::string msg) :
timestamp(ts), severity(s), message(msg) {}

std::ostream& operator<<(std::ostream& out, const LogLineFilter::LogEntry& log) {
    return out << std::format("{} {} {}\n", log.timestamp, log.severity, log.message);          
}