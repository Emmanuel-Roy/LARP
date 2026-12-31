#ifndef LARPGGUF_H
#define LARPGGUF_H

import std;

struct Header { //Contains data in GGUF Header.
    std::uint32_t Magic; // First Four bytes, must be equal to 47 47 55 46 ("GGUF"). 
    std::uint32_t Version; // We don't support version 1, cause it uses 32 bit counts and the header is 16 bytes instead of 24.
    std::uint64_t Tensor_Count; // How many Tensor entries we have.
    std::uint64_t Metadata_Count; // How many Metadata entries we have.
};

struct MetaDataUnit { //Obviously not very efficent, but we don't have many entries, savings in the kilobytes. Maybe optimize later. 
    std::string UnitName; // Same as the key for the hashmap, used to make printing data easier.

    // Type key: uint8 = 0, int8 = 1, uint16 = 2, int16 = 3, uint32 = 4, int32 = 5, float32 = 6, boolean = 7, string = 8, array = 9, uint64 = 10, int64 = 11, float64 = 12
    std::uint32_t Type; // Check first four bytes for type
    std::uint32_t ArrayType; // We check the next four bytes to find element type if the above is an array (9)
    
    std::uint64_t Count; // Used to determine the number of elements in the Array Case. 

    // Also it's fine we bunch up uint8, 16, 32 etc into 64 since we don't do math or anything here. 
    std::uint64_t Unsigned;
    std::int64_t Signed;
    double Float;
    bool Bool;
    std::string String;

    // Using vectors here as well, no vectors of type metaunit
    std::vector<std::uint64_t> Unsigned_Vector;
    std::vector<std::int64_t> Signed_Vector;
    std::vector<double> Float_Vector;
    std::vector<std::uint8_t> Bool_Vector; //We use uint8_t because thats how the gguf is natively formatted.
    std::vector<std::string> String_Vector;
};

struct TensorUnit {
    std::string TensorName;
    std::uint32_t NumDims; // GGUF supports up to 4
    std::uint64_t Dims[4]; // Contains the count of elements in each dimension, ignore unused slots
    std::uint32_t Type; // Data type of the tensor.
    std::uint64_t Offset; // Where the tensor is stored relative to the start of the data.
};

struct TensorInfo {
    std::vector<TensorUnit> TensorAccess; // Storage of all our of TensorUnits
    std::unordered_map<std::string, std::uint64_t> TensorLookup; // Fast look up of each TensorUnit
    std::uint64_t Alignment; // Check general.alignment, if the key is not there, default to 32.
    std::uint64_t TensorDataStart; // Where the Tensor Info Ends, and our Tensor Data Begins
    std::uint64_t TensorDataSize; // File Size - TensorDataSize
};

class GGUF_Model {
    public:
        // We access the parsed data in our struct through our class.
        Header HeaderData;
        TensorInfo TensorInfo;

        std::vector<MetaDataUnit> MetaDataAccess; // Storage for all of our MetaData
        std::unordered_map<std::string, std::uint64_t> MetaDataLookup; // We use a hash map for fast look up of the indicies in our MetaDataAccess Vector.

        // Our data is just straight bytes, all the divisions in data types are based upon base bytes.
        std::vector<std::uint8_t> TensorData; // Converted version of RawTensors to Float32
        
        // Functions
        void LoadDataFromFile(const std::string& FileName);
        // void WriteDataToFile(const std::string& FileName);
        void PrintHeader();
        void PrintMetaData();
        void PrintTensorInfo();
        //Not printing the straight tensor data.
    private:     
        void LoadHeader(std::ifstream& FileName);
        void LoadMetaData(std::ifstream& FileName);
        void LoadTensorInfo(std::ifstream& FileName);
        void LoadTensorData(std::ifstream& FileName);
        // Will include ouputing to gguf file functions here.
};

#endif