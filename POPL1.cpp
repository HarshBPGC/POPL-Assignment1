


#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <functional>
#include <memory>
#include <string>
#include <queue>
#include <limits>
#include <cstdio>

using namespace std;

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif

// Abstract base class for input sources
class InputSource {
public:
    virtual ~InputSource() = default;
    virtual bool hasNext() = 0;
    virtual int getNext() = 0;
    virtual void reset() = 0;
};

// Keyboard input implementation
class KeyboardInput : public InputSource {
private:
    vector<int> data;
    size_t index;
    bool loaded;

public:
    KeyboardInput() : index(0), loaded(false) {}
    
    void loadData() {
        if (loaded) return;
        
        cout << "Enter integers (press Enter twice to finish):\n";
        string line;
        
        while (getline(cin, line) && !line.empty()) {
            istringstream iss(line);
            int num;
            while (iss >> num) {
                data.push_back(num);
            }
        }
        loaded = true;
    }
    
    bool hasNext() override {
        if (!loaded) loadData();
        return index < data.size();
    }
    
    int getNext() override {
        if (!loaded) loadData();
        return index < data.size() ? data[index++] : 0;
    }
    
    void reset() override {
        index = 0;
    }
};

// File input implementation
class FileInput : public InputSource {
private:
    ifstream file;
    string filename;
    int nextValue;
    bool hasNextValue;

public:
    FileInput(const string& fname) : filename(fname), hasNextValue(false) {
        file.open(filename);
        if (!file.is_open()) {
            throw runtime_error("Cannot open file: " + filename);
        }
        readNext();
    }
    
    ~FileInput() {
        if (file.is_open()) {
            file.close();
        }
    }
    
    void readNext() {
        hasNextValue = (file >> nextValue);
    }
    
    bool hasNext() override {
        return hasNextValue;
    }
    
    int getNext() override {
        int value = nextValue;
        readNext();
        return value;
    }
    
    void reset() override {
        file.clear();
        file.seekg(0, ios::beg);
        readNext();
    }
};

// Network input implementation
class NetworkInput : public InputSource {
private:
    int sockfd;
    vector<int> buffer;
    size_t bufferIndex;
    bool connected;

public:
    NetworkInput(int port) : sockfd(-1), bufferIndex(0), connected(false) {
        setupServer(port);
    }
    
    ~NetworkInput() {
        if (sockfd != -1) {
#ifdef _WIN32
            closesocket(sockfd);
            WSACleanup();
#else
            close(sockfd);
#endif
        }
    }
    
    void setupServer(int port) {
#ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
            throw runtime_error("WSAStartup failed");
        }
#endif
        
        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0) {
            throw runtime_error("Cannot create socket");
        }
        
        int opt = 1;
        setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));
        
        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        serverAddr.sin_port = htons(port);
        
        if (bind(sockfd, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
            throw runtime_error("Bind failed");
        }
        
        if (listen(sockfd, 1) < 0) {
            throw runtime_error("Listen failed");
        }
        
        cout << "Server listening on port " << port << endl;
    }
    
    void acceptConnection() {
        if (connected) return;
        
        sockaddr_in clientAddr;
        socklen_t clientLen = sizeof(clientAddr);
        int clientSock = accept(sockfd, (sockaddr*)&clientAddr, &clientLen);
        
        if (clientSock < 0) {
            throw runtime_error("Accept failed");
        }
        
        cout << "Client connected" << endl;
        
        char buffer_char[1024];
        int bytesRead = recv(clientSock, buffer_char, sizeof(buffer_char) - 1, 0);
        
        if (bytesRead > 0) {
            buffer_char[bytesRead] = '\0';
            istringstream iss(buffer_char);
            int num;
            while (iss >> num) {
                buffer.push_back(num);
            }
        }
        
#ifdef _WIN32
        closesocket(clientSock);
#else
        close(clientSock);
#endif
        connected = true;
    }
    
    bool hasNext() override {
        if (!connected) acceptConnection();
        return bufferIndex < buffer.size();
    }
    
    int getNext() override {
        if (!connected) acceptConnection();
        return bufferIndex < buffer.size() ? buffer[bufferIndex++] : 0;
    }
    
    void reset() override {
        bufferIndex = 0;
    }
};

// External sorting class for large datasets
class ExternalSorter {
private:
    static const size_t CHUNK_SIZE = 1000; // Adjust based on memory constraints
    string tempDir;
    vector<string> tempFiles;
    
    string createTempFile(int index) {
        return tempDir + "temp_" + to_string(index) + ".dat";
    }
    
    void sortAndWriteChunk(vector<int>& chunk, const string& filename) {
        sort(chunk.begin(), chunk.end());
        
        ofstream file(filename, ios::binary);
        if (!file) {
            throw runtime_error("Cannot create temp file: " + filename);
        }
        
        for (int val : chunk) {
            file.write(reinterpret_cast<const char*>(&val), sizeof(int));
        }
    }
    
