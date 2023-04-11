#include "Node.h"
#include "Storage/Storage.h"
#include <vector>
#include <queue>
#include <sstream>
#include <string>
#include <fstream>
#include <unordered_map>
// Create a Pseudo EOF to stop reading
// The idea comes from https://www2.cs.duke.edu/csed/poop/huff/info/#pseudo-eof
// not from me
const char PSEUDO_EOF = '\x7F';

using namespace std;

#ifndef HUFFMAN_H
#define HUFFMAN_H

/**
 * The Huffman class provides an implementation of the Huffman coding algorithm
 * for lossless data compression and decompression.
 */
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
     * A Copy constructor
     * @param rhs The right hand side to be deep-copied
     */
    Huffman(const Huffman& rhs);
    /**
     * Compresses the input file using Huffman encoding and writes the compressed data to the file
     * @param infile The input file to be compressed
     * @param out_file The output file to store the compressed data
     */
    void compress(const string& infile, const string& out_file);
    /**
     * Decompresses the input file and writes the decompressed data to the output file
     * @param in_file The input file containing compressed data
     * @param out_file The output file to store the decompressed data
     */
    void decompress(const string &in_file, const string &out_file);
private:
    // Section 1
    /**
     * Builds the frequency table for the given input file
     * @param filePath The path of the input file for which the frequency table is to be built
     */
    void BuildFrequencyTable(const string& filePath);
    /**
     * Constructs the Huffman tree based on the frequency table
     * @param filePath The path of the input file for which the Huffman tree is to be built
     */
    void BuildTree(const string& filePath);
    /**
     * Constructs the Huffman dictionary using the Huffman tree
     * @param tree A pointer to the root node of the Huffman tree
     * @param prefix A string representing the current prefix for the node during tree traversal
     */
    void BuildDictionary(Node*tree, const string& prefix);
    /**
     * Writes the given content to the specified output file
     * @param filename The name of the output file
     * @param result The content to be written to the output file
     */
    void OutputFile(const string& filename, const string& result);
    // section 2
    /**
     * Decodes a compressed message using the Huffman dictionary
     * @param compressedMsg The compressed message in the form of a binary string
     * @return The decompressed message as a string
     */
    string Decode(const string& compressedMsg);
    // section 3
    /**
     * Deletes the Huffman tree using a post-order traversal
     * @param node A pointer to the current node during the tree traversal
     */
    void deleteTree(Node*& node);
    /**
     * A helper function of copy constructor and assignment operator
     * @param otherNode A pointer to the root node to be deep-copied
     * @return A pointer to the new deep-copied Huffman tree node
     */
    Node* copy(const Node* otherNode);
    /**
     * Assignment operator
     * @param rhs The right hand side to be copied
     * @return A reference to the current object
    */
    Huffman& operator=(const Huffman& rhs);

    // data member
    unordered_map<char, int> FrequencyT;
    unordered_map<char, string> Dict;
    Node* treeRoot;
};
#endif //HUFFMAN_H
