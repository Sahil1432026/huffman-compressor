#pragma once
#include<cstdint>
#include<string>
#include<map>
struct Node
{
    uint8_t byte;
    uint64_t freq;
    Node* left;
    Node* right;
    Node(uint8_t b,uint64_t f)
    {
        byte=b;
        freq=f;
        left=nullptr;
        right=nullptr;
    }
    Node(uint64_t f,Node* l,Node* r)
    {
        byte=0;
        freq=f;
        left=l;
        right=r;
    }
    bool isLeaf() const
    {
        return left==nullptr && right==nullptr;
    }
};
struct CompareNode
{
    bool operator()(const Node* a, const Node* b) const
    {
        if(a->freq==b->freq) return a->byte > b->byte;
        return a->freq > b->freq;
    }
};
class HuffmanCompressor
{
public:
    bool compress(const std::string& input,const std::string& output);
    bool decompress(const std::string& input,const std::string& output);

private:
    Node* buildTree(const std::map<uint8_t,uint64_t>& freq);
    void generateCodes(Node* root,const std::string& prefix,std::map<uint8_t,std::string>& codes);
    void freeTree(Node* root);
};
