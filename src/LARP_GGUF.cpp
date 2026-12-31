import std; //just for fixing clangd error messages
#include "LARP_GGUF.h"

void GGUF_Model::LoadDataFromFile(const std::string& FileName) {
    std::ifstream GGUFFile (FileName, std::ios::binary);

    if (!GGUFFile.is_open()) {
        std::cout << "Error: Could not open file." << std::endl;
        std::terminate();
    }

    LoadHeader(GGUFFile);
    //LoadMetaData(GGUFFile);
    //LoadTensorInfo(GGUFFile);
    //LoadTensorData(GGUFFile);

    GGUFFile.close();
}

void GGUF_Model::LoadHeader(std::ifstream& FileName) {
    //Read in the first 24 bytes and copy
    FileName.read(reinterpret_cast<char*>(&HeaderData.Magic), sizeof(HeaderData.Magic));
    if (HeaderData.Magic != 0x46554747) { //Our machine is little endian
        std::cout << "GGUF Magic Error, not equal to GGUF." << std::endl;
        std::terminate();
    }

    FileName.read(reinterpret_cast<char*>(&HeaderData.Version), sizeof(HeaderData.Version));
    if ((HeaderData.Version != 2) && (HeaderData.Version != 3)) {
        if (HeaderData.Version == 1) {
            std::cout << "GGUF Version 1 unsupported." << std::endl;
        }
        else {
            std::cout << "GGUF Version unsupported." << std::endl;
        }
        std::terminate();
    }
    FileName.read(reinterpret_cast<char*>(&HeaderData.Tensor_Count), sizeof(HeaderData.Tensor_Count));
    FileName.read(reinterpret_cast<char*>(&HeaderData.Metadata_Count), sizeof(HeaderData.Metadata_Count));
}

void GGUF_Model::LoadMetaData(std::ifstream& FileName) {

}

void GGUF_Model::LoadTensorInfo(std::ifstream& FileName) {

}

void GGUF_Model::LoadTensorData(std::ifstream& FileName) {
    // Using the TensorInfo, read in data from TensorDataStart to eof
    //TensorData 
    //TensorInfo.TensorDataStart
}

void GGUF_Model::PrintHeaderInformation() {
    //Header Information
    std::cout << "Header Information: " << std::endl; 
    std::cout << "Magic " << reinterpret_cast<const char*>(&HeaderData.Magic) << std::endl;
    std::cout << "Version " << HeaderData.Version << std::endl;
    std::cout << "Tensor Count " << HeaderData.Tensor_Count << std::endl;
    std::cout << "Metadata Count " << HeaderData.Metadata_Count << std::endl;
}