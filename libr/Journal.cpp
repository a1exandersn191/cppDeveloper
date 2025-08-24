#define _CRT_SECURE_NO_WARNINGS

#include "Journal.h"
#include <limits>
#include <iostream>



Journal::Journal(std::string journalName, char defLevel)
{
    jName = journalName + ".txt";
    journal.open(jName);
    if (journal.is_open())
        journal << "ID\t Data\t Priority level\t Text Message\n";
    journal.close();
    deflevelKey = toupper(defLevel);
    defImportanceLevel = levels[deflevelKey];
    messageId = 1;
}



void Journal::addMessage() {
    std::cout << "Enter message: " << std::endl;
    std::cin >> message.textMessage;
    std::cout << "Enter importance level:\n"
        " H - Hight;\n"
        " M - Medium;\n"
        " L - Low; \n "
        << deflevelKey << " - Default: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    message.levelKey = std::cin.get();


    if (!levels.count(toupper(message.levelKey))) {
        message.importanceLevel = defImportanceLevel;
        message.levelKey = deflevelKey;
        std::cout << "Using default priority" << std::endl;
    }
    else message.importanceLevel = levels[toupper(message.levelKey)];
    message.sendTime = time(NULL);
    message.sTime = localtime(&message.sendTime);
    std::ofstream journal(jName, std::ios::app);
    if (journal.is_open() && message.importanceLevel <= defImportanceLevel) {
        journal << messageId << "\t "
            << message.sTime->tm_hour << ":"
            << message.sTime->tm_min <<"\t "
            << message.levelKey << "\t "
            << message.textMessage << "\n";
        messageId++;
    }

    journal.close();
}
void Journal::GiveName()
{
    std::cout << jName <<std::endl;
}
void Journal::editImportanceLevel() {
   again: std::cout << "Enter minimum importance level:\n"
        " H - Hight;\n"
        " M - Medium;\n"
        " L - Low: " << std::endl;
    std::cin >> deflevelKey;
    if (!levels.count(toupper(deflevelKey))) goto again;
    else defImportanceLevel = levels[toupper(deflevelKey)];

}
