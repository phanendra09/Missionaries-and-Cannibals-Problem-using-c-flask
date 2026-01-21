#include <iostream>
#include <vector>
#include <queue>
#include <set>
#include <tuple>
#include <algorithm>

using namespace std;

struct State {
    int M_left, C_left, boat; // boat: 0=left, 1=right
    vector<State> path;
};

// Check if the state is valid (missionaries not eaten)
bool valid(int M_left, int C_left) {
    int M_right = 3 - M_left;
    int C_right = 3 - C_left;

    if (M_left < 0 || M_left > 3 || C_left < 0 || C_left > 3) return false;

    // Missionaries outnumbered on left?
    if (M_left > 0 && C_left > M_left) return false;
    // Missionaries outnumbered on right?
    if (M_right > 0 && C_right > M_right) return false;

    return true;
}

int main() {
    queue<State> q;
    set<tuple<int,int,int>> visited;

    // Initial state: 3 Missionaries, 3 Cannibals, Boat on Left (0)
    State start = {3, 3, 0};
    start.path.push_back(start);
    
    q.push(start);
    visited.insert({3, 3, 0});

    // Possible moves: {M, C}
    vector<pair<int,int>> moves = {
        {1,0}, {2,0}, {0,1}, {0,2}, {1,1}
    };

    while(!q.empty()) {
        State cur = q.front(); 
        q.pop();

        // Goal state: 0 Missionaries, 0 Cannibals on Left, Boat on Right (1)
        if (cur.M_left == 0 && cur.C_left == 0 && cur.boat == 1) {
            for (auto &s : cur.path) {
                cout << s.M_left << " " << s.C_left << " " << s.boat << endl;
            }
            return 0;
        }

        for (auto &mv : moves) {
            int M = mv.first;
            int C = mv.second;
            
            int nM = cur.M_left;
            int nC = cur.C_left;
            int nb = cur.boat;

            if (cur.boat == 0) { // Moving Left -> Right
                nM -= M; 
                nC -= C; 
                nb = 1;
            } else { // Moving Right -> Left
                nM += M; 
                nC += C; 
                nb = 0;
            }

            if (valid(nM, nC)) {
                if (!visited.count({nM, nC, nb})) {
                    visited.insert({nM, nC, nb});
                    State nxt = {nM, nC, nb, cur.path};
                    nxt.path.push_back({nM, nC, nb});
                    q.push(nxt);
                }
            }
        }
    }
    return 0;
}