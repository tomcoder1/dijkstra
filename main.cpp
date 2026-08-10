#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <climits>
#include <cctype>
using namespace std;

const long long INF = LLONG_MAX;

struct Edge {
    long to;
    long weight;
};

struct Node {
    long long dist;
    long vertex;
};

class Graph {
public:
    vector<string> names;
    vector<long> cycleTime;
    vector<vector<Edge>> adjacencyList;

    Graph(long n) {
        names.resize(n);
        cycleTime.resize(n);
        adjacencyList.resize(n);
    }

    void addVertex(long index, string name, long time);
    long findVertex(string name);
    void addEdge(string from, string to, long weight);
    void print();
    void fprint(ofstream& fout);
};

class MinHeap {
private:
    Node* heap;
    long heapSize;
    long capacity;

    bool smaller(Node a, Node b) {
        if (a.dist != b.dist) return a.dist < b.dist;
        return a.vertex < b.vertex;
    }

    void swapNode(long i, long j) {
        Node temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void resize() {
        long newCapacity = capacity * 2;
        Node* newHeap = new Node[newCapacity];

        for (long i = 0; i < heapSize; i++) {
            newHeap[i] = heap[i];
        }

        delete[] heap;
        heap = newHeap;
        capacity = newCapacity;
    }

    void heapifyUp(long index) {
        while (index > 0) {
            long parent = (index - 1) / 2;

            if (smaller(heap[index], heap[parent])) {
                swapNode(index, parent);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(long index) {
        while (true) {
            long left = index * 2 + 1;
            long right = index * 2 + 2;
            long smallest = index;

            if (left < heapSize && smaller(heap[left], heap[smallest])) {
                smallest = left;
            }

            if (right < heapSize && smaller(heap[right], heap[smallest])) {
                smallest = right;
            }

            if (smallest != index) {
                swapNode(index, smallest);
                index = smallest;
            } else {
                break;
            }
        }
    }

public:
    MinHeap(long initialCapacity = 16) {
        capacity = initialCapacity;
        heapSize = 0;
        heap = new Node[capacity];
    }

    ~MinHeap() {
        delete[] heap;
    }

    bool empty() {
        return heapSize == 0;
    }

    void push(Node node) {
        if (heapSize == capacity) {
            resize();
        }

        heap[heapSize] = node;
        heapifyUp(heapSize);
        heapSize++;
    }

    Node top() {
        return heap[0];
    }

    void pop() {
        if (heapSize == 0) return;

        heap[0] = heap[heapSize - 1];
        heapSize--;

        if (heapSize > 0) {
            heapifyDown(0);
        }
    }
};

long long departTime(long long time, long cycle);
string trim(string s);
bool isNumber(string s);
vector<string> split(string s, char delimiter);
void dijkstra(const Graph& g, long source, long target, vector<long long>& distance, vector<long>& parent);
string pathString(const Graph& g, long source, long target, const vector<long>& parent);

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Usage: ./StudentID tests.txt StudentID.txt" << endl;
        return 1;
    }

    ifstream fin(argv[1]);
    ofstream fout(argv[2]);

    if (!fin) {
        cout << "Cannot open input file." << "\n";
        return 1;
    }

    if (!fout) {
        cout << "Cannot open output file." << "\n";
        return 1;
    }

    vector<string> lines;
    string line;

    while (getline(fin, line)) {
        line = trim(line);
        if (!line.empty()) {
            lines.push_back(line);
        }
    }

    long idx = 0;
    long t = stol(lines[idx++]);

    while (t--) {
        long n = stol(lines[idx++]);
        Graph g(n);

        for (long i = 0; i < n; i++) {
            vector<string> parts = split(lines[idx++], ',');

            g.addVertex(i, parts[0], stol(parts[1]));
        }

        while (idx < (long)lines.size() && !isNumber(lines[idx])) {
            vector<string> parts = split(lines[idx++], ',');

            g.addEdge(parts[0], parts[1], stol(parts[2]));
        }

        vector<long long> distance(n);
        vector<long> parent(n);

        long source = g.findVertex("A");
        long target = g.findVertex("G");

        if (source < 0 || target < 0) {
            cout << -1 << "\n" << "No path\n";
            fout << -1 << "\n" << "No path\n";
        } else {
            dijkstra(g, source, target, distance, parent);

            if (distance[target] == INF) {
                cout << -1 << "\n" << "No path\n";
                fout << -1 << "\n" << "No path\n";
            } else {
                string path = pathString(g, source, target, parent);
                cout << distance[target] << "\n" << path << "\n";
                fout << distance[target] << "\n" << path << "\n";
            }
        }
    }
    return 0;
}

void Graph::addVertex(long index, string name, long time) {
    names[index] = name;
    cycleTime[index] = time;
}

long Graph::findVertex(string name) {
    for (long i = 0; i < (long)names.size(); i++) {
        if (names[i] == name) {
            return i;
        }
    }
    return -1;
}

void Graph::addEdge(string from, string to, long weight) {
    long u = findVertex(from);
    long v = findVertex(to);

    if (u < 0 || v < 0) return;

    adjacencyList[u].push_back({v, weight});
    adjacencyList[v].push_back({u, weight});
}

void Graph::print() {
    for (long i = 0; i < (long)adjacencyList.size(); i++) {
        cout << names[i] << " with time = " << cycleTime[i] << ":  ";

        for (long j = 0; j < (long)adjacencyList[i].size(); j++) {
            cout << names[adjacencyList[i][j].to] << "," << adjacencyList[i][j].weight << "  ";
        }

        cout << "\n";
    }
}

void Graph::fprint(ofstream& fout) {
    for (long i = 0; i < (long)adjacencyList.size(); i++) {
        fout << names[i] << " with time = " << cycleTime[i] << ":  ";

        for (long j = 0; j < (long)adjacencyList[i].size(); j++) {
            fout << names[adjacencyList[i][j].to] << "," << adjacencyList[i][j].weight << "  ";
        }

        fout << "\n";
    }
}

long long departTime(long long time, long cycle) {
    if (time <= 30) return time;
    if (cycle <= 0) return time;
    if (time % cycle == 0) return time;
    return time + (cycle - (time % cycle));
}

string trim(string s) {
    while (!s.empty() && isspace((unsigned char)s.front())) s.erase(s.begin());
    while (!s.empty() && isspace((unsigned char)s.back())) s.pop_back();
    return s;
}

bool isNumber(string s) {
    s = trim(s);

    if (s.empty()) return false;

    for (char c : s) {
        if (!isdigit(c)) {
            return false;
        }
    }

    return true;
}

vector<string> split(string s, char delimiter) {
    vector<string> result;
    string part;
    stringstream ss(s);

    while (getline(ss, part, delimiter)) {
        result.push_back(trim(part));
    }

    return result;
}

void dijkstra(const Graph& g, long source, long target, vector<long long>& distance, vector<long>& parent) {
    long n = g.names.size();
    vector<bool> inTree(n, false);

    distance.assign(n, INF);
    parent.assign(n, -1);
    distance[source] = 0;

    MinHeap pq(n + 5);
    pq.push({0, source});

    while (!pq.empty() && !inTree[target]) {
        Node current = pq.top();
        pq.pop();
        long recent = current.vertex;

        if (inTree[recent]) continue;
        if (current.dist != distance[recent]) continue;
        
        inTree[recent] = true;
        if (recent == target) break;
        long long leaveTime = departTime(distance[recent], g.cycleTime[recent]);

        for (Edge adj: g.adjacencyList[recent]) {
            long u = adj.to;
            if (!inTree[u] && leaveTime + adj.weight < distance[u]) {
                distance[u] = leaveTime + adj.weight;
                parent[u] = recent;
                pq.push({distance[u], u});
            }
        }
    }
}

string pathString(const Graph& g, long source, long target, const vector<long>& parent) {
    vector<long> path;

    long i = target;
    path.push_back(target);

    while (i != source) {
        i = parent[i];
        path.push_back(i);
    }

    string output = "";

    for (long i = path.size() - 1; i >= 0; i--) {
        output = output + g.names[path[i]] + " ";
    }

    return trim(output);
}