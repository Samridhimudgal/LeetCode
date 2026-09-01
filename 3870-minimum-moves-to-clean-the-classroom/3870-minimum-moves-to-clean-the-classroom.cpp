class Solution {
public:
    int minMoves(vector<string>& classroom, int energy) {
        int m = classroom.size(), n = classroom[0].size();
        int sx = -1, sy = -1, cnt = 0;
        vector<vector<int>> litterIdx(m, vector<int>(n, -1));

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                char c = classroom[i][j];
                if (c == 'S') { sx = i; sy = j; }
                else if (c == 'L') { litterIdx[i][j] = cnt++; }
            }
        }

        if (cnt == 0) return 0;

        int fullMask = (1 << cnt) - 1;
        // visited[x][y][e][mask]
        vector<vector<vector<vector<bool>>>> visited(
            m, vector<vector<vector<bool>>>(
                n, vector<vector<bool>>(
                    energy + 1, vector<bool>(1 << cnt, false))));

        // state: (x, y, e, mask)
        queue<tuple<int,int,int,int>> q;
        int startMask = 0; // 'S' cell is never 'L'
        q.push({sx, sy, energy, startMask});
        visited[sx][sy][energy][startMask] = true;

        int dx[4] = {0, 0, 1, -1};
        int dy[4] = {1, -1, 0, 0};

        int moves = 0;
        while (!q.empty()) {
            int sz = q.size();
            for (int k = 0; k < sz; k++) {
                auto [x, y, e, mask] = q.front(); q.pop();

                if (mask == fullMask) return moves;
                if (e == 0) continue; // stuck, cannot move further

                for (int d = 0; d < 4; d++) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                    char c = classroom[nx][ny];
                    if (c == 'X') continue;

                    int ne = e - 1;
                    if (c == 'R') ne = energy; // reset on arrival

                    int nmask = mask;
                    if (c == 'L' && litterIdx[nx][ny] != -1) {
                        nmask |= (1 << litterIdx[nx][ny]);
                    }

                    if (!visited[nx][ny][ne][nmask]) {
                        visited[nx][ny][ne][nmask] = true;
                        q.push({nx, ny, ne, nmask});
                    }
                }
            }
            moves++;
        }

        return -1;
    }
};