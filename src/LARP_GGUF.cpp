#include "LARP_GGUF.h"
#include <fstream>
using namespace std;



void GGUF_Model::LoadDataFromFile(const std::string& FileName) {
    LoadHeader(FileName);
    //LoadMetaData(FileName);
    //LoadTensorInfo(FileName);
    //LoadTensorData(FileName);
}

void GGUF_Model::LoadHeader(const std::string& FileName) {
    //Open File, stream in the first 24 bytes and copy
    ifstream GGUFFile (FileName, ios::binary);

    if (!GGUFFile.is_open()) {
        cout << "Error: Could not open file." << endl;
        terminate();
    }

    HeaderData.Magic = 
    HeaderData.Version = 
    HeaderData.Tensor_Count =
    HeaderData.Metadata_Count = 
}

void GGUF_Model::LoadMetaData(const std::string& FileName) {

}

void GGUF_Model::LoadTensorInfo(const std::string& FileName) {

}

void GGUF_Model::LoadTensorData(const std::string& FileName) {

}