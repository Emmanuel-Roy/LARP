#include <cstdint>
#include <iostream>
import std; //just for fixing clangd error messages
#include "LARP_GGUF.h"

void GGUF_Model::LoadDataFromFile(const std::string& FileName) {
    std::ifstream GGUFFile (FileName, std::ios::binary);

    if (!GGUFFile.is_open()) {
        std::cout << "Error: Could not open file." << std::endl;
        std::terminate();
    }

    LoadHeader(GGUFFile);
    LoadMetaData(GGUFFile);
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
    //Loop till all entries are in our vector :3
    for (std::uint64_t i = 0; i < HeaderData.Metadata_Count; i++) {

        // Read the length of the string.
        std::uint64_t KeyLength;
        FileName.read(reinterpret_cast<char*>(&KeyLength), sizeof(KeyLength));

        // Now get the actual string (key)
        std::string StringKey;
        StringKey.resize(KeyLength); // Resize to be KeyLength Bytes
        FileName.read(StringKey.data(), StringKey.size());

        // Create the MetaDataUnit and Get the type code
        MetaDataUnit Data;
        FileName.read(reinterpret_cast<char*>(&Data.Type), sizeof(Data.Type));
        
        // Array case will be checked first, then the other variations 
        if (Data.Type == 0x9) {
            // We need to get the array type
            FileName.read(reinterpret_cast<char*>(&Data.ArrayType), sizeof(Data.ArrayType));
            if (Data.ArrayType == 0x9) {
                std::cout << "No Array's of Array's." << std::endl;
                std::terminate();
            }
            // Get the count
            FileName.read(reinterpret_cast<char*>(&Data.Count), sizeof(Data.Count));
            // Read Count elements into the unit.
            for (std::uint64_t j = 0; j < Data.Count; j++) {
                switch (Data.ArrayType) {
                    case 0x0: { //uint8 (1 byte)
                        std::uint8_t Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Unsigned_Vector.push_back(Temp);
                        break;
                    }
                    case 0x1: { //int8 (1 byte)
                        std::int8_t Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Signed_Vector.push_back(Temp);
                        break;
                    }
                    case 0x2: { //uint16 (2 byte)
                        std::uint16_t Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Unsigned_Vector.push_back(Temp);
                        break;
                    }
                    case 0x3: { //int16 (2 byte)
                        std::int16_t Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Signed_Vector.push_back(Temp);
                        break;
                    }
                    case 0x4: { //uint32 (4 byte)
                        std::uint32_t Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Unsigned_Vector.push_back(Temp);
                        break;
                    }
                    case 0x5: { //int32 (4 byte)
                        std::int32_t Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Signed_Vector.push_back(Temp);
                        break;
                    }
                    case 0x6: { //float32 (4 byte)
                        float Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Float_Vector.push_back(Temp); 
                        break;
                    }
                    case 0x7: { //boolean (1 byte)
                        std::uint8_t Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Bool_Vector.push_back(Temp); 
                        break;
                    }
                    case 0x8: { //String 
                        // Read Length, then read the bytes there, same as before. I should have just made this a function.                                
                        std::uint64_t StringLength;
                        FileName.read(reinterpret_cast<char*>(&StringLength), sizeof(StringLength));

                        std::string StringUnit;
                        StringUnit.resize(StringLength); // Resize to be KeyLength Bytes
                        FileName.read(StringUnit.data(), StringUnit.size());

                        // push to string vector 
                        Data.String_Vector.push_back(std::move(StringUnit)); //move here saves us some time, since we hand over the buffer instead of copying the string.
                        break;
                    }
                    case 0xA: { //uint64 (8 bytes)
                        std::uint64_t Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Unsigned_Vector.push_back(Temp);
                        break;
                    }
                    case 0xB: { //int64 (8 bytes)
                        std::int64_t Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Signed_Vector.push_back(Temp);
                        break;
                    }
                    case 0xC: { //float64 (8 bytes)
                        double Temp; 
                        FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                        Data.Float_Vector.push_back(Temp); 
                        break;
                    }
                    default: {
                        std::cout << "Unknown DataType " << Data.ArrayType << " for MetaDataUnit " << i << " array element " << j << "." << std::endl;
                        std::terminate();
                        break;
                    }
                }
            }
        }
        else {
            // Normal Element Case (Re-use same switch)
            switch (Data.Type) {
                case 0x0: { //uint8 (1 byte)
                    std::uint8_t Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Unsigned = Temp;
                    break;
                }
                case 0x1: { //int8 (1 byte)
                    std::int8_t Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Signed = Temp;
                    break;
                }
                case 0x2: { //uint16 (2 byte)
                    std::uint16_t Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Unsigned = Temp;
                    break;
                }
                case 0x3: { //int16 (2 byte)
                    std::int16_t Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Signed = Temp;
                    break;
                }
                case 0x4: { //uint32 (4 byte)
                    std::uint32_t Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Unsigned = Temp;
                    break;
                }
                case 0x5: { //int32 (4 byte)
                    std::int32_t Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Signed = Temp;
                    break;
                }
                case 0x6: { //float32 (4 byte)
                    float Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Float = Temp;
                    break;
                }
                case 0x7: { //boolean (1 byte)
                    std::uint8_t Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Bool = Temp;
                    break;
                }
                case 0x8: { //String 
                    // Read Length, then read the bytes there, same as before. I should have just made this a function.                                
                    std::uint64_t StringLength;
                    FileName.read(reinterpret_cast<char*>(&StringLength), sizeof(StringLength));

                    std::string StringUnit;
                    StringUnit.resize(StringLength); // Resize to be KeyLength Bytes
                    FileName.read(StringUnit.data(), StringUnit.size());

                    // push to string vector 
                    Data.String = std::move(StringUnit); //move here saves us some time, since we hand over the buffer instead of copying the string.
                    break;
                }
                case 0xA: { //uint64 (8 bytes)
                    std::uint64_t Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Unsigned = Temp;
                    break;
                }
                case 0xB: { //int64 (8 bytes)
                    std::int64_t Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Signed = Temp;
                    break;
                }
                case 0xC: { //float64 (8 bytes)
                    double Temp; 
                    FileName.read(reinterpret_cast<char*>(&Temp), sizeof(Temp));
                    Data.Float = Temp;
                    break;
                }
                default: {
                    std::cout << "Unknown DataType " << Data.Type << " for MetaDataUnit " << i << "." << std::endl;
                    std::terminate();
                    break;
                }
            }
        }
        //Push to vector and hashmap.
        Data.UnitName = StringKey; // Let each element know it's name, faster debugging.
        MetaDataAccess.push_back(std::move(Data));
        MetaDataLookup[StringKey] = MetaDataAccess.size() - 1;
    }
}

