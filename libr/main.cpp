#include "Journal.h"
#include <iostream>
#include <vector>
#include <future>
#include <thread>
#include <set>
unsigned enteredJournal = 0;
std::set<char> Levels = { 'H','M','L' };
void firstThread(std::vector<Journal>& journals, std::promise<std::vector<Journal>&>& promise)
{
    
    int switchNum = 1;
   
    std::string JournalName = "Default";
    char priority = 'L';
    error: std::cout << "select action \n"
    "1 - creating new journal\n"
    "2-journal list" << std::endl;
     std::cin >> switchNum;
     if (std::cin.fail()) { 
         std::cout << "Error.\n";

        
         std::cin.clear();

         
         std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
         goto error;
     }
    
   
    
    
    again: switch (switchNum)
    {
    case 1:
    {

        std::cout << "Enter journal name (press enter for default): ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::getline(std::cin, JournalName);

       
        if (JournalName == "") {
            JournalName = "default" ;
            std::cout << "Using default journal name: " << JournalName << std::endl;
        }

        std::cout << "Enter priority (press enter for default): ";
       
        priority = std::cin.get();
        

        if (!Levels.count(toupper(priority))) {
            priority = 'l';
            std::cout << "Using default priority: " << priority << std::endl;
        }

       
        journals.push_back(Journal(JournalName, priority));
        enteredJournal = journals.size() - 1;
        break;
    }
    case 2:
    {
        if (journals.size() == 0) 
        {
            std::cout << "journals do not exist"<<std::endl;
            switchNum = 1;
            goto again;
        }
    again2: for (size_t i = 0; i <= journals.size() - 1; i++)
    {
        journals[i].GiveName();
    }
    std::cin >> enteredJournal;
    enteredJournal--;
    if (enteredJournal > journals.size()-1) goto again2;
    break;
    }
    default:
        goto error;
        break;
    }
    promise.set_value(journals);
}
void secondThread(std::future<std::vector<Journal>&>& future)
{
    unsigned swithNum;
    std::vector<Journal>& journals = future.get();

error2: std::cout << "Enter action:\n"
                     "1 - Add message to selected Journal;\n"
                     "2 - Edit minimum priority level from selected Journal;" << std::endl;
    std::cin >> swithNum;
    if (std::cin.fail()) {
        std::cout << "Error.\n";


        std::cin.clear();


        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        goto error2;
    }

    switch (swithNum)
    {
    case 1:
    {
        journals[enteredJournal].addMessage();
        break;
    }
    case 2:
    {
        journals[enteredJournal].editImportanceLevel();
        break;
    }
    default:
        goto error2;
        break;
    }
}


int main() 
{
    std::vector <Journal> journals;
    while (true)
    {
       
                  
        std::promise<std::vector <Journal>&> promise;
        std::future<std::vector <Journal>&> future = promise.get_future();
        std::thread thread1(firstThread, std::ref(journals), std::ref(promise));

        thread1.join();

        std::thread thread2(secondThread, std::ref(future));
        thread2.join();
        
    }

}

