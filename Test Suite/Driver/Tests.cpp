
#include "../Run_Tests.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

// pass/fail
int passed = 0;
int failed = 0;

// log test results
void recordLog(bool success, const std::string& testName, std::vector<std::string>& errors)
{
    if (success) {
        passed++;
    } else {
        failed ++;
        errors.push_back(testName + " failed.");
    }
}

void syntaxErrorTest(){ // missing semi colon
    std::string input = R"(
    int main(){
        int x = 5;
        return 0;
         }
    )";
}

void runtimeErrorTest(){ // tests for segmentation error, pointer location does not exist
    std::string input = R"(
    int main(){
        int*ptr = nullptr;
        *ptr = 10;
        return 0;
         }
    )";
}


void sematicErrorTest(){ // tests for type mismatch
    std::string input = R"(
    int main(){
        int y = "hello";
        return 0;
         }
    )";
}

void ioMissingFileTest(){ // tests for missing input file
    std::string input = "fakeMissingFile.cpp":
}

void ioEmptyFileTest(){ // tests for empty input file
    std::string input = "fakeEmptyFile.cpp":

    std::ofstream file(input);
    file.close();
}



testReturn driverTests(){
    testReturn passFail; //If you come up with a better name, feel free to change it.
    passFail.passed = 1;
    passFail.failed = 0;


    if (failed > 0) {
    passFail.errorMessages.push_back("A test or more failed."); 
    std::cout << passFail.passed;
    std::cout << passFail.failed;
    }
    return passFail;
}