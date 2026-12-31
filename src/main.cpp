#include "LARP_GGUF.h"
using namespace std;


int main() {
    string FileName;
    cout << "Please enter the filename of your model." << endl;
    cin >> FileName;
    
    GGUF_Model LLM_Test;
    LLM_Test.LoadDataFromFile(FileName);
    
    return 0;
}