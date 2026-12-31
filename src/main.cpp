import std; //just for fixing clangd error messages
#include "LARP_GGUF.h"


int main() {
    std::string FileName;
    std::cout << "Please enter the filename of your model." << std::endl;
    std::getline(std::cin, FileName);
    
    GGUF_Model LLM_Test;
    LLM_Test.LoadDataFromFile(FileName);
    LLM_Test.PrintHeaderInformation();
    
    return 0;
}