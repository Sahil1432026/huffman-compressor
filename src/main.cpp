#include"huffman.hpp"
#include<filesystem>
#include<iostream>
#include<string>
int main(int argc,char* argv[])
{
    if(argc!=4)
    {
        std::cerr<<"Usage: "<<argv[0]<<" -c/-d <input> <output>\n";
        return 1;
    }
    const std::string mode=argv[1];
    const std::string input=argv[2];
    const std::string output=argv[3];
    HuffmanCompressor hc;
    if(mode=="-c")
    {
        if(!hc.compress(input,output))
        {
            std::cerr<<"Compression failed!\n";
            return 1;
        }
        uintmax_t origSize=std::filesystem::file_size(input);
        uintmax_t compSize=std::filesystem::file_size(output);
        std::cout<<"Original: "<<origSize<<" bytes\nCompressed: "<<compSize<<" bytes\n";
        if(origSize>0) std::cout<<"Ratio: "<<(static_cast<double>(compSize)/origSize)*100.0<<"%\n";
    }
    else if(mode=="-d")
    {
        if(!hc.decompress(input,output))
        {
            std::cerr<<"Decompression failed!\n";
            return 1;
        }
        std::cout<<"Decompressed successfully!\n";
    }
    else
    {
        std::cerr<<"Unknown mode!\n";
        return 1;
    }
    return 0;
}