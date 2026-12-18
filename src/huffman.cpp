#include"huffman.hpp"
#include<queue>
#include<vector>
#include<cstdio>
Node* HuffmanCompressor::buildTree(const std::map<uint8_t,uint64_t>& freq)
{
    if(freq.empty()) return nullptr;
    std::priority_queue<Node*,std::vector<Node*>,CompareNode> pq;
    for(auto const &[byte,count]:freq)
    {
        pq.push(new Node(byte,count));
    }
    if(pq.size()==1)
    {
        Node* temp=pq.top();
        pq.pop();
        return new Node(temp->freq,temp,nullptr);
    }
    while(pq.size()>1)
    {
        Node* left=pq.top();
        pq.pop();
        Node* right=pq.top();
        pq.pop();
        pq.push(new Node(left->freq+right->freq,left,right));
    }
    return pq.top();
}
void HuffmanCompressor::generateCodes(Node* root,const std::string& prefix,std::map<uint8_t,std::string>& codes)
{
    if(root==nullptr) return;
    if(root->isLeaf())
    {
        codes[root->byte]=prefix;
        return;
    }
    generateCodes(root->left,prefix+"0",codes);
    generateCodes(root->right,prefix+"1",codes);
}
void HuffmanCompressor::freeTree(Node* root)
{
    if(root==nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}
bool HuffmanCompressor::compress(const std::string& input, const std::string& output)
{
    FILE* in=std::fopen(input.c_str(),"rb");
    if(!in) return false;
    std::map<uint8_t,uint64_t>freq;
    uint64_t totalBytes=0;
    uint8_t byte;
    while(std::fread(&byte,1,1,in)==1)
    {
        freq[byte]++;
        totalBytes++;
    }
    FILE* out=std::fopen(output.c_str(), "wb");
    if(!out)
    {
        std::fclose(in);
        return false;
    }
    if(totalBytes==0)
    {
        std::fwrite(&totalBytes,sizeof(totalBytes),1,out);
        std::fclose(in);
        std::fclose(out);
        return true;
    }
    Node* root=buildTree(freq);
    std::map<uint8_t, std::string> codes;
    generateCodes(root,"",codes);
    std::fwrite(&totalBytes,sizeof(totalBytes),1,out);
    uint32_t uniqueCount=static_cast<uint32_t>(freq.size());
    std::fwrite(&uniqueCount,sizeof(uniqueCount),1,out);
    for(const auto&[b,count]:freq)
    {
        std::fwrite(&b,sizeof(b),1,out);
        std::fwrite(&count,sizeof(count),1,out);
    }
    std::fseek(in, 0, SEEK_SET);
    uint8_t buffer=0;
    int bitCount=0;
    while(std::fread(&byte,1,1,in)==1)
    {
        const std::string& code=codes[byte];
        for(char bit:code)
        {
            buffer=(buffer<<1)|(bit=='1'?1:0);
            bitCount++;
            if(bitCount==8)
            {
                std::fwrite(&buffer,1,1,out);
                buffer=0;
                bitCount=0;
            }
        }
    }
    if(bitCount)
    {
        buffer<<=(8-bitCount);
        std::fwrite(&buffer,1,1,out);
    }
    freeTree(root);
    std::fclose(in);
    std::fclose(out);
    return true;
}
bool HuffmanCompressor::decompress(const std::string& input, const std::string& output)
{
    FILE* in=std::fopen(input.c_str(),"rb");
    if(!in) return false;
    uint64_t totalBytes=0;
    if(std::fread(&totalBytes,sizeof(totalBytes),1,in)!=1)
    {
        std::fclose(in);
        return false;
    }
    FILE* out=std::fopen(output.c_str(), "wb");
    if(!out)
    {
        std::fclose(in);
        return false;
    }
    if(totalBytes==0)
    {
        std::fclose(in);
        std::fclose(out);
        return true;
    }
    uint32_t uniqueCount=0;
    std::fread(&uniqueCount,sizeof(uniqueCount),1,in);
    std::map<uint8_t,uint64_t>freq;
    for(uint32_t i=0; i<uniqueCount; i++)
    {
        uint8_t b=0;
        uint64_t count=0;
        std::fread(&b,sizeof(b),1,in);
        std::fread(&count,sizeof(count),1,in);
        freq[b]=count;
    }
    Node* root=buildTree(freq);
    Node* curr=root;
    uint64_t decodedCount=0;
    uint8_t buffer=0;
    while(decodedCount<totalBytes && std::fread(&buffer,1,1,in)==1)
    {
        for(int i=7; i>=0 && decodedCount<totalBytes; i--)
        {
            int bit=(buffer>>i)&1;
            curr=(bit==0)?curr->left:curr->right;
            if(curr->isLeaf())
            {
                std::fwrite(&curr->byte,1,1,out);
                decodedCount++;
                curr=root;
            }
        }
    }
    freeTree(root);
    std::fclose(in);
    std::fclose(out);
    return true;
}