void GGUF_Model::LoadTensorInfo(std::ifstream& FileName) {
    //Loop till all entries are in our vector :3
    for (std::uint64_t i = 0; i < HeaderData.Tensor_Count; i++) {





    }
}

void GGUF_Model::LoadTensorData(std::ifstream& FileName) {
    // Using the TensorInfo, read in data from TensorDataStart to eof
    //TensorData 
    //TensorInfo.TensorDataStart
}

void GGUF_Model::PrintHeader() {
    //Header Information
    std::cout << "Header Information: " << std::endl; 
    std::cout << "Magic: " << reinterpret_cast<const char*>(&HeaderData.Magic) << std::endl;
    std::cout << "Version: " << HeaderData.Version << std::endl;
    std::cout << "Tensor Count: " << HeaderData.Tensor_Count << std::endl;
    std::cout << "Metadata Count: " << HeaderData.Metadata_Count << std::endl;
}

void GGUF_Model::PrintMetaData() {
    // Yes cout is slow use piping. "build/larp.exe < logs/out.txt" then type in your model name after.
    // Use with "build/larp.exe | Out-File -Encoding utf8 logs/out.txt" for utf8 on windows

    std::cout << "MetaData Information: " << std::endl; 
    for (size_t cnt = 0; auto& Data: MetaDataAccess) {
        
        std::cout << "MetaData " << cnt << " Name: " << Data.UnitName << std::endl; 
        std::cout << "MetaData " << cnt << " Type: " << Data.Type << std::endl; 
        
        //If array print all the data
        if (Data.Type == 0x9) {
            for (std::uint64_t arraycount = 0; arraycount < Data.Count; arraycount++) {
                switch(Data.ArrayType) {
                    case (0x0): 
                    case (0x2):
                    case (0x4):
                    case (0xA): { //uint
                        std::cout << "MetaData " << cnt << " Array Element " << arraycount << " Type " << Data.ArrayType << " Data " << Data.Unsigned_Vector[arraycount] << std::endl; 
                        break;
                    }
                    case (0x1): 
                    case (0x3):
                    case (0x5):
                    case (0xB): { //int
                        std::cout << "MetaData " << cnt << " Array Element " << arraycount << " Type " << Data.ArrayType << " Data " << Data.Signed_Vector[arraycount] << std::endl; 
                        break;
                    }   
                    case (0x6):
                    case (0xC): { //float32
                        std::cout << "MetaData " << cnt << " Array Element " << arraycount << " Type " << Data.ArrayType << " Data " << Data.Float_Vector[arraycount] << std::endl; 
                        break;
                    }   
                    case (0x7): { //bool
                        std::cout << "MetaData " << cnt << " Array Element " << arraycount << " Type " << Data.ArrayType << " Data " << Data.Bool_Vector[arraycount] << std::endl; 
                        break;
                    }
                    case (0x8): { //string
                        std::cout << "MetaData " << cnt << " Array Element " << arraycount << " Type " << Data.ArrayType << " Data " << Data.String_Vector[arraycount] << std::endl; 
                        break;
                    }
                    default: {
                        std::cout << "An Error Has Occured, Terminating..." << std::endl;
                        std::terminate();
                        break;
                    }
                }
            }
        }
        else {
            //Now for scalars:
            switch(Data.Type) {
                case (0x0): 
                case (0x2):
                case (0x4):
                case (0xA):
                { //uint
                    std::cout << "MetaData " << cnt << " Type " << Data.Type << " Data " << Data.Unsigned << std::endl; 
                    break;
                }
                case (0x1): 
                case (0x3):
                case (0x5):
                case (0xB):
                { //int
                    std::cout << "MetaData " << cnt << " Type " << Data.Type << " Data " << Data.Signed << std::endl; 
                    break;
                }   
                case (0x6):
                case (0xC): { //float
                    std::cout << "MetaData " << cnt << " Type " << Data.Type << " Data " << Data.Float << std::endl; 
                    break;
                }   
                case (0x7): { //bool
                    std::cout << "MetaData " << cnt << " Type " << Data.Type << " Data " << Data.Bool << std::endl; 
                    break;
                }
                case (0x8): { //string
                    std::cout << "MetaData " << cnt << " Type " << Data.Type << " Data " << Data.String << std::endl; 
                    break;
                }
                default: {
                    std::cout << "An Error Has Occured, Terminating..." << std::endl;
                    std::terminate();
                    break;
                }
            }
        }
        cnt++;
    }
    std::cout << "Metadata Output Complete!" << std::endl;
}

void GGUF_Model::PrintTensorInfo() {

}