    vector<int> readChunk(const string& filename) {
        vector<int> chunk;
        ifstream file(filename, ios::binary);
        
        if (file) {
            int val;
            while (file.read(reinterpret_cast<char*>(&val), sizeof(int))) {
                chunk.push_back(val);
            }
        }
        return chunk;
    }
    
public:
    ExternalSorter(const string& tmpDir = "./") : tempDir(tmpDir) {}
    
    ~ExternalSorter() {
        // Clean up temp files
        for (const auto& file : tempFiles) {
            remove(file.c_str());
        }
    }
    
    void sort(InputSource& input, function<void(int)> output) {
        // Phase 1: Create sorted chunks
        vector<int> chunk;
        int chunkIndex = 0;
        
        while (input.hasNext()) {
            chunk.push_back(input.getNext());
            
            if (chunk.size() >= CHUNK_SIZE) {
                string tempFile = createTempFile(chunkIndex++);
                sortAndWriteChunk(chunk, tempFile);
                tempFiles.push_back(tempFile);
                chunk.clear();
            }
        }
        
        // Handle remaining data
        if (!chunk.empty()) {
            string tempFile = createTempFile(chunkIndex++);
            sortAndWriteChunk(chunk, tempFile);
            tempFiles.push_back(tempFile);
        }
        
        // Phase 2: Merge sorted chunks
        if (tempFiles.size() == 1) {
            // Single chunk case
            auto data = readChunk(tempFiles[0]);
            for (int val : data) {
                output(val);
            }
        } else {
            // Multi-way merge
            mergeChunks(output);
        }
    }
    
private:
    void mergeChunks(function<void(int)> output) {
        struct ChunkReader {
            ifstream file;
            int current;
            bool hasData;
            
            ChunkReader(const string& filename) : file(filename, ios::binary), hasData(false) {
                readNext();
            }
            
            void readNext() {
                hasData = file.read(reinterpret_cast<char*>(&current), sizeof(int));
            }
        };
        
        vector<unique_ptr<ChunkReader>> readers;
        for (const auto& file : tempFiles) {
            readers.push_back(make_unique<ChunkReader>(file));
        }
        
        auto compare = [](const unique_ptr<ChunkReader>& a, const unique_ptr<ChunkReader>& b) {
            return a->current > b->current;
        };
        
        priority_queue<unique_ptr<ChunkReader>, vector<unique_ptr<ChunkReader>>, decltype(compare)> pq(compare);
        
        for (auto& reader : readers) {
            if (reader->hasData) {
                pq.push(move(reader));
            }
        }
        
        while (!pq.empty()) {
            auto minReader = move(const_cast<unique_ptr<ChunkReader>&>(pq.top()));
            pq.pop();
            
            output(minReader->current);
            minReader->readNext();
            
            if (minReader->hasData) {
                pq.push(move(minReader));
            }
        }
    }
};

// Main sorting function - callable from anywhere
class SortingEngine {
public:
    // In-memory sorting for small datasets
    static vector<int> sortInMemory(InputSource& input) {
        vector<int> data;
        
        while (input.hasNext()) {
            data.push_back(input.getNext());
        }
        
        sort(data.begin(), data.end());
        return data;
    }
    
    // External sorting for large datasets
    static void sortExternal(InputSource& input, function<void(int)> output, const string& tempDir = "./") {
        ExternalSorter sorter(tempDir);
        sorter.sort(input, output);
    }
};

// Main function to demonstrate the sorting functionality
int main() {
    try {
        cout << "Choose input source:\n";
        cout << "1. Keyboard input\n";
        cout << "2. File input\n";
        cout << "3. Network input\n";
        cout << "Enter choice (1-3): ";
        
        int choice;
        cin >> choice;
        
        unique_ptr<InputSource> input;
        
        switch (choice) {
            case 1:
                input = make_unique<KeyboardInput>();
                break;
            case 2: {
                string filename;
                cout << "Enter filename: ";
                cin >> filename;
                input = make_unique<FileInput>(filename);
                break;
            }
            case 3: {
                int port;
                cout << "Enter port number: ";
                cin >> port;
                input = make_unique<NetworkInput>(port);
                break;
            }
            default:
                cout << "Invalid choice. Using keyboard input.\n";
                input = make_unique<KeyboardInput>();
                break;
        }
        
        cout << "\nSorting data...\n";
        
        // Use in-memory sorting for demonstration
        auto sortedData = SortingEngine::sortInMemory(*input);
        
        cout << "Sorted data:\n";
        for (int val : sortedData) {
            cout << val << " ";
        }
        cout << endl;
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
