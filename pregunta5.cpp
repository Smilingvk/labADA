#include <bits/stdc++.h>
using namespace std;

static int cnt = 0;
static vector<int> pre;
static int indent = 0; 

void printIndent() {
    for (int i = 0; i < indent; ++i) cout << "  ";
}

void dfsR(const vector<vector<int>> &adj, int v) {
    printIndent(); cout << "dfsR(" << v << ")\n";

    pre[v] = cnt++;
    indent++;
    printIndent(); cout << "visit " << v << " (pre=" << pre[v] << ")\n";

    for (int w : adj[v]) {
        printIndent(); cout << "check " << v << " -> " << w;
        if (pre[w] == -1) cout << " (not visited)\n";
        else cout << " (already visited)\n";

        if (pre[w] == -1) {
            dfsR(adj, w);
        }
    }

    indent--;
    printIndent(); cout << "return dfsR(" << v << ")\n";
}

void GRAPHdfs(const vector<vector<int>> &adj) {
    int V = (int)adj.size();
    cnt = 0;
    pre.assign(V, -1);
    indent = 0;

    for (int v = 0; v < V; ++v) {
        if (pre[v] == -1) {
            printIndent(); cout << "start dfs at " << v << "\n";
            dfsR(adj, v);
        }
    }
}

vector<vector<int>> readAdjacencyFile(const string &filename) {
    istream *inptr = nullptr;
    ifstream fin;
    if (filename != "-") {
        fin.open(filename);
        if (!fin.is_open()) {
            cerr << "Error: no se pudo abrir '" << filename << "'\n";
            exit(EXIT_FAILURE);
        }
        inptr = &fin;
    } else {
        inptr = &cin;
    }
    istream &in = *inptr;

    string line;
    if (!std::getline(in, line)) {
        cerr << "Error: no se pudo leer la primera línea (V)\n";
        exit(EXIT_FAILURE);
    }
    auto trim = [](string &s){
        size_t a = s.find_first_not_of(" \t\r\n");
        size_t b = s.find_last_not_of(" \t\r\n");
        if (a == string::npos) { s.clear(); return; }
        s = s.substr(a, b-a+1);
    };
    trim(line);
    if (line.empty()) {
        cerr << "Error: primera línea vacía\n";
        exit(EXIT_FAILURE);
    }
    int V;
    try {
        V = stoi(line);
    } catch (...) {
        cerr << "Error: formato inválido en la primera línea (no es un entero)\n";
        exit(EXIT_FAILURE);
    }
    if (V < 0) {
        cerr << "Error: V debe ser >= 0\n";
        exit(EXIT_FAILURE);
    }

    vector<vector<int>> adj(V);

    for (int i = 0; i < V; ++i) {
        if (!std::getline(in, line)) {
            continue;
        }
        trim(line);
        if (line.empty()) continue;

        istringstream iss(line);
        int v;
        if (!(iss >> v)) continue; 
        if (v < 0 || v >= V) {
            cerr << "Error: índice de vértice fuera de rango en la línea " << (i+2) << ": " << v << "\n";
            exit(EXIT_FAILURE);
        }
        int w;
        while (iss >> w) {
            if (w < 0 || w >= V) {
                cerr << "Error: vecino fuera de rango en la línea " << (i+2) << ": " << w << "\n";
                exit(EXIT_FAILURE);
            }
            adj[v].push_back(w);
        }
    }

    return adj;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " archivo_adyacencia.txt\n";
        cerr << "  usa '-' para leer desde stdin\n";
        return EXIT_FAILURE;
    }

    string filename = argv[1];
    auto adj = readAdjacencyFile(filename);

    pre.assign(adj.size(), -1);

    GRAPHdfs(adj);

    cout << "\nResultado pre[] (descubrimiento):\n";
    for (size_t v = 0; v < adj.size(); ++v) {
        cout << "pre[" << v << "] = " << pre[v] << "\n";
    }

    return 0;
}
