#include <iostream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

struct Process {
    char name;
    int arrivalTime;
    int serviceTime;
    int priority;
};
struct Algorithm {
    int id;
    int quantum;
};

vector<string> split(const string& input, char delimiter) {
    vector<string> result;
    stringstream ss(input);
    string token;
    while (getline(ss, token, delimiter)) {
        result.resize(result.size() + 1);
        result[result.size() - 1] = token;
    }

    return result;
}
void parseAlgorithm(const string& token, Algorithm& alg) {
    vector<string> parts = split(token, '-');
    alg.id = stoi(parts[0]);
    alg.quantum = 0;
    if (parts.size() == 2) {
        alg.quantum = stoi(parts[1]);
    }
}
Process parseProcess(const string& line, bool isAging) {
    vector<string> parts = split(line, ',');
    Process p;
    p.name = parts[0][0];
    p.arrivalTime = stoi(parts[1]);
    if (isAging) {
        p.serviceTime = 0;
        p.priority = stoi(parts[2]);
    }
    else {
        p.serviceTime = stoi(parts[2]);
        p.priority = 0;
    }
    return p;
}
