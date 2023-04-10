#include "Huffman.h"
#include <utility>
Huffman::Huffman() {
    this->treeRoot = nullptr;
}

Huffman::~Huffman() {
    if (this->treeRoot != nullptr) {
        // delete tree
        deleteTree(this->treeRoot);
    }
}

void Huffman::deleteTree(Node*& node) {
    // postorder <left><right><data>
    if (node == nullptr) {
        return;
    }
    deleteTree(node->zero);
    deleteTree(node->one);
    delete node;
}

void Huffman::BuildFrequencyTable(const string& filePath) {
    // create frequency table
    // Traverse all characters in the input string
    // add the frequency in the map
    ifstream infile(filePath, ios::in);

    if (!infile.is_open()) {
        std::cerr << "Error: Could not open file." << std::endl;
        return;
    }

    // Read the file character by character
    char currentCharacter;
    while (infile.get(currentCharacter)) {
        if (this->FrequencyT.find(currentCharacter) != this->FrequencyT.end()) {
            this->FrequencyT[currentCharacter] = this->FrequencyT[currentCharacter] + 1;
        } else {
            this->FrequencyT[currentCharacter] = 1;
        }
    }

    // close the file
    infile.close();
}

void Huffman::BuildTree(const string& filePath) {
    // First build the frequency table
    BuildFrequencyTable(filePath);
    // create priority Queue
    auto priorityQ = new priority_queue<Node*, vector<Node*>, compareWeights>;
    // Create a priority queue of nodes
    for (const auto& MaPToNode : this->FrequencyT) {
        char character = MaPToNode.first;
        int frequency = MaPToNode.second;
        // create the node to put in the priority queue
        Node* newNode = new Node(character, frequency);
        priorityQ->push(newNode);
    }
    // Make parent nodes up to the root
    while (!priorityQ->empty()) {
        // Dequeue 2 lowest-priority nodes
        Node* left = priorityQ->top();
        priorityQ->pop();
        Node* right = priorityQ->top();
        priorityQ->pop();

        // Make a parent for the two nodes
        int freqSum = right->weight + left->weight;
        // create internal node
        Node* internalNode = new Node(' ', freqSum, left, right);
        // Enqueue parent back into priority queue
        // Enqueue parent into nodes
        priorityQ->push(internalNode);
    }
    // update the Root
    this->treeRoot = priorityQ->top();
    delete priorityQ;
}

void Huffman::BuildDictionary(Node* tree, const string& prefix) {
    // node is a leaf the return to the last level
    if (tree->one == nullptr && tree->zero == nullptr) {
        // push back to the map
        this->Dict[tree->letter] = prefix;
        return;
    }
    else {
        BuildDictionary(tree->zero, prefix + "0");
        BuildDictionary(tree->one, prefix + "1");
    }
}

void Huffman::compress(const string& in_file, const string& out_file) {
    //string content = ReadFile(in_file);
    // Build the Hoffman Tree
    BuildTree(in_file);
    // Build the dictionary of the char
    BuildDictionary(this->treeRoot, "");

    // dynamic allocate storage to read and write file
    Storage* storage = new Storage;

    // check status
    if (!storage->open(out_file, "write")) {
        std::cout << "There was an error opening the file." << std::endl;
        exit(0);
    }
    // store the Frequency in the file
    stringstream buffer;
    // add dictionary to the header file
    for (auto& it : this->Dict) {
        // save the letter as binary string to avoid delimiter repeated problem
        std::bitset<8> char_bits(static_cast<unsigned long long>(it.first));
        // write to buffer
        buffer << char_bits.to_string() << ' ' << it.second << '\n';
    }
    // set header
    storage->setHeader(buffer.str());

    // open the file to be compressed
    ifstream inFile(in_file);
    if (!inFile.is_open()) {
        std::cerr << "Error: Could not open input file." << std::endl;
        exit(0);
    }

    //start compression
    char currentCharacter;
    while (inFile.get(currentCharacter)) {
        storage->insert(this->Dict[currentCharacter]);
    }

    // close the file that to be compressed
    inFile.close();
    // close the storage object for writing
    storage->close();
    // delete dynamic allocation
    delete storage;
}

string Huffman::Decode(const string& compressedMsg) {
    // Construct a reverse dictionary for faster lookup
    unordered_map<string, char> reverseDict;
    // traverse and set value
    for (const auto& it : Dict) {
        reverseDict[it.second] = it.first;
    }

    // reduce the number of reallocation as the string grows
    stringstream decodedTextStream;
    string currentCode;
    for (auto i = 0; i < compressedMsg.length(); i++) {
        // concatenate the bit and find in hashmap
        char bit = compressedMsg[i];
        currentCode += bit;
        // find the position
        auto it = reverseDict.find(currentCode);
        if (it != reverseDict.end()) {
            decodedTextStream << it->second;
            // reset as default
            currentCode = "";
        }
    }
    return decodedTextStream.str();
}

void Huffman::decompress(const string &in_file, const string &out_file) {
    // Build a new Frequency table
    // Create a new storage object
    Storage *storage = new Storage();
    // open a file for reading
    if (!storage->open(in_file, "read")) {
        std::cout << "There was an error opening the file." << std::endl;
        exit(0);
    };

    // get header
    string header = storage->getHeader();

    // tackle the header information
    istringstream iss(header);
    string key_bits_str;
    string value;
    // read the header information one by one
    // put into diction
    while (iss >> key_bits_str >> value) {
        std::bitset<8> char_bits(key_bits_str);
        char key = static_cast<char>(char_bits.to_ulong());
        this->Dict[key] = value;
    }

    string result;
    stringstream contentStream;
    // extract all binary string 8 bits at a time until there is nothing left to read
    while (storage->extract(result)) {
        // result stores all the content
        contentStream << result;
    }

    OutputFile(out_file,  Decode(contentStream.str()));
    // close the storage object for reading
    storage->close();
    // delete dynamic allocate
    delete storage;
}


void Huffman::OutputFile(const string& filename, const string& result) {
    // open the file and write to it
    ofstream outfile(filename, ios::out);
    outfile << result;
    outfile.close();
}





