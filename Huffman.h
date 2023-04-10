#include "Node.h"
#include "Storage/Storage.h"
#include <vector>
#include <queue>
#include <sstream>
#include <string>
#include <fstream>
#include <unordered_map>
using namespace std;

#ifndef HUFFMAN_H
#define HUFFMAN_H
class Huffman {
public:
    /**
     * A default constructor
     */
    Huffman();
    /**
     * A destructor
     */
    ~Huffman();
    /**
     *
     * @param infile
     * @param out_file
     */
    void compress(const string& infile, const string& out_file);
    /**
    *
    * @param in_file
    * @param out_file
    */
    void decompress(const string &in_file, const string &out_file);
private:
    // Section 1
    /**
     *
     * @param filePath
     */
    void BuildFrequencyTable(const string& filePath);
    /**
     *
     * @param filePath
     */
    void BuildTree(const string& filePath);
    /**
     *
     */
    void BuildDictionary(Node*tree, const string& prefix);
    /**
     *
     * @param filename
     * @param result
     */
    void OutputFile(const string& filename, const string& result);
    // section 2
    /**
     *
     * @param compressedMsg
     * @return
     */
    string Decode(const string& compressedMsg);
    // section 3
    /**
     *
     * @param node
     */
    void deleteTree(Node*& node);
    // data member
    // For compress
    unordered_map<char, int> FrequencyT;
    unordered_map<char, string> Dict;
    Node* treeRoot;

    // For decompress
    //unordered_map<string, string> newDict;
};
#endif //HUFFMAN_H
