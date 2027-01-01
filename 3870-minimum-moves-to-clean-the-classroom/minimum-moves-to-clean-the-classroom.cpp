class Solution {
public:
    int start_r,start_c,r,c,e;
    int cnt; // no. of litters
    struct state{
        int curr_r;
        int curr_c;
        int curr_e;
        int mask;
    };
    vector<vector<int>>directions = {{0,1},{1,0},{0,-1},{-1,0}};
    int minMoves(vector<string>& classroom, int energy) {
        r = classroom.size(); c = classroom[0].size();
        vector<vector<int>> litter_mark(r, vector<int>(c, -1));
        e = energy;
        cnt = 0;
        for(int i = 0;i<classroom.size();i++){
            for(int j = 0;j<classroom[i].size();j++){
                if(classroom[i][j] == 'L'){
                    litter_mark[i][j] = cnt;
                    cnt++;
                }else if(classroom[i][j] == 'S'){
                    start_r = i;
                    start_c = j;
                }
            }
        }
        if(cnt == 0)return 0;
        int allLitterCollected = (1 << cnt) - 1; // 2^cnt - 1;

        bool visited[r+1][c+1][energy+1][allLitterCollected+1];
        memset(visited,false,sizeof(visited));

        queue<state>q;
        q.push({start_r,start_c,energy,0});

        int moves = 0;
        
        // BFS 
        while(!q.empty()){
            int len = q.size();

            while(len--){
                state curr = q.front();
                q.pop();

                if(curr.mask == allLitterCollected)return moves;
                if(curr.curr_e == 0)continue;

                for(auto &dir: directions){
                    int next_r = curr.curr_r + dir[0];
                    int next_c = curr.curr_c + dir[1];

                    if(next_r < 0 || next_r >= r || next_c < 0 || next_c >= c)
                        continue; // out of bounds
                    
                    char cell = classroom[next_r][next_c];
                    if(cell == 'X')continue;
                    int next_e = (cell == 'R'?e : curr.curr_e - 1);
                    int next_mask = curr.mask;
                    if(cell == 'L'){
                        next_mask |= (1 << (litter_mark[next_r][next_c]));
                    }

                    if(!visited[next_r][next_c][next_e][next_mask]){
                        visited[next_r][next_c][next_e][next_mask] = true;
                        q.push({next_r,next_c,next_e,next_mask});
                    }
                }
            }
            moves++;
        }
        return -1;
    }
};