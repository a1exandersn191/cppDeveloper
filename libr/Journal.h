#pragma once
#ifndef LIBRA_LIBRARY_H
#define LIBRA_LIBRARY_H
#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <ctime>



static std::map<char, unsigned> levels = { {'H', 1}, {'M', 1}, {'L', 3} };


struct Message {
    std::string textMessage;
    unsigned importanceLevel;
    char levelKey;
    time_t sendTime;
    struct tm* sTime;
};

class Journal {
public:
    Journal(std::string journalName, char defLevel);
    void editImportanceLevel();
    void  addMessage();
    void GiveName();
private:
    unsigned messageId;
    std::string jName;
    unsigned defImportanceLevel;
    char deflevelKey;
    Message message;
    std::ofstream journal;

};

#endif // LIBRA_LIBRARY_H
