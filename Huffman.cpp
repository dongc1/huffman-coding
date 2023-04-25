#include "Huffman.h"

Huffman::Huffman() {
    this->treeRoot = nullptr;
}

Huffman::~Huffman() {
    if (this->treeRoot != nullptr) {
        // delete tree
        deleteTree(this->treeRoot);
    }
}

Huffman::Huffman(const Huffman& rhs) {
    // Deep copy of the frequency table
    this->FrequencyT = rhs.FrequencyT;
    // copy the dictionary
    this->Dict = rhs.Dict;
    // copy the Huffman tree
    this->treeRoot = copy(rhs.treeRoot);
}

Huffman& Huffman::operator=(const Huffman& rhs) {
    // Check for self-assignment
    if (this == &rhs) {
        return *this;
    }

    // copy the frequency table
    this->FrequencyT = rhs.FrequencyT;

    // copy the dictionary
    this->Dict = rhs.Dict;

    // Delete the current tree if it exists
    if (this->treeRoot != nullptr) {
        deleteTree(this->treeRoot);
    }

    // Deep copy of the Huffman tree
    this->treeRoot = copy(rhs.treeRoot);

    return *this;
}

Node* Huffman::copy(const Node* otherNode) {
    // preorder <data><left><right>
    if (otherNode == nullptr) {
        return nullptr;
    }

    Node* newNode = new Node(otherNode->letter, otherNode->weight);
    newNode->zero = copy(otherNode->zero);
    newNode->one = copy(otherNode->one);
    return newNode;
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
        cout << "Error: Could not open file." << endl;
        return;
    }

    // Read the file character by character
    // build frequency table
    char currentCharacter;
    while (infile.get(currentCharacter)) {
        if (this->FrequencyT.find(currentCharacter) != this->FrequencyT.end()) {
            this->FrequencyT[currentCharacter] = this->FrequencyT[currentCharacter] + 1;
        } else {
            this->FrequencyT[currentCharacter] = 1;
        }
    }
    // Add PSEUDO_EOF to the dictionary first
    this->FrequencyT[PSEUDO_EOF] = 1;

    // close the file
    infile.close();
}

void Huffman::BuildTree() {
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
    while (priorityQ->size() > 1) {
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
        // put in the map
        this->Dict[tree->letter] = prefix;
        return;
    }
    else {
        BuildDictionary(tree->zero, prefix + "0");
        BuildDictionary(tree->one, prefix + "1");
    }
}

void Huffman::compress(const string& in_file, const string& out_file) {
    // First build the frequency table
    BuildFrequencyTable(in_file);
    // Build the Hoffman Tree
    BuildTree();
    // Build the dictionary of the char
    BuildDictionary(this->treeRoot, "");
    // dynamic allocate storage to read and write file
    Storage* storage = new Storage;

    // check status
    if (!storage->open(out_file, "write")) {
        std::cout << "There was an error opening the file." << std::endl;
        exit(0);
    }

    // add Frequency to the header file
    // concatenate the dictionary through string stream
    stringstream buffer;
    for (auto& it : this->FrequencyT) {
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
    // compare the dictionary character by character
    char currentCharacter;
    while (inFile.get(currentCharacter)) {
        // write to file
        storage->insert(this->Dict[currentCharacter]);
    }

    // Insert PSEUDO_EOF to the end of the file before close
    storage->insert(this->Dict[PSEUDO_EOF]);
    // close the file that to be compressed
    inFile.close();
    // close the storage object for writing
    storage->close();
    // delete dynamic allocation
    delete storage;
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
    // read the header information
    // put into frequency table
    while (iss >> key_bits_str >> value) {
        std::bitset<8> char_bits(key_bits_str);
        char key = static_cast<char>(char_bits.to_ulong());
        this->FrequencyT[key] = stoi(value);
    }

    // use frequency table to build tree
    BuildTree();

    // Open the output file for writing
    ofstream outfile(out_file, ios::out);

    string result;
    // for record the remaining char
    string remaining;

    bool eof_found = false;
    // read and write to file chunk by chunk
    while (storage->extract(result) && !eof_found) {
        result = remaining + result;

        Node* current = this->treeRoot;
        // create a flag to
        int flag = -1;
        // Reduce the number of reallocation as the string grows
        stringstream decodedTextStream;
        // Traversing the tree depends on the size of the result
        for (int i = 0; i < result.size(); ++i) {
            // Go to left or right child based on bit value
            if (result[i] == '0') {
                current = current->zero;
            }
            else {
                current = current->one;
            }
            // If the node is a leaf, add the character to decodedTextStream
            if (current->zero == nullptr && current->one == nullptr) {
                // update the flag index for the concatenation
                flag = i;
                // check if read the PSEUDO_EOF
                if (current->letter == PSEUDO_EOF) {
                    eof_found = true;
                    // break the for loop
                    break;
                }
                // Add the char the decodedTextStream
                decodedTextStream << current->letter;
                // reset the current node to the tree root
                current = this->treeRoot;
            }
        }
        // write to file
        outfile << decodedTextStream.str();

        // break the while loop
        if (eof_found) {
            break;
        }
        // concatenate the remaining to the result
        remaining = result.substr(flag + 1);
    }

    // close the writing file
    outfile.close();
    // close the storage object for reading
    storage->close();
    // delete dynamic allocate
    delete storage;
}